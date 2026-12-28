# Playback: from a request to a voice

How one sound effect or one stream starts playing: what the game hands the sound system, how the system finds the waves to play, which voice plays them, and what happens when every voice is busy. It belongs to the [Sound](index.md) section; the files named here are described on [Sound](../../resources/sound.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `sSound::executeExtractPlaySe`, `rSoundBank::enumAdaptedElement` and `StreamVoice::setFadeParam`.

## What the game asks for

A sound effect is asked for by a request table and a number: `sSound::requestSe(pRequest, reqNo, thisId, …)`, in four forms that give no position, a position, a position and an orientation, or a coordinate and a joint that the sound follows. The three forms of `REQUEST_TYPE` match them: no position, a fixed position, and *pursue*, which reads the owner's joint again every frame. The game's layer (`sSoundExt::requestSe` and `requestSeEx`) adds the game's choices before it asks: a parameter offset that varies the volume by the kind of model that makes the sound (`setExVolumeParamOfs`, from [rSoundParamOfs](../../../reference/resource-classes/sound/rSoundParamOfs.md)), and a check that drops a sound whose curve would make it silent where it stands (`checkVolumeZero`) *(the second is inferred from the name)*.

The ask is written as an entry into a ring that the sound system's update thread reads ([Asking and playing are apart](index.md#asking-and-playing-are-apart)). Everything below happens on that thread.

## A request element is a small program

The request table's element for the number holds a command (IDA's decompilation of `extractRequestSe`):

