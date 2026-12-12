# Placement and the mix

How a playing sound is heard from where it stands: how loud it is at its distance, from which speakers it comes, how its pitch shifts as it moves, and the chain of effects and mixers it passes before the output. It belongs to the [Sound](index.md) section, after [Playback](playback.md), which tells how the voice started.

!!! warning "Partial"
    The classes and members are [DWARF](../../../reference/glossary.md#dwarf)'s. `sSound::setListeningMatrix`, `Voice::updateVolume`, `moveEffect` and the speaker-angle setters have [rendered bodies](../../../reference/glossary.md#rendered-body); the distance, pan and Doppler steps are read from IDA's decompilation of `Voice::updatePosition`, `Voice::update` and `getDistanceCurveVolume`, which are [stubs](../../../reference/glossary.md#stub) in the reconstruction (corroboration only).

## Listeners

The sound system hears the world from up to four listeners (`sSound::mListening[4]`). A listener is a matrix, its inverse and its previous position; `setListeningMatrix(matrix, index)` (a rendered body) stores the matrix and its inverse and passes the matrix to the panner. A bit mask says which listeners are active (`mActiveListeningIndexBit`), and a voice can be heard by all of them or by some (`mListeningIndexBit`). Four listeners serve a split screen or a sound heard at two places at once; in this game the camera's listener is the usual one *(inferred: `getActiveListening0` to `3` and the per-listener members are all the evidence)*.

## Distance

Every frame a voice measures its distance to each listener it is heard by, the straight-line distance from the listener's position to the sound's, and keeps the last frame's value beside it (`Voice::mDistance[listener][2]`). For a sound that follows a joint (`REQUEST_TYPE_PURSUE`) it reads the joint's position first (IDA, `Voice::updatePosition`).

How the distance changes the sound is not a formula in the code but a curve in a file. The request element names three curves by id: one for the volume, one for the effect send (how much of the sound goes to the reverb), and one for the low-frequency send. `getDistanceCurveVolume(type, curveId, position, listener, mode)` (IDA) measures the distance and looks the value up in the shared curve set ([rSoundCurveSet](../../../reference/resource-classes/sound/rSoundCurveSet.md)) with `getVolume`, `getEffectSend` or `getLFE`; asked in decibels, it returns 20 · log10 of the gain, and −96 dB for silence. So a distant sound becomes both quieter and more reverberant by the shape the sound designer drew, and each request can use its own shape.

A sound can also depend on the direction to the listener. The directional set ([rSoundDirectionalSet](../../../reference/resource-classes/sound/rSoundDirectionalSet.md)) holds curves by angle, and a request element names one (`mDirectionalCurveId`): a horn or a voice is louder in front of its source than behind it *(the use is inferred from the names)*.

## Speakers and panning

The voice's gains are worked out per output channel. `Voice::updateVolume` (a rendered body) multiplies the voice's volume by its ratio, its extra volume and its category's master volume, does the same for the effect send, and multiplies the low-frequency send by the low-frequency master; then it pans by the source's channel count: a mono source (`updateVolume1ch`), a stereo source (`updateVolume2ch`), a 5.1 source (`updateVolume6ch`), or a speaker set (`updateVolumeSpeakerSet`).

The panner (`cSoundPanner`) places a mono source between the output speakers by its direction from the listener. The speakers' angles are settings: front and surround angles for 5.1, and for 7.1 a third, the back pair *(inferred from the name `enhanceAngle`)* (`sSound::SpeakerAngle`: `frontAngle`, `surroundAngle`, `enhanceAngle`), with the ITU-R layout as a preset (`setSpeakerAngle51ItuR`, a rendered body that takes `cSoundPanner::DefaultSpeakerAngleL` and `DefaultSpeakerAngleLs`, converts them to degrees, and accepts a front angle under 89.9° and a surround angle from 90° to 179.9°). A voice also has an *interior distance* (`mInteriorDistance`, from the request element): inside it the source is too close to have one direction, and is spread over the speakers *(inferred from the name)*. Other switches shape the result: a −3 dB pan law at the centre (`mIsPanDepthMinus3dB`, *[inferred](../../../reference/glossary.md#inferred) from the name*), a centre volume per voice, and whether a 5.1 source is diffused (`mIs51SourceDiffuse`).

A *speaker set* (`rSoundSpeakerSet`) makes one sound come from several points, such as a river along its bank. Each point has a position and a directional intensity, and the voice measures its distance to each (IDA, `Voice::updatePosition` with `rSoundSpeakerSetXml::getPositionAndIntensity`).

When the output has fewer or more channels than the mix, `sSound::AudioOut::upDownMix` folds or spreads it, with four gains the options can set in decibels: centre, low-frequency, surround and enhance (`mUpDownMixGains`, `setUpDownMixCenterGain` and its kin).

## The Doppler shift

A sound that approaches rises in pitch and one that recedes falls. The voice works out the shift from how its distance changed since the last frame (IDA, `Voice::updatePosition`). With *v* the rate at which the distance grows (the change since the last frame, scaled by the frame rate) and *c* the speed of sound (`mSonicSpeed`), the shift in cents (hundredths of a semitone) is

shift = 1200 · log2( *c* / max(0.1 · *c*, *c* + *v*) ) × the voice's Doppler scale × the master Doppler scale,

so a receding sound (*v* > 0) is lowered, an approaching one raised, and the bound at a tenth of *c* keeps a fast approach from raising it without limit. A voice with a Doppler scale of 0 keeps its pitch. The final pitch is 2^((pitch + shift + extra pitch) / 1200) times the wave's own rate (IDA, `Voice::update`): the request's pitch, the shift and any extra pitch the game adds are all in cents.

## Effects and the mix

After its pan, a voice feeds the platform's mixer, NGS2. The sound system builds it as racks of NGS2 voices (`sSound::NGS2Rack…`): a sampler voice per playing sound, submixer voices that group them, reverb voices and a mastering voice. Two routings exist, one with no effects (`NGS2RoutingNoEffect`) and one with reverb and equalizers (`NGS2RoutingReverbEQ`) *(the choice between them at start-up is not read: `setRouting` is a stub)*.

- **Reverb.** Up to four reverbs run at once (`mReverbResource`, four works), each with a preset from the reverb list ([rSoundReverb](../../../reference/resource-classes/sound/rSoundReverb.md)) on the platform's I3DL2 reverb, the standard set of room parameters. A voice sends to them by its effect-send level, and each reverb's return can be sent to chosen speakers (`setReverbOutputChannel`). The stage or area switches the preset with a fade (`setReverbId(id, index, fadeTime)`).
- **Equalizers.** Nine equalizers (`EQ_CATEGORY`: four for the voices' categories, four for the reverb returns, one for the master), each of four bands that can each be on or off (`EQ_ENABLE_SW`), of the kinds peaking, low shelf, high pass, high shelf and low pass (`EQ_FILTER_TYPE`), with presets from the equalizer list ([rSoundEQ](../../../reference/resource-classes/sound/rSoundEQ.md)), switched with a fade (`setEQId(id, fadeTime)`). `moveEffect` (a rendered body) steps the four reverbs and the nine equalizers every frame, so a fade between presets moves smoothly.
- **The master.** The mix ends in a compressor and a limiter (`mCompressor`, `mLimitter`, `cSoundCompressor`, `cSoundLimitter`), run as a submixer stage (`NGS2VoiceSubmixerCompLimitter::process`), which keep the sum of many loud sounds from clipping. A silence detector (`cSoundSilentDetectFilter`) and an RMS meter (`cSoundMeterRms`) watch the signal.

Above the effects sits the game's mix: a sub-mixer state ([rSoundSubMixer](../../../reference/resource-classes/sound/rSoundSubMixer.md)) moves the faders of named sends over a transition, a hold and a release, as an event does around its cut scene ([Sound](../../resources/sound.md#how-a-sound-is-heard)).

## What is still unknown

- How the panner divides a source among four, six or eight speakers (`cSoundPanner::pan4ch`, `pan51ch`, `pan71ch`, not read here). For two speakers it is now read (IDA, PS4, `cSoundPanner::getGains`): the source is turned into the listener's space, a source behind the listener is mirrored to the front, and a source outside the two speakers' angles goes wholly to the nearer one. Between them the source's direction is written as a sum of the two speakers' directions, the two weights are scaled to length 1, and each speaker's gain is its weight squared, so the two gains always add up to 1.
- How the intersect volume for a voice in the world is computed. Who sets these volumes is now read (IDA, PS4): only the sound extension does, from three places. Its ambient and weather volume changes (`sSoundExt::moveAmbientVolumeChange`, `moveWeatherVolumeChange`) lower a voice by a given number of decibels spread over an hour of game time, per viewport; and a voice callback (`intersectVolume`) applies the player's option volume and works with the sound occlusion segments (`uSoundOcclusion`), whose reading is not followed here.
- The routing graph NGS2 is given for each output layout. The two routing functions are not stubs in IDA but are not read in full: the system's connects the mastering rack's voices, and the reverb and EQ one connects a compressor and limiter, a master EQ, the reverbs with their silence-detect filters, and the EQs before and after the reverb.

Checked again against the newest reconstruction: `cSoundPanner::getGains` is still one of the [stubs](../../../reference/glossary.md#stub).
