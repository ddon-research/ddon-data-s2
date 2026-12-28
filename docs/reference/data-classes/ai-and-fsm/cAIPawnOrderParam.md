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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAIPawnOrderParam` records: 43 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 43 | 43 | `0` | `44` | `0` (1), `1` (1), `10` (1) |
| `mOrderType` | 0xc | 43 | 4 | `0` | `3` | `1` (36), `2` (5), `0` (1) |
| `mOrderGroup` | 0x10 | 43 | 2 | `1` | `2` | `1` (38), `2` (5) |
| `mOrderCategory` | 0x14 | 43 | 5 | `1` | `5` | `2` (17), `1` (12), `3` (8) |
| `mEnableFrame` | 0x18 | 43 | 5 | `600` | `27000` | `27000` (18), `1800` (10), `9000` (8) |
| `mOrderSpID` | 0x1c | 43 | 3 | `0` | `2` | `0` (41), `1` (1), `2` (1) |
| `mOrderAttrFlag` | 0x20 | 43 | 29 | `0` | `75497608` | `164360` (8), `50463112` (4), `147530` (3) |
| `mOrderAttrActID` | 0x24 | 43 | 7 | `0` | `3562771128` | `3452816845` (34), `0` (3), `3562771128` (2) |
| `mActionCancelFlag` | 0x38 | 43 | 3 | `2` | `8` | `2` (38), `4` (4), `8` (1) |

## Where the code reads it

- `cPawnActInterActNo::checkEndCheckSpAttract` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActNo::endWaitSpCatapultJump` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPrioThkCmd::isEnableActInterSupportSameElemWithOrder` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetActInter::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetOrder::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetOrder::findPawnAIAction` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cpPawnThink::isPawnOrderEnd` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderFailed` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderResetAction` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetOn` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::movePawnOrder` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::movePrioThinkErosionRescue` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::updateEnableActInterface` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `execPrioThinkCore` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `isAIPawnOrderAttrGroupFlg` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `rAIPawnOrder::loadCore` (`recompilation/src/DD_ONLINE/prog/rAIPawnOrder.cpp`)
- `rAIPawnOrder::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnOrder.cpp`)
- `rTbl2<cAIPawnOrderParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rAIPawnOrder.cpp`)
- `sAIPawnSys::getPawnOrderFormId` (`recompilation/src/DD_ONLINE/prog/sAIPawnSys.cpp`)
- `sAIPawnSys::reqPawnOrder` (`recompilation/src/DD_ONLINE/prog/sAIPawnSys.cpp`)
- `sAIPawnSys::sendPawnOrder` (`recompilation/src/DD_ONLINE/prog/sAIPawnSys.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAIPawnOrder`, which the export leaves out

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAIPawnOrder`](../../resource-classes/ai-and-fsm/rAIPawnOrder.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

## Sample

A file of [`rAIPawnOrder`](../../resource-classes/ai-and-fsm/rAIPawnOrder.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/pw_odr.pao.json`](/client/02030004-v2/game_common/pw/pw_odr.pao.json).
