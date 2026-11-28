---
status: reconstructed
---

# rPawnQuestTalk

What pawns say about a quest: per message group, its message type, response type and the personality it belongs to; one file per quest and one for the player's room *(inferred from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pqt` |
| Version | 1: `u32` at 0x4 after the magic `PQT\0` (0x545150); 1 in 58 of 58 files |
| DTI id | `0x40aea00f` |
| Base chain | `rPawnQuestTalk : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPawnQuestTalk.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 58 loose; 58 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 58 of 58 |
| Save | own 58 of 58 |
| Status | whole |

## Inner workings

`rPawnQuestTalk::load` (0x6b53b0) reads the magic and the version (either wrong returns false), then `mTalkDataList` (0x70) with `nDDOIO::readMtArray`: a count and that many `cTalkData` (`mGroupSerial`, `u32`; `mMsgType`, `mResType`, `mParsonality`, `u8`). `rPawnQuestTalk::save` (0x6b5460, a recorded body) writes the magic, 1, the count and each entry's `save`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 58 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 6 in 6 of 24 sampled `.ala` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/PawnQuestTalk.pqt` | 628 | `MyRoom/etc/npc` |
| `nativePC/rom/quest/q80201012/quest/80201012/q80201012.pqt` | 68 | `quest/q80201012/quest/80201012` |
| `quest/q80200000.arc:quest\80200000\q80200000` | 56 packed, 68 unpacked | `quest` |

How quests use this class: [Quests](../../../explanation/features/quests.md).
