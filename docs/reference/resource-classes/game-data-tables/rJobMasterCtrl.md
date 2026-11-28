---
status: reconstructed
---

# rJobMasterCtrl

The job masters, one per job: each record names the job, the job level they start at, the talk groups of the first meeting, training and first order, the job's tutorial quest and the job master's tutorial quest, and the area and area rank they require *(inferred from the member names; `Traning` is DWARF's spelling)*. One file, `game_common/etc/jobMasterCtrl.jmc`.

## At a glance

| | |
| --- | --- |
| Extension | `.jmc` (`getExt()`, 0x1a95f90) |
| Version | `u32` at 0x0 = 256 (`getDataVersion()`, `rJobMasterCtrl::DATA_VERSION`) |
| DTI id | `0x32328d7f` |
| Base chain | `rJobMasterCtrl : rTbl2<cJobMasterCtrl> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rJobMasterCtrl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line (`saveData`) |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cJobMasterCtrl>::load` (0x1a95fa0), the default `loadCore` (0x1a960b0), then `rJobMasterCtrl::loadData` (0x68e610) per record, 36 bytes on disk (the one file: 10 records, 368 bytes): nine `u32` through `nDDOIO::readData`, in member order:

| Field | Offset in `cJobMasterCtrl` |
| --- | --- |
| `mJobId` | 0x8 |
| `mStartJobLevel` | 0xc |
| `mFirstTalkGrpSerial`, `mTraningTalkGrpSerial`, `mFirstOrderTalkGrpSerial` | 0x10, 0x14, 0x18 |
| `mJobTutorialQuestId`, `mJobMasterTutorialQuestId` | 0x1c, 0x20 |
| `mAreaId`, `mAreaRank` | 0x24, 0x28 |

The class keeps its per-record writer: `rJobMasterCtrl::saveData` (0x68e6a0, vtable slot 22) writes the nine fields back through `nDDOIO::writeData` in the same order. The class has no `save` of its own, so the census counts no own round trip; the reconstruction's derived save writes the same layout.

## Sample values

`nativePC/rom/game_common/etc/jobMasterCtrl.jmc` (368 bytes): 10 records of `cJobMasterCtrl` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mJobId` | 1 | 2 | 3 | 4 | 5 |
| `mStartJobLevel` | 18 | 18 | 18 | 18 | 18 |
| `mFirstTalkGrpSerial` | 13960 | 13968 | 13967 | 13963 | 13964 |
| `mTraningTalkGrpSerial` | 14055 | 14066 | 14060 | 14059 | 14057 |
| `mFirstOrderTalkGrpSerial` | 0 | 14065 | 0 | 0 | 0 |
| `mJobTutorialQuestId` | 60000003 | 60000005 | 60000007 | 60000004 | 60000006 |
| `mJobMasterTutorialQuestId` | 60000050 | 60000054 | 60000052 | 60000051 | 60000053 |
| `mAreaId` | 1 | 5 | 4 | 3 | 2 |

The first 8 of 9 members. ddon-extractor's JSON agrees on all 90 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/jobMasterCtrl.jmc` | 368 | `game_common/etc` |
| `game_common.arc:etc\jobMasterCtrl` | 176 packed, 368 unpacked | `.` |
