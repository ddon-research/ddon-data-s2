---
status: reconstructed
---

# rQuestTextData

The texts a [quest](../../glossary.md#quest) shows: a short list of entries, each a text type and the index of its message in the quest's message package; one file per quest *([inferred](../../glossary.md#inferred) from the members and the folders `quest/<id>/ui/00_param/quest_text`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qtd` |
| Version | 2: `u32` at 0x4 after the magic `QTD\0` (0x445451); 2 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x1346ab64` |
| [Base chain](../../glossary.md#base-chain) | `rQuestTextData : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rQuestTextData.h`](/recompilation/src/DD_ONLINE/prog/rQuestTextData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1,355 loose; 1,355 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1,355 of 1,355 files |
| Save | own 1,355 of 1,355 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rQuestTextData::load` (0x6b8970) reads the magic and the version (either wrong returns false), then `mArray` (0x70) with `nDDOIO::readMtArray`: a count and that many `cTextData` (`mType`, `mMsgGmdIdx`, `u32` each). `rQuestTextData::save` (0x6b8870) writes the magic, the version, the count and the two words of each entry.

## Sample values

`nativePC/rom/quest/q00000001/ui/00_param/quest_text/q00000001_00.qtd` (44 bytes): 4 records in the extractor's `QuestTextDataList` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Message` | `MsgGmdIdx` | `Type` | `TypeName` |
| --- | --- | --- | --- |
| {En: "Resolutions and Omens", Jp: "Resolutions and Omens"} | 0 | 0 | "QUEST_TEXT_TYPE_NAME" |
| {En: "Gritten Fort is being raided by the Orc…", Jp: "Gritten Fort is being raided by the Orc…"} | 1 | 1 | "QUEST_TEXT_TYPE_ORDER" |
| {En: "Make your way to Gritten Fort with Leo …", Jp: "Make your way to Gritten Fort with Leo …"} | 2 | 2 | "QUEST_TEXT_TYPE_PURPOSE" |
| {En: "Defeat all Orcs in the fort", Jp: "Defeat all Orcs in the fort"} | 3 | 2 | "QUEST_TEXT_TYPE_PURPOSE" |

## Data model

A quest's texts: each entry is a kind (the name, the order, and the other `QUEST_TEXT_TYPE` kinds) and a message index into the quest's own `.gmd`. For quest 1 the first two are the name "Resolutions and Omens" and the order "Gritten Fort is being raided by the Orc army …".

<!-- data-model:generated begin -->
The classes `rQuestTextData` holds its data in: 3 types with 2 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rQuestTextData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rQuestTextData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rQuestTextData::cTextData` | One text of a quest: its kind and its message. *(inferred)* | `MtObject` | 2 |
| `rQuestTextData::cTextData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rQuestTextData`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<rQuestTextData::cTextData>` | 32 | The quest's texts. |

### Nested types

#### `rQuestTextData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rQuestTextData::cTextData`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u32` |  | The kind of text, a `QUEST_TEXT_TYPE` (DWARF's `nQuest`): 0 the name (`QUEST_TEXT_TYPE_NAME`), 1 the order (`QUEST_TEXT_TYPE_ORDER`) in the extractor's export of `q00000001_00.qtd`. |
| 0xc | `mMsgGmdIdx` | `u32` |  | The text: a message index into the quest's `quest_info/q<id>_00.gmd`. *(inferred: the extractor's path rule)* |

#### `rQuestTextData::cTextData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cQuestResourceManager::cQuestResource::loadResource` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 6,816 records in 1,355 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1,355 | 6,816 | 1 | 5 | 19 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/quest/q#/ui/#_param/quest_text/*.qtd` | 1,355 | 6,816 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Message.En` |  | 6,800 | 3,703 |  |  | `"Defeat the enemy encountered"` (337), `"Report to the requester"` (169), `""` (120) |
| `Message.Jp` |  | 6,800 | 3,703 |  |  | `"Defeat the enemy encountered"` (337), `"Report to the requester"` (169), `""` (120) |
| `MsgGmdIdx` |  | 6,816 | 19 | `0` | `18` | `0` (1,355), `1` (1,354), `2` (812) |
| `Type` |  | 6,816 | 9 | `0` | `8` | `2` (3,105), `0` (1,355), `1` (1,323) |
| `TypeName` |  | 6,816 | 9 |  |  | `"QUEST_TEXT_TYPE_PURPOSE"` (3,105), `"QUEST_TEXT_TYPE_NAME"` (1,355), `"QUEST_TEXT_TYPE_ORDER"` (1,323) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `QuestTextData` | 6,816 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/quest/q00000001/ui/00_param/quest_text/q00000001_00.qtd`.

<!-- data-model:statistics end -->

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

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/quest/q00000001/ui/00_param/quest_text/q00000001_00.qtd.json`](/client/02030004-v2/quest/q00000001/ui/00_param/quest_text/q00000001_00.qtd.json).
