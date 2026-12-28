---
status: reconstructed
---

# rPawnQuestTalk

What [pawns](../../glossary.md#pawn) say about a [quest](../../glossary.md#quest): per message group, its message type, response type and the personality it belongs to; one file per quest and one for the player's room *([inferred](../../glossary.md#inferred) from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pqt` |
| Version | 1: `u32` at 0x4 after the magic `PQT\0` (0x545150); 1 in 58 of 58 files |
| [DTI](../../glossary.md#dti) id | `0x40aea00f` |
| [Base chain](../../glossary.md#base-chain) | `rPawnQuestTalk : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPawnQuestTalk.h`](/recompilation/src/DD_ONLINE/prog/rPawnQuestTalk.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 58 loose; 58 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 58 of 58 files |
| Save | own 58 of 58 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rPawnQuestTalk::load` (0x6b53b0) reads the magic and the version (either wrong returns false), then `mTalkDataList` (0x70) with `nDDOIO::readMtArray`: a count and that many `cTalkData` (`mGroupSerial`, `u32`; `mMsgType`, `mResType`, `mParsonality`, `u8`). `rPawnQuestTalk::save` (0x6b5460, a [recorded body](../../glossary.md#recorded-body)) writes the magic, 1, the count and each entry's `save`.

## Sample values

`nativePC/rom/MyRoom/etc/npc/PawnQuestTalk.pqt` (628 bytes): 88 records in the extractor's `PawnQuestTalk` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `GroupSerial` | `MsgType` | `MsgTypeName` | `Personality` | `PersonalityType` | `ResType` | `ResTypeName` |
| --- | --- | --- | --- | --- | --- | --- |
| 2671 | 1 | "MSGTYPE_BATTLE_ORDER" | 1 | "AIPAWN_PERSONALITY_NORMAL" | 0 | "RESTYPE_PAWN_STAGE" |
| 2672 | 2 | "MSGTYPE_BATTLE_NO_ORDER" | 1 | "AIPAWN_PERSONALITY_NORMAL" | 0 | "RESTYPE_PAWN_STAGE" |
| 2673 | 3 | "MSGTYPE_BATTLE_TALK" | 1 | "AIPAWN_PERSONALITY_NORMAL" | 0 | "RESTYPE_PAWN_STAGE" |
| 2674 | 5 | "MSGTYPE_DELIVER_ORDER" | 1 | "AIPAWN_PERSONALITY_NORMAL" | 0 | "RESTYPE_PAWN_STAGE" |
| 2675 | 6 | "MSGTYPE_DELIVER_NO_ORDER" | 1 | "AIPAWN_PERSONALITY_NORMAL" | 0 | "RESTYPE_PAWN_STAGE" |

## Data model

What pawns say during quests: groups of messages, each for a moment of battle (ddon-extractor's names: an order given, no order, battle talk) and a pawn personality, with the message group's serial; 58 files.

<!-- data-model:generated begin -->
The classes `rPawnQuestTalk` holds its data in: 3 types with 4 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPawnQuestTalk.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rPawnQuestTalk::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rPawnQuestTalk::cTalkData` | One group of pawn lines for a quest situation: 88 in `PawnQuestTalk.pqt`, 58 files. | `MtObject` | 4 |
| `rPawnQuestTalk::cTalkData::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rPawnQuestTalk`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mTalkDataList` | `rPawnQuestTalk::TalkDataArray` | 32 | The groups. |

### Nested types

#### `rPawnQuestTalk::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rPawnQuestTalk::cTalkData`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGroupSerial` | `u32` |  | The serial of the message group the pawn speaks (2671 …). *(inferred: the name)* |
| 0xc | `mMsgType` | `u8` |  | When the line is spoken (`MSGTYPE_BATTLE_ORDER`, `MSGTYPE_BATTLE_NO_ORDER`, `MSGTYPE_BATTLE_TALK`, …; the enum on this page). |
| 0xd | `mResType` | `u8` |  | Where the messages come from (`RESTYPE_PAWN_STAGE`, …). |
| 0xe | `mParsonality` | `u8` |  | The pawn personality the group is for (`AIPAWN_PERSONALITY_NORMAL`, …). |

#### `rPawnQuestTalk::cTalkData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rPawnQuestTalk::MSGTYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MSGTYPE_BATTLE_ORDER_UI` | 0 |  |
| `MSGTYPE_BATTLE_ORDER` | 1 |  |
| `MSGTYPE_BATTLE_NO_ORDER` | 2 |  |
| `MSGTYPE_BATTLE_TALK` | 3 |  |
| `MSGTYPE_DELIVER_ORDER_UI` | 4 |  |
| `MSGTYPE_DELIVER_ORDER` | 5 |  |
| `MSGTYPE_DELIVER_NO_ORDER` | 6 |  |
| `MSGTYPE_DELIVER_DELIVER` | 7 |  |
| `MSGTYPE_DELIVER_NO_DELIVER` | 8 |  |
| `MSGTYPE_PHOTO_ORDER_UI` | 9 |  |
| `MSGTYPE_PHOTO_ORDER` | 10 |  |
| `MSGTYPE_PHOTO_NO_ORDER` | 11 |  |
| `MSGTYPE_PHOTO_TALK` | 12 |  |
| `MSGTYPE_PHOTO_CLEAR` | 13 |  |

#### `rPawnQuestTalk::RESTYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RESTYPE_PAWN_STAGE` | 0 |  |
| `RESTYPE_QUEST` | 1 |  |

### Readers

- `cQuestResourceManager::cQuestResource::loadResource` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::getPawnQuestTalk` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cTalkStatePawnQuest::getTalkData` (`recompilation/src/DD_ONLINE/prog/cTalkStatePawnQuest.cpp`)
- `cTalkStatePawnQuest::initialize` (`recompilation/src/DD_ONLINE/prog/cTalkStatePawnQuest.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 544 records in 58 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 58 | 544 | 8 | 8 | 88 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/quest/q#/quest/#/*.pqt` | 57 | 456 |
| `nativePC/rom/MyRoom/etc/npc/*.pqt` | 1 | 88 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `GroupSerial` |  | 544 | 544 | `2671` | `21050` | `20086` (1), `20088` (1), `20089` (1) |
| `MsgType` |  | 544 | 13 | `1` | `13` | `9` (408), `4` (48), `1` (8) |
| `MsgTypeName` |  | 544 | 13 |  |  | `"MSGTYPE_PHOTO_ORDER_UI"` (408), `"MSGTYPE_DELIVER_ORDER_UI"` (48), `"MSGTYPE_BATTLE_NO_ORDER"` (8) |
| `Personality` |  | 544 | 8 | `1` | `8` | `1` (68), `2` (68), `3` (68) |
| `PersonalityType` |  | 544 | 8 |  |  | `"AIPAWN_PERSONALITY_ACTIVE"` (68), `"AIPAWN_PERSONALITY_COOL"` (68), `"AIPAWN_PERSONALITY_NORMAL"` (68) |
| `ResType` |  | 544 | 2 | `0` | `1` | `1` (456), `0` (88) |
| `ResTypeName` |  | 544 | 2 |  |  | `"RESTYPE_QUEST"` (456), `"RESTYPE_PAWN_STAGE"` (88) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `TalkData` | 544 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/etc/npc/PawnQuestTalk.pqt`.

<!-- data-model:statistics end -->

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

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/PawnQuestTalk.pqt.json`](/client/02030004-v2/MyRoom/etc/npc/PawnQuestTalk.pqt.json).
