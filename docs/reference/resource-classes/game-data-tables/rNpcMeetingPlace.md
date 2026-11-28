---
status: reconstructed
---

# rNpcMeetingPlace

Where an NPC is met: each record gives an NPC id, a stage and a start-position number *(the purpose is inferred from the member and class names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nmp` |
| Version | `u32` at 0x0 = 0 (`getDataVersion()`, `cNpcMeetingPlace::DATA_VERSION`) |
| DTI id | `0x52b0ad9a` |
| Base chain | `rNpcMeetingPlace : rTbl2<cNpcMeetingPlace> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcMeetingPlace.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cNpcMeetingPlace>::load` (0x1a9ff90), the default `loadCore` (0x1aa00a0), then `rNpcMeetingPlace::loadData` (0x6ae320) per record, 12 bytes on disk (`NpcMeetingPlace.nmp`: 13 records, 164 bytes):

| Field | Type | Offset in `cNpcMeetingPlace` |
| --- | --- | --- |
| `mNpcId` | `u32` | 0x8 |
| `mStageNo` | `s32` | 0xc |
| `mStartPosNo` | `u32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/npc/npc_common/etc/npc/NpcMeetingPlace.nmp` (164 bytes): 13 records of `cNpcMeetingPlace` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mNpcId` | `mStageNo` | `mStartPosNo` |
| --- | --- | --- |
| 1027 | 200 | 51 |
| 1035 | 203 | 6 |
| 1017 | 200 | 52 |
| 1020 | 200 | 54 |
| 1025 | 200 | 53 |

ddon-extractor's JSON agrees on all 39 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/NpcMeetingPlace.nmp` | 164 | `npc/npc_common/etc/npc` |
| `npc/npc_common.arc:etc\npc\NpcMeetingPlace` | 104 packed, 164 unpacked | `npc` |
