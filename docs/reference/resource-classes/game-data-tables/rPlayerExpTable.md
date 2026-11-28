---
status: reconstructed
---

# rPlayerExpTable

The player's level curve: one record per level, giving the experience needed and the job points gained *(the purpose is inferred from the member and file names; the file's 80 records suggest one per level)*.

## At a glance

| | |
| --- | --- |
| Extension | `.exp` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`; `cPlayerExpTable::DATA_VERSION` is a `u16` 2) |
| DTI id | `0x2ea55f30` |
| Base chain | `rPlayerExpTable : rTbl2<cPlayerExpTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPlayerExpTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cPlayerExpTable>::load` (0x1aa2620), the default `loadCore` (0x1aa2730), then `rPlayerExpTable::loadData` (0x6b5ef0) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 8 bytes on disk (`PlayerExpTable.exp`: 80 records, 648 bytes):

| Field | Type | Offset in `cPlayerExpTable` |
| --- | --- | --- |
| `mNeedExp` | `u32` | 0x8 |
| `mGainJobPoint` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/PlayerExpTable.exp` (648 bytes): 80 records of `cPlayerExpTable` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mNeedExp` | `mGainJobPoint` |
| --- | --- |
| 0 | 0 |
| 300 | 200 |
| 800 | 200 |
| 1600 | 300 |
| 2800 | 300 |

ddon-extractor's JSON agrees on all 160 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/PlayerExpTable.exp` | 648 | `game_common/param` |
| `game_common.arc:param\PlayerExpTable` | 424 packed, 648 unpacked | rom root |
