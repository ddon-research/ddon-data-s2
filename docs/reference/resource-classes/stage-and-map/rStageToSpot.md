---
status: reconstructed
---

# rStageToSpot

A table from stage numbers to map spots, with a recommended level per entry *(inferred from the members `mStageNo`, `mSpotId` and `mRecommendLevel` of `cStageToSpot`)*. One table, `game_common/param/stage_to_spot.sts`.

## At a glance

| | |
| --- | --- |
| Extension | `.sts` |
| Version | 0 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| DTI id | `0x2e244717` |
| Base chain | `rStageToSpot : rTbl2<cStageToSpot> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageToSpot.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent |
| Load | 1 of 1 file |
| Save | 1 of 1 round-trips through a derived save |
| Status | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cStageToSpot>::load` (0x1aa8e30, rendered) and `loadCore` (0x1aa8f40), which call `rStageToSpot::loadData` (0x6c4770, rendered) once per record: `mStageNo` (`u32`), `mSpotId`, `mRecommendLevel`. The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/game_common/param/stage_to_spot.sts` (1,727 bytes): 191 records of `cStageToSpot` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mStageNo` | `mSpotId` | `mRecommendLevel` |
| --- | --- | --- |
| 110 | 814 | 63 |
| 110 | 735 | 61 |
| 110 | 683 | 60 |
| 110 | 736 | 62 |
| 111 | 684 | 60 |

ddon-extractor's JSON agrees on all 573 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/stage_to_spot.sts` | 1,727 | `game_common/param` |
| `game_common.arc:param\stage_to_spot` | 936 packed, 1,727 unpacked | `nativePC/rom` |
