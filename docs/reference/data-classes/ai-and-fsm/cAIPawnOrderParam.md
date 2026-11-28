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
| 0x8 | `mID` | `u32` |  | The order's id. *(inferred: the name)* |
| 0xc | `mOrderType` | `u32` |  | The kind of order a player gives a pawn (come, go, wait, help). *(inferred: the name; the four orders are the game's pawn commands)* |
| 0x10 | `mOrderGroup` | `u32` |  | The order's group. *(inferred: the name)* |
| 0x14 | `mOrderCategory` | `u32` |  | The order's category. *(inferred: the name)* |
| 0x18 | `mEnableFrame` | `f32` |  | For how many frames the order stays in force. *(inferred: the name)* |
| 0x1c | `mOrderSpID` | `u32` |  | A special order id (ddon-extractor's `AIPawnOrderSpType`). *(inferred)* |
| 0x20 | `mOrderAttrFlag` | `u32` |  | The order's attribute flags. *(inferred: the name)* |
| 0x24 | `mOrderAttrActID` | `u32` |  | An action id tied to the attribute. *(inferred: the name)* |
| 0x28 | `mOrderAttrActGroup` | `cAIPawnActionGroupFlag` | 16 | The pawn action groups the order allows or calls (`cAIPawnActionGroupFlag`). *(inferred: the name)* |
| 0x38 | `mActionCancelFlag` | `u32` |  | Which running actions the order cancels. *(inferred: the name)* |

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
