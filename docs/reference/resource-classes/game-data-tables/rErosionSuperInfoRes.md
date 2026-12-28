---
status: reconstructed
---

# rErosionSuperInfoRes

The core points of a large eroded enemy: each record gives a core-point type, the damage rate it adjusts, when it appears, and the [erosion](../../glossary.md#erosion) region category it belongs to *([inferred](../../glossary.md#inferred) from the member names; `mApearTime` is [DWARF](../../glossary.md#dwarf)'s spelling)*.

## At a glance

| | |
| --- | --- |
| Extension | `.eroSuper_info` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cErosionSuperInfoRes::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x717dd443` |
| [Base chain](../../glossary.md#base-chain) | `rErosionSuperInfoRes : rTbl2<cErosionSuperInfoRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rErosionRegion.h`](/recompilation/src/DD_ONLINE/prog/rErosionRegion.h) (shared with the other erosion tables) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3 of 3 files |
| Save | own 0; derived 3 of 3 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionSuperInfoRes>::load` (0x1a8df70), the default `loadCore` (0x1a8e080), then `rErosionSuperInfoRes::loadData` (0x6720e0) per record, 16 bytes on disk (every file: 4 records, 72 bytes), through `nDDOIO::readData` in member order:

| Field | Type | Offset in `cErosionSuperInfoRes` |
| --- | --- | --- |
| `mCorepointType` | `s32` | 0x8 |
| `mAdjustDamageRate` | `f32` | 0xc |
| `mApearTime` | `f32` | 0x10 |
| `mRegionCategory` | `s32` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015017/obj/em/em015017/params/em015017.eroSuper_info` (72 bytes): 4 records of `cErosionSuperInfoRes` (24 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mCorepointType` | `mAdjustDamageRate` | `mApearTime` | `mRegionCategory` |
| --- | --- | --- | --- |
| 6 | 0.05 | 30 | 1 |
| 7 | 0.05 | 50 | 2 |
| 8 | 0.05 | 70 | 3 |
| 9 | 0.05 | 90 | 4 |

## Data model

The core points of the three *Severely Infected* large enemies (em015017 Gorecyclops, em015310 Griffin, em015717 Behemoth): four [`cErosionSuperInfoRes`](../../data-classes/game-data-tables/cErosionSuperInfoRes.md) records each, one per region category 1 to 4, with the core-point type, the damage rate it adjusts (0.05) and when it appears (30, 50, 70, 90). See [Erosion](../../../explanation/resources/erosion.md).

<!-- data-model:generated begin -->
The classes `rErosionSuperInfoRes` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rErosionSuperInfoRes.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cErosionSuperInfoRes`](../../data-classes/game-data-tables/cErosionSuperInfoRes.md) | Four core points per large eroded enemy, 3 files. | `MtObject` | 4 |
| `rErosionSuperInfoRes::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rErosionSuperInfoRes`

No data members.

### Nested types

#### `rErosionSuperInfoRes::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cErosionSuperInfoRes` | 4 | 24 | [`cErosionSuperInfoRes`](../../data-classes/game-data-tables/cErosionSuperInfoRes.md) |

### Readers

- `cpErosionSuperEnemy::setErosionSuperInfoRes` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionSuperInfoRes`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 12 records of `cErosionSuperInfoRes` in 3 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 12 | 4 | 4 | 4 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.eroSuper_info` | 3 | 12 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCorepointType` | 0x8 | 12 | 4 | `6` | `9` | `6` (3), `7` (3), `8` (3) |
| `mAdjustDamageRate` | 0xc | 12 | 1 | `0.05` | `0.05` | `0.05` (12) |
| `mApearTime` | 0x10 | 12 | 4 | `30` | `90` | `30` (3), `50` (3), `70` (3) |
| `mRegionCategory` | 0x14 | 12 | 4 | `1` | `4` | `1` (3), `2` (3), `3` (3) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM015017/obj/em/em015017/params/em015017.eroSuper_info`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in [ARCC](../../glossary.md#arcc) tables |

`mRegionCategory` names the same field as in [rErosionRegion](rErosionRegion.md); no edge in the graph links the two.

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015017/obj/em/em015017/params/em015017.eroSuper_info` | 72 | `EM/EM015017/obj/em/em015017/params` |
| `nativePC/rom/EM/EM015717/obj/em/em015717/params/em015317.eroSuper_info` | 72 | `EM/EM015717/obj/em/em015717/params` |
| `EM/EM015017.arc:obj\em\em015017\params\em015017` | 56 packed, 72 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015017/obj/em/em015017/params/em015017.eroSuper_info.json`](/client/02030004-v2/EM/EM015017/obj/em/em015017/params/em015017.eroSuper_info.json).
