---
status: reconstructed
---

# rStageToSpot

A table from [stage](../../glossary.md#stage) numbers to map spots, with a recommended level per entry *([inferred](../../glossary.md#inferred) from the members `mStageNo`, `mSpotId` and `mRecommendLevel` of `cStageToSpot`)*. One table, `game_common/param/stage_to_spot.sts`.

## At a glance

| | |
| --- | --- |
| Extension | `.sts` |
| Version | 0 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x2e244717` |
| [Base chain](../../glossary.md#base-chain) | `rStageToSpot : rTbl2<cStageToSpot> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStageToSpot.h`](/recompilation/src/DD_ONLINE/prog/rStageToSpot.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | derived 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cStageToSpot>::load` (0x1aa8e30, rendered) and `loadCore` (0x1aa8f40), which call `rStageToSpot::loadData` (0x6c4770, rendered) once per record: `mStageNo` (`u32`), `mSpotId`, `mRecommendLevel`. The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/game_common/param/stage_to_spot.sts` (1,727 bytes): 191 records of `cStageToSpot` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mStageNo` | `mSpotId` | `mRecommendLevel` |
| --- | --- | --- |
| 110 | 814 | 63 |
| 110 | 735 | 61 |
| 110 | 683 | 60 |
| 110 | 736 | 62 |
| 111 | 684 | 60 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 573 values compared.

## Data model

Stage-to-spot ties a stage to the spot on the world map where it is shown and gives its recommended level: 191 records, one for each of 158 stages (some stages appear at more than one spot). Spot ids are the same ones [rWarpLocation](rWarpLocation.md) uses and ddon-extractor resolves to spot names.

<!-- data-model:generated begin -->
The classes `rStageToSpot` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStageToSpot.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cStageToSpot`](../../data-classes/stage-and-map/cStageToSpot.md) | One stage's spot on the world map and its recommended level. | `MtObject` | 3 |
| `rStageToSpot::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStageToSpot`

No data members.

### Nested types

#### `rStageToSpot::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cStageToSpot` | 3 | 24 | [`cStageToSpot`](../../data-classes/stage-and-map/cStageToSpot.md) |

### Readers

- `cpOmWarp::getStageName` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmWarp::setup` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `sAreaExt::getRecommendLevel` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sGame::getStageToSpot` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::loadCommonData` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStageToSpot`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 191 records of `cStageToSpot` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 573 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 191 | 191 | 191 | 191 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.sts` | 1 | 191 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStageNo` | 0x8 | 191 | 158 | `110` | `952` | `121` (7), `123` (6), `110` (4) |
| `mSpotId` | 0xc | 191 | 190 | `450` (The White Dragon Temple) | `825` (The Rift's Inner Depths) | `480` (Mergoda Ruins) (2), `450` (The White Dragon Temple) (1), `456` (Hobolic Cave) (1) |
| `mRecommendLevel` | 0x10 | 191 | 63 | `1` | `79` | `60` (13), `70` (12), `72` (9) |

The names come from the game's message files (`spot_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/stage_to_spot.sts`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/stage_to_spot.sts` | 1,727 | `game_common/param` |
| `game_common.arc:param\stage_to_spot` | 936 packed, 1,727 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/stage_to_spot.sts.json`](/client/02030004-v2/game_common/param/stage_to_spot.sts.json).
