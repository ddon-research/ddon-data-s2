---
status: reconstructed
---

# rCalcDamageLvAdj

The damage formula's level-difference adjustment: for each level difference `mLvDiff`, six adjustment factors *([inferred](../../glossary.md#inferred) from the names; which six cases the array indexes is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdl` |
| Version | `u32` at 0x0 = 17 (`getDataVersion()`, `cCalcDamageLvAdj::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x3b5b24bb` |
| [Base chain](../../glossary.md#base-chain) | `rCalcDamageLvAdj : rTbl2<cCalcDamageLvAdj> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCalcDamageLvAdj>::load` (0x1a776d0), the default `loadCore` (0x1a777e0), then `rCalcDamageLvAdj::loadData` (0x649610) per record, 26 bytes on disk (the sample: 6 records, 164 bytes):

| Field | Type | Offset in `cCalcDamageLvAdj` |
| --- | --- | --- |
| `mLvDiff` | `s16` | 0x8 |
| `mLvAdj` | `f32[6]`, read in index order | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`. Its [pawn](../../glossary.md#pawn) counterpart, by the [extension](../../glossary.md#extension) `.cdl_pawn`, is [rDmLvPawnAdjParam](rDmLvPawnAdjParam.md) *(inferred from the name)*.

## Sample values

`nativePC/rom/game_common/etc/calcDamageAdjLv.cdl` (164 bytes): 6 records of `cCalcDamageLvAdj` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mLvDiff` | `mLvAdj` † |
| --- | --- |
| -999 | [1, 1, 1, 1, …] (6) |
| -20 | [1, 1, 1, 1, …] (6) |
| -6 | [1, 1, 1, 1, …] (6) |
| 6 | [1, 1, 1, 1, …] (6) |
| 20 | [1, 1, 1, 1, …] (6) |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 6 values compared.

## Data model

An `rCalcDamageLvAdj` (`calcDamageAdjLv.cdl`) holds six bands of level difference between attacker and defender (up to -999, -20, -6, 6, 20, 999), each with six multipliers, one per `nObjCollision::LV_ADJ_TYPE`: damage, stagger, knock-back, condition, knock-down and stamina damage. `sObjCollision::getLvAdjData(attacker, defender)` picks the band.

<!-- data-model:generated begin -->
The classes `rCalcDamageLvAdj` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCalcDamageLvAdj.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCalcDamageLvAdj`](../../data-classes/game-data-tables/cCalcDamageLvAdj.md) | A band of level difference and the six multipliers it applies. | `MtObject` | 2 |
| `rCalcDamageLvAdj::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCalcDamageLvAdj`

No data members.

### Nested types

#### `rCalcDamageLvAdj::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCalcDamageLvAdj` | 2 | 40 | [`cCalcDamageLvAdj`](../../data-classes/game-data-tables/cCalcDamageLvAdj.md) |

### Readers

- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getLvAdjData` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCalcDamageLvAdj`, which the export leaves out
- `uHuman::calcStaminaDamage` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 6 records of `cCalcDamageLvAdj` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 6 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 6 | 6 | 6 | 6 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/*.cdl` | 1 | 6 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLvDiff` | 0x8 | 6 | 6 | `-999` | `999` | `-20` (1), `-6` (1), `-999` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/etc/calcDamageAdjLv.cdl`.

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
| `nativePC/rom/game_common/etc/calcDamageAdjLv.cdl` | 164 | `game_common/etc` |
| `game_common.arc:etc\calcDamageAdjLv` | 48 packed, 164 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/calcDamageAdjLv.cdl.json`](/client/02030004-v2/game_common/etc/calcDamageAdjLv.cdl.json).
