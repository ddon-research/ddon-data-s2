---
status: reconstructed
---

# rErosionRegion

The [erosion](../../glossary.md#erosion) regions of an enemy: each record gives a region category and up to three joints, each with the shell index fired when the region breaks and when it regrows, plus the joints and type of a scale change *([inferred](../../glossary.md#inferred) from the member names; "ersion" is the file's own spelling)*.

## At a glance

| | |
| --- | --- |
| Extension | `.reg_ersion` |
| Version | `u32` at 0x0 = 6 (`getDataVersion()`, `cErosionRegionRes::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x084a77d5` |
| [Base chain](../../glossary.md#base-chain) | `rErosionRegion : rTbl2<cErosionRegionRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rErosionRegion.h`](/recompilation/src/DD_ONLINE/prog/rErosionRegion.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 8 loose files; 8 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 8 of 8 files |
| Save | own 0; derived 8 of 8 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole; every load method proven |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionRegionRes>::load` (0x1a8d930), the default `loadCore` (0x1a8da40), then `rErosionRegion::loadData` (0x671be0) per record, 52 bytes on disk (`em015012.reg_ersion`: 3 records, 164 bytes; `em015717.reg_ersion`: 4 records, 216 bytes): thirteen `s32` through `nDDOIO::readData`, in member order but for one gap:

| Field | Offset in `cErosionRegionRes` |
| --- | --- |
| `mRegionCategory` | 0x8 |
| `mJointNo`, `mBreakShlIndex`, `mGenerateShlIndex` | 0x10, 0x14, 0x18 |
| `mJointNo2`, `mBreakShlIndex2`, `mGenerateShlIndex2` | 0x1c, 0x20, 0x24 |
| `mJointNo3`, `mBreakShlIndex3`, `mGenerateShlIndex3` | 0x28, 0x2c, 0x30 |
| `mScaleJointNo`, `mScaleJointNo2`, `mScaleChangeType` | 0x34, 0x38, 0x3c |

`mRegeneratePriority` (0xc) is never read from the file.

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015012/obj/em/em015012/params/em015012.reg_ersion` (164 bytes): 3 records of `cErosionRegionRes` (64 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 |
| --- | --- | --- | --- |
| `mRegionCategory` | 1 | 2 | 3 |
| `mRegeneratePriority` | 0 | 0 | 0 |
| `mJointNo` | 69 | 68 | 70 |
| `mBreakShlIndex` | 0 | 0 | 0 |
| `mGenerateShlIndex` | 0 | 0 | 0 |
| `mJointNo2` | -1 | -1 | 71 |
| `mBreakShlIndex2` | 0 | 0 | 0 |
| `mGenerateShlIndex2` | 0 | 0 | 0 |

The first 8 of 14 members.

## Data model

Where erosion sits on an infected enemy's body: each [`cErosionRegionRes`](../../data-classes/game-data-tables/cErosionRegionRes.md) is one region of up to three joints of the enemy's model, with the shell (attack object) fired when the region breaks and when it regrows, and the joints that grow while it is eroded. The same eight files as [rErosionInfoRes](rErosionInfoRes.md), 27 regions in all; the region categories 1 to 4 are the ones [rErosionSuperInfoRes](rErosionSuperInfoRes.md)'s core points name. See [Erosion](../../../explanation/resources/erosion.md).

<!-- data-model:generated begin -->
The classes `rErosionRegion` holds its data in: 2 types with 14 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rErosionRegion.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cErosionRegionRes`](../../data-classes/game-data-tables/cErosionRegionRes.md) | One record per erosion region (joint set) of an enemy; 8 files, 27 regions. | `MtObject` | 14 |
| `rErosionRegion::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rErosionRegion`

No data members.

### Nested types

#### `rErosionRegion::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cErosionRegionRes` | 14 | 64 | [`cErosionRegionRes`](../../data-classes/game-data-tables/cErosionRegionRes.md) |

### Readers

- `cErosionRegion::setErosionRes` (`recompilation/src/DD_ONLINE/prog/cErosionRegion.cpp`)
- `cpErosionEnemy::setErosionRegionRes` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- `rTbl2<cErosionRegionRes>::allocData` (`recompilation/src/DD_ONLINE/prog/rErosionRegion.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionRegion`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 27 records of `cErosionRegionRes` in 8 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 8 | 27 | 3 | 3 | 4 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.reg_ersion` | 8 | 27 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mRegionCategory` | 0x8 | 27 | 4 | `1` | `4` | `1` (8), `2` (8), `3` (8) |
| `mRegeneratePriority` | 0xc | 27 | 1 | `0` | `0` | `0` (27) |
| `mJointNo` | 0x10 | 27 | 11 | `68` | `156` | `101` (4), `149` (4), `156` (4) |
| `mBreakShlIndex` | 0x14 | 27 | 1 | `0` | `0` | `0` (27) |
| `mGenerateShlIndex` | 0x18 | 27 | 2 | `0` | `11` | `0` (26), `11` (1) |
| `mJointNo2` | 0x1c | 27 | 4 | `-1` | `106` | `-1` (19), `106` (4), `71` (2) |
| `mBreakShlIndex2` | 0x20 | 27 | 1 | `0` | `0` | `0` (27) |
| `mGenerateShlIndex2` | 0x24 | 27 | 1 | `0` | `0` | `0` (27) |
| `mJointNo3` | 0x28 | 27 | 1 | `-1` | `-1` | `-1` (27) |
| `mBreakShlIndex3` | 0x2c | 27 | 1 | `0` | `0` | `0` (27) |
| `mGenerateShlIndex3` | 0x30 | 27 | 1 | `0` | `0` | `0` (27) |
| `mScaleJointNo` | 0x34 | 27 | 9 | `68` | `159` | `68` (8), `156` (4), `159` (4) |
| `mScaleJointNo2` | 0x38 | 27 | 6 | `-1` | `75` | `-1` (16), `69` (4), `71` (3) |
| `mScaleChangeType` | 0x3c | 27 | 2 | `1` | `2` | `2` (15), `1` (12) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM015012/obj/em/em015012/params/em015012.reg_ersion`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 8 entries in [ARCC](../../glossary.md#arcc) tables |

The other erosion tables, by name only (no edge links them): [rErosionInfoRes](rErosionInfoRes.md) in the same folder, [rErosionSmallInfoRes](rErosionSmallInfoRes.md), [rErosionSuperInfoRes](rErosionSuperInfoRes.md), and the game-wide [rErosionRegionScaleChange](rErosionRegionScaleChange.md) and [rErosionShakeConvert](rErosionShakeConvert.md).

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015012/obj/em/em015012/params/em015012.reg_ersion` | 164 | `EM/EM015012/obj/em/em015012/params` |
| `nativePC/rom/EM/EM015717/obj/em/em015717/params/em015717.reg_ersion` | 216 | `EM/EM015717/obj/em/em015717/params` |
| `EM/EM015012.arc:obj\em\em015012\params\em015012` | 56 packed, 164 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015012/obj/em/em015012/params/em015012.reg_ersion.json`](/client/02030004-v2/EM/EM015012/obj/em/em015012/params/em015012.reg_ersion.json).
