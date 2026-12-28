---
status: reconstructed
---

# rErosionInfoRes

The timers of an enemy's [erosion](../../glossary.md#erosion): per record, four regeneration timers and the timers that cancel it. It sits beside the enemy's [rErosionRegion](rErosionRegion.md) file in the same folder *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.reg_info` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cErosionInfoRes::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x67efad39` |
| [Base chain](../../glossary.md#base-chain) | `rErosionInfoRes : rTbl2<cErosionInfoRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rErosionRegion.h`](/recompilation/src/DD_ONLINE/prog/rErosionRegion.h) (shared with the other erosion tables) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 8 loose files; 8 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 8 of 8 files |
| Save | own 0; derived 8 of 8 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionInfoRes>::load` (0x1a8d5a0), the default `loadCore` (0x1a8d6b0), then `rErosionInfoRes::loadData` (0x6718e0) per record, 32 bytes on disk (`em015012.reg_info`: 4 records, 136 bytes; `em015717.reg_info`: 5 records, 168 bytes), eight `readF32`:

1. `mRegenerateTimer[0..3]` (`f32` x 4, 0x8);
2. `mCancelTimer[1..4]` (`f32` x 4; the array of five sits at 0x18).

`mCancelTimer[0]` is never read from the file.

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015012/obj/em/em015012/params/em015012.reg_info` (136 bytes): 4 records of `cErosionInfoRes` (48 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

Every member (2) is a type the dump does not print, and no extractor JSON names them: no value to show.

## Data model

The erosion timers of the enemies the game calls *Infected* and *Severely Infected*: one [`cErosionInfoRes`](../../data-classes/game-data-tables/cErosionInfoRes.md) record with four regrow timers and five cancel timers, in the enemy's own folder beside its [rErosionRegion](rErosionRegion.md). Eight enemies carry one, the large infected kinds such as em015012, the Infected Gorecyclops, and the Scourge (em020601); the [Erosion](../../../explanation/resources/erosion.md) page lists them all. The timers' units are not traced.

<!-- data-model:generated begin -->
The classes `rErosionInfoRes` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rErosionInfoRes.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cErosionInfoRes`](../../data-classes/game-data-tables/cErosionInfoRes.md) | One record per eroded enemy, in the enemy's folder beside its erosion regions. | `MtObject` | 2 |
| `rErosionInfoRes::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rErosionInfoRes`

No data members.

### Nested types

#### `rErosionInfoRes::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cErosionInfoRes` | 2 | 48 | [`cErosionInfoRes`](../../data-classes/game-data-tables/cErosionInfoRes.md) |

### Readers

- `cpErosionEnemy::setErosionInfoRes` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionInfoRes`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 35 records of `cErosionInfoRes` in 8 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 8 | 35 | 4 | 4 | 5 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.reg_info` | 8 | 35 |

#### Field values

No field holds a printed value.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM015012/obj/em/em015012/params/em015012.reg_info`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 8 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015012/obj/em/em015012/params/em015012.reg_info` | 136 | `EM/EM015012/obj/em/em015012/params` |
| `nativePC/rom/EM/EM015717/obj/em/em015717/params/em015717.reg_info` | 168 | `EM/EM015717/obj/em/em015717/params` |
| `EM/EM015012.arc:obj\em\em015012\params\em015012` | 64 packed, 136 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015012/obj/em/em015012/params/em015012.reg_info.json`](/client/02030004-v2/EM/EM015012/obj/em/em015012/params/em015012.reg_info.json).
