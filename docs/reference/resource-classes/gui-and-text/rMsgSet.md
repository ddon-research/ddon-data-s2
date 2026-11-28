---
status: reconstructed
---

# rMsgSet

A conversation script: groups of messages, each group naming its speaker (NPC) and each message pointing into a message package by index, with its display type and time, motion, voice and face; used for quests, pawn talk and NPC dialogue *(inferred from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mss` |
| Version | 3 (`DATA_VERSION`): `u16` at 0x4 after the magic `mgst` (`MAGIC`); 3 in 64 of 64 sampled files |
| DTI id | `0x133917ba` |
| Base chain | `rMsgSet : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rMsgSet.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 4,655 loose; 4,655 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 4,655 of 4,655 |
| Save | own 4,655 of 4,655 |
| Status | whole |

## Inner workings

`rMsgSet::load` (0x6a5580, a recorded body) reads the magic (`u32`) and the version (`u16`), then the total group and message counts. It allocates one block for all groups and messages (`mpNativeMsgGroupArray`, `mpNativeMsgDataArray`), constructs them in place, and sizes `mArray` (0x70). For each group slot it reads one byte: 0 leaves the slot empty; otherwise `cMsgGroup::load` reads the group (`mGroupSerial`, `mGroupType`, `mNpcId`, `mGroupNameSerial`, `mNameDispOff`) and its messages from the preallocated pool. Each `cMsgData` holds `mMsgSerial`, `mGmdIndex` (the message's index in its [rGUIMessage](rGUIMessage.md) package *(inferred from the name)*), `mMsgType`, `mJumpGroupSerial`, `mDispType`, `mDispTime`, `mSetMotion`, `mVoiceReqNo` and `mTalkFaceType`.

`rMsgSet::save` (0x6a5a50) writes the magic and version, counts the groups and messages present, writes both totals, then per slot a 0 byte for an empty one or a 1 byte and the group's `save`.

## Sample values

`nativePC/rom/clankyoten/ui/00_message/pawn/clan/ppm001.mss` (1,022 bytes): 18 records in the extractor's `NativeMsgGroupArray` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `GroupNameSerial` | `GroupSerial` | `GroupType` | `MsgData` | `NameDispOff` | `NpcId` | `NpcName` | `GroupTypeName` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 19911 | 68 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |
| 0 | 19912 | 69 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |
| 0 | 19913 | 70 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |
| 0 | 19914 | 71 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |
| 0 | 19915 | 72 | [1 entry] | false | 5118 | {En: "クラン自分ポーン_ノーマル〈1003〉", Jp: "クラン自分ポーン_ノーマル〈1003〉"} | "" |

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
