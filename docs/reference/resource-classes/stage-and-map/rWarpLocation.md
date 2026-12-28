---
status: reconstructed
---

# rWarpLocation

The warp destinations a player can choose: per destination an id, a sort order, the area, spot, [stage](../../glossary.md#stage) and position number it leads to, where it sits on the map and its icon *([inferred](../../glossary.md#inferred) from the members of `cWarpLocation`)*. Two tables: the field list and the [lobby](../../glossary.md#lobby) list.

## At a glance

| | |
| --- | --- |
| Extension | `.wal` |
| Version | 352 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x334f284d` |
| [Base chain](../../glossary.md#base-chain) | `rWarpLocation : rTbl2<cWarpLocation> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWarpLocation.h`](/recompilation/src/DD_ONLINE/prog/rWarpLocation.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose files; 2 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 2 of 2 files |
| Save | derived 2 of 2 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cWarpLocation>::load` (0x1ab7850, rendered) and `loadCore` (0x1ab7960), which call `rWarpLocation::loadData` (0x7104e0, rendered) once per record: `mId`, `mSortNo`, `mAreaId`, `mSpotId`, `mStageNo`, `mPosNo`, `mMapPosX`, `mMapPosY`, `mIconType`, each by `nDDOIO::readData`. The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/ui/gui_cmn/ui/03_warp/warpLocationList.wal` (1,777 bytes): 61 records of `cWarpLocation` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mId` | 1 | 2 | 3 | 4 | 5 |
| `mSortNo` | 10 | 20 | 30 | 40 | 50 |
| `mAreaId` | 1 | 1 | 2 | 3 | 3 |
| `mSpotId` | 450 | 451 | 452 | 482 | 453 |
| `mStageNo` | 200 | 100 | 100 | 412 | 100 |
| `mPosNo` | 7 | 52 | 53 | 3 | 54 |
| `mMapPosX` | 134 | 161 | 108 | 141 | 158 |
| `mMapPosY` | 226 | 258 | 250 | 293 | 311 |

The first 8 of 9 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 549 values compared.

## Data model

Warp locations are the destinations of the warp menu: 70 records, each with its spot (which ddon-extractor names from the [GMD](../../glossary.md#gmd), such as Outside the Audience Chamber), the stage and start position it puts the player at, its area and the icon and position on the map screen. Most of them, 33, lead into [Lestania](../../glossary.md#lestania) (stage 100).

<!-- data-model:generated begin -->
The classes `rWarpLocation` holds its data in: 3 types with 9 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWarpLocation.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cWarpLocation`](../../data-classes/stage-and-map/cWarpLocation.md) | One warp destination on the map: its spot, stage, start position and icon. | `cUIResource` | 9 |
| `rWarpLocation::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rWarpLocation`

No data members.

### Nested types

#### `rWarpLocation::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cUIResource` | 0 | 8 | [`cUIResource`](../../data-classes/shared/cUIResource.md) |
| `cWarpLocation` | 9 | 40 | [`cWarpLocation`](../../data-classes/stage-and-map/cWarpLocation.md) |

### Readers

- `cSeedGameSvConnection::OnPacket_S2C_LEADER_WARP_NTC` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `sGUIExt::getWarpInfo` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::loadResidentResource` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWarpLocation`, which the export leaves out
- `uGUINewspaper::questwarpCallBack` (`recompilation/src/DD_ONLINE/prog/uGUINewspaper.cpp`)
- `uGUIRimWarp::callbackGetWarpPointList` (`recompilation/src/DD_ONLINE/prog/uGUIRimWarp.cpp`)
- `uGUIRimWarp::getPosNo` (`recompilation/src/DD_ONLINE/prog/uGUIRimWarp.cpp`)
- `uGUIRimWarp::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUIRimWarp.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 70 records of `cWarpLocation` in 2 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 630 values compared in 2 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 70 | 9 | 61 | 61 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/#_warp/*.wal` | 1 | 61 |
| `nativePC/rom/ui/uGUIRimWarp/ui/#_warp/*.wal` | 1 | 9 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mId` | 0x8 | 70 | 61 | `1` | `67` | `1` (2), `2` (2), `3` (2) |
| `mSortNo` | 0xc | 70 | 62 | `0` | `210` | `0` (9), `10` (1), `100` (1) |
| `mAreaId` | 0x10 | 70 | 18 | `0` | `17` | `0` (9), `1` (7), `15` (6) |
| `mSpotId` | 0x14 | 70 | 70 | `450` | `1026` | `1025` (1), `1026` (1), `450` (1) |
| `mStageNo` | 0x18 | 70 | 22 | `100` | `905` | `100` (33), `200` (8), `120` (4) |
| `mPosNo` | 0x1c | 70 | 54 | `0` | `197` | `1` (7), `4` (4), `0` (3) |
| `mMapPosX` | 0x20 | 70 | 58 | `60` | `309` | `134` (3), `269` (3), `150` (2) |
| `mMapPosY` | 0x22 | 70 | 61 | `8` | `421` | `226` (3), `125` (2), `207` (2) |
| `mIconType` | 0x24 | 70 | 4 | `0` | `3` | `3` (39), `2` (21), `0` (9) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/gui_cmn/ui/03_warp/warpLocationList.wal`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `ui/gui_cmn.arc` and `ui/uGUIRimWarp.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/03_warp/warpLocationList.wal` | 1,777 | `ui/gui_cmn/ui/03_warp` |
| `nativePC/rom/ui/uGUIRimWarp/ui/03_warp/lobbyWarpLocationList.wal` | 269 | `ui/uGUIRimWarp/ui/03_warp` |
| `ui/gui_cmn.arc:ui\03_warp\warpLocationList` | 912 packed, 1,777 unpacked | `nativePC/rom/ui` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/03_warp/warpLocationList.wal.json`](/client/02030004-v2/ui/gui_cmn/ui/03_warp/warpLocationList.wal.json).
