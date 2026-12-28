# `nDDOUtility::cBitSet<128>`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nDDOUtility::cBitSet<128>` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nDDOUtility.h` |
| Held by | `aStage::mLocationFlag`, `cAIPawnEmNode::mDisableAttrFlag`, `cAIPawnEmNode::mWeakAttrFlag`, `cAIPawnOrderParam::mOrderAttrActGroup`, `cPawnAIAction::mGroup` |
| Reached from | [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md), [`rAIPawnOrder`](../../resource-classes/ai-and-fsm/rAIPawnOrder.md), [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md), [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mBit` | `u32[4]` |  | The bits, 32 to a word; this set holds 128. |

## Values

The reconstruction's own `load` ran over 405 files of the resource classes that hold `nDDOUtility::cBitSet<128>`; no value of `nDDOUtility::cBitSet<128>` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPawnAIAction::findActInterfaceFromGroup` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::isActInterGroup` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::load` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPrioThkCmd::addEnableActID` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportSameElemWithOrder` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `convAIPawnElementGroupFlagToEnum` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `convertAIPawnActGroupOCDToOcd` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `convertAIPawnActGroupToOcd` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `cpPawnThink::isPawnOrderResetAction` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetPowerDn` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetPowerDnOcd` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetPowerUp` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::updateEnableActInterface` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `isAIPawnOrderAttrGroupFlg` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `rAIPawnEmParam::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnEmParam.cpp`)
- `rAIPawnOrder::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnOrder.cpp`)
- `sCaplinkManager::isContentDisp` (`recompilation/src/DD_ONLINE/prog/sCaplinkManager.cpp`)
- `setTargetEnemyWeakGroupFlg` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `setTargetEnemyWeakGroupFlg` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)

## Related

- The resource classes: [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md), [`rAIPawnOrder`](../../resource-classes/ai-and-fsm/rAIPawnOrder.md), [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md), [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.pep.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.pep.json).
