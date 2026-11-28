---
status: reconstructed
---

# rQuestSequenceList

The order of quests: each record pairs a sequence number with a quest id *(the purpose is inferred from the member and file names, `QuestSequence`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qsq` |
| Version | `u32` at 0x0 = 256 (`getDataVersion()`) |
| DTI id | `0x317ba376` |
| Base chain | `rQuestSequenceList : rTbl2<cQuestSequence> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestSequenceList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line (`saveData` per record only) |
| Load | 1 of 1 files (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cQuestSequence>::load` (0x1aa3500), the default `loadCore` (0x1aa3610), then `rQuestSequenceList::loadData` (0x6b83f0) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 8 bytes on disk (`QuestSequence.qsq`: 331 records, 2,656 bytes):

| Field | Type | Offset in `cQuestSequence` |
| --- | --- | --- |
| `mSeqNo` | `u32` | 0x8 |
| `mQstId` | `u32` | 0xc |

The class has an out-of-line `saveData(MtDataWriter&, cQuestSequence*)` (0x6b8420, a proven body, vtable slot 22) that writes `mSeqNo` and `mQstId` with `nDDOIO::writeData`, but no table-level `save` in the ELF, so the census counts no own round trip; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/quest/QuestSequence.qsq` (2,656 bytes): 331 records of `cQuestSequence` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mSeqNo` | `mQstId` |
| --- | --- |
| 0 | 1 |
| 1 | 2 |
| 2 | 3 |
| 3 | 4 |
| 4 | 5 |

ddon-extractor's JSON agrees on all 331 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/quest/QuestSequence.qsq` | 2,656 | `game_common/quest` |
| `game_common.arc:quest\QuestSequence` | 1,264 packed, 2,656 unpacked | rom root |

How quests use this class: [Quests](../../../explanation/features/quests.md).
