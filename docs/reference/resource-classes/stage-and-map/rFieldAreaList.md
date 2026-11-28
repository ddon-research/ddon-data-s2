---
status: reconstructed
---

# rFieldAreaList

The list of field areas: each with its id, a message index, the land and area it belongs to, and the stages it contains *(inferred from the member names `mFieldAreaId`, `mGmdIdx`, `mLandId`, `mAreaId`, `mStageNoList`, `mBelongStageNoList`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fal` |
| Version | 2 (`u32` at 0x4, after the magic `FAl\0`) |
| DTI id | `0x4114ac4c` |
| Base chain | `rFieldAreaList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFieldAreaList.h` |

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

`rFieldAreaList::load` (0x676a30, a harness-verified body) reads through an `MtDataReader`:

1. `u32` magic, 0x6c4146 (`FAl\0`).
2. `u32` version, 2.
3. A `u32` count, then per `cFieldAreaInfo`: `mFieldAreaId` and `mGmdIdx` (`u32`), `mLandId` and `mAreaId` (`u16`), then `mStageNoList` and `mBelongStageNoList` through `nDDOIO::readMtArray` (a count, then one `s32` `mStageNo` per entry).

`rFieldAreaList::save` (0x676c70, a harness-verified body) writes the same fields in the same order. `mVersionId` (offset 0x50) is neither read nor written.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/FieldArea/field_area_list.fal` | 204 | `game_common/etc/FieldArea` |
| `game_common.arc:etc\FieldArea\field_area_list` | 112 packed, 204 unpacked | `nativePC/rom` |
