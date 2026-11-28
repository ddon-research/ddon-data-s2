---
status: reconstructed
---

# rAreaInfoJointArea

A table that pairs a joint-area id with an area id: which area each joint area belongs to *(inferred from the member names `mMAJAId` and `mAreaId`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.arj` |
| Version | 2 (`u32` at 0x4, after the magic `ARJ\0`) |
| DTI id | `0x61f41287` |
| Base chain | `rAreaInfoJointArea : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaInfoJointArea.h` |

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

`rAreaInfoJointArea::load` (0x644770) reads through an `MtDataReader`:

1. `u32` magic, 0x4A5241 (`ARJ\0`).
2. `u32` version, 2.
3. `mAreaInfoJointArea`, an `MtTypedArray<cAreaInfoJointArea>`, through `nDDOIO::readMtArray`: a `u32` count, then two `u32` per entry.

`rAreaInfoJointArea::save` (0x644670, an approximate body) writes each entry's `mAreaId` (offset 0xc) before its `mMAJAId` (offset 0x8), so that is the order of the two fields in a file.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/area_ja_list.arj` | 204 | `game_common/scr` |
| `game_common.arc:scr\area_ja_list` | 88 packed, 204 unpacked | `nativePC/rom` |
