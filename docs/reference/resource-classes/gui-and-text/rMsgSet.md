---
status: reconstructed
---

# rMsgSet

A conversation script: groups of messages, each group naming its speaker (NPC) and each message pointing into a message package by index, with its display type and time, motion, voice and face; used for [quests](../../glossary.md#quest), [pawn](../../glossary.md#pawn) talk and NPC dialogue *([inferred](../../glossary.md#inferred) from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mss` |
| Version | 3 (`DATA_VERSION`): `u16` at 0x4 after the magic `mgst` (`MAGIC`); 3 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x133917ba` |
| [Base chain](../../glossary.md#base-chain) | `rMsgSet : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rMsgSet.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 4,655 loose; 4,655 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 4,655 of 4,655 |
| Save | own 4,655 of 4,655 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rMsgSet::load` (0x6a5580, a [recorded body](../../glossary.md#recorded-body)) reads the magic (`u32`) and the version (`u16`), then the total group and message counts. It allocates one block for all groups and messages (`mpNativeMsgGroupArray`, `mpNativeMsgDataArray`), constructs them in place, and sizes `mArray` (0x70). For each group slot it reads one byte: 0 leaves the slot empty; otherwise `cMsgGroup::load` reads the group (`mGroupSerial`, `mGroupType`, `mNpcId`, `mGroupNameSerial`, `mNameDispOff`) and its messages from the preallocated pool. Each `cMsgData` holds `mMsgSerial`, `mGmdIndex` (the message's index in its [rGUIMessage](rGUIMessage.md) package *(inferred from the name)*), `mMsgType`, `mJumpGroupSerial`, `mDispType`, `mDispTime`, `mSetMotion`, `mVoiceReqNo` and `mTalkFaceType`.

`rMsgSet::save` (0x6a5a50) writes the magic and version, counts the groups and messages present, writes both totals, then per slot a 0 byte for an empty one or a 1 byte and the group's `save`.

## Sample values

`nativePC/rom/clankyoten/ui/00_message/pawn/clan/ppm001.mss` (1,022 bytes): 18 records in the extractor's `NativeMsgGroupArray` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `GroupNameSerial` | `GroupSerial` | `GroupType` | `MsgData` | `NameDispOff` | `NpcId` | `NpcName` | `GroupTypeName` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 19911 | 68 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |
| 0 | 19912 | 69 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |
| 0 | 19913 | 70 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |
| 0 | 19914 | 71 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |
| 0 | 19915 | 72 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |

## Data model

An NPC's lines, grouped into talks. A talk (`cMsgGroup`) names the NPC who speaks and holds its lines in order; a line (`cMsgData`) names its text by a message index into the `.gmd` beside the file, and adds how it is shown, a motion, a voice and a facial expression. Other tables start a talk by its serial number: [rSituationMsgCtrl](rSituationMsgCtrl.md) says in which part of the story a talk is said, and [rAreaMasterRankData](rAreaMasterRankData.md) which talk an [area master](../../glossary.md#area-master) gives at each rank.

<!-- data-model:generated begin -->
The classes `rMsgSet` holds its data in, from the DWARF layout records: 5 types with 15 fields, 5 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rMsgSet.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rMsgSet::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rMsgSet::cMsgData` | One line of a talk: the message, its type, motion, voice and face. *(inferred)* | `MtObject` | 9 |
| `rMsgSet::cMsgData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rMsgSet::cMsgGroup` | One talk of an NPC: its lines, in order. *(inferred)* | `MtObject` | 6 |
| `rMsgSet::cMsgGroup::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rMsgSet`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<rMsgSet::cMsgGroup>` | 32 | The talks of the file. |
| 0x90 | `mpNativeMsgGroupArray` | `rMsgSet::cMsgGroup*` |  | The talks as one native array. *(inferred: the name)* |
| 0x98 | `mNativeMsgGroupArrayNum` | `u32` |  | Their number. *(inferred: the name)* |
| 0xa0 | `mpNativeMsgDataArray` | `rMsgSet::cMsgData*` |  | All lines as one native array. *(inferred: the name)* |
| 0xa8 | `mNativeMsgDataArrayNum` | `u32` |  | Their number. *(inferred: the name)* |

### Nested types

#### `rMsgSet::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rMsgSet::cMsgData`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMsgSerial` | `u32` |  | The line's serial number, unique across files (524104 and up in `ppm001.mss`); other tables name a line by it. *(inferred: the name and the extractor's `findMessageById`)* |
| 0xc | `mGmdIndex` | `u32` |  | The line's text: a message index into the `.gmd` beside the `.mss` file, of the same name. *(inferred: the extractor pairs the two by name)* |
| 0x10 | `mMsgType` | `u32` |  | The kind of line. *(inferred: the name)* |
| 0x14 | `mJumpGroupSerial` | `u32` |  | A talk to continue with, by `mGroupSerial`, 0 for none. *(inferred: the name)* |
| 0x18 | `mDispType` | `u32` |  | How the line is shown. *(inferred: the name)* |
| 0x1c | `mDispTime` | `u32` |  | How long the line is shown, 0 for until dismissed. *(inferred: the name)* |
| 0x20 | `mSetMotion` | `u32` |  | The motion the speaker plays. *(inferred: the name)* |
| 0x24 | `mVoiceReqNo` | `s32` |  | The voice to play, -1 for none. *(inferred: the name)* |
| 0x28 | `mTalkFaceType` | `u8` |  | The speaker's facial expression. *(inferred: the name)* |

#### `rMsgSet::cMsgData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rMsgSet::cMsgGroup`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGroupSerial` | `u32` |  | The talk's serial number, which other tables name (`rSituationMsgCtrl`, `rAreaMasterRankData`). *(inferred: the names)* |
| 0xc | `mGroupType` | `u32` |  | The kind of talk. *(inferred: the name)* |
| 0x10 | `mNpcId` | `u32` |  | The NPC who speaks, the id of the NPC ledger (`npc_name.gmd`'s names through the extractor's `getNpcName`). *(inferred)* |
| 0x14 | `mGroupNameSerial` | `u32` |  | A name shown for the talk, 0 for none. *(inferred: the name)* |
| 0x18 | `mNameDispOff` | `bool` |  | Whether the speaker's name is hidden. *(inferred: the name)* |
| 0x20 | `mMsgData` | `MtTypedArray<rMsgSet::cMsgData>` | 32 | The talk's lines, in order. |

#### `rMsgSet::cMsgGroup::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cTalkMsgData::addDispPageNo` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::getDispGrpType` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::getDispMsgType` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::getDispPageNum` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::getMessage` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::getSetMotionNo` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::getTalkNpcId` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::getVoiceReqNo` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::isDispNpcName` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::isExistGrpType` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::setDispGrpSerialNo` (`shared/cTalkMsgData.cpp`)
- `cTalkMsgData::setMsgSetData` (`shared/cTalkMsgData.cpp`)
- `sAIPawnTalkMgr::cAIPawnTalkInfo::loadPawnTalkMsgData` (`shared/sAIPawnTalkMgr.cpp`)
- `sGame::loadCommonData` (`shared/sGame.cpp`)
- `~MtTypedArray` (`shared/rMsgSet.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 4,655 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 442 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 1,622 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/clankyoten/ui/00_message/pawn/clan/ppm001.mss` | 1,022 | `clankyoten/ui/00_message/pawn/clan` |
| `nativePC/rom/quest/q00000022/ui/00_message/quest/q00000022.mss` | 4,540 | `quest/q00000022/ui/00_message/quest` |
| `game_common.arc:ui\00_message\pw\pwtlk03` | 640 packed, 5,782 unpacked | `.` |
