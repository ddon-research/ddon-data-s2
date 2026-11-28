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

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/area_stage_list.ars` | 2,356 | `game_common/scr` |
| `game_common.arc:scr\area_stage_list` | 632 packed, 2,356 unpacked | `nativePC/rom` |
