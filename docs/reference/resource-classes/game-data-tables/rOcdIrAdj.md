---
status: reconstructed
---

# rOcdIrAdj

An "Ocd" rank per level: each record maps a level to a rank factor *(the purpose is [inferred](../../glossary.md#inferred) from the member names; what "Ocd" and "Ir" stand for is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.ir_adj` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cOcdIrAdj::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x575e584a` |
| [Base chain](../../glossary.md#base-chain) | `rOcdIrAdj : rTbl2<cOcdIrAdj> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdIrAdj>::load` (0x1aa0c90), the default `loadCore` (0x1aa0da0), then `rOcdIrAdj::loadData` (0x6b1e60) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 8 bytes on disk (`ocdIrAdj.ir_adj`: 20 records, 168 bytes):

| Field | Type | Offset in `cOcdIrAdj` |
| --- | --- | --- |
| `mLv` | `u32` | 0x8 |
| `mOcdRank` | `f32` | 0xc |

The header also declares [rOcdIrAdjPL](rOcdIrAdjPL.md), the same table keyed by item rank. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/ocdIrAdj.ir_adj` (168 bytes): 20 records of `cOcdIrAdj` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mLv` | `mOcdRank` |
| --- | --- |
| 1 | 1 |
| 6 | 2 |
| 11 | 3 |
| 16 | 4 |
| 21 | 5 |

## Data model

The condition rank by level: 20 [`cOcdIrAdj`](../../data-classes/game-data-tables/cOcdIrAdj.md) bands, level 1, 6, 11 up to 96, ranks 1 to 20. What "Ir" abbreviates is not in DWARF. See [Object conditions](../../../explanation/resources/object-conditions.md).

<!-- data-model:generated begin -->
The classes `rOcdIrAdj` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOcdIrAdj.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cOcdIrAdj`](../../data-classes/game-data-tables/cOcdIrAdj.md) | 20 level bands. | `MtObject` | 2 |
| `rOcdIrAdj::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rOcdIrAdj`

No data members.

### Nested types

#### `rOcdIrAdj::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cOcdIrAdj` | 2 | 16 | [`cOcdIrAdj`](../../data-classes/game-data-tables/cOcdIrAdj.md) |

### Readers

- `cpOcdCtrl::calcOcdIrAdj` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `sObjCondition::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- `sObjCondition::getOcdIrAdjData` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdIrAdj`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 20 records of `cOcdIrAdj` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 20 | 20 | 20 | 20 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.ir_adj` | 1 | 20 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLv` | 0x8 | 20 | 20 | `1` | `96` | `1` (1), `11` (1), `16` (1) |
| `mOcdRank` | 0xc | 20 | 20 | `1` | `20` | `1` (1), `10` (1), `11` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/ocdIrAdj.ir_adj`.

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
| `nativePC/rom/em_common/obj/em/emParams/ocdIrAdj.ir_adj` | 168 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\ocdIrAdj` | 104 packed, 168 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/ocdIrAdj.ir_adj.json`](/client/02030004-v2/em_common/obj/em/emParams/ocdIrAdj.ir_adj.json).
