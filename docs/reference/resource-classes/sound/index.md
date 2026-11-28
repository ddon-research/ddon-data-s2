---
icon: lucide/volume-2
---

# Sound

Sound banks and sources, the requests that play them, the game's sound-effect tables per motion, attribute and sequence, streamed music, and the shaping data: curves, directional sets, equalizers, reverbs and sub-mixers ([Sound](../../../explanation/architecture/sound/index.md)). 23 classes ([resource graph](../../glossary.md#resource-graph)), including the PC-only [rSoundSourceMSADPCM](../sound/rSoundSourceMSADPCM.md), which has no class in the PS4 [ELF](../../glossary.md#elf).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rEmSoundTable](rEmSoundTable.md) | `.esn` | reconstructed | The sounds attached to an enemy's bones |
| [rSndPitchLimit](rSndPitchLimit.md) | `.spl` | reconstructed | The character editor's voice pitch limits |
| [rSoundAreaInfo](rSoundAreaInfo.md) | `.sar` | reconstructed | A [stage](../../glossary.md#stage) area's ambience, music, zones and attribute sounds |
| [rSoundAttributeSe](rSoundAttributeSe.md) | `.aser` | reconstructed | The base table of ground-material sound effects ([XFS](../../glossary.md#xfs)) |
| [rSoundBank](rSoundBank.md) | `.sbkr` | reconstructed | A bank of sound effects: programs, elements and their wave sources |
| [rSoundBossBgm](rSoundBossBgm.md) | `.sbb` | reconstructed | Which battle music plays against which enemy |
| [rSoundCurveSet](rSoundCurveSet.md) | `.scsr` | reconstructed | The set of sound curves |
| [rSoundDirectionalSet](rSoundDirectionalSet.md) | `.sdsr` | reconstructed | The set of directional sound curves |
| [rSoundEQ](rSoundEQ.md) | `.equr` | reconstructed | The list of equalizer settings |
| [rSoundHitInfo](rSoundHitInfo.md) | `.shi` | reconstructed | Hit sounds per struck surface |
| [rSoundMotionSe](rSoundMotionSe.md) | `.mser` | reconstructed | The sound effects motions trigger (XFS) |
| [rSoundOptData](rSoundOptData.md) | `.sot` | reconstructed | The sound options table |
| [rSoundParamOfs](rSoundParamOfs.md) | `.spo` | reconstructed | Offsets applied to sound-effect parameters |
| [rSoundRequest](rSoundRequest.md) | `.srqr` | reconstructed | The request table an object plays its sound effects through |
| [rSoundReverb](rSoundReverb.md) | `.revr` | reconstructed | A list of reverb settings |
| [rSoundSequenceSe](rSoundSequenceSe.md) | `.ssqr` | reconstructed | A sequenced ambient sound of a stage area (XFS) |
| [rSoundSimpleCurve](rSoundSimpleCurve.md) | none | partial | A sub-mixer's simple curve (XFS; not a root) |
| [rSoundSource](rSoundSource.md) | none | partial | The base class of sound sources (not a root) |
| [rSoundSourceMSADPCM](rSoundSourceMSADPCM.md) | `.xsew` | partial | The [PC client](../../glossary.md#pc-client)'s MS-ADPCM waves; no class in the PS4 ELF |
| [rSoundStreamRequest](rSoundStreamRequest.md) | `.stqr` | reconstructed | Streamed music, sound and voice: sources and request elements |
| [rSoundStreamSourcePackage](rSoundStreamSourcePackage.md) | none | partial | A package of a stream request's sources (not a root; no file) |
| [rSoundSubMixer](rSoundSubMixer.md) | `.smxr` | reconstructed | One sub-mixer state: presets and faders |
| [rSoundSubMixerSet](rSoundSubMixerSet.md) | `.sms` | reconstructed | The set of sub-mixers (XFS) |
