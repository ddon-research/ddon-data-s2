---
status: reconstructed
---

# rGUIMessage

A message package: the game's text for one screen, [quest](../../glossary.md#quest), talk or list, as named messages in one language, found by name through a hash table; 6,840 files, the largest class in this category ([GUI](../../../explanation/architecture/gui.md)).

## At a glance

| | |
| --- | --- |
| Extension | `.gmd` |
| Version | 0x10302 (66,306): `u32` at 0x4 after the magic `GMD\0` (0x444d47), checked by the load; the same in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x242bb29a` |
| [Base chain](../../glossary.md#base-chain) | `rGUIMessage : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/XFramework/rGUIMessage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt`; files whose `u32` at 0x14 is not 0 have 32-bit message indices and are left out (a per-file line) |
| Files | 6,840 loose; 6,840 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 6,840 of 6,840 |
| Save | own 6,840 of 6,840 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGUIMessage::load` (0x12179d0, a [recorded body](../../glossary.md#recorded-body)) reads after the magic and `mVersion`: `mLanguageId` (`u32`), `mUpdateTime` (`u64`), `mIndexNum`, `mMessageNum`, `mIndexNameBufferSize`, `mBufferSize` and the package name's length. It allocates one block for the index table, the message pointer table, the package name, the index names and the message text, and reads in turn the package name (`mPackageName`), `mIndexNum` 32-byte `INDEX` records (`mpIndex`: index, hashes A and B, and a name offset and a link offset, each in a union with a pointer the load fills *([inferred](../../glossary.md#inferred) from the unions)*) with the 256-entry hash table `mpHashTable`, the index name buffer and the message buffer (`mBufferTop`), whose zero-terminated strings `mpMessage` then points to.

`rGUIMessage::save` (0x1217cf0) writes the same header and tables, turning the pointers back into offsets.

## Sample values

`nativePC/rom/MyRoom/ui/00_message/common/furniture_group_name.gmd` (1,548 bytes): 9 records in the extractor's `Indices` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Index` | `Key` | `KeyCrcHashDouble` | `KeyCrcHashTriple` | `KeyOffset` | `LinkOffset` | `Message` | `MessageIndex` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | "FURNITURE_GROUP_NAME_1" | 418188484 | 3737738995 | 0 | 0 | "Study" | 0 |
| 1 | "FURNITURE_GROUP_NAME_2" | 4144063555 | 250497249 | 23 | 0 | "Kitchen" | 1 |
| 2 | "FURNITURE_GROUP_NAME_3" | 460701185 | 1091353327 | 46 | 0 | "Bed" | 2 |
| 3 | "FURNITURE_GROUP_NAME_4" | 4087919372 | 1976656516 | 69 | 0 | "Table" | 3 |
| 4 | "FURNITURE_GROUP_NAME_7" | 474274699 | 2784392342 | 92 | 0 | "Bath" | 4 |

## Data model

A `.gmd` package holds the game's text, and almost every other table that shows text holds only a *message index* into one. The index is the position of a message in the package: `rGUIMessage::getMessage(index)` returns `mpMessage[index]`. Each message also has a key, and `getIndexFromName(name)` finds a message by key through the hash table, so code can ask for `STAGE_NAME_1` instead of index 0.

To read an id from a table, find the package that table pairs with, then the message. The package is fixed by the system that reads the table, not stored in the record: ability names are in `ui/gui_cmn/ui/00_message/skill/ability_name.gmd`, [stage](../../glossary.md#stage) names in `ui/gui_cmn/ui/00_message/common/stage_list.gmd`, a quest's texts in its own `quest/q<id>/ui/00_message/quest_info/q<id>_00.gmd`, and an NPC talk file (`.mss`) beside the `.gmd` of the same name. For example, the first record of `ability_data.abd` has `mId` 27 and `mMsgNameIndex` 0; message 0 of `ability_name.gmd` has the key `ABILITY_NAME_27` and the text "Precision", and message 0 of `ability_info.gmd`, `ABILITY_INFO_27`, describes it. The keys often carry the record's own id, which confirms the pairing. Message 0 of `stage_list.gmd` is `STAGE_NAME_1`, "Lestania". ddon-extractor resolves ids in the same way: its lookup table lists the packages, and the pages of the tables in this category name the package each field uses. *(The package paths are ddon-extractor's; the game's code names them where it opens them.)* [GUI layouts and game text](../../../explanation/resources/gui-layouts.md#text-a-package-and-an-index) lists the pairings of this category's tables.

<!-- data-model:generated begin -->
The classes `rGUIMessage` holds its data in, from the DWARF layout records: 3 types with 13 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rGUIMessage.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rGUIMessage::INDEX` | One named message: its key's hashes, its name and the index of its text. |  | 11 |
| `rGUIMessage::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rGUIMessage`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mVersion` | `u32` |  | The format version 0x10302, checked by `load`. |
| 0x74 | `mLanguageId` | `u32` |  | The language of the package's text (`getLanguageId`); 0, `LANGUAGE_JAPANESE`, in the extractor's export of the season-2 PC files. |
| 0x78 | `mUpdateTime` | `t64` |  | When the package was built (`getUpdateTime2`, `checkUpdateTime`). *(inferred: the name)* |
| 0x80 | `mIndexNum` | `u32` |  | The number of named entries in `mpIndex` (`getIndexNum`). |
| 0x88 | `mpIndex` | `rGUIMessage::INDEX*` |  | The named entries, in message order: `getIndex(u32)` returns `&mpIndex[index]`. |
| 0x90 | `mIndexNameBufferSize` | `u32` |  | The size of the key name buffer. |
| 0x98 | `mIndexNameBuffer` | `MT_CTSTR` |  | The keys, zero-terminated (`STAGE_NAME_1`, `ABILITY_NAME_27`); `INDEX::pName` points into it. |
| 0xa0 | `mMessageNum` | `u32` |  | The number of messages (`getMessageNum`); `getMessage(index)` returns "" past it. |
| 0xa8 | `mPackageName` | `MT_CTSTR` |  | The package's name (`getPackageName`); `TextWeb` in the files read. |
| 0xb0 | `mBufferSize` | `u32` |  | The size of the message text buffer. |
| 0xb8 | `mBufferTop` | `MT_STR` |  | The message text, zero-terminated strings with inline tags such as `<COL ffdc78>`. |
| 0xc0 | `mpMessage` | `MT_STR*` |  | One pointer per message into `mBufferTop`: `getMessage(index)` returns `mpMessage[index]`. A table's message index is an index into this array. |
| 0xc8 | `mpHashTable` | `rGUIMessage::HASH_TABLE_NODE[256]` | 2048 | 256 buckets that find a key's `INDEX` by its hashes (`searchINDEXFromHashTable`, used by `getIndex(name)` and `getIndexFromName`). |

### Nested types

#### `rGUIMessage::HASH_TABLE_NODE`

A union of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `offset` | `size_t` |  | In the file, the bucket's first entry as an index or offset; after the load, the pointer `pIndex`. *(inferred: the union)* |
| 0x0 | `pIndex` | `rGUIMessage::INDEX*` |  | The first `INDEX` of the bucket. |

#### `rGUIMessage::INDEX`

A struct of 32 bytes (0x20); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `index` | `u32` |  | A bit-field: the entry's message index, which `getIndexFromName` returns (0xffffffff for an unknown name). |
| 0x0 | `isSameHashDiffName` | `u32` |  | A bit-field: set when another key has the same hash, so the search compares names. *(inferred: the name)* |
| 0x4 | `hashA` | `u32` |  | The key's first hash (`hashString` with one CRC base). *(inferred: the names; the extractor calls the two `KeyCrcHashDouble` and `KeyCrcHashTriple`)* |
| 0x8 | `hashB` | `u32` |  | The key's second hash. *(inferred: the names)* |
| 0xc | `padding` | `u32` |  | Padding. |
| 0x10 | `(anonymous)` | `rGUIMessage::INDEX::anonymous_type` |  | A union: an offset in the file, the pointer the load puts in its place. |
| 0x10 | `offset` | `size_t` |  | In the file, the offset of the key in `mIndexNameBuffer`, or of the next entry of the same bucket. |
| 0x10 | `pName` | `MT_CTSTR` |  | The key, a string in `mIndexNameBuffer`. |
| 0x18 | `(anonymous)` | `rGUIMessage::INDEX::anonymous_type` |  | A union: an offset in the file, the pointer the load puts in its place. |
| 0x18 | `linkOffst` | `size_t` |  | In the file, the offset of the next entry in the same hash bucket (the spelling `Offst` is the game's). |
| 0x18 | `pLink` | `rGUIMessage::INDEX*` |  | The next entry in the same hash bucket. |

#### `rGUIMessage::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rGUIMessage::INSERT_RESULT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `INSERT_SUCCESS` | 0 |  |
| `INSERT_FAILURE_NULL_NAME` | 1 |  |
| `INSERT_FAILURE_NULL_INSERT_PTR` | 2 |  |
| `INSERT_FAILURE_HASH_TABLE_OVERFLOW` | 3 |  |
| `INSERT_FAILURE_HASH_MODE_UNKNOWN` | 4 |  |

### Readers

- `cAcquirement::cNormalSkillData::loadResource` (`shared/cAcquirementData.cpp`)
- `cAcquirement::cSkillDataBase::getMsg` (`shared/cAcquirementData.cpp`)
- `cFurnitureMenuFlow::start` (`shared/cFurnitureMenuFlow.cpp`)
- `cGUIUtility::GetItemEquipCategoryName` (`shared/cGUIUtility.cpp`)
- `cGUIUtility::GetJobInfoMsg` (`shared/cGUIUtility.cpp`)
- `cGUIUtility::GetMsgFromIndexName` (`shared/cGUIUtility.cpp`)
- `cGUIUtility::getCrestElementParamMsg` (`shared/cGUIUtility.cpp`)
- `cGUIUtility::getEquipPartsName` (`shared/cGUIUtility.cpp`)
- `cGUIUtility::getEquipPartsNameFromCategory` (`shared/cGUIUtility.cpp`)
- `cGUIUtility::getWeightRankMsg` (`shared/cGUIUtility.cpp`)
- `cMenuUILargeSetting::move` (`shared/cMenuBase.cpp`)
- `cQuestResourceManager::getCycleContentsInfo` (`shared/cQuestResourceManager.cpp`)
- `cQuestResourceManager::getCycleContentsName` (`shared/cQuestResourceManager.cpp`)
- `cQuestResourceManager::getCycleContentsOrderPlace` (`shared/cQuestResourceManager.cpp`)
- `cQuestResourceManager::initGame` (`shared/cQuestResourceManager.cpp`)
- `cQuestSvRequestManager::canRequest` (`rCharacterEditCameraParam/cQuestSvRequestManager.cpp`)
- `cSystemCheck::loadResource` (`shared/cSystemCheck.cpp`)
- `cTalkMsgData::setMsgData` (`shared/cTalkMsgData.cpp`)
- `nFurnitureMenuFlow::cFurnitureGroupListItems::init` (`shared/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::init` (`shared/nFurnitureMenuFlow.cpp`)
- `nQuest::cGUIAreaMasterData::getRepeatBonusMsg` (`shared/nQuest.cpp`)
- `nQuest::cGUIInfoData::getRepeatBonusMsg` (`shared/nQuest.cpp`)
- `nQuest::cGUIListData::setupRepeatBonusMsg` (`shared/nQuest.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `rItemList::rItemParam::getItemInfo` (`shared/rItemList.cpp`)
- and 86 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-guimessage.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rGUI](rGUI.md) | load-call in `rGUI::setData` (`rGUI.cpp:849`) |
| loaded or held by | [rReplaceWardGmdList](rReplaceWardGmdList.md) | DTI in files: 117 in `same_letter_list.repgmdlist` |
| loaded or held by | [rScheduler](../event-and-camera/rScheduler.md) | inner: 39 loaded by the harness |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 6,836 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 783 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 2,595 in `lng_jpn.lrc` |

## Layout differences

Some PC files carry 32-bit message indices (`u32` at 0x14 not 0). The host translates those files at staging with `pc32`; the [census](../../glossary.md#census) leaves them out of the class's count ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/ui/00_message/common/furniture_group_name.gmd` | 1,548 | `MyRoom/ui/00_message/common` |
| `nativePC/rom/quest/q40000149/ui/00_message/examine_message/quest/quest_examine_q40000149.gmd` | 48 | `quest/q40000149/ui/00_message/examine_message/quest` |
| `character_edit_select.arc:ui\00_message\ui\character_edit_dialog_win` | 2,920 packed, 7,692 unpacked | `.` |
