---
status: reconstructed
---

# rQuestHistoryData

The [quest](../../glossary.md#quest) history list: per quest its id, the image shown and its sort order *([inferred](../../glossary.md#inferred) from the members and the file name `quest_history_001`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qhd` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in the one file |
| [DTI](../../glossary.md#dti) id | `0x3e6000f2` |
| [Base chain](../../glossary.md#base-chain) | `rQuestHistoryData : rTbl2<cQuestHistoryData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rQuestHistoryData.h`](/recompilation/src/DD_ONLINE/prog/rQuestHistoryData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (54), then the records. `loadData` (0x6b66d0) reads each `cQuestHistoryData` with `nDDOIO::readData`: `mQuestId`, `mImageId`, `mSortId`. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/history/history_data_001/ui/00_param/history/quest_history_001.qhd` (440 bytes): 54 records of `cQuestHistoryData` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mQuestId` | `mImageId` | `mSortId` |
| --- | --- | --- |
| 1 | 1 | 1 |
| 2 | 2 | 2 |
| 25 | 3 | 6 |
| 3 | 4 | 3 |
| 4 | 5 | 4 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 162 values compared.

## Data model

The story history: the main quests in order, each with its picture. The first is quest 1, "Resolutions and Omens".

<!-- data-model:generated begin -->
The classes `rQuestHistoryData` holds its data in: 3 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rQuestHistoryData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cQuestHistoryData`](../../data-classes/gui-and-text/cQuestHistoryData.md) | One quest of the story history: the quest, its picture and its place. *(inferred)* | `cUIResource` | 3 |
| `rQuestHistoryData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rQuestHistoryData`

No data members.

### Nested types

#### `rQuestHistoryData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cQuestHistoryData` | 3 | 16 | [`cQuestHistoryData`](../../data-classes/gui-and-text/cQuestHistoryData.md) |
| `cUIResource` | 0 | 8 | [`cUIResource`](../../data-classes/shared/cUIResource.md) |

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rQuestHistoryData`, which the export leaves out
- `uGUIQuestHistory::createList` (`recompilation/src/DD_ONLINE/prog/uGUIQuestHistory.cpp`)
- `uGUIQuestHistory::updateLoadWait` (`recompilation/src/DD_ONLINE/prog/uGUIQuestHistory.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 54 records of `cQuestHistoryData` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 162 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 54 | 54 | 54 | 54 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/history/history_data_#/ui/#_param/history/*.qhd` | 1 | 54 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mQuestId` | 0x8 | 54 | 54 | `1` | `20250` | `1` (1), `10` (1), `11` (1) |
| `mImageId` | 0xc | 54 | 30 | `0` | `29` | `0` (25), `1` (1), `10` (1) |
| `mSortId` | 0xe | 54 | 54 | `1` | `54` | `1` (1), `10` (1), `11` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/history/history_data_001/ui/00_param/history/quest_history_001.qhd`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/history/history_data_001/ui/00_param/history/quest_history_001.qhd` | 440 | `ui/history/history_data_001/ui/00_param/history` |
| `ui/history/history_data_001.arc:ui\00_param\history\quest_history_001` | 216 packed, 440 unpacked | `ui/history` |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/history/history_data_001/ui/00_param/history/quest_history_001.qhd.json`](/client/02030004-v2/ui/history/history_data_001/ui/00_param/history/quest_history_001.qhd.json).
