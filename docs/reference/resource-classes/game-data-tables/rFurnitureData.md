---
status: reconstructed
---

# rFurnitureData

Where the furniture of the player's room stands: each record places one object (`mOmId`) at a position with an angle. One file, `st0211.fnd`, for the room stage `st0211` *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fnd` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cFurnitureData::DATA_VERSION`) |
| DTI id | `0x3093161c` |
| Base chain | `rFurnitureData : rTbl2<cFurnitureData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFurnitureData.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md), read by the class's own `rFurnitureData::load` (0x67a400, recorded) in place of `rTbl2<cFurnitureData>::load`: it opens an `MtDataReader` with a 4,096-byte buffer, reads the `u32` version and returns false unless it equals `getDataVersion()`, reads the `u32` count, calls `allocData`, then `loadData` per record, stopping with false at the first record that fails.

`rFurnitureData::loadData` (0x67a390) returns false for a null record; otherwise it reads 28 bytes (the one file: 114 records, 3,200 bytes):

| Field | Type | Offset in `cFurnitureData` |
| --- | --- | --- |
| `mOmId` | `u32` (`readU32`) | 0x8 |
| `mPos` | `MtVector3` (`readV3`, 12 bytes) | 0x10 |
| `mAngle` | `MtVector3` (`readV3`, 12 bytes) | 0x20 |

The default `rTbl2<cFurnitureData>::loadCore` (0x1a91550) is also in the ELF. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

The room's other tables: [rFurnitureGroup](rFurnitureGroup.md), [rFurnitureItem](rFurnitureItem.md), [rFurnitureLayout](rFurnitureLayout.md) and [rAnimalData](rAnimalData.md) (no edge in the graph links them).

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 3,200 | `MyRoom/scr/st0211/etc` |
| `MyRoom.arc:scr\st0211\etc\st0211` | 840 packed, 3,200 unpacked | `.` |
