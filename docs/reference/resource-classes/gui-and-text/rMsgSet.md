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
| Header | [`recompilation/src/DD_ONLINE/prog/rMsgSet.h`](/recompilation/src/DD_ONLINE/prog/rMsgSet.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 4,655 loose; 4,655 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 4,655 of 4,655 files |
| Save | own 4,655 of 4,655 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rMsgSet::load` (0x6a5580, a [recorded body](../../glossary.md#recorded-body)) reads the magic (`u32`) and the version (`u16`), then the total group and message counts. It allocates one block for all groups and messages (`mpNativeMsgGroupArray`, `mpNativeMsgDataArray`), constructs them in place, and sizes `mArray` (0x70). For each group slot it reads one byte: 0 leaves the slot empty; otherwise `cMsgGroup::load` reads the group, in this order, which is not the member order: `mGroupSerial`, `mNpcId`, `mGroupNameSerial`, `mGroupType`, `mNameDispOff`; then a `u32` message count and, per message, a byte that is 0 for an empty slot, and the message, taken from the preallocated pool, into `mMsgData`. Each `cMsgData` holds `mMsgSerial`, `mGmdIndex` (the message's index in its [rGUIMessage](rGUIMessage.md) package *(inferred from the name)*), `mMsgType`, `mJumpGroupSerial`, `mDispType`, `mDispTime`, `mSetMotion`, `mVoiceReqNo` and `mTalkFaceType`.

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
The classes `rMsgSet` holds its data in: 5 types with 15 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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

- `aStage::loadStageResource` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cQuestResourceManager::cQuestResource::loadExmineData` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::cQuestResource::loadMessageData` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cTalkMsgData::addDispPageNo` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::getDispGrpType` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::getDispMsgType` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::getDispPageNum` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::getDispTime` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::getMessage` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::getSetMotionNo` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::getTalkNpcId` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::getVoiceReqNo` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::isDispNpcName` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::isExistGrpType` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::setDispGrpNoFromGrpType` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::setDispGrpSerialNo` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::setMsgSetData` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cpTalk::loadMsgData` (`recompilation/src/DD_ONLINE/prog/cpTalk.cpp`)
- `cpTalkPartnerPawn::loadMsgData` (`recompilation/src/DD_ONLINE/prog/cpTalkPartnerPawn.cpp`)
- `cpTalkPawn::loadMsgData` (`recompilation/src/DD_ONLINE/prog/cpTalkPawn.cpp`)
- `sAIPawnTalkMgr::cAIPawnTalkInfo::loadPawnTalkMsgData` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sClanKyoten::initPawnClanBaseTalkMsgDataCore` (`recompilation/src/DD_ONLINE/prog/sClanKyotenPawn.cpp`)
- `sClanKyoten::initPawnExpeditionTalkMsgDataCore` (`recompilation/src/DD_ONLINE/prog/sClanKyotenPawn.cpp`)
- `sGame::loadCommonData` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sNpcManager::initPawnTalkMsgDataCore` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 29,950 records in 4,655 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 4,655 | 29,950 | 0 | 5 | 103 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/pw_talk/pawn_talk_st#_#/ui/#_message/pawn/talk/stage/st#/*.mss` | 1,617 | 12,549 |
| `nativePC/rom/quest/q#/ui/#_message/examine_message/quest/*.mss` | 733 | 640 |
| `nativePC/rom/quest/q#/ui/#_message/quest/*.mss` | 642 | 5,860 |
| `nativePC/rom/npc/n#/ui/#_message/npc/base/*.mss` | 553 | 3,697 |
| `nativePC/rom/pw_talk/pt_feature#_persona#/ui/#_message/pawn/talk/stage/feature#/*.mss` | 528 | 2,872 |
| `nativePC/rom/stage/st#/st#/ui/#_message/examine_message/stage/*.mss` | 220 | 177 |
| `nativePC/rom/event/st#/st#ev#/ui/#_message/event/st#/*.mss` | 216 | 2,334 |
| `nativePC/rom/pw_talk/pawn_talk_area_#_#/ui/#_message/pawn/talk/area/area#/*.mss` | 97 | 483 |
| `nativePC/rom/clankyoten/ui/#_message/pawn/clan/*.mss` | 16 | 184 |
| `nativePC/rom/game_common/ui/#_message/pw/*.mss` | 8 | 824 |

And 4 patterns more.

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `GroupNameSerial` |  | 29,950 | 1 | `0` | `0` | `0` (29,950) |
| `GroupSerial` |  | 29,950 | over 10,000 | `0` | `100161` | `0` (824), `100` (3), `101` (3) |
| `GroupType` |  | 29,950 | 69 | `0` | `83` | `0` (27,597), `1` (970), `24` (460) |
| `MsgData[].DispTime` |  | 38,821 | 2 | `0` | `2` | `0` (38,819), `2` (2) |
| `MsgData[].DispType` |  | 38,821 | 1 | `0` | `0` | `0` (38,821) |
| `MsgData[].GmdIndex` |  | 38,821 | 126 | `0` | `125` | `0` (3,958), `1` (3,878), `2` (3,802) |
| `MsgData[].JumpGroupSerial` |  | 38,821 | 1 | `0` | `0` | `0` (38,821) |
| `MsgData[].Message.En` |  | 38,820 | over 10,000 |  |  | `"こう魔物が増えちゃ、たまらないな"` (144), `"何か使えるものがあるかもしれませんね"` (143), `"やあ、調子はどうだい"` (142) |
| `MsgData[].Message.Jp` |  | 38,820 | over 10,000 |  |  | `"こう魔物が増えちゃ、たまらないな"` (144), `"何か使えるものがあるかもしれませんね"` (143), `"やあ、調子はどうだい"` (142) |
| `MsgData[].MsgSerial` |  | 38,821 | over 10,000 | `1` | `592599` | `1` (2), `10` (2), `100` (2) |
| `MsgData[].MsgType` |  | 38,821 | 104 | `0` | `104` | `0` (37,910), `1` (93), `2` (10) |
| `MsgData[].SetMotion` |  | 38,821 | 1 | `0` | `0` | `0` (38,821) |
| `MsgData[].TalkFaceType` |  | 38,821 | 2 | `0` | `1` | `0` (20,488), `1` (18,333) |
| `MsgData[].VoiceReqNo` |  | 38,821 | 68 | `-1` | `67` | `-1` (37,638), `0` (199), `1` (176) |
| `NameDispOff` |  | 29,950 | 2 |  |  | `false` (28,956), `true` (994) |
| `NpcId` |  | 29,950 | 588 | `0` | `9011` | `0` (17,765), `5` (529), `7100` (456) |
| `NpcName.En` |  | 12,185 | 549 |  |  | `"Leo"` (529), `"Partner Pawn"` (456), `"Joseph"` (428) |
| `NpcName.Jp` |  | 12,185 | 549 |  |  | `"Leo"` (529), `"Partner Pawn"` (456), `"Joseph"` (428) |
| `GroupTypeName` |  | 29,777 | 44 |  |  | `"MSG_GROUP_TYPE_NONE"` (27,597), `"MSG_GROUP_TYPE_NORMAL"` (970), `"MSG_GROUP_TYPE_REV_FINAL"` (460) |
| `MsgData` |  | 5 | 1 |  |  | `[]` (5) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `MsgData` | 38,821 |
| `MsgGroup` | 29,950 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/clankyoten/ui/00_message/pawn/clan/ppm001.mss`.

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

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md), [Pawns](../../../explanation/features/pawns.md), [NPCs and dialogue](../../../explanation/features/npcs.md) and [Events, cutscenes and the scenario](../../../explanation/features/events.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/clankyoten/ui/00_message/pawn/clan/ppm001.mss.json`](/client/02030004-v2/clankyoten/ui/00_message/pawn/clan/ppm001.mss.json).
