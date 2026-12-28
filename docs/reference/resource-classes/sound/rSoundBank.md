---
status: reconstructed
---

# rSoundBank

A bank of sound effects: programs that select elements, elements that each name a sound source (a wave file) with its playback settings, and buses *(from the load's `Header`, `Program`, `Element` and `Bus` records and the element's `mpSource`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sbkr` |
| Version | `mVersion` (`u32` at 0x4, after the magic `SBKR`); 4 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x15d782fb` |
| [Base chain](../../glossary.md#base-chain) | `rSoundBank : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/XFramework/rSoundBank.h`](/recompilation/src/XFramework/rSoundBank.h) |

## Status

!!! note "Wave sources"
    The wave files the elements name are PC-only [rSoundSourceMSADPCM](../sound/rSoundSourceMSADPCM.md) entries, which the [harness](../../glossary.md#harness) keeps by a host class.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit sound programs, `pc32`) |
| Files | 7,175 loose files; 7,175 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 7,175 of 7,175 files |
| Save | own 7,175 of 7,175 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundBank::load` (0xe45a70, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. A `Header`: `mMagic` must be 0x524b4253 (`SBKR`) and `mVersion` the class's `mVersion`. It frees the previous data and takes `mProgramNum`, `mElementNum` and `mBusNum`.
2. One allocation holds the `Program`, `Element` and `Bus` arrays in that order.
3. `mProgramNum` `Program` records, read raw; each `mpElements`, an element index in the file, becomes a pointer into the element array.
4. Per element: a 64-byte path, then the rest of the `Element` from `mDTIID` on. With a path, `mpSource` is created through `sResource::create` with the class `MtDTI::from(mDTIID)`; without one it is null.
5. `mBusNum` `Bus` records, read raw.

`rSoundBank::loadEnd` (0xe45cf0) prepares each source in use for buffering and releases the others. `rSoundBank::save` (0xe45d80, a recorded body) writes the header, the programs with their element pointers turned back into indices, and per element its source's path and DTI id (the parent class's id when the source class is intermediate), or a zero id and an empty string, followed by the element's fields from `mOscillator` on; then the buses.

### The file's header

`load` checks the header and keeps its three counts. Offsets, types and sizes are [DWARF](../../glossary.md#dwarf)'s.

#### `rSoundBank::Header`

A struct of 20 bytes (0x14); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mMagic` | `s32` |  | 0x524b4253, `SBKR`; the load checks it. |
| 0x4 | `mVersion` | `u32` |  | Must equal the class's `mVersion`. |
| 0x8 | `mProgramNum` | `u32` |  | The number of `Program` records, kept in `mProgramNum`. |
| 0xc | `mElementNum` | `u32` |  | The number of elements, kept in `mElementNum`. |
| 0x10 | `mBusNum` | `u32` |  | The number of `Bus` records, kept in `mBusNum`. |

## Data model

A sound bank is the instrument behind a set of sound effects. Its programs are what a request plays: each program chooses among a run of elements, in turn or at random. Each element is one wave, a sound source the load creates from the element's path, with how to play it: its level, pan and pitch with random spreads, its volume and pitch envelopes, a filter, the key and velocity ranges it answers and a delay. The buses are the bank's outputs. A request table ([rSoundRequest](rSoundRequest.md)) names the bank and a program number. [Sound](../../../explanation/resources/sound.md) explains how requests, banks and sources fit together. 7,175 files.

<!-- data-model:generated begin -->
The classes `rSoundBank` holds its data in: 4 types with 65 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundBank.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundBank::Bus` | One output bus of the bank: its level and pitch. |  | 4 |
| `rSoundBank::Element` | One playable sound: its wave (a sound source) and how it is played, with its level, pan, pitch, envelopes, filter and key range, each with a random spread. |  | 53 |
| `rSoundBank::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundBank::Program` | One program, the unit a request plays: the elements it chooses from and how it chooses. |  | 8 |

### Fields of `rSoundBank`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mProgramNum` | `u32` |  | The number of programs. |
| 0x78 | `mpProgramArray` | `rSoundBank::Program*` |  | The programs, the first part of the one allocation the load makes. |
| 0x80 | `mElementNum` | `u32` |  | The number of elements. |
| 0x88 | `mpElementArray` | `rSoundBank::Element*` |  | The elements, after the programs. |
| 0x90 | `mBusNum` | `u32` |  | The number of buses. |
| 0x98 | `mpBusArray` | `rSoundBank::Bus*` |  | The buses, after the elements. |

### Nested types

#### `rSoundBank::Bus`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mLevel` | `f32` |  | The bus's level. *(inferred: the name)* |
| 0x4 | `mBusNo` | `u8` |  | The bus's number. *(inferred: the name)* |
| 0x5 | `mPadding` | `u8` |  | Padding. |
| 0x6 | `mPitch` | `s16` |  | The bus's pitch shift. *(inferred: the name)* |

#### `rSoundBank::Element`

A struct of 88 bytes (0x58); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpSource` | `rSoundSource*` |  | The wave the element plays, the sound source `load` creates from the element's path and `mDTIID`; null without a path. |
| 0x8 | `mDTIID` | `u32` |  | The class id of the source (on the PS4 an AT9 source class, on the PC `rSoundSourceMSADPCM`). |
| 0xc | `mOscillator` | `u8` |  | The oscillator kind, a wave or a generated tone. *(inferred: the name)* |
| 0xd | `mAttribute` | `u8` |  | Attribute bits of the element. *(inferred: the name)* |
| 0xe | `mAttribute2` | `u8` |  | More attribute bits. *(inferred: the name)* |
| 0xf | `mAlternateGroup` | `u8` |  | The group of elements among which one plays in turn. *(inferred: the name)* |
| 0x10 | `mRandomTrigger` | `u8` |  | The chance or trigger for random choice. *(inferred: the name)* |
| 0x11 | `mLevel` | `u8` |  | The volume. *(inferred: the name)* |
| 0x12 | `mRandomLevelLow` | `u8` |  | The random volume spread below. *(inferred: the name)* |
| 0x13 | `mRandomLevelHigh` | `u8` |  | The random volume spread above. *(inferred: the name)* |
| 0x14 | `mPan` | `s8` |  | The stereo position. *(inferred: the name)* |
| 0x15 | `mRandomPanLeft` | `s8` |  | The random pan spread to the left. *(inferred: the name)* |
| 0x16 | `mRandomPanRight` | `s8` |  | The random pan spread to the right. *(inferred: the name)* |
| 0x17 | `mLinkGroup` | `u8` |  | A group of elements that play together. *(inferred: the name)* |
| 0x18 | `mPitch` | `s16` |  | The pitch shift. *(inferred: the name)* |
| 0x1a | `mRandomPitchLow` | `s16` |  | The random pitch spread below. *(inferred: the name)* |
| 0x1c | `mRandomPitchHigh` | `s16` |  | The random pitch spread above. *(inferred: the name)* |
| 0x1e | `mDelayTime` | `u16` |  | The delay before the element starts. *(inferred: the name)* |
| 0x20 | `mVelocityLowRange` | `u8` |  | The lowest request velocity the element answers. *(inferred: the name)* |
| 0x21 | `mVelocityHighRange` | `u8` |  | The highest. *(inferred: the name)* |
| 0x22 | `mVelocityLowLevel` | `u8` |  | The level at the lowest velocity. *(inferred: the name)* |
| 0x23 | `mVelocityHighLevel` | `u8` |  | The level at the highest. *(inferred: the name)* |
| 0x24 | `mVelocityCurve` | `MtEaseCurve` | 8 | The curve between them. *(inferred: the name)* |
| 0x2c | `mAEGAttackTime` | `u16` |  | The volume envelope's attack time. *(inferred: the name, AEG the amplitude envelope)* |
| 0x2e | `mAEGDecayTime` | `u16` |  | The volume envelope's decay time. *(inferred: the name)* |
| 0x30 | `mAEGSustainRate` | `s16` |  | The volume envelope's sustain rate. *(inferred: the name)* |
| 0x32 | `mAEGReleaseTime` | `u16` |  | The volume envelope's release time. *(inferred: the name)* |
| 0x34 | `mPEGAttackTime` | `u16` |  | The pitch envelope's attack time. *(inferred: the name, PEG the pitch envelope)* |
| 0x36 | `mPEGDecayTime` | `u16` |  | The pitch envelope's decay time. *(inferred: the name)* |
| 0x38 | `mPEGSustainRate` | `s16` |  | The pitch envelope's sustain rate. *(inferred: the name)* |
| 0x3a | `mPEGReleaseTime` | `u16` |  | The pitch envelope's release time. *(inferred: the name)* |
| 0x3c | `mAEGSustainLevel` | `u8` |  | The volume envelope's sustain level. *(inferred: the name)* |
| 0x3d | `mAEGRateScaling` | `s8` |  | How the volume envelope's times scale with the key. *(inferred: the name)* |
| 0x3e | `mAEGRateVelocitySens` | `s8` |  | How they scale with the velocity. *(inferred: the name)* |
| 0x3f | `mPEGInitialLevel` | `s8` |  | The pitch envelope's start level. *(inferred: the name)* |
| 0x40 | `mPEGAttackLevel` | `s8` |  | Its attack level. *(inferred: the name)* |
| 0x41 | `mPEGSustainLevel` | `s8` |  | Its sustain level. *(inferred: the name)* |
| 0x42 | `mPEGReleaseLevel` | `s8` |  | Its release level. *(inferred: the name)* |
| 0x43 | `mPEGRateScaling` | `s8` |  | How its times scale with the key. *(inferred: the name)* |
| 0x44 | `mPEGRateVelocitySens` | `s8` |  | How they scale with the velocity. *(inferred: the name)* |
| 0x45 | `mPEGRange` | `s8` |  | Its pitch range. *(inferred: the name)* |
| 0x46 | `mRandomValueLow` | `u16` |  | The low end of a random value. *(inferred: the name)* |
| 0x48 | `mRandomValueHigh` | `u16` |  | The high end. *(inferred: the name)* |
| 0x4a | `mFilterType` | `u8` |  | The filter kind. *(inferred: the name)* |
| 0x4b | `mFilterQ` | `u8` |  | The filter's resonance. *(inferred: the name)* |
| 0x4c | `mFilterGain` | `s16` |  | The filter's gain. *(inferred: the name)* |
| 0x4e | `mFilterFreq` | `u16` |  | The filter's frequency. *(inferred: the name)* |
| 0x50 | `mRandomFilterFreqRange` | `u16` |  | The random spread of that frequency. *(inferred: the name)* |
| 0x52 | `mFilterFreqVelocitySens` | `s8` |  | How the frequency follows the velocity. *(inferred: the name)* |
| 0x53 | `mOriginalKey` | `u8` |  | The key the wave was recorded at. *(inferred: the name)* |
| 0x54 | `mLowKey` | `u8` |  | The lowest key the element answers. *(inferred: the name)* |
| 0x55 | `mHighKey` | `u8` |  | The highest. *(inferred: the name)* |
| 0x56 | `mFlangingTime` | `u16` |  | The flanging effect's time. *(inferred: the name)* |

#### `rSoundBank::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundBank::Program`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `mProgramNumber` | `u32 : 16` | 16 bits | The program's number, which requests name, 16 bits. *(inferred: the name)* |
| 0x0, bit 16 | `mMonophonic` | `u32 : 1` | 1 bits | Whether a new play stops the one before, 1 bit. *(inferred: the name)* |
| 0x0, bit 17 | `mElementNum` | `u32 : 10` | 10 bits | The number of elements from `mpElements`, 10 bits. |
| 0x0, bit 27 | `mHistoricalRandom` | `u32 : 1` | 1 bits | Whether the random choice avoids the last ones played, 1 bit. *(inferred: the name)* |
| 0x0, bit 28 | `mPadding` | `u32 : 4` | 4 bits | 4 unused bits. |
| 0x8 | `mpElements` | `rSoundBank::Element*` |  | The program's first element, an index in the file that `load` turns into a pointer into the element array. |
| 0x10, bit 0 | `mRandomAmount` | `u32 : 24` | 24 bits | How much of the choice is random. *(inferred: the name)* |
| 0x10, bit 24 | `mOutputBus` | `u32 : 8` | 8 bits | The bus the program plays to. *(inferred: the name)* |

### Enums

#### `rSoundBank::ElementAttribute`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FIXED_KEY` | 1 |  |
| `RANDOM_LEVEL` | 2 |  |
| `RANDOM_PITCH` | 4 |  |
| `RANDOM_PANNING` | 8 |  |
| `AMP_ENVELOPE` | 16 |  |
| `PITCH_ENVELOPE` | 32 |  |
| `HISTORICAL_RANDOM` | 64 |  |

#### `rSoundBank::ElementAttribute2`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SECONDARY` | 1 |  |
| `FILTER` | 2 |  |
| `RANDOM_FILTER_FREQ` | 4 |  |
| `BLANK` | 16 |  |

#### `rSoundBank::OscillatorType`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `OT_WAVE` | 0 |  |
| `OT_SINE` | 1 |  |
| `OT_SQUARE` | 2 |  |
| `OT_SQUARE_1_3` | 3 |  |
| `OT_SQUARE_1_7` | 4 |  |
| `OT_SAW` | 5 |  |
| `OT_TRIANGLE` | 6 |  |
| `OT_SAMPLE_HOLD` | 7 |  |

### Other resources it names

- [`rSoundSource`](rSoundSource.md)

### Readers

- `rSoundRequest::freeMemory` (`recompilation/src/XFramework/rSoundRequest.cpp`)
- `rSoundRequest::save` (`recompilation/src/XFramework/rSoundRequest.cpp`)
- `rSoundRequest::setup` (`recompilation/src/XFramework/rSoundRequest.cpp`)
- `sSound::SeEntry::getBank` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::SeVoice::applyAmpEnvelope` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::SeVoice::applyEnvelope` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::SeVoice::applyPitchEnvelope` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::SeVoice::getBank` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::SeVoice::keyOff` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::SeVoice::prepare` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::checkFlanging` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::executeExtractPlaySe` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::extractPlaySe` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::extractPlaySeCallback` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::extractStopSe` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::findRandomHistory` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::getSeIsLoop` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::removeRandomHistory` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::stopExclusiveSeVoice` (`recompilation/src/XFramework/sSound.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 7,175 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-soundbank.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); grey: rSoundSourceMSADPCM, which has no [DWARF](../../glossary.md#dwarf); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundSource](rSoundSource.md) | member `Element::mpSource` at 0x0; load-call by the DTI in the file |
| loads | [rSoundSourceMSADPCM](rSoundSourceMSADPCM.md) | 444 paths and 130 DTI ids in 24 of 24 sampled files |
| held by | [rSoundRequest](rSoundRequest.md) | member `mBankList` at 0xb8; created in `rSoundRequest::setup` (0x1200910); 37 paths in 24 of 24 sampled files |
| loaded by | [rSoundAreaInfo](rSoundAreaInfo.md), [rSoundSequenceSe](rSoundSequenceSe.md) | inner resources; 98 and 19 paths |
| loaded by | [rStageInfo](../stage-and-map/rStageInfo.md), [rZone](../stage-and-map/rZone.md), [rGUI](../gui-and-text/rGUI.md) | inner resources; 21 paths in `.zon` files |
| named by | [rShlParamList](../game-data-other/rShlParamList.md) | 161 paths in 22 of 24 sampled `.shl` |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `Human.arc` and `MyRoom.arc` |

## Algorithms

The bank's sources are wave files. On the PC they are RIFF WAVE files in Microsoft ADPCM (`wFormatTag` 2, 4 bits per sample, 128 samples per block); the PS4 build plays ATRAC9 through its AT9 source classes instead. The sources' DTI ids in the PC banks are those of [rSoundSourceMSADPCM](../sound/rSoundSourceMSADPCM.md) (the resource graph's algorithms table).

## Layout differences

A `Program`'s `mpElements` is pointer-sized: the PC file holds 4-byte slots, the PS4 reads 8. The host's PC-to-PS4 translation widens the programs at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/sound/se/em/em010100/se/em010100.sbkr` | 3,389 | `EM/EM010100/sound/se/em/em010100/se` |
| `nativePC/rom/stage/st0120/st0120/sound/se/mt/mt_stone/mt_stone.sbkr` | 2,928 | `stage/st0120/st0120/sound/se/mt/mt_stone` |
| `Human.arc:sound\se\hm\hm_com\hm_com` | 1,192 packed, 8,537 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/sound/se/em/em010100/se/em010100.sbkr.json`](/client/02030004-v2/EM/EM010100/sound/se/em/em010100/se/em010100.sbkr.json).
