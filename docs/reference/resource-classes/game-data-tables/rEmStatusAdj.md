---
status: reconstructed
---

# rEmStatusAdj

An enemy's attack adjustments in a raised state: damage, shrink, blow, stamina-damage and ailment multipliers, one file per enemy and attack kind under `obj/em/emStatus_rage` (`EM_CYCLOPS_phy`, `EM_OGRE_phy`) *([inferred](../../glossary.md#inferred) from the member names and the folder)*.

## At a glance

| | |
| --- | --- |
| Extension | `.esa` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cEmStatusAdj::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x04fc5716` |
| [Base chain](../../glossary.md#base-chain) | `rEmStatusAdj : rTbl2<cEmStatusAdj> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmStatusAdj.h`](/recompilation/src/DD_ONLINE/prog/rEmStatusAdj.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 96 loose files; 96 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 96 of 96 files |
| Save | own 0; derived 96 of 96 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmStatusAdj>::load` (0x1a88e60), the default `loadCore` (0x1a88f70), then `rEmStatusAdj::loadData` (0x66a130) per record, 20 bytes on disk (every sampled file: 1 record, 28 bytes):

| Field | Type | Offset in `cEmStatusAdj` |
| --- | --- | --- |
| `mDamageAtkAdj` | `f32` | 0x8 |
| `mShrinkAtkAdj` | `f32` | 0xc |
| `mBlowAtkAdj` | `f32` | 0x10 |
| `mStaminaDamageAtkAdj` | `f32` | 0x14 |
| `mOcdAtkAdj` | `f32` | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015000/obj/em/emStatus_rage/EM_CYCLOPS_phy.esa` (28 bytes): 1 record of `cEmStatusAdj` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mDamageAtkAdj` | 0.2 |
| `mShrinkAtkAdj` | 0.2 |
| `mBlowAtkAdj` | 0.2 |
| `mStaminaDamageAtkAdj` | 0.5 |
| `mOcdAtkAdj` | 0.3 |

## Data model

An `rEmStatusAdj` (`.esa`, 96 files by enemy kind: `EM_GRIFFIN_phy`, `EM_CYCLOPS_ma`) holds what a raging enemy adds to its damage, stagger, knock-back, stamina damage and condition attack adjustments: `uEnemy::makeDamageStatusAdj` adds them when `mIsRage` is set.

<!-- data-model:generated begin -->
The classes `rEmStatusAdj` holds its data in: 2 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmStatusAdj.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmStatusAdj`](../../data-classes/game-data-tables/cEmStatusAdj.md) | What an enemy adds to its attack while it rages. | `MtObject` | 5 |
| `rEmStatusAdj::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmStatusAdj`

No data members.

### Nested types

#### `rEmStatusAdj::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmStatusAdj` | 5 | 32 | [`cEmStatusAdj`](../../data-classes/game-data-tables/cEmStatusAdj.md) |

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmStatusAdj`, which the export leaves out
- `uEnemy::callbackGuard_make` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::makeDamageStatusAdj` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::makeGuardAttackInfo` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 96 records of `cEmStatusAdj` in 96 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 96 | 96 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/emStatus_rage/*.esa` | 96 | 96 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mDamageAtkAdj` | 0x8 | 96 | 3 | `0.1` | `0.2` | `0.2` (87), `0.1` (5), `0.15` (4) |
| `mShrinkAtkAdj` | 0xc | 96 | 1 | `0.2` | `0.2` | `0.2` (96) |
| `mBlowAtkAdj` | 0x10 | 96 | 1 | `0.2` | `0.2` | `0.2` (96) |
| `mStaminaDamageAtkAdj` | 0x14 | 96 | 4 | `0.4` | `1.3` | `0.5` (87), `0.4` (4), `1` (4) |
| `mOcdAtkAdj` | 0x18 | 96 | 3 | `0.15` | `0.5` | `0.3` (88), `0.15` (4), `0.5` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM015000/obj/em/emStatus_rage/EM_CYCLOPS_phy.esa`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 96 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 12 hits in 7 of 24 sampled `.ala` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015000/obj/em/emStatus_rage/EM_CYCLOPS_phy.esa` | 28 | `EM/EM015000/obj/em/emStatus_rage` |
| `nativePC/rom/EM/EM015500/obj/em/emStatus_rage/EM_OGRE_phy.esa` | 28 | `EM/EM015500/obj/em/emStatus_rage` |
| `nativePC/rom/EM/EM070410/obj/em/emStatus_rage/EM_CYCLOPS_ma.esa` | 28 | `EM/EM070410/obj/em/emStatus_rage` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015000/obj/em/emStatus_rage/EM_CYCLOPS_phy.esa.json`](/client/02030004-v2/EM/EM015000/obj/em/emStatus_rage/EM_CYCLOPS_phy.esa.json).
