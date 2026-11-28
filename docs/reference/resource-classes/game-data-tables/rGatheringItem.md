---
status: reconstructed
---

# rGatheringItem

The items that can be gathered: each record pairs an item number with a gathering type *(inferred from the member and file names)*. One file for the whole game, `game_common/param/gathering_item.gat`.

## At a glance

| | |
| --- | --- |
| Extension | `.gat` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cGatheringItem::DATA_VERSION`) |
| DTI id | `0x3ba9e8ca` |
| Base chain | `rGatheringItem : rTbl2<cGatheringItem> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rGatheringItem.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cGatheringItem>::load` (0x1a92770), the default `loadCore` (0x1a92880), then `rGatheringItem::loadData` (0x67bac0) per record, 8 bytes on disk (the one file: 24 records, 200 bytes), both through `nDDOIO::readData`:

| Field | Type | Offset in `cGatheringItem` |
| --- | --- | --- |
| `mItemNo` | `u32` | 0x8 |
| `mType` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/gathering_item.gat` (200 bytes): 24 records of `cGatheringItem` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mItemNo` | `mType` |
| --- | --- |
| 58 | 1 |
| 9402 | 1 |
| 9405 | 1 |
| 9402 | 2 |
| 9405 | 2 |

ddon-extractor's JSON agrees on all 48 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/gathering_item.gat` | 200 | `game_common/param` |
| `game_common.arc:param\gathering_item` | 88 packed, 200 unpacked | `.` |
