---
status: reconstructed
---

# rDmJobPawnAdjParam

The damage formula's per-job adjustments for [pawns](../../glossary.md#pawn): base physical, magic and blow/shrink factors per job *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dja_pawn` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cDmJobPawnAdjParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x6ea2e537` |
| [Base chain](../../glossary.md#base-chain) | `rDmJobPawnAdjParam : rTbl2<cDmJobPawnAdjParam> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDmJobPawnAdjParam>::load` (0x1a78ca0), the default `loadCore` (0x1a78db0), then `rDmJobPawnAdjParam::loadData` (0x64c900) per record, 16 bytes on disk (the sample: 10 records, 168 bytes):

| Field | Type | Offset in `cDmJobPawnAdjParam` |
| --- | --- | --- |
| `mJobType` | `u32` | 0x8 |
| `mBaseAttackAdj` | `f32` | 0xc |
| `mBaseMagicAttackAdj` | `f32` | 0x10 |
| `mBaseBlowShrinkAdj` | `f32` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The player counterpart is [rDmJobAdjParam](rDmJobAdjParam.md).

## Sample values

`nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobPawnAdj.dja_pawn` (168 bytes): 10 records of `cDmJobPawnAdjParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mJobType` | `mBaseAttackAdj` | `mBaseMagicAttackAdj` | `mBaseBlowShrinkAdj` |
| --- | --- | --- | --- |
| 1 | 3 | 2 | 3.5 |
| 2 | 3 | 2 | 1.75 |
| 3 | 3 | 2 | 3.5 |
| 4 | 2 | 3 | 2.625 |
| 5 | 3 | 3 | 5.25 |

## Data model

An `rDmJobPawnAdjParam` (`dmJobPawnAdj.dja_pawn`) holds, per job, a pawn's multipliers on base physical and magic attack (2 or 3) and its stagger and knock-back bonus (1.75 for the Seeker to 7 for the Warrior). `getDmJobPawnAdjParam(jobID)` finds the row.

<!-- data-model:generated begin -->
The classes `rDmJobPawnAdjParam` holds its data in, from the DWARF layout records: 2 types with 4 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rDmJobPawnAdjParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cDmJobPawnAdjParam`](../../data-classes/game-data-tables/cDmJobPawnAdjParam.md) | One job's adjustments for pawns. | `MtObject` | 4 |
| `rDmJobPawnAdjParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rDmJobPawnAdjParam`

No data members.

### Nested types

#### `rDmJobPawnAdjParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cDmJobPawnAdjParam` | 4 | 24 | [`cDmJobPawnAdjParam`](../../data-classes/game-data-tables/cDmJobPawnAdjParam.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cDmJobPawnAdjParam::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `sObjCollision::createResource` (`shared/sObjCollision.cpp`)
- `sObjCollision::getDmJobPawnAdjParam` (`shared/sObjCollision.cpp`)
- `save` (`derived/rDmJobPawnAdjParam.save.cpp`)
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
| `nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobPawnAdj.dja_pawn` | 168 | `game_common/obj/pl/pl000000/param/etc` |
| `game_common.arc:obj\pl\pl000000\param\etc\dmJobPawnAdj` | 72 packed, 168 unpacked | rom root |
