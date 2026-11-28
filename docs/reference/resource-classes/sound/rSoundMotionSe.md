---
status: reconstructed
---

# rSoundMotionSe

The sound effects a character's or enemy's motions trigger, as an XFS object database indexed by id *([inferred](../../glossary.md#inferred) from the class name, the member `mMotionSe`, `createIDToIndexTbl` and the files' folders `sound/se/em` and `sound/se/hm`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mser` |
| Version | 9, the XFS minor version (`u16` at 0x6); the load passes 9 as a literal |
| [DTI](../../glossary.md#dti) id | `0x4ca26828` |
| Base chain | `rSoundMotionSe : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundMotionSe.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 483 loose files; 483 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 483 of 483 files |
| Save | own 483 of 483 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundMotionSe::load` (0x6fb010) deserializes the [XFS](../../formats/xfs.md) database into the member object `mMotionSe` (not into `this`) with an `MtSerializer` (64 KiB), version 9, `MODE_STATE`, then builds the id-to-index table with `createIDToIndexTbl`. `rSoundMotionSe::save` (0x6faf80) serializes `mMotionSe` back as version 9 with no DTI.

## Data model

<!-- data-model:generated begin -->
The classes `rSoundMotionSe` holds its data in, from the DWARF layout records: 5 types with 15 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundMotionSe.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundMotionSe::MyDTI` |  | `MtDTI` | 0 |
| `rSoundMotionSe::cSoundMotionSeData` |  | `MtObject` | 1 |
| `rSoundMotionSe::cSoundMotionSeData::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rSoundMotionSe`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mHeader` | `rSoundMotionSe::HEADER` | 8 |  |
| 0x78 | `mMotionSe` | `MtTypedArray<rSoundMotionSe::cSoundMotionSeData>` | 32 |  |
| 0x98 | `mpIDToIndexTbl` | `u16*` |  |  |
| 0xa0 | `mIDToIndexTblNum` | `u16` |  |  |

### Nested types

#### `rSoundMotionSe::HEADER`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Magic` | `u32` |  |  |
| 0x4 | `Version` | `u8` |  |  |

#### `rSoundMotionSe::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundMotionSe::cSoundMotionSeData`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mData` | `rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA` | 48 |  |

#### `rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mSeJointID` | `s32` |  |  |
| 0x4 | `mUpMarginY` | `f32` |  |  |
| 0x8 | `mDownMarginY` | `f32` |  |  |
| 0x10 | `mOffset` | `MtVector3` | 16 |  |
| 0x20 | `mSeJointAttachFlag` | `bool` |  |  |
| 0x21 | `mAttributeSeFlag` | `bool` |  |  |
| 0x22 | `mUniqueID` | `s16` |  |  |
| 0x24 | `mSeReqNo_1` | `s16` |  |  |
| 0x26 | `mSeReqNo_2` | `s16` |  |  |
| 0x28 | `mSeReqNo_3` | `s16` |  |  |
| 0x2a | `mFreeArea` | `u8[2]` |  |  |
| 0x2c | `mRequestType` | `u32` |  |  |

#### `rSoundMotionSe::cSoundMotionSeData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rSoundMotionSe::MOTION_SE_REQ_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MOTION_SE_REQ_TYPE_0` | 0 |  |
| `MOTION_SE_REQ_TYPE_1` | 1 |  |
| `MOTION_SE_REQ_TYPE_2` | 2 |  |
| `MOTION_SE_REQ_TYPE_3` | 3 |  |
| `MOTION_SE_REQ_TYPE_4` | 4 |  |
| `MOTION_SE_REQ_TYPE_5` | 5 |  |
| `MOTION_SE_REQ_TYPE_6` | 6 |  |
| `MOTION_SE_REQ_TYPE_7` | 7 |  |
| `MOTION_SE_REQ_TYPE_8` | 8 |  |
| `MOTION_SE_REQ_TYPE_9` | 9 |  |
| `MOTION_SE_REQ_TYPE_10` | 10 |  |
| `MOTION_SE_REQ_TYPE_11` | 11 |  |
| `MOTION_SE_REQ_TYPE_12` | 12 |  |
| `MOTION_SE_REQ_TYPE_13` | 13 |  |
| `MOTION_SE_REQ_TYPE_14` | 14 |  |
| `MOTION_SE_REQ_TYPE_15` | 15 |  |
| `MOTION_SE_REQ_TYPE_SE_END` | 16 |  |
| `MOTION_SE_REQ_TYPE_STREAM` | 16 |  |
| `MOTION_SE_REQ_TYPE_ATTR` | 17 |  |
| `MOTION_SE_REQ_MAX_NUM` | 18 |  |

### Readers

- `cOmComponent::initMotionSe` (`shared/cOmComponent.cpp`)
- `cpMotionSe::setMotionSe` (`shared/cpMotionSe.cpp`)
- `uSoundMotionSe::getReqId` (`shared/uSoundMotionSe.cpp`)
- `uSoundMotionSe::getReqNo` (`shared/uSoundMotionSe.cpp`)
- `uSoundMotionSe::requestAttributeSe` (`shared/uSoundMotionSe.cpp`)
- `uSoundMotionSe::requestMotionSe` (`shared/uSoundMotionSe.cpp`)
- `uSoundMotionSe::setMotionSe` (`shared/uSoundMotionSe.cpp`)
- `~MtTypedArray` (`shared/rSoundMotionSe.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 58 DTI ids in 2 of 2 `.omp` |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 47 and 194 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc` and the enemies' `.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/sound/se/em/em010100/em010100.mser` | 5,753 | `EM/EM010100/sound/se/em/em010100` |
| `nativePC/rom/EM/EM011068/sound/se/hm/hm.mser` | 40,453 | `EM/EM011068/sound/se/hm` |
| `Human.arc:sound\se\hm\hm` | 3,832 packed, 40,453 unpacked | `nativePC/rom` |
