# About sound

How the client plays sound, as a whole: the game asks for a sound by a number in a table, a framework system turns the ask into a voice on the platform's audio library, and a game manager above it decides which music should be playing. This page is the overview of the Sound section; its child pages follow a sound from the ask to the speakers. For readers who know the [resource system](../../resources/lifecycle.md). What each sound file holds is told on [Sound](../../resources/sound.md) and the [sound classes](../../../reference/resource-classes/sound/index.md); this section tells how the engine uses them.

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `rSoundSourceAT9::initAT9`, `NGS2System::setRouting` and `NGS2RoutingReverbEQ::setRouting`.

## The section

- [Playback: from a request to a voice](playback.md): the command queue, the voices and how one is chosen or taken from another sound, the bank's programs, and streaming.
- [Placement and the mix](placement-and-mixing.md): the listeners, the distance and direction curves, the speakers, the Doppler shift, and the chain of effects up to the output.
- [Music](music.md): the game's music manager, which follows the stage, the battle, the quest and the events, and picks the battle music by the strongest enemy.

## The layers

Sound is three layers, the same split as the rest of the client ([About the frameworks](../frameworks.md)). The game asks; the framework plays; the platform mixes.

| Layer | Classes | What it does |
| --- | --- | --- |
| The game | `sSoundExt : sSound`, `sSoundManager`, the game's tables (`rSoundAttributeSe`, `rSoundMotionSe`, `rSoundHitInfo`, `rSoundBossBgm`, `rSoundAreaInfo`), the sound units `uSoundGenerator` and `uSoundSequenceSe` | chooses a request number for a situation, loads the request tables a stage needs, decides the music, places sounds in the world |
| The framework | `sSound : cSystem` with its voices, entries, threads and effects; the resources `rSoundRequest`, `rSoundStreamRequest`, `rSoundBank`, `rSoundSource` and the shaping tables | turns a request into a voice, keeps it placed and shaped every frame, streams long sounds |
| The platform | NGS2, the PS4's audio library (`sSound::NGS2System`, racks of sampler, submixer, reverb and mastering voices), and the audio output port (`sSound::AudioOut`) | decodes the waves, mixes them, applies the effects, sends the result to the speakers |

The [`XFramework/sSound.h`](/recompilation/src/XFramework/sSound.h) classes are the framework; [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) holds the game's, and 28 of XFramework's compile units are sound units.

The picture shows the files and objects a sound passes through before it plays. An arrow points from a resource or object to what it feeds *(the order is inferred from the class names and members, and corroborated by IDA's decompilation of the request path on [Playback](playback.md))*.

```mermaid
--8<-- "diagrams/architecture-sound-path.mmd"
```

Legend: amber, resources loaded from files; blue, the sound system's objects in memory; grey, the platform's audio library.

## Asking and playing are apart

The game never touches a voice. A call such as `sSound::requestSe(request, number, owner, position, …)` writes an *entry*, a small record of what was asked, into a ring of entries (`SeEntry` for effects, `StreamEntry` for streams, each ring with a read pointer, a write pointer and an end marker behind a lock). The sound system's own thread (`sSound::UpdateThread`) reads the ring, finds the request's element, and starts, changes or stops voices. A second thread (`sSound::LoadThread`) keeps the streams' buffers filled. So the game thread pays only for writing an entry, and the audio work keeps its own pace (`sSound::resolveEntry` walks the two rings and hands each entry to the function for its command, such as `extractRequestSe` or `extractStopStream`; the load thread calls each stream voice's `loadBuffer` and sleeps 50 milliseconds between two rounds).

The update thread does its work in one order each time (`NativeSystemPS4::updateExecute`, `NativeSystem::updateVoice`): the entries, the effect voices, the stream voices, an external voice, the streams' buffers, and last the platform's own update.

An entry carries a command (`sSound::ENTRY_COMMAND`: request, play, stop, pause, resume, control, fade). A *control* entry changes one setting of a voice that already plays, one of the fifty kinds of `sSound::CONTROL_TYPE`: its position, volume, pan or pitch, absolute or relative, its curves, its equalizer, its priority, its reverb send, its Doppler scale, and more. The game names the voices it means by the request, the request number and the owner (`thisId`, the address of the object that asked), so an enemy can stop its own roar without knowing which voice plays it.

## The voices

The system owns a fixed set of voices, allocated once inside `sSound` itself:

- 96 voices for sound effects (`mSeVoice[96]`, of which `mSeVoiceNum` are in use), each playing one element of a bank;
- 8 voices for streams (`mStreamVoice[8]`), for music, ambience and long spoken lines;
- one external voice (`mExtVoice`), which plays samples the program writes itself (`writeExternalVoice`), such as voice chat *(the use is inferred from the name)*.

A voice is in one of five states (`VOICE_STATUS`: stop, play, pause, prepare, stopping) and carries a pending command for the update thread (`VOICE_COMMAND`). Each voice belongs to one of six categories (`VOICE_CATEGORY`: effects, music, environment, voice, system, event), and each category has a master volume (`mSeMasterVolume`, `mBgmMasterVolume`, `mEnvMasterVolume`, `mVoiceMasterVolume`, `mSystemMasterVolume`, `mEventMasterVolume`) under a total master volume and a master for the low-frequency channel. The game's options set these in decibels (`setBgmMasterVolumeDecibel` and its kin).

