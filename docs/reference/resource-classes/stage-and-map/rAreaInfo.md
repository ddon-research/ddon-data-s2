---
status: reconstructed
---

# rAreaInfo

The list of the world's areas, each with an id and a position on the world map *(inferred from the member names `mAreaId`, `mPosX`, `mPosY`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ari` |
| Version | 2 (`u32` at 0x4, after the magic `ARI\0`) |
| DTI id | `0x6ff78212` |
| Base chain | `rAreaInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | 1 of 1 round-trip through its own save |
| Status | whole |

## Inner workings

`rAreaInfo::load` (0x643e00) reads through an `MtDataReader`:

1. `u32` magic, 0x495241 (`ARI\0`); any other value fails the load.
2. `u32` version, 2.
3. `mAreaInfo`, an `MtTypedArray<rAreaInfo::cAreaInfo>`, through `nDDOIO::readMtArray`: a `u32` count, then per entry `mAreaId` (`u32`), `mPosX` and `mPosY` (`s32`).

`rAreaInfo::save` (0x643cf0, an approximate body) writes the same fields in the same order.

## Sample values

`nativePC/rom/game_common/scr/area_list.ari` (216 bytes): 17 records in the extractor's `AreaInfoList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AreaId` | `AreaName` | `PosX` | `PosY` |
| --- | --- | --- | --- |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | -55 | -15 |
| 2 | {En: "Breya Coast", Jp: "Breya Coast"} | -85 | 10 |
| 3 | {En: "Mysree Forest", Jp: "Mysree Forest"} | -30 | 72 |
| 4 | {En: "Volden Mines", Jp: "Volden Mines"} | 80 | 80 |
| 5 | {En: "Dowe Valley", Jp: "Dowe Valley"} | 51 | 25 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/area_list.ari` | 216 | `game_common/scr` |
| `game_common.arc:scr\area_list` | 136 packed, 216 unpacked | `nativePC/rom` |
