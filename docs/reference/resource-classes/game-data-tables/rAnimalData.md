---
status: reconstructed
---

# rAnimalData

The positions and orientations at which animals are placed in the player's room (`MyRoom`, stage `st0211`) *(inferred from the members and the one file's folder)*.

## At a glance

| | |
| --- | --- |
| Extension | `.aml` |
| Version | `u32` at 0x0 = 0 (`getDataVersion()`, `cAnimalData::DATA_VERSION`) |
| DTI id | `0x41c5c0ce` |
| Base chain | `rAnimalData : rTbl2<cAnimalData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAnimalData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole; every load method proven |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cAnimalData>::load` (0x1a73950), the default `loadCore` (0x1a73a60), then `rAnimalData::loadData` (0x6418b0) per record, which returns false for a null record:

| Field | Type | Offset in `cAnimalData` |
| --- | --- | --- |
| `mPos` | `MtVector3` (`readV3`) | 0x10 |
| `mAngle` | `MtVector3` (`readV3`) | 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row: `u32` version, `u32` record count (14 in the sample), then the records ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.aml` | 344 | `MyRoom/scr/st0211/etc` |
| `MyRoom.arc:scr\st0211\etc\st0211` | 296 packed, 344 unpacked | rom root |
