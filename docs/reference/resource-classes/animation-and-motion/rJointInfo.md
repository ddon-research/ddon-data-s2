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
| Header | [`recompilation/src/DD_ONLINE/prog/rJointInfo.h`](/recompilation/src/DD_ONLINE/prog/rJointInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 326 loose files; 326 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 326 of 326 files |
| Save | derived 326 of 326 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cJointInfo` records, read by `rTbl2<cJointInfo>::load` (0x1a96c90) and `loadCore` (0x1a96da0). `rJointInfo::loadData` (0x68f9a0) reads per record `mJntNo` and `mAttr` (`u16`), `mRadius` (`f32`), `mOfsPos` (three floats) and `mJointInfoID`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info` (52 bytes): 2 records of `cJointInfo` (48 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mJntNo` | `mAttr` | `mRadius` | `mOfsPos` † | `mJointInfoID` |
| --- | --- | --- | --- | --- |
| 2 | 1 | 40 | {X: 0, Y: 0, Z: 0} | 0 |
| 4 | 3 | 30 | {X: 0, Y: 0, Z: 0} | 1 |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 8 values compared.

## Data model

A joint information file marks the joints of a character, enemy or object that the game asks for by id: each `cJointInfo` gives a joint number, an id from 0 up, attribute bits, a radius and an offset. What the game does with a marked joint, such as aiming at it or checking a hit around it, is not in the evidence. 1,488 records over 326 files.

<!-- data-model:generated begin -->
The classes `rJointInfo` holds its data in: 2 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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

- `cpLockOn::setResource` (`recompilation/src/DD_ONLINE/prog/cpLockOn.cpp`)
- `cpOmBadStatus::setup` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmBreakTarget::setup` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJointInfo`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1,488 records of `cJointInfo` in 326 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 5,952 values compared in 326 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 326 | 1,488 | 1 | 2 | 20 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.jnt_info` | 311 | 1,473 |
| `nativePC/rom/om/om#/obj/om/om#/etc/*.jnt_info` | 8 | 8 |
| `nativePC/rom/EM/EM#/obj/em/emEnvCommon/params/*.jnt_info` | 6 | 6 |
| `nativePC/rom/Human/obj/pl/pl#/param/etc/*.jnt_info` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 1,488 | 98 | `0` | `253` | `2` (219), `4` (203), `13` (77) |
| `mAttr` | 0xa | 1,488 | 2 | `1` | `3` | `1` (1,047), `3` (441) |
| `mRadius` | 0xc | 1,488 | 34 | `0` | `1000` | `60` (200), `50` (199), `30` (168) |
| `mJointInfoID` | 0x20 | 1,488 | 19 | `0` | `18` | `0` (368), `1` (245), `2` (145) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 4 DTI ids in 2 of 2 `.omp` |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 34 and 139 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info` | 52 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM018200/obj/em/em018200/params/em018200_jnt.jnt_info` | 30 | `EM/EM018200/obj/em/em018200/params` |
| `Human.arc:obj\pl\pl000000\param\etc\pl` | 24 packed, 30 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info.json).
