---
status: reconstructed
---

# rErosionRegionScaleChange

How an [erosion](../../glossary.md#erosion) region's scale changes: each record gives the scale to start from and the number of frames the change takes. One file for every enemy, under `em_common/obj/em/emParams` *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scl_change` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cErosionRegionScaleChange::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x4aa35586` |
| [Base chain](../../glossary.md#base-chain) | `rErosionRegionScaleChange : rTbl2<cErosionRegionScaleChange> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rErosionRegionScaleChange.h`](/recompilation/src/DD_ONLINE/prog/rErosionRegionScaleChange.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionRegionScaleChange>::load` (0x1a8e8a0), the default `loadCore` (0x1a8e9b0), then `rErosionRegionScaleChange::loadData` (0x6724f0) per record, 16 bytes on disk (`emErosionScaleChange.scl_change`: 3 records, 56 bytes):

| Field | Type | Offset in `cErosionRegionScaleChange` |
| --- | --- | --- |
| `mInitScale` | `MtVector3` (`readV3`, 12 bytes) | 0x10 |
| `mChangeFrame` | `f32` (`nDDOIO::readData`) | 0x20 |

[rErosionRegion](rErosionRegion.md) has a `mScaleChangeType`; what it selects here is not traced. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/emErosionScaleChange.scl_change` (56 bytes): 3 records of `cErosionRegionScaleChange` (48 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mChangeFrame` |
| --- |
| 0 |
| 10 |
| 10 |

1 member the dump does not print and the extractor does not name is left out.

## Data model

How an eroded region's size changes: three [`cErosionRegionScaleChange`](../../data-classes/game-data-tables/cErosionRegionScaleChange.md) records, a starting scale and the frames the change takes, in one file all enemies share (`em_common/obj/em/emParams/emErosionScaleChange.scl_change`). See [Erosion](../../../explanation/resources/erosion.md).

<!-- data-model:generated begin -->
The classes `rErosionRegionScaleChange` holds its data in, from the DWARF layout records: 2 types with 2 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rErosionRegionScaleChange.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cErosionRegionScaleChange`](../../data-classes/game-data-tables/cErosionRegionScaleChange.md) | Three scale changes shared by every enemy. | `MtObject` | 2 |
| `rErosionRegionScaleChange::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rErosionRegionScaleChange`

No data members.

### Nested types

#### `rErosionRegionScaleChange::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cErosionRegionScaleChange` | 2 | 48 | [`cErosionRegionScaleChange`](../../data-classes/game-data-tables/cErosionRegionScaleChange.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cErosionRegionScaleChange::MyDTI::newInstance` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `cpErosionEnemy::setErosionScaleChangeRes` (`shared/cpErosionEnemy.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `getDataNum` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `load` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `loadCore` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `save` (`derived/rErosionRegionScaleChange.save.cpp`)
- `~rTbl2` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 3 records of `cErosionRegionScaleChange` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 3 | 3 | 3 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.scl_change` | 1 | 3 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mChangeFrame` | 0x20 | 3 | 2 | `0` | `10` | `10` (2), `0` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/emErosionScaleChange.scl_change`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/emErosionScaleChange.scl_change` | 56 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\emErosionScaleChange` | 32 packed, 56 unpacked | `.` |
