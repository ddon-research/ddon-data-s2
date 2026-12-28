---
status: reconstructed
---

# rDmLvPawnAdjParam

The damage formula's level adjustment for [pawns](../../glossary.md#pawn): per level key, a base rate and a weapon rate *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdl_pawn` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cDmLvPawnAdjParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x0e17edeb` |
| [Base chain](../../glossary.md#base-chain) | `rDmLvPawnAdjParam : rTbl2<cDmLvPawnAdjParam> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDmLvPawnAdjParam>::load` (0x1a79070), the default `loadCore` (0x1a79180), then `rDmLvPawnAdjParam::loadData` (0x64cd70) per record, 12 bytes on disk (the sample: 80 records, 968 bytes):

| Field | Type | Offset in `cDmLvPawnAdjParam` |
| --- | --- | --- |
| `mKeyLv` | `u32` | 0x8 |
| `mLvAdjRateBase` | `f32` | 0xc |
| `mLvAdjRateWep` | `f32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. Its record differs from [rCalcDamageLvAdj](rCalcDamageLvAdj.md)'s, whose [extension](../../glossary.md#extension) it extends.

## Sample values

`nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmLvPawnAdj.cdl_pawn` (968 bytes): 80 records of `cDmLvPawnAdjParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mKeyLv` | `mLvAdjRateBase` | `mLvAdjRateWep` |
| --- | --- | --- |
| 1 | 10 | 10 |
| 2 | 9 | 9 |
| 3 | 8 | 8 |
| 4 | 7 | 7 |
| 5 | 6 | 6 |

## Data model

An `rDmLvPawnAdjParam` (`dmLvPawnAdj.cdl_pawn`) holds, for each pawn level 1 to 80, two multipliers, on base and on weapon stats. `getDmLvPawnAdjParam(lv)` finds the row.

<!-- data-model:generated begin -->
The classes `rDmLvPawnAdjParam` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rDmLvPawnAdjParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cDmLvPawnAdjParam`](../../data-classes/game-data-tables/cDmLvPawnAdjParam.md) | A pawn's level multipliers at one level. | `MtObject` | 3 |
| `rDmLvPawnAdjParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rDmLvPawnAdjParam`

No data members.

### Nested types

#### `rDmLvPawnAdjParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cDmLvPawnAdjParam` | 3 | 24 | [`cDmLvPawnAdjParam`](../../data-classes/game-data-tables/cDmLvPawnAdjParam.md) |

### Readers

- `cStaminaCtrl::decreaseStamina` (`recompilation/src/DD_ONLINE/prog/cStaminaCtrl.cpp`)
- `cpHpDamageCtrl::makePawnDamageAdj` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::makePawnGuardAdj` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::makePawnHealAdj` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::makePawnShrinkBlowAdj` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getDmLvPawnAdjParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rDmLvPawnAdjParam`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 80 records of `cDmLvPawnAdjParam` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 80 | 80 | 80 | 80 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/pl/pl#/param/etc/*.cdl_pawn` | 1 | 80 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyLv` | 0x8 | 80 | 80 | `1` | `80` | `1` (1), `10` (1), `11` (1) |
| `mLvAdjRateBase` | 0xc | 80 | 9 | `2` | `10` | `2` (45), `4` (15), `3` (10) |
| `mLvAdjRateWep` | 0x10 | 80 | 9 | `2` | `10` | `4` (39), `3` (13), `5` (13) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmLvPawnAdj.cdl_pawn`.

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
| `nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmLvPawnAdj.cdl_pawn` | 968 | `game_common/obj/pl/pl000000/param/etc` |
| `game_common.arc:obj\pl\pl000000\param\etc\dmLvPawnAdj` | 232 packed, 968 unpacked | rom root |

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/pl/pl000000/param/etc/dmLvPawnAdj.cdl_pawn.json`](/client/02030004-v2/game_common/obj/pl/pl000000/param/etc/dmLvPawnAdj.cdl_pawn.json).
