---
status: reconstructed
---

# rWarpLocation

The warp destinations a player can choose: per destination an id, a sort order, the area, spot, stage and position number it leads to, where it sits on the map and its icon *(inferred from the members of `cWarpLocation`)*. Two tables: the field list and the lobby list.

## At a glance

| | |
| --- | --- |
| Extension | `.wal` |
| Version | 352 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| DTI id | `0x334f284d` |
| Base chain | `rWarpLocation : rTbl2<cWarpLocation> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWarpLocation.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 2 loose files; 2 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 2 of 2 files |
| Save | 2 of 2 round-trip through a derived save |
| Status | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cWarpLocation>::load` (0x1ab7850, rendered) and `loadCore` (0x1ab7960), which call `rWarpLocation::loadData` (0x7104e0, rendered) once per record: `mId`, `mSortNo`, `mAreaId`, `mSpotId`, `mStageNo`, `mPosNo`, `mMapPosX`, `mMapPosY`, `mIconType`, each by `nDDOIO::readData`. The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/ui/gui_cmn/ui/03_warp/warpLocationList.wal` (1,777 bytes): 61 records of `cWarpLocation` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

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

The first 8 of 9 members. ddon-extractor's JSON agrees on all 549 values compared.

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
