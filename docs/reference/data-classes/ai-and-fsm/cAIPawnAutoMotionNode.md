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

No `cAIPawnAutoMotionNode` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIPawnAutoMotionNode::MyDTI::newInstance` (`shared/rAIPawnAutoWordTbl.cpp`)
- `nDDOIO::readMtArray` (`shared/rAIPawnAutoWordTbl.cpp`)
- `rAIPawnAutoMotionTbl::getData` (`shared/rAIPawnAutoWordTbl.cpp`)
- `sAIPawnTalkMgr::lotAIPawnTalkMotioin` (`shared/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::lotAIPawnTalkWaitFrame` (`shared/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::lotPawnTalkMotNode` (`shared/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::searchAIPawnTalkMotion` (`shared/sAIPawnTalkMgr.cpp`)
- `save` (`derived/rAIPawnAutoMotionTbl.save.cpp`)
- `~MtTypedArray` (`shared/rAIPawnAutoWordTbl.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIPawnAutoMotionTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md)

<!-- data-model:generated end -->
