---
status: reconstructed
---

# rJointInfo

Per-joint information of a character, enemy or object: a joint number, attributes, a radius, an offset position and an id *([inferred](../../glossary.md#inferred) from the record fields `mJntNo`, `mAttr`, `mRadius`, `mOfsPos`, `mJointInfoID` and the files' folder `params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jnt_info` |
| Version | 259 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x46c399c4` |
| [Base chain](../../glossary.md#base-chain) | `rJointInfo : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rJointInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 326 loose files; 326 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent (only `cResource::save`) |
| Load | 326 of 326 files |
| Save | derived 326 of 326 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cJointInfo` records, read by `rTbl2<cJointInfo>::load` (0x1a96c90) and `loadCore` (0x1a96da0). `rJointInfo::loadData` (0x68f9a0) reads per record `mJntNo` and `mAttr` (`u16`), `mRadius` (`f32`), `mOfsPos` (three floats) and `mJointInfoID`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info` (52 bytes): 2 records of `cJointInfo` (48 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mJntNo` | `mAttr` | `mRadius` | `mOfsPos` † | `mJointInfoID` |
| --- | --- | --- | --- | --- |
| 2 | 1 | 40 | {X: 0, Y: 0, Z: 0} | 0 |
| 4 | 3 | 30 | {X: 0, Y: 0, Z: 0} | 1 |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 8 values compared.

## Data model

A joint information file marks the joints of a character, enemy or object that the game asks for by id: each `cJointInfo` gives a joint number, an id from 0 up, attribute bits, a radius and an offset. What the game does with a marked joint, such as aiming at it or checking a hit around it, is not in the evidence. 1,488 records over 326 files.

<!-- data-model:generated begin -->
The classes `rJointInfo` holds its data in, from the DWARF layout records: 2 types with 5 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rJointInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cJointInfo`](../../data-classes/animation-and-motion/cJointInfo.md) | One joint of a model marked for the game's use, with a radius, an offset and an id; 1,488 over 326 files. | `MtObject` | 5 |
| `rJointInfo::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rJointInfo`

No data members.

### Nested types

#### `rJointInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cJointInfo` | 5 | 48 | [`cJointInfo`](../../data-classes/animation-and-motion/cJointInfo.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cJointInfo::MyDTI::newInstance` (`shared/rJointInfo.cpp`)
- `cpLockOn::setResource` (`shared/cpLockOn.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rJointInfo.cpp`)
- `getDataNum` (`shared/rJointInfo.cpp`)
- `load` (`shared/rJointInfo.cpp`)
- `loadCore` (`shared/rJointInfo.cpp`)
- `save` (`derived/rJointInfo.save.cpp`)
- `~rTbl2` (`shared/rJointInfo.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 4 DTI ids in 2 of 2 `.omp` |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 34 and 139 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info` | 52 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM018200/obj/em/em018200/params/em018200_jnt.jnt_info` | 30 | `EM/EM018200/obj/em/em018200/params` |
| `Human.arc:obj\pl\pl000000\param\etc\pl` | 24 packed, 30 unpacked | `nativePC/rom` |
