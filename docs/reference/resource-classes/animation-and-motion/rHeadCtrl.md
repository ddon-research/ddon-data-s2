---
status: reconstructed
---

# rHeadCtrl

How a character or enemy turns its head toward a target: the base joint's turn speed and limits, a safe range, and per joint its share of the yaw and pitch and their limits *([inferred](../../glossary.md#inferred) from the members `mBaseAngleSpeed`, `mBasePitchLimit`, `mSafeRange` and the record fields `mAngleBlend`, `mPitchLimit`, and the files' folder `ik`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.head_ctrl` |
| Version | 1 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x481bb632` |
| [Base chain](../../glossary.md#base-chain) | `rHeadCtrl : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rHeadCtrl.h`](/recompilation/src/DD_ONLINE/prog/rHeadCtrl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 266 loose files; 266 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 266 of 266 files |
| Save | derived 266 of 266 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `rHeadCtrl::loadCore` (0x67e0f0, a [harness-verified](../../glossary.md#harness-verified) [approximate body](../../glossary.md#approximate-body)) reads the class's fields, then the records:

1. `mBaseJntNo` (`s32`), `mBaseAngleSpeed`, `mBaseAngleLimit` (x, y), `mPitchSpeed`, `mBasePitchLimit` (x, y), `mSafeRange` (x, y), all `f32`.
2. `mMotionSync`, `mSeqPage`, `mSeqNo` (`u32`).
3. `rTbl2<cHeadCtrl>::loadCore`: the record count and the `cHeadCtrl` records.

`rHeadCtrl::loadData` (0x67e030) reads per record `mJntNo` (`s32`), `mAngleBlend`, `mAngleLimit` (x, y), `mLocal`, `mLocalAxis` (`u32`), `mPitchBlend` and `mPitchLimit` (x, y).

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl` (122 bytes): 2 records of `cHeadCtrl` (48 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mJntNo` | `mAngleBlend` | `mLocal` | `mLocalAxis` | `mPitchBlend` |
| --- | --- | --- | --- | --- |
| 4 | 0 | false | 1 | 1 |
| 2 | 0 | false | 1 | 0 |

2 members the dump does not print and the extractor does not name are left out.

## Data model

A head control file says how a character or enemy turns its head to look at something. The resource itself holds the whole turn's settings: the base joint, the speeds and limits of the turn sideways and up and down, and a safe range inside which a target is followed. Its `cHeadCtrl` records then share the turn out over the neck and head joints, each with its part of the turn and its own limits; 266 files hold 782 such joints. [Character animation](../../../explanation/resources/character-animation.md) places it among the body's control files.

<!-- data-model:generated begin -->
The classes `rHeadCtrl` holds its data in: 2 types with 7 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rHeadCtrl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cHeadCtrl`](../../data-classes/animation-and-motion/cHeadCtrl.md) | One joint of the neck and head that turns towards a look-at target: its share of the turn and its limits; 782 over 266 files, mostly 2 to 4 per file. | `MtObject` | 7 |
| `rHeadCtrl::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rHeadCtrl`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x7c | `mBaseJntNo` | `s32` |  | The joint the whole turn is measured from. *(inferred: the name)* |
| 0x80 | `mBaseAngleSpeed` | `f32` |  | How fast the head turns sideways (yaw). *(inferred: the name)* |
| 0x88 | `mBaseAngleLimit` | `MtVector2` | 8 | The yaw limits, lowest and highest. *(inferred: the name)* |
| 0x90 | `mPitchSpeed` | `f32` |  | How fast the head turns up and down. *(inferred: the name)* |
| 0x98 | `mBasePitchLimit` | `MtVector2` | 8 | The pitch limits. *(inferred: the name)* |
| 0xa0 | `mSafeRange` | `MtVector2` | 8 | The angles inside which a target is followed without turning the body. *(inferred: the name)* |
| 0xa8 | `mMotionSync` | `u32` |  | Whether the turn follows the animation's sequence data. *(inferred: the name)* |
| 0xac | `mSeqPage` | `u32` |  | The animation's sequence page that switches the turn. *(inferred: the name, as `nMotion::SEQUENCE_INFO`)* |
| 0xb0 | `mSeqNo` | `u32` |  | The sequence number on that page. *(inferred: the name)* |

### Nested types

#### `rHeadCtrl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cHeadCtrl` | 7 | 48 | [`cHeadCtrl`](../../data-classes/animation-and-motion/cHeadCtrl.md) |

### Readers

- `cpHeadCtrl::initHeadCtrl` (`recompilation/src/DD_ONLINE/prog/cpHeadCtrl.cpp`)
- `cpHeadCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/cpHeadCtrl.cpp`)
- `cpHeadCtrl::updateHeadCtrl` (`recompilation/src/DD_ONLINE/prog/cpHeadCtrl.cpp`)
- `rTbl2<cHeadCtrl>::allocData` (`recompilation/src/DD_ONLINE/prog/rHeadCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHeadCtrl`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHuman::initHeadCtrl` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uNpc::setHeadCtrl` (`recompilation/src/DD_ONLINE/prog/uNpc.cpp`)
- `uOmModel::moveHead` (`recompilation/src/DD_ONLINE/prog/uOmModel.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 782 records of `cHeadCtrl` in 266 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 266 | 782 | 2 | 3 | 6 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/ik/*.head_ctrl` | 259 | 756 |
| `nativePC/rom/npc/npc_common/obj/np/np#/ik/*.head_ctrl` | 5 | 17 |
| `nativePC/rom/Human/obj/pl/pl#/ik/*.head_ctrl` | 1 | 4 |
| `nativePC/rom/om/om#/obj/om/om#/etc/*.head_ctrl` | 1 | 5 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 782 | 11 | `1` | `130` | `4` (257), `2` (187), `81` (61) |
| `mAngleBlend` | 0xc | 782 | 14 | `0` | `1` | `0` (136), `0.15` (132), `0.5` (130) |
| `mLocal` | 0x18 | 782 | 2 |  |  | `false` (662), `true` (120) |
| `mLocalAxis` | 0x1c | 782 | 2 | `1` | `5` | `1` (726), `5` (56) |
| `mPitchBlend` | 0x20 | 782 | 10 | `0` | `1` | `1` (287), `0` (227), `0.15` (112) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 28 and 23 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl` | 122 | `EM/EM010100/obj/em/em010100/ik` |
| `nativePC/rom/EM/EM010601/obj/em/em010600/ik/em010600.head_ctrl` | 155 | `EM/EM010601/obj/em/em010600/ik` |
| `Human.arc:obj\pl\pl000000\ik\human` | 96 packed, 188 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl.json).
