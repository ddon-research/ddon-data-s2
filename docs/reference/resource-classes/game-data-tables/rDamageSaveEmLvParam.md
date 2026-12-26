---
status: reconstructed
---

# rDamageSaveEmLvParam

Three damage-save parameters per enemy level key (`DamageSaveEm.damage_save`), the general counterpart of [rBlowSaveEmLvParam](rBlowSaveEmLvParam.md) *([inferred](../../glossary.md#inferred) from the names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.damage_save` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cDamageSaveEmLvParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x7a201f35` |
| [Base chain](../../glossary.md#base-chain) | `rDamageSaveEmLvParam : rTbl2<cDamageSaveEmLvParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCalcDamage.h`](/recompilation/src/DD_ONLINE/prog/rCalcDamage.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDamageSaveEmLvParam>::load` (0x1a79430), the default `loadCore` (0x1a79540), then `rDamageSaveEmLvParam::loadData` (0x64d290) per record, 16 bytes on disk (the sample: 1 record, 24 bytes):

| Field | Type | Offset in `cDamageSaveEmLvParam` |
| --- | --- | --- |
| `mKeyLv` | `u32` | 0x8 |
| `mSaveParamA`, `mSaveParamB`, `mSaveParamC` | `f32` each | 0xc, 0x10, 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/DamageSaveEm.damage_save` (24 bytes): 1 record of `cDamageSaveEmLvParam` (24 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mKeyLv` | 61 |
| `mSaveParamA` | 210 |
| `mSaveParamB` | 3 |
| `mSaveParamC` | 30 |

## Data model

An `rDamageSaveEmLvParam` (`DamageSaveEm.damage_save`) holds the damage reduction high-level enemies get: one row, from level 61, with three terms (210, 3, 30). `sObjCollision::getDamageSaveEmLvParam(lv)` picks the row; [combat](../../../explanation/features/combat.md#how-a-hit-resolves) names it as `calcFinalAttack`'s `damageEmLvAdj`.

<!-- data-model:generated begin -->
The classes `rDamageSaveEmLvParam` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rDamageSaveEmLvParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cDamageSaveEmLvParam`](../../data-classes/game-data-tables/cDamageSaveEmLvParam.md) | From which enemy level damage is reduced, and the three terms of the reduction. | `MtObject` | 4 |
| `rDamageSaveEmLvParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rDamageSaveEmLvParam`

No data members.

### Nested types

#### `rDamageSaveEmLvParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cDamageSaveEmLvParam` | 4 | 24 | [`cDamageSaveEmLvParam`](../../data-classes/game-data-tables/cDamageSaveEmLvParam.md) |

### Readers

- `cpHpDamageCtrl::calcFinalAttack` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getDamageSaveEmLvParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rDamageSaveEmLvParam`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1 record of `cDamageSaveEmLvParam` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.damage_save` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyLv` | 0x8 | 1 | 1 | `61` | `61` | `61` (1) |
| `mSaveParamA` | 0xc | 1 | 1 | `210` | `210` | `210` (1) |
| `mSaveParamB` | 0x10 | 1 | 1 | `3` | `3` | `3` (1) |
| `mSaveParamC` | 0x14 | 1 | 1 | `30` | `30` | `30` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/DamageSaveEm.damage_save`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/DamageSaveEm.damage_save` | 24 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\DamageSaveEm` | 32 packed, 24 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/DamageSaveEm.damage_save.json`](/client/02030004-v2/em_common/obj/em/emParams/DamageSaveEm.damage_save.json).
