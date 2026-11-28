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
| Base chain | `rSoundBank : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/XFramework/rSoundBank.h` |

## Status

!!! note "Wave sources"
    The wave files the elements name are PC-only [rSoundSourceMSADPCM](../sound/rSoundSourceMSADPCM.md) entries, which the harness keeps by a host class.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit sound programs, `pc32`) |
| Files | 7,175 loose files; 7,175 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 7,175 of 7,175 files |
| Save | own 7,175 of 7,175 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundBank::load` (0xe45a70, a [recorded body](../../glossary.md#body)) reads through an `MtDataReader`:

1. A `Header`: `mMagic` must be 0x524b4253 (`SBKR`) and `mVersion` the class's `mVersion`. It frees the previous data and takes `mProgramNum`, `mElementNum` and `mBusNum`.
2. One allocation holds the `Program`, `Element` and `Bus` arrays in that order.
3. `mProgramNum` `Program` records, read raw; each `mpElements`, an element index in the file, becomes a pointer into the element array.
4. Per element: a 64-byte path, then the rest of the `Element` from `mDTIID` on. With a path, `mpSource` is created through `sResource::create` with the class `MtDTI::from(mDTIID)`; without one it is null.
5. `mBusNum` `Bus` records, read raw.

`rSoundBank::loadEnd` (0xe45cf0) prepares each source in use for buffering and releases the others. `rSoundBank::save` (0xe45d80, a recorded body) writes the header, the programs with their element pointers turned back into indices, and per element its source's path and DTI id (the parent class's id when the source class is intermediate), or a zero id and an empty string, followed by the element's fields from `mOscillator` on; then the buses.

## Data model

<!-- data-model:generated begin -->
The classes `rSoundBank` holds its data in, from the DWARF layout records: 4 types with 65 fields, 4 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundBank.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundBank::Bus` |  |  | 4 |
| `rSoundBank::Element` |  |  | 53 |
| `rSoundBank::MyDTI` |  | `MtDTI` | 0 |
| `rSoundBank::Program` |  |  | 8 |

### Fields of `rSoundBank`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mProgramNum` | `u32` |  |  |
| 0x78 | `mpProgramArray` | `rSoundBank::Program*` |  |  |
| 0x80 | `mElementNum` | `u32` |  |  |
| 0x88 | `mpElementArray` | `rSoundBank::Element*` |  |  |
| 0x90 | `mBusNum` | `u32` |  |  |
| 0x98 | `mpBusArray` | `rSoundBank::Bus*` |  |  |

### Nested types

#### `rSoundBank::Bus`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mLevel` | `f32` |  |  |
| 0x4 | `mBusNo` | `u8` |  |  |
| 0x5 | `mPadding` | `u8` |  |  |
| 0x6 | `mPitch` | `s16` |  |  |

#### `rSoundBank::Element`

