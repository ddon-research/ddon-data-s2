---
status: reconstructed
---

# rAIPawnAutoMotionTbl

The motions a [pawn](../../glossary.md#pawn) plays on its own while talking or idle: each row a motion type and group, a selection and wait rule, a start-frame window and the situations it is allowed in *([inferred](../../glossary.md#inferred) from the members and the file name `talk_m`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pam` |
| Version | none checked by the load; client build 02020005 (the load reads two `u32` words, named `magic` and `version` in [DWARF](../../glossary.md#dwarf), without comparing them) |
| [DTI](../../glossary.md#dti) id | `0x31a95c86` |
| [Base chain](../../glossary.md#base-chain) | `rAIPawnAutoMotionTbl : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h`](/recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rAIPawnAutoMotionTbl::load` (0x63f460) wraps the stream in a 4,096-byte `MtDataReader`, reads two `u32` words and then `nDDOIO::readMtArray(r, mArray)`: a count and that many `cAIPawnAutoMotionNode` records into `mArray` (0x70). Each record holds `mMotType`, `mGroupNo`, `mGroupSelectType`, `mWaitMoveType` (`u32`), `mBeginMinFrame` and `mBeginMaxFrame` (`f32`), `mEnableSituation` (`cAIPawnTalkMotSituationFlag`) and `mEMotActionNo`. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/game_common/pw/talk_m.pam` (1,668 bytes): 46 records in the extractor's `AipawnAutoMotionNodeList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `AutoMotionGroupSelectType` | "AIPAWN_AUTOMOT_GROUP_SEL_DEFAULT" | "AIPAWN_AUTOMOT_GROUP_SEL_DEFAULT" | "AIPAWN_AUTOMOT_GROUP_SEL_DEFAULT" | "AIPAWN_AUTOMOT_GROUP_SEL_DEFAULT" | "AIPAWN_AUTOMOT_GROUP_SEL_DEFAULT" |
| `AutoMotionGroupType` | "AIPAWN_AUTOMOT_GROUP_GREET" | "AIPAWN_AUTOMOT_GROUP_BOW" | "AIPAWN_AUTOMOT_GROUP_SALUTE" | "AIPAWN_AUTOMOT_GROUP_WELCOME" | "AIPAWN_AUTOMOT_GROUP_NOD" |
| `AutoMotionType` | "AIPAWN_AUTOMOT_TYPE_GREET" | "AIPAWN_AUTOMOT_TYPE_GREET" | "AIPAWN_AUTOMOT_TYPE_NONE" | "AIPAWN_AUTOMOT_TYPE_GREET" | "AIPAWN_AUTOMOT_TYPE_JOY" |
| `BeginMaxFrame` | 180 | 180 | 180 | 180 | 180 |
| `BeginMinFrame` | 120 | 120 | 120 | 120 | 120 |
| `EmotActionNo` | 242 | 243 | 242 | 246 | 247 |
| `EnableSituation` | [2] | [2] | [0] | [2] | [926] |
| `EnableSituationTypes` | ["AIPAWN_AUTOMOT_SITUATION_PARTY"] | ["AIPAWN_AUTOMOT_SITUATION_PARTY"] | ["AIPAWN_AUTOMOT_SITUATION_NONE"] | ["AIPAWN_AUTOMOT_SITUATION_PARTY"] | ["AIPAWN_AUTOMOT_SITUATION_PARTY", "AIPAWN_AUTOMOT_SITUATION_QUEST_SUCCESS", "AIPAWN_AUTOMOT_SITUATION_RANKIN", "AIPAWN_AUTOMOT_SITUATION_JOB_LVUP", …] (7) |

The first 8 of 12 members.

## Data model

Pawns gesture on their own: they greet, bow, cheer or sulk when a [quest](../../glossary.md#quest) succeeds, a job levels up or the party waits in the [lobby](../../glossary.md#lobby). Each entry of this table is one such gesture, the group it belongs to, whether it is for male or female pawns, and the window of frames in which it may start. The situation and gesture names come from ddon-extractor; DWARF gives the field names only. *(inferred)*

<!-- data-model:generated begin -->
The classes `rAIPawnAutoMotionTbl` holds its data in: 4 types with 9 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAIPawnAutoMotionTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAIPawnAutoMotionNode`](../../data-classes/ai-and-fsm/cAIPawnAutoMotionNode.md) | A gesture a pawn makes on its own, with the situations that allow it. *(inferred)* | `cAIResource` | 8 |
| `rAIPawnAutoMotionTbl::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAIPawnAutoMotionTbl`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<cAIPawnAutoMotionNode>` | 32 | The gestures, one `cAIPawnAutoMotionNode` each. |

### Nested types

#### `rAIPawnAutoMotionTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIPawnAutoMotionNode` | 8 | 40 | [`cAIPawnAutoMotionNode`](../../data-classes/ai-and-fsm/cAIPawnAutoMotionNode.md) |
| `cAIResource` | 0 | 8 | [`cAIResource`](../../data-classes/ai-and-fsm/cAIResource.md) |
| `nDDOUtility::cBitSet<10>` | 1 | 4 | [`nDDOUtility::cBitSet<10>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-10.md) |

### Readers

- `cAIFSM::Core::ClearTransitionFromAllOnceParam::MyDTI::newInstance` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cPawnAIAction::isEnableActInterPre` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::load` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cpPawnThink::updateEnableActInterface` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `sAIPawnTalkMgr::getPawnTalkMotionGroup` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::initGame` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::lotAIPawnTalkMotioin` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::lotAIPawnTalkWaitFrame` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::lotPawnTalkMotNode` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::searchAIPawnTalkMotion` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::searchAIPawnTalkWordNode` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAIPawnAutoMotionTbl`, which the export leaves out
- `updatePawnAIActComCheckFlag` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 46 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 46 | 46 | 46 | 46 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/*.pam` | 1 | 46 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AutoMotionGroupSelectType` |  | 46 | 1 |  |  | `"AIPAWN_AUTOMOT_GROUP_SEL_DEFAULT"` (46) |
| `AutoMotionGroupType` |  | 46 | 42 |  |  | `"AIPAWN_AUTOMOT_GROUP_DANCE"` (2), `"AIPAWN_AUTOMOT_GROUP_RELAX"` (2), `"AIPAWN_AUTOMOT_GROUP_SLEEP"` (2) |
| `AutoMotionType` |  | 46 | 5 |  |  | `"AIPAWN_AUTOMOT_TYPE_NONE"` (22), `"AIPAWN_AUTOMOT_TYPE_JOY"` (10), `"AIPAWN_AUTOMOT_TYPE_GREET"` (7) |
| `BeginMaxFrame` |  | 46 | 3 | `180.0` | `600.0` | `180.0` (28), `300.0` (16), `600.0` (2) |
| `BeginMinFrame` |  | 46 | 3 | `120.0` | `300.0` | `120.0` (28), `210.0` (16), `300.0` (2) |
| `EmotActionNo` |  | 46 | 34 | `242` | `353` | `242` (12), `290` (2), `243` (1) |
| `EnableSituation` |  | 46 | 13 |  |  | `[0]` (12), `[2]` (9), `[384]` (6) |
| `EnableSituationTypes` |  | 46 | 13 |  |  | `["AIPAWN_AUTOMOT_SITUATION_NONE"]` (12), `["AIPAWN_AUTOMOT_SITUATION_PARTY"]` (9), `["AIPAWN_AUTOMOT_SITUATION_WAIT_LOBBY", "AIPAWN_AUTOMOT_SITUATION_WAIT_STAGE"]` (6) |
| `GroupNo` |  | 46 | 42 | `2` | `43` | `35` (2), `36` (2), `38` (2) |
| `GroupSelectType` |  | 46 | 1 | `1` | `1` | `1` (46) |
| `MotType` |  | 46 | 5 | `0` | `4` | `0` (22), `2` (10), `1` (7) |
| `WaitMoveType` |  | 46 | 6 | `0` | `5` | `0` (22), `2` (11), `1` (7) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AIPawnAutoMotionNode` | 46 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/pw/talk_m.pam`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

The word table beside it is [rAIPawnAutoWordTbl](rAIPawnAutoWordTbl.md) (same header; its rows name a `mLinkAutoMotionType`).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/talk_m.pam` | 1,668 | `game_common/pw` |
| `game_common.arc:pw\talk_m` | 360 packed, 1,668 unpacked | `.` |

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/talk_m.pam.json`](/client/02030004-v2/game_common/pw/talk_m.pam.json).
