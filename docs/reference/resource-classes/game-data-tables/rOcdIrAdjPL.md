---
status: reconstructed
---

# rOcdIrAdjPL

An "Ocd" rank per item rank, for the player side as the `PL` suffix suggests: each record maps an item rank to a rank factor *(the purpose is [inferred](../../glossary.md#inferred) from the member and class names; what "Ocd" and "Ir" stand for is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.ir_adj_pl` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cOcdIrAdjPL::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x2af779f8` |
| [Base chain](../../glossary.md#base-chain) | `rOcdIrAdjPL : rTbl2<cOcdIrAdjPL> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rOcdIrAdj.h`](/recompilation/src/DD_ONLINE/prog/rOcdIrAdj.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdIrAdjPL>::load` (0x1aa10e0), the default `loadCore` (0x1aa11f0), then `rOcdIrAdjPL::loadData` (0x6b21e0) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 8 bytes on disk (`ocdIrAdjPl.ir_adj_pl`: 28 records, 232 bytes):

| Field | Type | Offset in `cOcdIrAdjPL` |
| --- | --- | --- |
| `mItemLank` | `u32` | 0x8 |
| `mOcdRank` | `f32` | 0xc |

`mItemLank` is DWARF's spelling. The record differs from [rOcdIrAdj](rOcdIrAdj.md)'s only in its key. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/ocdIrAdjPl.ir_adj_pl` (232 bytes): 28 records of `cOcdIrAdjPL` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mItemLank` | `mOcdRank` |
| --- | --- |
| 1 | 1 |
| 2 | 2 |
| 3 | 3 |
| 4 | 4 |
| 5 | 5 |

## Data model

The condition rank by item rank, the player side's counterpart of [rOcdIrAdj](rOcdIrAdj.md): 28 [`cOcdIrAdjPL`](../../data-classes/game-data-tables/cOcdIrAdjPL.md) bands. See [Object conditions](../../../explanation/resources/object-conditions.md).

<!-- data-model:generated begin -->
The classes `rOcdIrAdjPL` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOcdIrAdjPL.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cOcdIrAdjPL`](../../data-classes/game-data-tables/cOcdIrAdjPL.md) | 28 item-rank bands. | `MtObject` | 2 |
| `rOcdIrAdjPL::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rOcdIrAdjPL`

No data members.

### Nested types

#### `rOcdIrAdjPL::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cOcdIrAdjPL` | 2 | 16 | [`cOcdIrAdjPL`](../../data-classes/game-data-tables/cOcdIrAdjPL.md) |

### Readers

- `cpOcdCtrl::calcOcdIrAdj` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `sObjCondition::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- `sObjCondition::getOcdIrAdjPLData` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdIrAdjPL`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 28 records of `cOcdIrAdjPL` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 28 | 28 | 28 | 28 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.ir_adj_pl` | 1 | 28 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemLank` | 0x8 | 28 | 28 | `1` | `236` | `1` (1), `10` (1), `101` (1) |
| `mOcdRank` | 0xc | 28 | 28 | `1` | `28` | `1` (1), `10` (1), `11` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/ocdIrAdjPl.ir_adj_pl`.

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
| `nativePC/rom/em_common/obj/em/emParams/ocdIrAdjPl.ir_adj_pl` | 232 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\ocdIrAdjPl` | 144 packed, 232 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/ocdIrAdjPl.ir_adj_pl.json`](/client/02030004-v2/em_common/obj/em/emParams/ocdIrAdjPl.ir_adj_pl.json).
