# `cAIPawnAutoWordNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIPawnAutoWordNode : cAIResource : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h` |
| Reached from | [`rAIPawnAutoWordTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoWordTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAutoWordSituationID` | `u32` |  |  |
| 0xc | `mAutoCommonSituationID` | `u32` |  |  |
| 0x10 | `mLinkAutoMotionType` | `u32` |  |  |
| 0x14 | `mPersonalityMsgNos` | `cAIPawnAutoWordNode::cPersonalityMsgNos` |  |  |
| 0x38 | `mPersonalitySndNos` | `cAIPawnAutoWordNode::cPersonalityMsgNos` |  |  |

## Where the code reads it

- `allocData` (`shared/rAIPawnAutoWordTbl.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAIPawnAutoWordNode::MyDTI::newInstance` (`shared/rAIPawnAutoWordTbl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAIPawnAutoWordTbl.cpp`)
- `getDataNum` (`shared/rAIPawnAutoWordTbl.cpp`)
- `load` (`shared/rAIPawnAutoWordTbl.cpp`)
- `loadCore` (`shared/rAIPawnAutoWordTbl.cpp`)
- `rAIPawnAutoWordTbl::loadData` (`shared/rAIPawnAutoWordTbl.cpp`)
- `sAIPawnTalkMgr::searchAIPawnTalkWordNode` (`shared/sAIPawnTalkMgr.cpp`)
- `save` (`derived/rAIPawnAutoWordTbl.save.cpp`)
- `~MtTypedArray` (`shared/sAIPawnTalkMgr.cpp`)
- `~rTbl2` (`shared/rAIPawnAutoWordTbl.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIPawnAutoWordTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoWordTbl.md)

<!-- data-model:generated end -->