A struct of 88 bytes (0x58); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpSource` | `rSoundSource*` |  |  |
| 0x8 | `mDTIID` | `u32` |  |  |
| 0xc | `mOscillator` | `u8` |  |  |
| 0xd | `mAttribute` | `u8` |  |  |
| 0xe | `mAttribute2` | `u8` |  |  |
| 0xf | `mAlternateGroup` | `u8` |  |  |
| 0x10 | `mRandomTrigger` | `u8` |  |  |
| 0x11 | `mLevel` | `u8` |  |  |
| 0x12 | `mRandomLevelLow` | `u8` |  |  |
| 0x13 | `mRandomLevelHigh` | `u8` |  |  |
| 0x14 | `mPan` | `s8` |  |  |
| 0x15 | `mRandomPanLeft` | `s8` |  |  |
| 0x16 | `mRandomPanRight` | `s8` |  |  |
| 0x17 | `mLinkGroup` | `u8` |  |  |
| 0x18 | `mPitch` | `s16` |  |  |
| 0x1a | `mRandomPitchLow` | `s16` |  |  |
| 0x1c | `mRandomPitchHigh` | `s16` |  |  |
| 0x1e | `mDelayTime` | `u16` |  |  |
| 0x20 | `mVelocityLowRange` | `u8` |  |  |
| 0x21 | `mVelocityHighRange` | `u8` |  |  |
| 0x22 | `mVelocityLowLevel` | `u8` |  |  |
| 0x23 | `mVelocityHighLevel` | `u8` |  |  |
| 0x24 | `mVelocityCurve` | `MtEaseCurve` | 8 |  |
| 0x2c | `mAEGAttackTime` | `u16` |  |  |
| 0x2e | `mAEGDecayTime` | `u16` |  |  |
| 0x30 | `mAEGSustainRate` | `s16` |  |  |
| 0x32 | `mAEGReleaseTime` | `u16` |  |  |
| 0x34 | `mPEGAttackTime` | `u16` |  |  |
| 0x36 | `mPEGDecayTime` | `u16` |  |  |
| 0x38 | `mPEGSustainRate` | `s16` |  |  |
| 0x3a | `mPEGReleaseTime` | `u16` |  |  |
| 0x3c | `mAEGSustainLevel` | `u8` |  |  |
| 0x3d | `mAEGRateScaling` | `s8` |  |  |
| 0x3e | `mAEGRateVelocitySens` | `s8` |  |  |
| 0x3f | `mPEGInitialLevel` | `s8` |  |  |
| 0x40 | `mPEGAttackLevel` | `s8` |  |  |
| 0x41 | `mPEGSustainLevel` | `s8` |  |  |
| 0x42 | `mPEGReleaseLevel` | `s8` |  |  |
| 0x43 | `mPEGRateScaling` | `s8` |  |  |
| 0x44 | `mPEGRateVelocitySens` | `s8` |  |  |
| 0x45 | `mPEGRange` | `s8` |  |  |
| 0x46 | `mRandomValueLow` | `u16` |  |  |
| 0x48 | `mRandomValueHigh` | `u16` |  |  |
| 0x4a | `mFilterType` | `u8` |  |  |
| 0x4b | `mFilterQ` | `u8` |  |  |
| 0x4c | `mFilterGain` | `s16` |  |  |
| 0x4e | `mFilterFreq` | `u16` |  |  |
| 0x50 | `mRandomFilterFreqRange` | `u16` |  |  |
| 0x52 | `mFilterFreqVelocitySens` | `s8` |  |  |
| 0x53 | `mOriginalKey` | `u8` |  |  |
| 0x54 | `mLowKey` | `u8` |  |  |
| 0x55 | `mHighKey` | `u8` |  |  |
| 0x56 | `mFlangingTime` | `u16` |  |  |

#### `rSoundBank::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundBank::Program`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mProgramNumber` | `u32` |  |  |
| 0x0 | `mMonophonic` | `u32` |  |  |
| 0x0 | `mElementNum` | `u32` |  |  |
| 0x0 | `mHistoricalRandom` | `u32` |  |  |
| 0x0 | `mPadding` | `u32` |  |  |
| 0x8 | `mpElements` | `rSoundBank::Element*` |  |  |
| 0x10 | `mRandomAmount` | `u32` |  |  |
| 0x10 | `mOutputBus` | `u32` |  |  |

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

- `rSoundRequest::freeMemory` (`shared/rSoundRequest.cpp`)
- `rSoundRequest::save` (`shared/rSoundRequest.cpp`)
- `rSoundRequest::setup` (`shared/rSoundRequest.cpp`)
- `sSound::SeVoice::applyAmpEnvelope` (`shared/sSound.cpp`)
- `sSound::checkFlanging` (`shared/sSound.cpp`)
- `sSound::executeExtractPlaySe` (`shared/sSound.cpp`)
- `sSound::extractPlaySeCallback` (`shared/sSound.cpp`)
- `sSound::findRandomHistory` (`shared/sSound.cpp`)
- `sSound::removeRandomHistory` (`shared/sSound.cpp`)
- `sSound::stopExclusiveSeVoice` (`shared/sSound.cpp`)
- `~MtTypedArray` (`shared/rSoundRequest.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-soundbank.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); grey: rSoundSourceMSADPCM, which has no DWARF; amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundSource](rSoundSource.md) | member `Element::mpSource` at 0x0; load-call by the DTI in the file |
| loads | [rSoundSourceMSADPCM](rSoundSourceMSADPCM.md) | 444 paths and 130 DTI ids in 24 of 24 sampled files |
| held by | [rSoundRequest](rSoundRequest.md) | member `mBankList` at 0xb8; created in `rSoundRequest::setup` (0x1200910); 37 paths in 24 of 24 sampled files |
| loaded by | [rSoundAreaInfo](rSoundAreaInfo.md), [rSoundSequenceSe](rSoundSequenceSe.md) | inner resources; 98 and 19 paths |
| loaded by | [rStageInfo](../stage-and-map/rStageInfo.md), [rZone](../stage-and-map/rZone.md), [rGUI](../gui-and-text/rGUI.md) | inner resources; 21 paths in `.zon` files |
| named by | [rShlParamList](../game-data-other/rShlParamList.md) | 161 paths in 22 of 24 sampled `.shl` |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc` and `MyRoom.arc` |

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
