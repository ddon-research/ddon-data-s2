# Sound

How the game turns "play the sound of this footstep" into a wave coming out of the speakers: the request tables the game asks, the banks and streams that hold the waves, and the files that shape how a sound is heard, from its distance curves to the mix of the whole scene. For readers who know the [resource lifecycle](lifecycle.md).

!!! note "Evidence"
    The classes and members are [DWARF](../../reference/glossary.md#dwarf)'s, and what each file holds and creates comes from the loads (`rSoundRequest::load` and `setup`, `rSoundBank::load`, `rSoundStreamRequest::load`, `rSoundAreaInfo::load`, `rSoundSubMixer::load`, `rSoundEQ::load`, `rSoundReverb::load`, `rSoundCurveSet::load`, `rSoundDirectionalSet::load`). The file counts are the [PC client](../../reference/glossary.md#pc-client)'s. What a setting does, where it rests on its name, is marked *[inferred](../../reference/glossary.md#inferred)* on the class pages.

## A request, a bank, a wave

The game never names a wave. A character, an enemy or an object plays a sound by a *request number* in its request table, an [rSoundRequest](../../reference/resource-classes/sound/rSoundRequest.md) (5,811 files). The request's element says everything about how the sound is heard: its category, volume, pan and pitch, its priority and how many of its kind may play at once, the curves that lower it with distance, the equalizer and effect it passes through, and which speakers carry it. It also names a bank and a program number in it. When the request table loads, it creates every bank its requests name and builds a lookup from request number to element, so that playing a request is one look-up.

The bank, an [rSoundBank](../../reference/resource-classes/sound/rSoundBank.md) (7,175 files), is the instrument. Its program is the unit a request plays, and a program chooses among a run of elements, one after another or at random, which is how a footstep or a sword swing sounds a little different each time. An element is one wave with its playing settings: level, pan and pitch with random spreads, a volume and a pitch envelope, a filter, and the key and velocity ranges it answers. The wave itself is a sound source, created by the bank's load from the element's path: on the PS4 an ATRAC9 source, on the PC a Microsoft ADPCM wave ([rSoundSourceMSADPCM](../../reference/resource-classes/sound/rSoundSourceMSADPCM.md), 90,483 files).

```mermaid
flowchart LR
  G[the game: a request number] --> R[rSoundRequest]
  R -->|element: bank and program| B[rSoundBank]
  B -->|element: path| W[sound source, a wave]
  G2[the game: a stream request number] --> S[rSoundStreamRequest]
  S -->|element: source| W2[streamed wave]
```

The diagram answers which file leads to the wave: an arrow points from what the game or a file names to what that name loads.

Music, ambience and spoken lines are too long for a bank, so they go through a stream request instead, an [rSoundStreamRequest](../../reference/resource-classes/sound/rSoundStreamRequest.md) (1,323 files). Its elements are request numbers as well, but each is tied to one streamed wave with its length, sample count, channels, rate and loop points, and is read either from memory, created at load, or from disk while it plays.

## What decides what plays

Several tables turn the game's situations into request numbers. An enemy's [rEmSoundTable](../../reference/resource-classes/sound/rEmSoundTable.md) attaches sounds to its bones. A motion sound file, [rSoundMotionSe](../../reference/resource-classes/sound/rSoundMotionSe.md) (483 files), lists the sounds a body's motions trigger at a joint, and when a sound depends on the ground, as a footstep does, the ground-attribute table [rSoundAttributeSe](../../reference/resource-classes/sound/rSoundAttributeSe.md) gives the request for each of 32 ground attributes. A hit sound file, [rSoundHitInfo](../../reference/resource-classes/sound/rSoundHitInfo.md), gives a weapon's sound for each surface it strikes, from flesh and bone to iron, wood and ice. Effects play sound requests of their own ([Visual effects](effects.md)).

Each [stage](../../reference/glossary.md#stage) area has its [rSoundAreaInfo](../../reference/resource-classes/sound/rSoundAreaInfo.md) (596 files), which sets its music by day and by night, in battle and for its cycle content, each as a music number and a stream request, its ambient request, its sound zones and, per ground attribute, the request for footsteps there. A stage's ambient sounds that come and go, such as distant birds or waves, are sequenced sounds ([rSoundSequenceSe](../../reference/resource-classes/sound/rSoundSequenceSe.md), 670 files). In battle against certain enemies the boss music table [rSoundBossBgm](../../reference/resource-classes/sound/rSoundBossBgm.md) picks the music by enemy id, for 172 enemies.

## How a sound is heard

A request does not hold its curves and effects, it names them by id in shared tables. The curve set [rSoundCurveSet](../../reference/resource-classes/sound/rSoundCurveSet.md) holds the curves of volume, effect send and low-frequency send over distance, the directional set [rSoundDirectionalSet](../../reference/resource-classes/sound/rSoundDirectionalSet.md) the curves by the angle to the listener, the equalizer list [rSoundEQ](../../reference/resource-classes/sound/rSoundEQ.md) the four-band equalizer presets and the reverb list [rSoundReverb](../../reference/resource-classes/sound/rSoundReverb.md) the reverb presets; the reverb list is shared by the game and copied into 353 stage folders.

Above single sounds sits the mix. A sub-mixer, [rSoundSubMixer](../../reference/resource-classes/sound/rSoundSubMixer.md) (28 files), is one state of the whole mix: while it is active its faders move the volume, equalizer and effect of the sends they name, over a transition, a hold and a release. The one [rSoundSubMixerSet](../../reference/resource-classes/sound/rSoundSubMixerSet.md) lists the mix states by id, and the game switches between them, as an event does before and after its cut scene ([rEventParam](../../reference/resource-classes/event-and-camera/rEventParam.md)'s `mSubMixerBefore` and `mSubMixerAfter`) *(the join is inferred from the names)*.

## Where this connects

- [Sound classes](../../reference/resource-classes/sound/index.md): each file's fields and data model.
- [Visual effects](effects.md): the sound requests effect lists play.
- [Events, cutscenes and the scenario](../features/events.md): the streams and mixes of cut scenes.
