---
status: reconstructed
---

# rLandInfo

The list of lands, each with the areas it holds: the level above areas in the world's hierarchy *(inferred from the members `mLandId` and `mAreaArray` of `mAreaId`s)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lai` |
| Version | 2 (`u32` at 0x4, after the magic `LAI\0`) |
| DTI id | `0x00e36e23` |
| Base chain | `rLandInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLandInfo.h` |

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

`rLandInfo::load` (0x6923b0) reads through an `MtDataReader`:

1. `u32` magic, 0x49414C (`LAI\0`).
2. `u32` version, 2.
3. `mLandInfo` through `nDDOIO::readMtArray`: a count, then per `cLandInfo` its `mLandId` (`u32`) and `mAreaArray`, a count and one `u32` `mAreaId` per `cLandAreaInfo`.

`rLandInfo::save` (0x692270, a harness-verified body) writes the same fields in the same order.

## Sample values

`nativePC/rom/game_common/scr/land_list.lai` (104 bytes): 3 records in the extractor's `LandInfo` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AreaArray` | `LandId` | `LandName` |
| --- | --- | --- |
| [12 entries] | 1 | {En: "Lestania", Jp: "Lestania"} |
| [1 entries] | 2 | {En: "Bloodbane Isle", Jp: "Bloodbane Isle"} |
| [4 entries] | 3 | {En: "Phindym", Jp: "Phindym"} |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/land_list.lai` | 104 | `game_common/scr` |
| `game_common.arc:scr\land_list` | 64 packed, 104 unpacked | `nativePC/rom` |
