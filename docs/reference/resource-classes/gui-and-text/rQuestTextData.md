---
status: reconstructed
---

# rQuestTextData

The texts a quest shows: a short list of entries, each a text type and the index of its message in the quest's message package; one file per quest *(inferred from the members and the folders `quest/<id>/ui/00_param/quest_text`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qtd` |
| Version | 2: `u32` at 0x4 after the magic `QTD\0` (0x445451); 2 in 64 of 64 sampled files |
| DTI id | `0x1346ab64` |
| Base chain | `rQuestTextData : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestTextData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1,355 loose; 1,355 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1,355 of 1,355 |
| Save | own 1,355 of 1,355 |
| Status | whole |

## Inner workings

`rQuestTextData::load` (0x6b8970) reads the magic and the version (either wrong returns false), then `mArray` (0x70) with `nDDOIO::readMtArray`: a count and that many `cTextData` (`mType`, `mMsgGmdIdx`, `u32` each). `rQuestTextData::save` (0x6b8870) writes the magic, the version, the count and the two words of each entry.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 1,355 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 122 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 626 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/quest/q00000001/ui/00_param/quest_text/q00000001_00.qtd` | 44 | `quest/q00000001/ui/00_param/quest_text` |
| `nativePC/rom/quest/q21016024/ui/00_param/quest_text/q21016024_00.qtd` | 52 | `quest/q21016024/ui/00_param/quest_text` |
| `quest/q00000001.arc:ui\00_param\quest_text\q00000001_00` | 32 packed, 44 unpacked | `quest` |

How quests use this class: [Quests](../../../explanation/features/quests.md).
