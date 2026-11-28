---
status: reconstructed
---

# rNpcIsUseJobParamEx

A list of NPC placements, each a stage, a set group, a unit and a quest, whose NPC uses the extended job parameters *(the purpose is inferred from the class, member and file names, `NPCUseJobParam`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ujp` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cNpcIsUseJobParamEx::DATA_VERSION`) |
| DTI id | `0x59c3614e` |
| Base chain | `rNpcIsUseJobParamEx : rTbl2<cNpcIsUseJobParamEx> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcIsUseJobParamEx.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cNpcIsUseJobParamEx>::load` (0x1a9f460), the default `loadCore` (0x1a9f570), then `rNpcIsUseJobParamEx::loadData` (0x6abdb0) per record, 9 bytes on disk with no padding (`NPCUseJobParam.ujp`: 44 records, 404 bytes):

| Field | Type | Offset in `cNpcIsUseJobParamEx` |
| --- | --- | --- |
| `mStageNo` | `u16` | 0x8 |
| `mGroupNo` | `u16` | 0xa |
| `mUnitNo` | `u8` | 0xc |
| `mQuestId` | `u32` | 0x10 |

The record has the same fields as [rNpcIsNoSetPS3](rNpcIsNoSetPS3.md)'s. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/npc/npc_common/etc/npc/NPCUseJobParam.ujp` (404 bytes): 44 records of `cNpcIsUseJobParamEx` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mStageNo` | `mGroupNo` | `mUnitNo` | `mQuestId` |
| --- | --- | --- | --- |
| 500 | 1 | 1 | 60200100 |
| 508 | 1 | 1 | 60200101 |
| 577 | 1 | 1 | 60200102 |
| 821 | 1 | 1 | 60200103 |
| 503 | 1 | 1 | 60200104 |

ddon-extractor's JSON agrees on all 176 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/NPCUseJobParam.ujp` | 404 | `npc/npc_common/etc/npc` |
| `npc/npc_common.arc:etc\npc\NPCUseJobParam` | 240 packed, 404 unpacked | `npc` |
