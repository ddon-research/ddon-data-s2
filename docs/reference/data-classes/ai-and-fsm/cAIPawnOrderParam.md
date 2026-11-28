# `cAIPawnOrderParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIPawnOrderParam : cAIResource : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnOrder.h` |
| Reached from | [`rAIPawnOrder`](../../resource-classes/ai-and-fsm/rAIPawnOrder.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mID` | `u32` |  |  |
| 0xc | `mOrderType` | `u32` |  |  |
| 0x10 | `mOrderGroup` | `u32` |  |  |
| 0x14 | `mOrderCategory` | `u32` |  |  |
| 0x18 | `mEnableFrame` | `f32` |  |  |
| 0x1c | `mOrderSpID` | `u32` |  |  |
| 0x20 | `mOrderAttrFlag` | `u32` |  |  |
| 0x24 | `mOrderAttrActID` | `u32` |  |  |
| 0x28 | `mOrderAttrActGroup` | `cAIPawnActionGroupFlag` | 16 |  |
| 0x38 | `mActionCancelFlag` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rAIPawnOrder.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAIPawnOrderParam::MyDTI::newInstance` (`shared/rAIPawnOrder.cpp`)
- `cPrioThkCmdRetOrder::findPawnAIAction` (`shared/rPriorityThink.cpp`)
- `cpPawnThink::isPawnOrderTargetOn` (`rPawnAIAction/cpPawnThink.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAIPawnOrder.cpp`)
- `getDataNum` (`shared/rAIPawnOrder.cpp`)
- `load` (`shared/rAIPawnOrder.cpp`)
- `loadCore` (`shared/rAIPawnOrder.cpp`)
- `rAIPawnOrder::loadCore` (`shared/rAIPawnOrder.cpp`)
- `rAIPawnOrder::loadData` (`shared/rAIPawnOrder.cpp`)
- `sAIPawnSys::getPawnOrderFormId` (`shared/sAIPawnSys.cpp`)
- `save` (`derived/rAIPawnOrder.save.cpp`)
- `~rTbl2` (`shared/rAIPawnOrder.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIPawnOrder`](../../resource-classes/ai-and-fsm/rAIPawnOrder.md)

<!-- data-model:generated end -->
