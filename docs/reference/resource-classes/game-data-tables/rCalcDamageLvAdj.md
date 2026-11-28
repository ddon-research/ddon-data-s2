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
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 [round trip](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCalcDamageLvAdj>::load` (0x1a776d0), the default `loadCore` (0x1a777e0), then `rCalcDamageLvAdj::loadData` (0x649610) per record, 26 bytes on disk (the sample: 6 records, 164 bytes):

| Field | Type | Offset in `cCalcDamageLvAdj` |
| --- | --- | --- |
| `mLvDiff` | `s16` | 0x8 |
| `mLvAdj` | `f32[6]`, read in index order | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`. Its [pawn](../../glossary.md#pawn) counterpart, by the [extension](../../glossary.md#extension) `.cdl_pawn`, is [rDmLvPawnAdjParam](rDmLvPawnAdjParam.md) *(inferred from the name)*.

## Sample values

`nativePC/rom/game_common/etc/calcDamageAdjLv.cdl` (164 bytes): 6 records of `cCalcDamageLvAdj` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rCalcDamageLvAdj` holds its data in, from the DWARF layout records: 2 types with 2 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cCalcDamageLvAdj::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `sObjCollision::createResource` (`shared/sObjCollision.cpp`)
- `sObjCollision::getLvAdjData` (`shared/sObjCollision.cpp`)
- `save` (`derived/rCalcDamageLvAdj.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
