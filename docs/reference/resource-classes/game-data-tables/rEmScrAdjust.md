---
status: reconstructed
---

# rEmScrAdjust

Enemy terrain-collision ("scr") adjustments: per size class, the collision radius and height, the fall limit and the range of the ground-normal check *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.em_scr_adj` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cEmScrAdjust::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5c7c2df7` |
| [Base chain](../../glossary.md#base-chain) | `rEmScrAdjust : rTbl2<cEmScrAdjust> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmScrAdjust.h`](/recompilation/src/DD_ONLINE/prog/rEmScrAdjust.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmScrAdjust>::load` (0x1a884a0), the default `loadCore` (0x1a885b0), then `rEmScrAdjust::loadData` (0x669510) per record, 16 bytes on disk (the sample: 7 records, 120 bytes):

| Field | Type | Offset in `cEmScrAdjust` |
| --- | --- | --- |
| `mRadius` | `f32` | 0x8 |
| `mHeight` | `f32` | 0xc |
| `mFallLimit` | `f32` | 0x10 |
| `mNormalCheckRange` | `f32` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/em.em_scr_adj` (120 bytes): 7 records of `cEmScrAdjust` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mRadius` | `mHeight` | `mFallLimit` | `mNormalCheckRange` |
| --- | --- | --- | --- |
| 30 | 50 | 50 | -1 |
| 150 | 200 | 130 | 60 |
| 300 | 0 | 150 | 60 |
| 400 | 500 | 200 | 60 |
| 90 | 100 | 50 | -1 |

## Data model

An `rEmScrAdjust` (`em.em_scr_adj`) holds seven rows of a radius, a height, a fall limit and a slope check range *(inferred from the names; the rows are not keyed, and no reader beyond the load)*.

<!-- data-model:generated begin -->
The classes `rEmScrAdjust` holds its data in, from the DWARF layout records: 2 types with 4 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmScrAdjust.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmScrAdjust`](../../data-classes/game-data-tables/cEmScrAdjust.md) | One size class's movement limits. | `MtObject` | 4 |
| `rEmScrAdjust::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmScrAdjust`

No data members.

### Nested types

#### `rEmScrAdjust::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmScrAdjust` | 4 | 24 | [`cEmScrAdjust`](../../data-classes/game-data-tables/cEmScrAdjust.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cEmScrAdjust::MyDTI::newInstance` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `getDataNum` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `load` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `loadCore` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `save` (`derived/rEmScrAdjust.save.cpp`)
- `~rTbl2` (`rEmScrAdjust/rEmScrAdjust.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 7 records of `cEmScrAdjust` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 7 | 7 | 7 | 7 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.em_scr_adj` | 1 | 7 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mRadius` | 0x8 | 7 | 7 | `0` | `400` | `0` (1), `150` (1), `30` (1) |
| `mHeight` | 0xc | 7 | 5 | `0` | `500` | `0` (2), `100` (2), `200` (1) |
| `mFallLimit` | 0x10 | 7 | 5 | `0` | `200` | `50` (3), `0` (1), `130` (1) |
| `mNormalCheckRange` | 0x14 | 7 | 2 | `-1` | `60` | `-1` (4), `60` (3) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/em.em_scr_adj`.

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
| `nativePC/rom/em_common/obj/em/emParams/em.em_scr_adj` | 120 | `em_common/obj/em/emParams` |
