---
status: reconstructed
---

# rNpcConstItem

A list of tag and offset pairs for NPCs, one file in the shared NPC data *(the purpose is inferred from the member and file names only: what `mMTag` tags and what `mOffset` offsets is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nci` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cNpcConstItem::DATA_VERSION`) |
| DTI id | `0x1d572fed` |
| Base chain | `rNpcConstItem : rTbl2<cNpcConstItem> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcConstItem.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 1 of 1 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cNpcConstItem>::load` (0x1a9e460), the default `loadCore` (0x1a9e570), then `rNpcConstItem::loadData` (0x6a9720) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 8 bytes on disk (`npcConstItem.nci`: 26 records, 216 bytes):

| Field | Type | Offset in `cNpcConstItem` |
| --- | --- | --- |
| `mMTag` | `u32` | 0x8 |
| `mOffset` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/npc/npc_common/etc/npc/npcConstItem.nci` (216 bytes): 26 records of `cNpcConstItem` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mMTag` | `mOffset` |
| --- | --- |
| 0 | 0 |
| 594 | 1 |
| 595 | 1 |
| 596 | 7 |
| 597 | 1 |

ddon-extractor's JSON agrees on all 52 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/npcConstItem.nci` | 216 | `npc/npc_common/etc/npc` |
| `npc/npc_common.arc:etc\npc\npcConstItem` | 96 packed, 216 unpacked | `npc` |
