---
status: reconstructed
---

# rAreaInfoStage

A table that assigns each stage number to an area id: which area a stage lies in *(inferred from the member names `mStageNo` and `mAreaId`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ars` |
| Version | 2 (`u32` at 0x4, after the magic `ARS\0`) |
| DTI id | `0x71827b54` |
| Base chain | `rAreaInfoStage : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaInfoStage.h` |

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

`rAreaInfoStage::load` (0x645010) reads through an `MtDataReader`:

1. `u32` magic, 0x535241 (`ARS\0`).
2. `u32` version, 2.
3. `mAreaInfoStage`, an `MtTypedArray<cAreaInfoStage>`, through `nDDOIO::readMtArray`: a `u32` count, then per entry `mStageNo` and `mAreaId` (`u32` each).

`rAreaInfoStage::save` (0x644f10, an approximate body) writes the same fields in the same order.

## Sample values

`nativePC/rom/game_common/scr/area_stage_list.ars` (2,356 bytes): 293 records in the extractor's `AreaInfoStageList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AreaId` | `AreaName` | `StageName` | `StageNo` |
| --- | --- | --- | --- |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | {En: "Lestania", Jp: "Lestania"} | 100 |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | {En: "Battlefield outside Gritten Fort", Jp: "Battlefield outside Gritten Fort"} | 101 |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | "" | 102 |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | {En: "Audience Chamber", Jp: "Audience Chamber"} | 201 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/area_stage_list.ars` | 2,356 | `game_common/scr` |
| `game_common.arc:scr\area_stage_list` | 632 packed, 2,356 unpacked | `nativePC/rom` |
