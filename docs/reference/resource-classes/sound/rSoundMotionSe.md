---
status: reconstructed
---

# rSoundMotionSe

The sound effects a character's or enemy's motions trigger, as an [XFS](../../glossary.md#xfs) object database indexed by id *([inferred](../../glossary.md#inferred) from the class name, the member `mMotionSe`, `createIDToIndexTbl` and the files' folders `sound/se/em` and `sound/se/hm`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mser` |
| Version | 9, the XFS minor version (`u16` at 0x6); the load passes 9 as a literal |
| [DTI](../../glossary.md#dti) id | `0x4ca26828` |
| [Base chain](../../glossary.md#base-chain) | `rSoundMotionSe : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundMotionSe.h`](/recompilation/src/DD_ONLINE/prog/rSoundMotionSe.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 483 loose files; 483 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 483 of 483 files |
| Save | own 483 of 483 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundMotionSe::load` (0x6fb010) deserializes the [XFS](../../formats/xfs.md) database into the member object `mMotionSe` (not into `this`) with an `MtSerializer` (64 KiB), version 9, `MODE_STATE`, then builds the id-to-index table with `createIDToIndexTbl`. `rSoundMotionSe::save` (0x6faf80) serializes `mMotionSe` back as version 9 with no DTI.

## Data model

A motion sound file lists the sounds a character's or enemy's motions trigger: each record has an id the motions name, the joint the sound plays at and an offset, up to three sound request numbers, and whether the sound depends on the ground under the joint, as a footstep does. It is stored as an XFS object, and the load builds a lookup by id. 483 files.

<!-- data-model:generated begin -->
The classes `rSoundMotionSe` holds its data in: 5 types with 15 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundMotionSe.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundMotionSe::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundMotionSe::cSoundMotionSeData` | One sound a motion triggers: the joint it plays at, its offset, up to three sound requests and how it is requested, by its unique id. | `MtObject` | 1 |
| `rSoundMotionSe::cSoundMotionSeData::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundMotionSe`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mHeader` | `rSoundMotionSe::HEADER` | 8 | The file's magic and version. |
| 0x78 | `mMotionSe` | `MtTypedArray<rSoundMotionSe::cSoundMotionSeData>` | 32 | The records, deserialized from the XFS data into this member. |
| 0x98 | `mpIDToIndexTbl` | `u16*` |  | The lookup from a record's `mUniqueID` to its index, built by `createIDToIndexTbl`. |
| 0xa0 | `mIDToIndexTblNum` | `u16` |  | The size of that lookup. |

### Nested types

#### `rSoundMotionSe::HEADER`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Magic` | `u32` |  | The file's magic. |
| 0x4 | `Version` | `u8` |  | The format version, 9. |

#### `rSoundMotionSe::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundMotionSe::cSoundMotionSeData`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mData` | `rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA` | 48 | The record's settings, a `MOTION_SE_DATA`. |

#### `rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mSeJointID` | `s32` |  | The joint the sound plays at. *(inferred: the name)* |
| 0x4 | `mUpMarginY` | `f32` |  | A height above the joint within which the ground counts, for a footstep. *(inferred: the name)* |
| 0x8 | `mDownMarginY` | `f32` |  | The height below it. *(inferred: the name)* |
| 0x10 | `mOffset` | `MtVector3` | 16 | An offset from the joint. *(inferred: the name)* |
| 0x20 | `mSeJointAttachFlag` | `bool` |  | Whether the sound follows the joint. *(inferred: the name)* |
| 0x21 | `mAttributeSeFlag` | `bool` |  | Whether the sound depends on the ground's attribute ([rSoundAttributeSe](rSoundAttributeSe.md)). *(inferred: the name)* |
| 0x22 | `mUniqueID` | `s16` |  | The record's id, which motions name. *(inferred: the name and `createIDToIndexTbl`)* |
| 0x24 | `mSeReqNo_1` | `s16` |  | The first sound request number. *(inferred: the name)* |
| 0x26 | `mSeReqNo_2` | `s16` |  | The second. *(inferred: the name)* |
| 0x28 | `mSeReqNo_3` | `s16` |  | The third. *(inferred: the name)* |
| 0x2a | `mFreeArea` | `u8[2]` |  | Two free bytes. *(inferred: the name)* |
| 0x2c | `mRequestType` | `u32` |  | How the sound is requested. *(inferred: the name)* |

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

- `cOmComponent::initMotionSe` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cpMotionSe::setMotionSe` (`recompilation/src/DD_ONLINE/prog/cpMotionSe.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHumanEnemy::registResourceCore` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)
- `uSoundMotionSe::getReqId` (`recompilation/src/DD_ONLINE/prog/uSoundMotionSe.cpp`)
- `uSoundMotionSe::getReqNo` (`recompilation/src/DD_ONLINE/prog/uSoundMotionSe.cpp`)
- `uSoundMotionSe::requestAttributeSe` (`recompilation/src/DD_ONLINE/prog/uSoundMotionSe.cpp`)
- `uSoundMotionSe::requestMotionSe` (`recompilation/src/DD_ONLINE/prog/uSoundMotionSe.cpp`)
- `uSoundMotionSe::requestMotionSebyWork` (`recompilation/src/DD_ONLINE/prog/uSoundMotionSe.cpp`)
- `uSoundMotionSe::setMotionSe` (`recompilation/src/DD_ONLINE/prog/uSoundMotionSe.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 483 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 58 DTI ids in 2 of 2 `.omp` |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 47 and 194 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `Human.arc` and the enemies' `.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/sound/se/em/em010100/em010100.mser` | 5,753 | `EM/EM010100/sound/se/em/em010100` |
| `nativePC/rom/EM/EM011068/sound/se/hm/hm.mser` | 40,453 | `EM/EM011068/sound/se/hm` |
| `Human.arc:sound\se\hm\hm` | 3,832 packed, 40,453 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/sound/se/em/em010100/em010100.mser.json`](/client/02030004-v2/EM/EM010100/sound/se/em/em010100/em010100.mser.json).
