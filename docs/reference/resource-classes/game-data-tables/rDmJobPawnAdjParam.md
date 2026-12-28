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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDmJobPawnAdjParam>::load` (0x1a78ca0), the default `loadCore` (0x1a78db0), then `rDmJobPawnAdjParam::loadData` (0x64c900) per record, 16 bytes on disk (the sample: 10 records, 168 bytes):

| Field | Type | Offset in `cDmJobPawnAdjParam` |
| --- | --- | --- |
| `mJobType` | `u32` | 0x8 |
| `mBaseAttackAdj` | `f32` | 0xc |
| `mBaseMagicAttackAdj` | `f32` | 0x10 |
| `mBaseBlowShrinkAdj` | `f32` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The player counterpart is [rDmJobAdjParam](rDmJobAdjParam.md).

## Sample values

`nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobPawnAdj.dja_pawn` (168 bytes): 10 records of `cDmJobPawnAdjParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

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
The classes `rDmJobPawnAdjParam` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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

- `cpHpDamageCtrl::makePawnDamageAdj` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::makePawnGuardAdj` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getDmJobPawnAdjParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rDmJobPawnAdjParam`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 10 records of `cDmJobPawnAdjParam` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 10 | 10 | 10 | 10 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/pl/pl#/param/etc/*.dja_pawn` | 1 | 10 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJobType` | 0x8 | 10 | 10 | `1` | `10` | `1` (1), `10` (1), `2` (1) |
| `mBaseAttackAdj` | 0xc | 10 | 2 | `2` | `3` | `3` (7), `2` (3) |
| `mBaseMagicAttackAdj` | 0x10 | 10 | 2 | `2` | `3` | `2` (5), `3` (5) |
| `mBaseBlowShrinkAdj` | 0x14 | 10 | 5 | `1.75` | `7` | `3.5` (4), `2.625` (2), `5.25` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobPawnAdj.dja_pawn`.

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

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md) and [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/pl/pl000000/param/etc/dmJobPawnAdj.dja_pawn.json`](/client/02030004-v2/game_common/obj/pl/pl000000/param/etc/dmJobPawnAdj.dja_pawn.json).
