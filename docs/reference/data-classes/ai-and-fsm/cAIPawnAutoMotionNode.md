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
| 0x8 | `mMotType` | `u32` |  |  |
| 0xc | `mGroupNo` | `u32` |  |  |
| 0x10 | `mGroupSelectType` | `u32` |  |  |
| 0x14 | `mWaitMoveType` | `u32` |  |  |
| 0x18 | `mBeginMinFrame` | `f32` |  |  |
| 0x1c | `mBeginMaxFrame` | `f32` |  |  |
| 0x20 | `mEnableSituation` | `cAIPawnTalkMotSituationFlag` | 4 |  |
| 0x24 | `mEMotActionNo` | `u32` |  |  |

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
