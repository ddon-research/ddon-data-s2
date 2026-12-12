---
status: reconstructed
---

# rBlowSaveEmLvParam

A rate per enemy level key that scales how much blow damage an enemy keeps (`BlowDamageSave.blow_save`), one of the damage formula's tables in `rCalcDamage.h` *([inferred](../../glossary.md#inferred) from the names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.blow_save` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cBlowSaveEmLvParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5e9971c1` |
| [Base chain](../../glossary.md#base-chain) | `rBlowSaveEmLvParam : rTbl2<cBlowSaveEmLvParam> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cBlowSaveEmLvParam>::load` (0x1a79800), the default `loadCore` (0x1a79910), then `rBlowSaveEmLvParam::loadData` (0x64d630) per record, 8 bytes on disk:

| Field | Type | Offset in `cBlowSaveEmLvParam` |
| --- | --- | --- |
| `mKeyLv` | `u32` | 0x8 |
| `mSaveRate` | `f32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/BlowDamageSave.blow_save` (16 bytes): 1 record of `cBlowSaveEmLvParam` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mKeyLv` | 61 |
| `mSaveRate` | 1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 2 values compared.

## Data model

An `rBlowSaveEmLvParam` (`BlowDamageSave.blow_save`) holds the level-based knock-back resistance of high-level enemies: one row, key level 61 and rate 1. `cBlowShrinkDmInfo::calcSaveShrinkBlowAttack` uses it for enemies only: job factor × `BLOW_SAVE_BASE_ADJ` × rate × (level − 61 + 1).

<!-- data-model:generated begin -->
The classes `rBlowSaveEmLvParam` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rBlowSaveEmLvParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cBlowSaveEmLvParam`](../../data-classes/game-data-tables/cBlowSaveEmLvParam.md) | From which enemy level knock-back resistance grows, and by how much per level. | `MtObject` | 2 |
| `rBlowSaveEmLvParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rBlowSaveEmLvParam`

No data members.

### Nested types

#### `rBlowSaveEmLvParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cBlowSaveEmLvParam` | 2 | 16 | [`cBlowSaveEmLvParam`](../../data-classes/game-data-tables/cBlowSaveEmLvParam.md) |

### Readers

- `cBlowShrinkDmInfo::calcSaveShrinkBlowAttack` (`recompilation/src/DD_ONLINE/prog/cBlowShrinkDmInfo.cpp`)
- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getBlowSaveEmLvParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rBlowSaveEmLvParam`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1 record of `cBlowSaveEmLvParam` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 2 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.blow_save` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyLv` | 0x8 | 1 | 1 | `61` | `61` | `61` (1) |
| `mSaveRate` | 0xc | 1 | 1 | `1` | `1` | `1` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/BlowDamageSave.blow_save`.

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
| `nativePC/rom/em_common/obj/em/emParams/BlowDamageSave.blow_save` | 16 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\BlowDamageSave` | 24 packed, 16 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/BlowDamageSave.blow_save.json`](/client/02030004-v2/em_common/obj/em/emParams/BlowDamageSave.blow_save.json).