- **1, play**: play a program of a bank (the element's `mpBank` and `mProgramNo`), with a key and a velocity, the element's own two bytes; the velocity is clamped to 127.
- **2, key off**: stop the matching voices as a key release, so that each fades by its release envelope (`STOP_TYPE_KEYOFF`).
- **3, stop**: stop the matching voices at once.

An element can then name another request number (`mLink`). The extraction follows the chain until an element links to nothing (−1) or to itself, at most `mSeLinkMax` steps, so one number can start several layered sounds or stop one sound while starting another. The words *program*, *key* and *velocity* are MIDI's, and the bank works like a sampler instrument: a program is an instrument, and each element answers a range of keys and velocities (`mLowKey`, `mHighKey`, `mVelocityLowRange`, `mVelocityHighRange`).

## Choosing the element

A program holds a run of elements and plays the ones that fit (IDA's decompilation of `rSoundBank::enumAdaptedElement`):

1. An element answers when the key is in its key range (or the key is 255, any key) and the velocity in its velocity range.
2. Among the elements that answer, a weighted random draw decides. The program's `mRandomAmount` is the total weight; each element's `mRandomTrigger` is its weight, and `mRandomValueLow` to `mRandomValueHigh` its share of the draw. An element of weight 0 plays whatever the draw, which is how a layer that always sounds sits beside a layer that varies. The weight of the elements outside the key range is taken out of the total first.
3. The sound system keeps a short history of what each program played last (`sSound::RandomHistory`, 16 entries, `findRandomHistory`, `removeRandomHistory`). When the program asks for it (`mHistoricalRandom`), or the element is marked for it, the element played last time is taken out of the draw, so the same footstep or swing is not heard twice in a row.
4. An element of a *link group* (`mLinkGroup`) brings the other elements of its group with it: when one is chosen, all the elements that carry the same group play together.

Each chosen element goes to `executeExtractPlaySe` with the request element's settings.

## Choosing a voice

Before a voice is taken, the request's own rules can refuse it (IDA's decompilation of `executeExtractPlaySe`). They are checked against the voices that already play the same sound, the voices whose request, global id, three ids and owner match (`Voice::isRequestIdMatching`):

- **The booking time.** A request element can have a booking timer (`mBookingTimer`): if a matching voice started less than that time ago (plus its delay), the new one is refused. A sound fired every frame by a held button sounds once.
- **Flanging.** The same bank element started again at the same moment would sound as a comb filter, the effect called flanging; `checkFlanging` refuses it.
- **The limit.** A request element's `mLimit` is how many of its voices may play at once. Past it, the system stops the lowest of the matching voices, by the rule below, until the count is under the limit; if none of them is lower than the new sound, the new one is refused.

Then the voice itself. `getAvailableSeVoice` (a rendered body) takes, in order, a voice that is stopped with no command pending, then a voice that is being stopped, and otherwise asks `getLowPrioritySeVoice` for the least important voice that plays. That one is taken only when its priority is lower than the new sound's, or equal when the new sound's priority mode allows it (`mPrioMode` 1); otherwise the new sound does not play. The least important voice is found by three keys (IDA's decompilation of `getLowPrioritySeVoice`):

1. the lowest priority (`mPriority`, from the request element, higher numbers more important);
2. among equals, the farthest: the voice's distance averaged over the listeners it is heard by;
3. among equals, the oldest: the lowest request count (`mRequestCount`, a counter each new voice takes).

So in a crowded battle the distant and the minor sounds give way first, and a sound marked important is never cut by a lesser one.

## Starting the voice

The new voice takes its settings from the request element and the bank element (IDA, `executeExtractPlaySe`): its request ids and owner, priority, limit and booking timer; its pan and pitch; its volume curve, effect-send curve, directional curve and low-frequency curve by id; its equalizer; its speaker set; its Doppler scale and its interior distance; and a delay, the request's and the element's added. The request stores levels in decibels, and the voice converts each to a gain, 10^(dB/20), with −96 dB as silence; a reverb send below 0.001 is cut to nothing. The voice's channel count comes from its sound source.

The voice then waits for its delay, plays, and follows its envelopes: a bank element has a volume envelope and a pitch envelope (`SeVoice::applyEnvelope`, `applyAmpEnvelope`), and a key-off moves it to its release (`mNoteOffAmpLevel`, `mNoteOffStartTime`). Every frame the voice updates its position and volume ([Placement and the mix](placement-and-mixing.md)).

## Streams

Music, ambience and long voice lines are streams: a stream request ([rSoundStreamRequest](../../../reference/resource-classes/sound/rSoundStreamRequest.md)) names one streamed wave per element, with its length, channels, rate and loop points. A stream plays on one of the eight stream voices, chosen by the same kind of priority rule (`getLowPriorityStreamVoice`). The element's read type (`rSoundStreamRequest::SOUND_STREAM_READ_TYPE`) says whether the wave was read into memory when the request loaded or is read from disk as it plays. A voice read from disk keeps a buffer that the load thread fills ahead of the play position (`StreamVoice::loadBuffer`; `sSound::updateStreamBuffer`, a rendered body, asks each of the eight voices' platform voice to refill its buffer) *(the double buffering is inferred from the members; `loadBuffer` was not read for this page)*.

A stream voice fades by itself: a fade-in, a fade-out and moves to an absolute, relative or proportional volume (`FADE_TYPE`), each over a time and for the dry sound, the effect send and the low-frequency send apart (`StreamVoice::setFadeParam`, `fadeControl`). It can start at a play position or a marker in the wave (`MARKER_PLAY_TYPE`: by marker id, by sample or by index), which is how music resumes where it was paused ([Music](music.md#pause-and-resume)). A stream can also be time-stretched without a change of pitch by PICOLA, a time-domain pitch-shifting method (`cSoundPicolaPitchShift`, `CONTROL_TYPE_PICOLA_PITCHSHIFT`).

The game's voices for characters go through a stream path of their own: `sSoundExt::requestVoice` keeps a handle per spoken line (`cVoiceRequest`), and the player's and pawns' voice tables are loaded per voice type and personality (`loadPlVoiceSRQResource`, `loadPawnVoiceSRQResource`).

## What is still unknown

The code and the files read for this page leave these points open:

- How `resolveEntry` orders the ring's entries against the voices' commands within one audio frame.
- How large a stream voice's buffer is and its refill mark: both are constants of each voice (`STREAM_BUFFER_SIZE`, `STREAM_BUFFER_LOWER_SIZE`) set where the voice is built, which IDA shows inlined, and are not read here. How far ahead the load thread reads is now read (IDA, PS4, `NativeVoiceStreamPS4::loadBuffer`): the buffer is a ring, and whenever less than the lower size remains unplayed, the thread reads the stream's next waveform blocks into it, block by block, until the ring is full again or the stream ends.
- Where the game sets the priorities that decide voice stealing, beyond the request element's own. Checked again in IDA (PS4): the stealing picks the lowest-priority effect or stream voice (`sSound::getLowPrioritySeVoice`, `getLowPriorityStreamVoice`), and no other function of the sound system sets a voice's priority by name.
