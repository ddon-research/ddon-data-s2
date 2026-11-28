---
status: reconstructed
---

# rAIPawnAutoMotionTbl

The motions a pawn plays on its own while talking or idle: each row a motion type and group, a selection and wait rule, a start-frame window and the situations it is allowed in *(inferred from the members and the file name `talk_m`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pam` |
| Version | none checked by the load; client build 02020005 (the load reads two `u32` words, named `magic` and `version` in DWARF, without comparing them) |
| DTI id | `0x31a95c86` |
| Base chain | `rAIPawnAutoMotionTbl : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| Status | whole |

## Inner workings

`rAIPawnAutoMotionTbl::load` (0x63f460) wraps the stream in a 4,096-byte `MtDataReader`, reads two `u32` words and then `nDDOIO::readMtArray(r, mArray)`: a count and that many `cAIPawnAutoMotionNode` records into `mArray` (0x70). Each record holds `mMotType`, `mGroupNo`, `mGroupSelectType`, `mWaitMoveType` (`u32`), `mBeginMinFrame` and `mBeginMaxFrame` (`f32`), `mEnableSituation` (`cAIPawnTalkMotSituationFlag`) and `mEMotActionNo`. The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/game_common/pw/talk_m.pam` (1,668 bytes): 46 records in the extractor's `AipawnAutoMotionNodeList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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
