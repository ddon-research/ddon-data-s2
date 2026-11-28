---
status: reconstructed
---

# rFurnitureLayout

The furniture slots of the player's room: each slot has an id, the group it belongs to, whether its furniture can be removed, a sort number and the index of its name in a GMD message file *(inferred from the member and file names)*. One file, `MyRoom/param/furniture_layout.fnl`.

## At a glance

| | |
| --- | --- |
| Extension | `.fnl` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cFurnitureLayout::DATA_VERSION`) |
| DTI id | `0x032417b3` |
| Base chain | `rFurnitureLayout : rTbl2<cFurnitureLayout> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cFurnitureLayout>::load` (0x1a91da0), the default `loadCore` (0x1a91eb0), then `rFurnitureLayout::loadData` (0x67b0f0) per record, 14 bytes on disk (the one file: 35 records, 498 bytes), through `nDDOIO::readData`. The read order differs from the member order:

| Order | Field | Type | Offset in `cFurnitureLayout` |
| --- | --- | --- | --- |
| 1 | `mID` | `u32` | 0x8 |
| 2 | `mIsRemovable` | `bool`, one byte | 0x10 |
| 3 | `mGroupId` | `u32` | 0xc |
| 4 | `mGmdIdx` | `u32` | 0x14 |
| 5 | `mSortNo` | `u8` | 0x11 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/param/furniture_layout.fnl` (498 bytes): 35 records of `cFurnitureLayout` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mID` | `mGroupId` | `mIsRemovable` | `mSortNo` | `mGmdIdx` |
| --- | --- | --- | --- | --- |
| 1 | 1 | false | 21 | 0 |
| 2 | 1 | true | 24 | 1 |
| 3 | 1 | true | 22 | 2 |
| 4 | 1 | true | 23 | 3 |
| 5 | 1 | false | 26 | 4 |

ddon-extractor's JSON agrees on all 175 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

`mGroupId` names the id of [rFurnitureGroup](rFurnitureGroup.md) by its name only; no edge in the graph links them.

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/param/furniture_layout.fnl` | 498 | `MyRoom/param` |
| `MyRoom.arc:param\furniture_layout` | 200 packed, 498 unpacked | `.` |
