---
status: reconstructed
---

# rHeadCtrl

How a character or enemy turns its head toward a target: the base joint's turn speed and limits, a safe range, and per joint its share of the yaw and pitch and their limits *([inferred](../../glossary.md#inferred) from the members `mBaseAngleSpeed`, `mBasePitchLimit`, `mSafeRange` and the record fields `mAngleBlend`, `mPitchLimit`, and the files' folder `ik`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.head_ctrl` |
| Version | 1 (`u32` at 0x0, the rTbl2 version) |
| [DTI](../../glossary.md#dti) id | `0x481bb632` |
| Base chain | `rHeadCtrl : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rHeadCtrl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 266 loose files; 266 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent (only `cResource::save`) |
| Load | 266 of 266 files |
| Save | derived 266 of 266 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `rHeadCtrl::loadCore` (0x67e0f0, a harness-verified approximate body) reads the class's fields, then the records:

1. `mBaseJntNo` (`s32`), `mBaseAngleSpeed`, `mBaseAngleLimit` (x, y), `mPitchSpeed`, `mBasePitchLimit` (x, y), `mSafeRange` (x, y), all `f32`.
2. `mMotionSync`, `mSeqPage`, `mSeqNo` (`u32`).
3. `rTbl2<cHeadCtrl>::loadCore`: the record count and the `cHeadCtrl` records.

`rHeadCtrl::loadData` (0x67e030) reads per record `mJntNo` (`s32`), `mAngleBlend`, `mAngleLimit` (x, y), `mLocal`, `mLocalAxis` (`u32`), `mPitchBlend` and `mPitchLimit` (x, y).

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl` (122 bytes): 2 records of `cHeadCtrl` (48 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mJntNo` | `mAngleBlend` | `mLocal` | `mLocalAxis` | `mPitchBlend` |
| --- | --- | --- | --- | --- |
| 4 | 0 | false | 1 | 1 |
| 2 | 0 | false | 1 | 0 |

2 members the dump does not print and the extractor does not name are left out.

## Data model

<!-- data-model:generated begin -->
The classes `rHeadCtrl` holds its data in, from the DWARF layout records: 2 types with 7 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rHeadCtrl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cHeadCtrl`](../../data-classes/animation-and-motion/cHeadCtrl.md) |  | `MtObject` | 7 |
| `rHeadCtrl::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rHeadCtrl`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x7c | `mBaseJntNo` | `s32` |  |  |
| 0x80 | `mBaseAngleSpeed` | `f32` |  |  |
| 0x88 | `mBaseAngleLimit` | `MtVector2` | 8 |  |
| 0x90 | `mPitchSpeed` | `f32` |  |  |
| 0x98 | `mBasePitchLimit` | `MtVector2` | 8 |  |
| 0xa0 | `mSafeRange` | `MtVector2` | 8 |  |
| 0xa8 | `mMotionSync` | `u32` |  |  |
| 0xac | `mSeqPage` | `u32` |  |  |
| 0xb0 | `mSeqNo` | `u32` |  |  |

### Nested types

#### `rHeadCtrl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cHeadCtrl` | 7 | 48 | [`cHeadCtrl`](../../data-classes/animation-and-motion/cHeadCtrl.md) |

### Readers

- `allocData` (`rHeadCtrl/rHeadCtrl.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cHeadCtrl::MyDTI::newInstance` (`rHeadCtrl/rHeadCtrl.cpp`)
- `cpHeadCtrl::setResource` (`shared/cpHeadCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rHeadCtrl/rHeadCtrl.cpp`)
- `getDataNum` (`rHeadCtrl/rHeadCtrl.cpp`)
- `load` (`rHeadCtrl/rHeadCtrl.cpp`)
- `loadCore` (`rHeadCtrl/rHeadCtrl.cpp`)
- `save` (`derived/rHeadCtrl.save.cpp`)
- `uHuman::initHeadCtrl` (`shared/uHuman.cpp`)
- `~rTbl2` (`rHeadCtrl/rHeadCtrl.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 28 and 23 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl` | 122 | `EM/EM010100/obj/em/em010100/ik` |
| `nativePC/rom/EM/EM010601/obj/em/em010600/ik/em010600.head_ctrl` | 155 | `EM/EM010601/obj/em/em010600/ik` |
| `Human.arc:obj\pl\pl000000\ik\human` | 96 packed, 188 unpacked | `nativePC/rom` |
