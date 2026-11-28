# About sound

How the client plays sound: one sound system on the platform's audio library, banks and requests as resources, a chain of effects, and the game's sound units and managers. For readers who know the [resource system](../resources/lifecycle.md).

!!! warning "Partial"
    The classes and members are [DWARF](../../reference/glossary.md#dwarf) declarations. Of the sound code's methods with code (the `sSound`, `rSound`, `cSound`, `nSound` and `uSound` files), 1,172 of 1,733 have a [rendered body](../../reference/glossary.md#rendered-body), real code in place of an empty one. Playback itself, from a request to a voice, rests on structure.

## The pieces

| Piece | Classes | Where |
| --- | --- | --- |
| The system | `sSound : cSystem` on the platform's NGS2 library (an `SceNgs2Handle` member), `sSoundExt : sSound`, the game's `sSoundManager` | `XFramework/sSound.h`, `DD_ONLINE/prog/` |
| Banks and sources | `rSoundBank`, `rSoundSource`, `rSoundSourceStreamAT9`, `rSoundStreamSourcePackage` | `XFramework/` |
| Requests | `rSoundRequest`, `rSoundStreamRequest`, and the game's `rSoundAttributeSe`, `rSoundMotionSe`, `rSoundSequenceSe`, `rSoundBossBgm` | `XFramework/`, `DD_ONLINE/prog/` |
| Shaping | `rSoundCurveSet`, `rSoundDirectionalSet`, `rSoundDirectionalCurve`, `rSoundEQ`, `rSoundReverb`, `rSoundSpeakerSet`, `rSoundSubMixerSet` | `XFramework/` |
| Effects | `cSoundCompressor`, `cSoundLimitter`, `cSoundMultiBandEQ`, `cSoundPanner`, `cSoundPicolaPitchShift`, `cSoundSilentDetectFilter`, `cSoundMeterRms`, `cSoundEffect` | `XFramework/` |
| Physics sound | `cSoundPhysicsRigidBody`, `cSoundPhysicsSoftBody`, `cSoundPhysicsJoint`, `rSoundPhysicsList` | `XFramework/` |
| In the world | `uSoundGenerator : uSoundZoneBase` and the `nSoundGenerator` contents (`cSeContents`, `cSeqSeContents`, `cStreamContents`) | `DD_ONLINE/prog/` |

28 of XFramework's compile units are sound units.

## From a request to a voice

The diagram shows the resources a sound passes through before it plays. An arrow points from a resource or object to what it feeds *([inferred](../../reference/glossary.md#inferred) from the class names and members; playback's bodies are not examined here)*.

```mermaid
--8<-- "diagrams/architecture-sound-path.mmd"
```

Legend: amber, resources loaded from files; blue, the sound system's objects in memory; grey, the platform's audio library.

A voice's state in `sSound` is per channel and per listener: eight effect sends (`mEffectSendLevel[8]`), LFE and centre volumes, surround volumes and panner gains over eight channels, distances and speaker positions for four listeners, a Doppler scaler, filter frequency, gain and Q, and extra volume, pitch and pan. The frame steps sound at `MOVE_PROFILE_420_MOVE_SOUND`, after the camera and physics ([Main loop and threads](main-loop.md#the-order-of-a-frame)).

## Files

The [PC client](../../reference/glossary.md#pc-client)'s sound banks hold 12-byte programs and its requests 32-bit offsets; both are translated for the PS4 code ([PS4 and PC layouts](../resources/ps4-and-pc.md)). The PC archives also hold 90,483 entries of a type id that no class in the PS4 [ELF](../../reference/glossary.md#elf) has: the id is the name hash of `rSoundSourceMSADPCM`, the PC's sound format (the [census](../../reference/glossary.md#census) of the client's files; [the id's hash](concepts.md#the-id-jamcrc-of-the-name)).

### The codecs: MS-ADPCM on the PC, ATRAC9 on the PS4

The two builds store their sound samples in different codecs, and the class that reads them differs with the codec:

| | PC client (build 02030004) | PS4 client (build 02020005) |
| --- | --- | --- |
| Source classes | `rSoundSourceMSADPCM` (`.xsew`): no class, no `MtDTI` and no symbol of that name in the PS4 ELF | `rSoundSourceAT9`, `rSoundSourceSeAT9`, `rSoundSourceStreamAT9` (`getExt` symbols in the ELF) |
| Container | RIFF WAVE: a `RIFF` header, `WAVE`, an `fmt ` chunk of 50 bytes | not examined here |
| Codec | Microsoft ADPCM: `wFormatTag` 2 (`WAVE_FORMAT_ADPCM`), 4 bits per sample, 128 samples per block, the seven standard coefficient pairs (256, 0; 512, −256; 0, 0; 192, 64; 240, 0; 460, −208; 392, −232) | ATRAC9, Sony's codec, decoded through the platform's audio library *(inferred from the class names)* |
| Standard | Microsoft's *Multimedia Standards Update* (1994), `ADPCMWAVEFORMAT` in `mmreg.h`; the RIFF WAVE `fmt ` chunk | Sony's SDK documentation; no public specification |
| Evidence | the header of a sampled `.xsew` (`job01_cs13_wsh.xsew`: `fmt ` size 0x32, tag 2, one channel, block align 70); 90,483 `.xsew` files, the same number as the archive entries of type 0x724df879 | the AT9 classes' declarations and `getExt` symbols |

A bank names its sources by type id: `rSoundBank` (`SBKR`, version 4) creates each element's source with `MtDTI::from(mDTIID)` (`rSoundBank::load`, 0xe45a70), so a PC bank carries the MSADPCM id where a PS4 bank would carry an AT9 one *(inferred: no PS4 data file is part of the evidence)*. The reconstruction's host keeps the PC entries under a host class of its own; the PS4 code has no reader for them.
