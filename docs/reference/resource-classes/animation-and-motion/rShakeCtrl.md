---
status: reconstructed
---

# rShakeCtrl

How a character's or enemy's joints shake when it takes damage: a frame count, cycle and rate, and per joint the shake's rotation, axis and translation and how it passes to a child joint *([inferred](../../glossary.md#inferred) from the members `mFrame`, `mCycle`, `mRate`, the record fields `mShakeRot`, `mJntNoChild`, `mChildRate` and the file names `*_damage`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.shake_ctrl` |
| Version | 15 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x3b6c453c` |
| [Base chain](../../glossary.md#base-chain) | `rShakeCtrl : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rShakeCtrl.h`](/recompilation/src/DD_ONLINE/prog/rShakeCtrl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 405 loose files; 405 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 405 of 405 files |
| Save | derived 405 of 405 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `rShakeCtrl::loadCore` (0x6bb160, a [recorded body](../../glossary.md#recorded-body)) reads `mFrame`, `mCycle` and `mRate`, then the record count and that many `cShakeCtrl` records. `rShakeCtrl::loadData` (0x6bb0c0) reads per record `mJntNo`, `mShakeRot`, `mShakeAxis`, `mShakeTrans`, `mJntNoChild`, `mChildRate`, `mAxis`, `mFlag` and `mIK`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100_damage.shake_ctrl` (56 bytes): 1 record of `cShakeCtrl` (48 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mJntNo` | 0 |
| `mShakeRot` | 5 |
| `mShakeAxis` | 5 |
| `mShakeTrans` | 5 |
| `mJntNoChild` | -1 |
| `mChildRate` | 1 |
| `mAxis` | 1 |
| `mFlag` | 1 |

The first 8 of 9 members.

## Data model

A shake control file makes a body shudder when it is hit: the resource gives the shake's length, period and strength, and each `cShakeCtrl` record a joint with how far it turns and moves and the share that passes on to a child record. Most of the 405 files are the `_damage` shakes of characters and enemies, 1,793 joints in all.

<!-- data-model:generated begin -->
The classes `rShakeCtrl` holds its data in: 2 types with 9 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rShakeCtrl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cShakeCtrl`](../../data-classes/animation-and-motion/cShakeCtrl.md) | One joint's shake: how far it turns and moves and how much passes to its child joint; 1,793 over 405 files. | `MtObject` | 9 |
| `rShakeCtrl::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rShakeCtrl`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x7c | `mFrame` | `f32` |  | The shake's length, in frames. *(inferred: the name)* |
| 0x80 | `mCycle` | `f32` |  | The shake's period. *(inferred: the name)* |
| 0x84 | `mRate` | `f32` |  | The shake's strength. *(inferred: the name)* |

### Nested types

#### `rShakeCtrl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cShakeCtrl` | 9 | 48 | [`cShakeCtrl`](../../data-classes/animation-and-motion/cShakeCtrl.md) |

### Readers

- `cpShakeCtrl::findNearestCnsShakeCtrl` (`recompilation/src/DD_ONLINE/prog/cpShakeCtrl.cpp`)
- `cpShakeCtrl::initShakeCtrl` (`recompilation/src/DD_ONLINE/prog/cpShakeCtrl.cpp`)
- `cpShakeCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/cpShakeCtrl.cpp`)
- `cpShakeCtrl::shake` (`recompilation/src/DD_ONLINE/prog/cpShakeCtrl.cpp`)
- `cpShakeCtrl::updateShakeCtrl` (`recompilation/src/DD_ONLINE/prog/cpShakeCtrl.cpp`)
- `rTbl2<cShakeCtrl>::allocData` (`recompilation/src/DD_ONLINE/prog/rShakeCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rShakeCtrl`, which the export leaves out
- `uCnsShakeCtrl::shake` (`recompilation/src/DD_ONLINE/prog/uCnsShakeCtrl.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHuman::initShakeCtrl` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1,793 records of `cShakeCtrl` in 405 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 405 | 1,793 | 1 | 6 | 9 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/ik/*.shake_ctrl` | 403 | 1,791 |
| `nativePC/rom/Human/obj/pl/pl#/ik/*.shake_ctrl` | 2 | 2 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 1,793 | 18 | `0` | `105` | `0` (404), `4` (191), `10` (174) |
| `mShakeRot` | 0xc | 1,793 | 16 | `0` | `60` | `5` (442), `10` (440), `20` (298) |
| `mShakeAxis` | 0x10 | 1,793 | 10 | `0` | `30` | `10` (621), `5` (466), `0` (312) |
| `mShakeTrans` | 0x14 | 1,793 | 15 | `0` | `100` | `0` (714), `5` (335), `10` (303) |
| `mJntNoChild` | 0x18 | 1,793 | 4 | `-1` | `4` | `0` (1,356), `-1` (387), `1` (32) |
| `mChildRate` | 0x1c | 1,793 | 9 | `0.1` | `2` | `1` (660), `0.5` (462), `0.2` (358) |
| `mAxis` | 0x20 | 1,793 | 6 | `0` | `5` | `1` (610), `4` (596), `3` (194) |
| `mFlag` | 0x24 | 1,793 | 2 | `0` | `1` | `1` (992), `0` (801) |
| `mIK` | 0x28 | 1,793 | 3 | `0` | `15` | `12` (1,042), `15` (737), `0` (14) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100_damage.shake_ctrl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 48 and 37 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100_damage.shake_ctrl` | 56 | `EM/EM010100/obj/em/em010100/ik` |
| `nativePC/rom/EM/EM015920/obj/em/em020600/ik/em020600_shake.shake_ctrl` | 236 | `EM/EM015920/obj/em/em020600/ik` |
| `Human.arc:obj\pl\pl000000\ik\human_damage` | 40 packed, 56 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100_damage.shake_ctrl.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100_damage.shake_ctrl.json).
