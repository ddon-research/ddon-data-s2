# `cWarpLocation`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWarpLocation : cUIResource : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWarpLocation.h` |
| Reached from | [`rWarpLocation`](../../resource-classes/stage-and-map/rWarpLocation.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The warp location's id, 1 to 67. |
| 0xc | `mSortNo` | `u32` |  | Its place in the list, 0 to 210 in steps of 10. |
| 0x10 | `mAreaId` | `u32` |  | Its area, 0 to 17: an `rLandInfo` area (ddon-extractor names 1 Hidell Plains, 3 Mysree Forest). |
| 0x14 | `mSpotId` | `u32` |  | Its spot, 450 to 1026, each once; ddon-extractor names the spots from their GMD (Outside the Audience Chamber, Craft Room). |
| 0x18 | `mStageNo` | `s32` |  | The stage the warp leads to: 100 Lestania (33), 200 The White Dragon Temple (8), 120 Farana Plains. |
| 0x1c | `mPosNo` | `u32` |  | The start position in that stage (`rStartPos`), 0 to 197. |
| 0x20 | `mMapPosX` | `u16` |  | The icon's X on the map screen, in pixels, 60 to 309 *(inferred: the name and range)*. |
| 0x22 | `mMapPosY` | `u16` |  | The icon's Y, 8 to 421 *(inferred: the name and range)*. |
| 0x24 | `mIconType` | `u8` |  | The icon shown, 0 to 3 (3 ×39, 2 ×21) *(inferred: the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cWarpLocation` records: 70 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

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

## Where the code reads it

- `cSeedGameSvConnection::OnPacket_S2C_LEADER_WARP_NTC` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `rWarpLocation::loadData` (`recompilation/src/DD_ONLINE/prog/rWarpLocation.cpp`)
- `sGUIExt::getWarpInfo` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWarpLocation`, which the export leaves out
- `uGUINewspaper::questwarpCallBack` (`recompilation/src/DD_ONLINE/prog/uGUINewspaper.cpp`)
- `uGUIRimWarp::callbackGetWarpPointList` (`recompilation/src/DD_ONLINE/prog/uGUIRimWarp.cpp`)
- `uGUIRimWarp::getPosNo` (`recompilation/src/DD_ONLINE/prog/uGUIRimWarp.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource class: [`rWarpLocation`](../../resource-classes/stage-and-map/rWarpLocation.md)

<!-- data-model:generated end -->

## Sample

A file of [`rWarpLocation`](../../resource-classes/stage-and-map/rWarpLocation.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/03_warp/warpLocationList.wal.json`](/client/02030004-v2/ui/gui_cmn/ui/03_warp/warpLocationList.wal.json).
