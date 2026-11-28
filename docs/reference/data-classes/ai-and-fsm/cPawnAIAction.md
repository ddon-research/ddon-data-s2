# `cPawnAIAction`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPawnAIAction : cAIResource : MtObject` |
| Size | 176 bytes (0xb0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPawnAI.h` |
| Reached from | [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPawnActID` | `u32` |  |  |
| 0xc | `mGroup` | `cAIPawnActionGroupFlag` | 16 |  |
| 0x1c | `mLifeFrame` | `f32` |  |  |
| 0x20 | `mStandOffFrame` | `f32` |  |  |
| 0x28 | `mpActInters` | `MtTypedArray<cPawnAIActInter>` | 32 |  |
| 0x48 | `mPawnAIActComCtrlFlag` | `cPawnAIActComCtrlFlag` | 4 |  |
| 0x4c | `mPawnAIActComCtrlOrderID` | `u32` |  |  |
| 0x50 | `mPawnAIActCancelFlag` | `cPawnAIActCancelFlag` | 4 |  |
| 0x54 | `mEnableJobFlag` | `u32` |  |  |
| 0x58 | `mPawnAIActComEnableFlag` | `cPawnAIActComCheckFlag` | 4 |  |
| 0x5c | `mPawnAIActComDisableFlag` | `cPawnAIActComCheckFlag` | 4 |  |
| 0x60 | `mUseRate` | `s32` |  |  |
| 0x64 | `mUseRangeMin` | `f32` |  |  |
| 0x68 | `mUseRangeMax` | `f32` |  |  |
| 0x6c | `mEnableJobCharge` | `u32` |  |  |
| 0x70 | `mProperTargetType` | `u32` |  |  |
| 0x74 | `mStaminaRateMin` | `f32` |  |  |
| 0x78 | `mStaminaRateMax` | `f32` |  |  |
| 0x7c | `mUseRateFromStaminaVeryLow` | `f32` |  |  |
| 0x80 | `mUseRateFromStaminaLow` | `f32` |  |  |
| 0x84 | `mUseRateFromStaminaMiddleLow` | `f32` |  |  |
| 0x88 | `mUseRateFromStaminaMiddleHigh` | `f32` |  |  |
| 0x8c | `mUseRateFromStaminaHigh` | `f32` |  |  |
| 0x90 | `mUseRateFromStaminaVeryHigh` | `f32` |  |  |
| 0x94 | `mSupportHpRateMin` | `f32` |  |  |
| 0x98 | `mSupportHpRateMax` | `f32` |  |  |
| 0x9c | `mSupportPawnActFlag` | `cAIPawnActSupportFlag` | 8 |  |
| 0xa4 | `mAIPawnGroupThinkID` | `u32` |  |  |
| 0xa8 | `mJustRangeActNo` | `s32` |  |  |
| 0xac | `mJustRangeJob` | `s32` |  |  |

## Where the code reads it

- `allocData` (`shared/rPawnAI.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cPrioThkCmd::addEnableActID` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmd::calcDoAction` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmd::getProperTarget` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportAfter` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportNearEm` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportPartyNoElmC` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportPartyNoEnchant` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportPre` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportSameElemWithOrder` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdRetOrder::findPawnAIAction` (`shared/rPriorityThink.cpp`)
- `cpPawnThink::isPawnOrderTargetCure` (`rPawnAIAction/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetEnchant` (`rPawnAIAction/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetOn` (`rPawnAIAction/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetPowerDn` (`rPawnAIAction/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetPowerDnOcd` (`rPawnAIAction/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetPowerUp` (`rPawnAIAction/cpPawnThink.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rPawnAI.cpp`)
- `getDataNum` (`shared/rPawnAI.cpp`)
- `load` (`shared/rPawnAI.cpp`)
- `loadCore` (`shared/rPawnAI.cpp`)
- `rPawnAIAction::loadCore` (`shared/rPawnAI.cpp`)
- `rPawnAIAction::loadData` (`shared/rPawnAI.cpp`)
- and 2 more

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md)

<!-- data-model:generated end -->
