---
status: reconstructed
---

# rPartnerReactParam

How a partner reacts in the player's room: each record gives whether an action is a normal one, the action number and up to four NPC motion numbers to play *(the purpose is inferred from the member names and the file's place, `MyRoom/etc/npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ppr` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cPartnerReactParam::DATA_VERSION`) |
| DTI id | `0x0875d1c5` |
| Base chain | `rPartnerReactParam : rTbl2<cPartnerReactParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPartnerReactParam.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cPartnerReactParam>::load` (0x1aa1e50), the default `loadCore` (0x1aa1f60), then `rPartnerReactParam::loadData` (0x6b4dc0) per record, which reads each field with `nDDOIO::readData` at its DWARF width in member order, 13 bytes on disk with no padding (`partnerReact.ppr`: 70 records, 918 bytes):

| Field | Type | Offset in `cPartnerReactParam` |
| --- | --- | --- |
| `mIsNmlAct` | `bool` | 0x8 |
| `mActNo` | `u32` | 0xc |
| `mNpcMotNo`, `mNpcMotNo2`, `mNpcMotNo3`, `mNpcMotNo4` | `s16` | 0x10 to 0x16 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/etc/npc/partnerReact.ppr` (918 bytes): 70 records of `cPartnerReactParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mIsNmlAct` | `mActNo` | `mNpcMotNo` | `mNpcMotNo2` | `mNpcMotNo3` | `mNpcMotNo4` |
| --- | --- | --- | --- | --- | --- |
| true | 222 | 2 | 1 | 5 | 5 |
| false | 0 | 2 | 1 | 5 | 5 |
| false | 1 | 2 | 1 | 5 | 5 |
| false | 2 | 2 | 1 | 5 | 5 |
| false | 3 | 2 | 1 | 8 | 8 |

ddon-extractor's JSON agrees on all 420 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/partnerReact.ppr` | 918 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\partnerReact` | 360 packed, 918 unpacked | rom root |
