---
status: reconstructed
---

# rJobTutorialQuestList

The job tutorial quests: a list of quest ids *(inferred from the member and the file name `jobTutorialQuestList`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jtq` |
| Version | 1: `u16` at 0x4 after the magic `JTQ\0` (0x51544a); the `u32` at 0x4 is 917,505 (0xe0001: version 1 and the low half of the count) in the one file |
| DTI id | `0x39c5f515` |
| Base chain | `rJobTutorialQuestList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rJobTutorialQuestList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rJobTutorialQuestList::load` (0x68ecd0) reads the magic (`u32`) and the version (`u16`, must be 1), then `mJobTutorialList` with `nDDOIO::readMtArray`: a `u32` count and that many `cQuestId` (`mQuestId`, `u32`). The one file is 66 bytes: 4 + 2 + 4 + 14 × 4. `rJobTutorialQuestList::save` (0x68ebe0) writes the magic, the `u16` version, the count and each quest id.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/quest/jobTutorialQuestList.jtq` | 66 | `game_common/quest` |
| `game_common.arc:quest\jobTutorialQuestList` | 56 packed, 66 unpacked | `.` |

How quests use this class: [Quests](../../../explanation/features/quests.md).