When all voices are busy, a new sound takes the voice of a less important one; [Playback](playback.md#choosing-a-voice) gives the rule.

## The frame

The application steps the sound system (profiling phase `420_MOVE_SOUND`) on its asynchronous thread, beside the network, after the camera and physics have moved, so each frame's listener and sound positions are the frame's final ones ([The order of a frame](../main-loop/frame.md)). The game's camera sets the listener (`setListeningMatrix`); the units that make sound update their entries' coordinates (`updateSeEntryCoord`, `updateStreamEntryCoord`); the game's music manager (`sSoundManager`) steps its states ([Music](music.md)).

## The files

The sound files and what each holds are on [Sound](../../resources/sound.md). Their headers, read on the [PC client](../../../reference/glossary.md#pc-client)'s files, are:

| File | Class | Header on the files |
| --- | --- | --- |
| `.srqr` | [rSoundRequest](../../../reference/resource-classes/sound/rSoundRequest.md) | magic `SRQR`, version 3, then the element count (41 in a sampled enemy voice table) |
| `.stqr` | [rSoundStreamRequest](../../../reference/resource-classes/sound/rSoundStreamRequest.md) | magic `STQR`, version 2, then the element count |
| `.sbkr` | [rSoundBank](../../../reference/resource-classes/sound/rSoundBank.md) | magic `SBKR`, version 4, then the numbers of programs, elements and buses (21, 43 and 3 in a sampled enemy voice bank) |
| `.xsew` | [rSoundSourceMSADPCM](../../../reference/resource-classes/sound/rSoundSourceMSADPCM.md) | a RIFF WAVE file, the PC's waves ([the codecs](#the-codecs-ms-adpcm-on-the-pc-atrac9-on-the-ps4)) |
| `.sbb` | [rSoundBossBgm](../../../reference/resource-classes/sound/rSoundBossBgm.md) | magic `SBB\0`, version 1, a count of 172, then 172 entries of 16 bytes: 12 + 172 × 16 = 2,764 bytes, the file's size |
| `.sar` | [rSoundAreaInfo](../../../reference/resource-classes/sound/rSoundAreaInfo.md) | magic `sar\0`, version 15 |
| `.scsr`, `.sdsr` | [rSoundCurveSet](../../../reference/resource-classes/sound/rSoundCurveSet.md), [rSoundDirectionalSet](../../../reference/resource-classes/sound/rSoundDirectionalSet.md) | magic `SCSR` and `SDSR`, version 2 each; one file of each, shared by the whole game |
| `.ssqr` | [rSoundSequenceSe](../../../reference/resource-classes/sound/rSoundSequenceSe.md) | an [XFS](../../../reference/glossary.md#xfs) file, MT's serialized objects |

The PC client's sound banks hold 12-byte programs and its requests 32-bit offsets; both are translated for the PS4 code ([PS4 and PC layouts](../../resources/ps4-and-pc.md)). The PC archives also hold 90,483 entries of a type id that no class in the PS4 ELF has: the id is the name hash of `rSoundSourceMSADPCM`, the PC's sound format ([the id's hash](../concepts.md#the-id-jamcrc-of-the-name)).

### The codecs: MS-ADPCM on the PC, ATRAC9 on the PS4

The two builds store their sound samples in different codecs, and the class that reads them differs with the codec:

| | PC client (build 02030004) | PS4 client (build 02020005) |
| --- | --- | --- |
| Source classes | `rSoundSourceMSADPCM` (`.xsew`): no class, no `MtDTI` and no symbol of that name in the PS4 ELF | `rSoundSourceAT9`, `rSoundSourceSeAT9`, `rSoundSourceStreamAT9` (`getExt` symbols in the ELF) |
| Container | RIFF WAVE: a `RIFF` header, `WAVE`, an `fmt ` chunk of 50 bytes | not described: `rSoundSourceAT9::load` was not read for this page, `initAT9` is a [stub](../../../reference/glossary.md#stub), and no PS4 sound file is part of the evidence |
| Codec | Microsoft ADPCM: `wFormatTag` 2 (`WAVE_FORMAT_ADPCM`), 4 bits per sample, 128 samples per block, the seven standard coefficient pairs (256, 0; 512, −256; 0, 0; 192, 64; 240, 0; 460, −208; 392, −232) | ATRAC9, Sony's codec, decoded through the platform's audio library *(inferred from the class names)* |
| Standard | Microsoft's *Multimedia Standards Update*, `ADPCMWAVEFORMAT` in `mmreg.h`; the RIFF WAVE `fmt ` chunk | Sony's SDK documentation; no public specification |
| Evidence | the header of a sampled `.xsew` (`job01_cs13_wsh.xsew`: `fmt ` size 0x32, tag 2, one channel, block align 70); 90,483 `.xsew` files, the same number as the archive entries of type 0x724df879 | the AT9 classes' declarations and `getExt` symbols |

A bank names its sources by type id: `rSoundBank` creates each element's source with `MtDTI::from(mDTIID)` (`rSoundBank::load`), so a PC bank carries the MSADPCM id where a PS4 bank would carry an AT9 one *(inferred: no PS4 data file is part of the evidence)*. The PS4 code has no reader for the PC's waves.

## What is still unknown

- The ATRAC9 sources' container on the PS4: no PS4 data file is part of the evidence. The PS4 code shows how a stream is read (IDA, `NativeVoiceStreamPS4::loadBuffer`): through `rSoundSourceStreamAT9`'s `seek` and `read`, by waveform blocks whose file offsets and sizes the voice's waveform information lists.
- How the platform layer is routed at start-up for each output (stereo, 5.1, 7.1): `NGS2System::setRouting` and `NGS2RoutingReverbEQ::setRouting` are stubs in the reconstruction, and what IDA shows of them is on [Placement and mixing](placement-and-mixing.md#what-is-still-unknown).

The PC client's text dump holds no ATRAC9 source either: its sound sources are all MS ADPCM (`rSoundSourceMSADPCM`, 90,483 entries).
