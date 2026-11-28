---
status: reconstructed
---

# rFurnitureGroup

The groups of furniture in the player's room: each group has an id, the camera used to show it, the index of its name in a GMD message file, and a sort number *(inferred from the member and file names)*. One file, `MyRoom/param/furniture_group.fng`.

## At a glance

| | |
| --- | --- |
| Extension | `.fng` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cFurnitureGroup::DATA_VERSION`) |
| DTI id | `0x7f65a700` |
| Base chain | `rFurnitureGroup : rTbl2<cFurnitureGroup> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFurnitureItem.h` (shared with [rFurnitureItem](rFurnitureItem.md)) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cFurnitureGroup>::load` (0x1a91a20), the default `loadCore` (0x1a91b30), then `rFurnitureGroup::loadData` (0x67aac0) per record, 13 bytes on disk (the one file: 9 records, 125 bytes), through `nDDOIO::readData` in member order:

| Field | Type | Offset in `cFurnitureGroup` |
| --- | --- | --- |
| `mID` | `u32` | 0x8 |
| `mCameraNo` | `u32` | 0xc |
| `mGmdIdx` | `u32` | 0x10 |
| `mSortNo` | `u8` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/param/furniture_group.fng` (125 bytes): 9 records of `cFurnitureGroup` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mID` | `mCameraNo` | `mGmdIdx` | `mSortNo` |
| --- | --- | --- | --- |
| 1 | 120 | 0 | 10 |
| 2 | 121 | 1 | 20 |
| 3 | 122 | 2 | 30 |
| 4 | 123 | 3 | 40 |
| 7 | 124 | 4 | 50 |

ddon-extractor's JSON agrees on all 36 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/param/furniture_group.fng` | 125 | `MyRoom/param` |
| `MyRoom.arc:param\furniture_group` | 88 packed, 125 unpacked | `.` |
