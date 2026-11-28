---
status: reconstructed
---

# rSoundAreaInfo

The sound setup of one stage area: its stage and area numbers, the ambience and music by day, night, cycle and battle, the equalizer lengths, the sound zones, the ground-attribute sound requests, and the ambient and music requests *(from the members `mStageNo`, `mAreaNo`, `mDayBgmNo`, `mNightBgmNo`, `mBtlBgmNo`, `mpSndZoneRes`, `mpAttributeSTQRes`, `mpBgmSTQRes` and the files' folder `stage/.../sound/etc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sar` |
| Version | `DATA_VERSION` 15 (`u32` at 0x4, after the magic `sar\0`) |
| [DTI](../../glossary.md#dti) id | `0x2243c1dc` |
| Base chain | `rSoundAreaInfo : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundAreaInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 596 loose files; 596 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 596 of 596 files |
| Save | own 596 of 596 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundAreaInfo::load` (0x6eb650, a harness-verified approximate body) reads through an `MtDataReader`:

1. `u32` magic 0x726173 (`sar\0`) and `u32` version `DATA_VERSION`.
2. `mStageNo`, `mAreaNo`, `mIsAmb`, `mBgmNo`, `mDayBgmNo`, `mNightBgmNo`, `mIsSecond`, `mIsAmb2`, `mBgmNo2`, `mDayBgmNo2`, `mNightBgmNo2`, `mIsCycle`, `mCycleBgmNo`, `mBtlBgmNo`, `mBtlBgmOutroNo`, and `mEqLength[0..3]`.
3. Three resource references into `mpSndZoneRes[3]`, then `ATTRIBUTE_NUM_MAX` pairs of `mIsAttribute[i]` and a reference into `mpAttributeSTQRes[i]`, then `mpAmbientRes`, `mpBgmSTQRes`, `mpCycleBgmSTQRes` and `mpBtlBgmSTQRes`. Each reference is a 64-byte class name; when it is not empty, a 64-byte path follows and the resource is created from `MtDTI::from(name, cResource::DTI)` and the path.

`rSoundAreaInfo::save` (0x6ebd00, a harness-verified approximate body) writes the same, each reference as its class name and path, or an empty string.

## Data model

<!-- data-model:generated begin -->
The classes `rSoundAreaInfo` holds its data in, from the DWARF layout records: 1 type with 0 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundAreaInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundAreaInfo::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rSoundAreaInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mStageNo` | `s32` |  |  |
| 0x74 | `mAreaNo` | `s32` |  |  |
| 0x78 | `mIsAmb` | `bool` |  |  |
| 0x7c | `mBgmNo` | `u32` |  |  |
| 0x80 | `mDayBgmNo` | `u32` |  |  |
| 0x84 | `mNightBgmNo` | `u32` |  |  |
| 0x88 | `mIsSecond` | `bool` |  |  |
| 0x89 | `mIsAmb2` | `bool` |  |  |
| 0x8c | `mBgmNo2` | `u32` |  |  |
| 0x90 | `mDayBgmNo2` | `u32` |  |  |
| 0x94 | `mNightBgmNo2` | `u32` |  |  |
| 0x98 | `mCycleBgmNo` | `u32` |  |  |
| 0x9c | `mBtlBgmNo` | `u32` |  |  |
| 0xa0 | `mBtlBgmOutroNo` | `u32` |  |  |
| 0xa4 | `mIsCycle` | `bool` |  |  |
| 0xa8 | `mEqLength` | `f32[4]` |  |  |
| 0xb8 | `mpSndZoneRes` | `res_ptr<rZone>[3]` | 24 |  |
| 0xd0 | `mIsAttribute` | `bool[32]` |  |  |
| 0xf0 | `mpAttributeSTQRes` | `res_ptr<rSoundRequest>[32]` | 256 |  |
| 0x1f0 | `mpAmbientRes` | `res_ptr<rSoundRequest>` | 8 |  |
| 0x1f8 | `mpBgmSTQRes` | `res_ptr<rSoundStreamRequest>` | 8 |  |
| 0x200 | `mpCycleBgmSTQRes` | `res_ptr<rSoundStreamRequest>` | 8 |  |
| 0x208 | `mpBtlBgmSTQRes` | `res_ptr<rSoundStreamRequest>` | 8 |  |

### Nested types

#### `rSoundAreaInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Other resources it names

- [`rSoundRequest`](rSoundRequest.md)
- [`rSoundStreamRequest`](rSoundStreamRequest.md)
- [`rZone`](../stage-and-map/rZone.md)

### Readers

- `aStage::getStageAreaInfo` (`shared/aStage.cpp`)
- `sSoundExt::getSAR` (`shared/sSoundExt.cpp`)
- `sSoundExt::getSoundAreaInfo` (`shared/sSoundExt.cpp`)
- `sSoundExt::getSoundAreaInfoToInn` (`shared/sSoundExt.cpp`)
- `sSoundExt::loadBgmResource` (`shared/sSoundExt.cpp`)
- `sSoundExt::loadBgmSplitAreaResource` (`shared/sSoundExt.cpp`)
- `sSoundManager::getSAR` (`rLayout/sSoundManager.cpp`)
- `sSoundManager::getStageBgmReqNo` (`rLayout/sSoundManager.cpp`)
- `sSoundManager::getStgState` (`rLayout/sSoundManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

rSoundAreaInfo has 12 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rZone](../stage-and-map/rZone.md) | member `mpSndZoneRes[3]` at 0xb8; load-call; 72 paths in 24 of 24 sampled files; 1,777 inner loads |
| loads | [rSoundRequest](rSoundRequest.md) | member `mpAttributeSTQRes[32]` at 0xf0 and the ambient request; 98 paths in 23 of 24 sampled files |
| loads | [rSoundStreamRequest](rSoundStreamRequest.md) | member `mpBgmSTQRes` at 0x1f8 and the cycle and battle music; 25 paths in 12 of 24 |
| loads | [rSoundBank](rSoundBank.md), [rSoundSequenceSe](rSoundSequenceSe.md), [rSoundReverb](rSoundReverb.md) | inner resources through its requests and zones (4,435, 670 and 353 loads) |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mprSoundInfo` at 0x148; 288 inner loads; 24 paths in 24 of 24 sampled `.sti` |
| named by | [rStageJoint](../stage-and-map/rStageJoint.md) | 28 paths in 3 of 8 `.sja` |
| named by | [rStageCustomPartsEx](../stage-and-map/rStageCustomPartsEx.md), [rStageCustomParts](../stage-and-map/rStageCustomParts.md) | 194 and 15 DTI ids |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 51 and 131 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the stages' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/pd000/pd000_00/sound/etc/pd000/pd000_m00.sar` | 368 | `stage/pd000/pd000_00/sound/etc/pd000` |
| `nativePC/rom/stage/st0424/st0424/sound/etc/st0424/st0424.sar` | 657 | `stage/st0424/st0424/sound/etc/st0424` |
| `stage/pd000/pd000_00.arc:sound\etc\pd000\pd000_m00` | 128 packed, 368 unpacked | `nativePC/rom/stage/pd000` |
