---
status: reconstructed
---

# rQuestHistoryData

The quest history list: per quest its id, the image shown and its sort order *(inferred from the members and the file name `quest_history_001`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qhd` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in the one file |
| DTI id | `0x3e6000f2` |
| Base chain | `rQuestHistoryData : rTbl2<cQuestHistoryData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestHistoryData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| Status | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (54), then the records. `loadData` (0x6b66d0) reads each `cQuestHistoryData` with `nDDOIO::readData`: `mQuestId`, `mImageId`, `mSortId`. The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/history/history_data_001/ui/00_param/history/quest_history_001.qhd` (440 bytes): 54 records of `cQuestHistoryData` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mQuestId` | `mImageId` | `mSortId` |
| --- | --- | --- |
| 1 | 1 | 1 |
| 2 | 2 | 2 |
| 25 | 3 | 6 |
| 3 | 4 | 3 |
| 4 | 5 | 4 |

ddon-extractor's JSON agrees on all 162 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/history/history_data_001/ui/00_param/history/quest_history_001.qhd` | 440 | `ui/history/history_data_001/ui/00_param/history` |
| `ui/history/history_data_001.arc:ui\00_param\history\quest_history_001` | 216 packed, 440 unpacked | `ui/history` |

How quests use this class: [Quests](../../../explanation/features/quests.md).
