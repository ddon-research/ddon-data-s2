# `cAIPawnAutoMotionNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIPawnAutoMotionNode : cAIResource : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h` |
| Held by | `rAIPawnAutoMotionTbl::mArray` |
| Reached from | [`rAIPawnAutoMotionTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMotType` | `u32` |  | The kind of gesture: none, greet, joy, shout, pray (ddon-extractor's `AIPawnAutoMotionType`, values 0 to 7). *(inferred)* |
| 0xc | `mGroupNo` | `u32` |  | The gesture group, one of ddon-extractor's `AIPawnAutoMotionGroupType` (greet, bow, salute, nod, cry, laugh and 26 more). *(inferred)* |
| 0x10 | `mGroupSelectType` | `u32` |  | Which pawns the entry is for: default, man or woman (ddon-extractor's `AIPawnAutoMotionGroupSelectType`). *(inferred)* |
| 0x14 | `mWaitMoveType` | `u32` |  | Whether the pawn waits or moves while it gestures. *(inferred: the name)* |
| 0x18 | `mBeginMinFrame` | `f32` |  | The earliest frame at which the gesture may begin. *(inferred: the name)* |
| 0x1c | `mBeginMaxFrame` | `f32` |  | The latest frame at which the gesture may begin. *(inferred: the name)* |
| 0x20 | `mEnableSituation` | `cAIPawnTalkMotSituationFlag` | 4 | The situations that allow the gesture (`cAIPawnTalkMotSituationFlag`): party, quest success, rank-in, job level-up, quest failed, player dead, waiting in the lobby or stage, battle end (ddon-extractor's `AIPawnAutoMotionSituationType`). *(inferred)* |
| 0x24 | `mEMotActionNo` | `u32` |  | The emote action number the pawn plays. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cAIPawnAutoMotionNode`; no value of `cAIPawnAutoMotionNode` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rAIPawnAutoMotionTbl::getData` (`recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.cpp`)
- `rAIPawnAutoMotionTbl::isMatchMotType` (`recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.cpp`)
- `sAIPawnTalkMgr::getPawnTalkMotionGroup` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::lotAIPawnTalkMotioin` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::lotAIPawnTalkWaitFrame` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::lotPawnTalkMotNode` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::searchAIPawnTalkMotion` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAIPawnAutoMotionTbl`, which the export leaves out

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAIPawnAutoMotionTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIPawnAutoMotionTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/talk_m.pam.json`](/client/02030004-v2/game_common/pw/talk_m.pam.json).
