---
status: reconstructed
---

# rLegCtrl

The foot and hand placement on uneven ground for a character or enemy: how far the legs may adjust, the speeds, the heights and toe and heel offsets of hands and feet, and the leg type *([inferred](../../glossary.md#inferred) from the members `mDiffMax`, `mFootHeight`, `mFootToe`, `mHandHeel`, `mLegType` and the files' folder `ik`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.leg_ctrl` |
| Version | 12 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x077c9d9a` |
| [Base chain](../../glossary.md#base-chain) | `rLegCtrl : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rLegCtrl.h`](/recompilation/src/DD_ONLINE/prog/rLegCtrl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 246 loose files; 246 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 246 of 246 files |
| Save | derived 246 of 246 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `rLegCtrl::loadCore` (0x69d070, a [recorded body](../../glossary.md#recorded-body)) reads, in order: `mDisablePS3`, `mDiffMax`, `mDiffMin`, `mCOGMin`, `mDiffSpeed`, `mPitchSpeed`, `mFootDiffSpeed`, `mResetDiffSpeed`, `mResetFootDiffSpeed`, `mHandBlend`, `mHandHeight`, `mHandToe`, `mHandHeel`, `mFootBlend`, `mFootHeight`, `mFootToe`, `mFootHeel`, `mCheckHeight`, `mCheckHeightHand`, `mLegType` and `mFlag`; then the record count, and that many `cLegCtrl` records, each read by `rLegCtrl::loadData` (0x69d050) as its one field `mValue`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.leg_ctrl` (89 bytes): 0 records of `cLegCtrl` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

The file holds no record.

## Data model

A leg control file sets how a character or enemy places its feet (and an animal its front feet, the "hands") on uneven ground: how far a leg may rise or sink, how fast the legs and feet adjust and return, the heights and toe and heel offsets of feet and hands, how far the ground is looked for, and the leg kind. The resource's own members hold it all; the record type `cLegCtrl` is a placeholder and the 246 files hold no record.

<!-- data-model:generated begin -->
The classes `rLegCtrl` holds its data in: 2 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rLegCtrl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cLegCtrl`](../../data-classes/animation-and-motion/cLegCtrl.md) | A placeholder record with one word; every file holds none. | `MtObject` | 1 |
| `rLegCtrl::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rLegCtrl`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x7c | `mDisablePS3` | `bool` |  | Whether the adjustment is off on the PS3, a setting of the earlier platform. *(inferred: the name)* |
| 0x80 | `mDiffMax` | `f32` |  | The most a leg may be raised to reach the ground. *(inferred: the name)* |
| 0x84 | `mDiffMin` | `f32` |  | The most a leg may be lowered. *(inferred: the name)* |
| 0x88 | `mCOGMin` | `f32` |  | The most the body's centre of gravity may sink. *(inferred: the name)* |
| 0x8c | `mDiffSpeed` | `f32` |  | How fast the legs adjust. *(inferred: the name)* |
| 0x90 | `mPitchSpeed` | `f32` |  | How fast the body tilts with the slope. *(inferred: the name)* |
| 0x94 | `mFootDiffSpeed` | `f32` |  | How fast the feet adjust. *(inferred: the name)* |
| 0x98 | `mResetDiffSpeed` | `f32` |  | How fast the legs return when the adjustment ends. *(inferred: the name)* |
| 0x9c | `mResetFootDiffSpeed` | `f32` |  | How fast the feet return. *(inferred: the name)* |
| 0xa0 | `mHandBlend` | `f32` |  | How much the hands (the front feet of a four-legged body) follow the ground. *(inferred: the name)* |
| 0xa4 | `mHandHeight` | `f32` |  | The hand's height above the ground. *(inferred: the name)* |
| 0xa8 | `mHandHeel` | `f32` |  | The hand's heel offset. *(inferred: the name)* |
| 0xac | `mHandToe` | `f32` |  | The hand's toe offset. *(inferred: the name)* |
| 0xb0 | `mFootBlend` | `f32` |  | How much the feet follow the ground. *(inferred: the name)* |
| 0xb4 | `mFootHeight` | `f32` |  | The foot's height above the ground. *(inferred: the name)* |
| 0xb8 | `mFootToe` | `f32` |  | The foot's toe offset. *(inferred: the name)* |
| 0xbc | `mFootHeel` | `f32` |  | The foot's heel offset. *(inferred: the name)* |
| 0xc0 | `mCheckHeightHand` | `f32` |  | How far the ground is looked for under a hand. *(inferred: the name)* |
| 0xc4 | `mCheckHeight` | `f32` |  | How far it is looked for under a foot. *(inferred: the name)* |
| 0xc8 | `mLegType` | `u32` |  | The body's leg kind, such as two or four legs. *(inferred: the name)* |
| 0xcc | `mFlag` | `u32` |  | Option bits. *(inferred: the name)* |

### Nested types

#### `rLegCtrl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cLegCtrl` | 1 | 16 | [`cLegCtrl`](../../data-classes/animation-and-motion/cLegCtrl.md) |

### Enums

#### `rLegCtrl::FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FLAG_RESET_NO_GROUND` | 1 |  |

#### `rLegCtrl::LEG_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LEG_TYPE_2` | 0 |  |
| `LEG_TYPE_4_S` | 1 |  |
| `LEG_TYPE_4_L` | 2 |  |

### Readers

- `cpLegCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/cpLegCtrl.cpp`)
- `rTbl2<cLegCtrl>::allocData` (`recompilation/src/DD_ONLINE/prog/rLegCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rLegCtrl`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHuman::initLegCtrl` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 246 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 26 and 17 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.leg_ctrl` | 89 | `EM/EM010100/obj/em/em010100/ik` |
| `nativePC/rom/EM/EM015820/obj/em/em015800/ik/em015800.leg_ctrl` | 89 | `EM/EM015820/obj/em/em015800/ik` |
| `Human.arc:obj\pl\pl000000\ik\human` | 56 packed, 89 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.leg_ctrl.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.leg_ctrl.json).
