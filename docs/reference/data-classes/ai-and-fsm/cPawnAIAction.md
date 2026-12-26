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
| 0x8 | `mPawnActID` | `u32` |  | The pawn action's id. *(inferred: the name)* |
| 0xc | `mGroup` | `cAIPawnActionGroupFlag` | 16 | The action groups the action belongs to (`cAIPawnActionGroupFlag`). *(inferred: the name)* |
| 0x1c | `mLifeFrame` | `f32` |  | How many frames the action lasts at most. *(inferred: the name)* |
| 0x20 | `mStandOffFrame` | `f32` |  | How many frames the pawn waits before it may use the action again. *(inferred: the name)* |
| 0x28 | `mpActInters` | `MtTypedArray<cPawnAIActInter>` | 32 | The interruptions that can break into the action (`cPawnAIActInter`). *(inferred: the name)* |
| 0x48 | `mPawnAIActComCtrlFlag` | `cPawnAIActComCtrlFlag` | 4 | Command control flags (`cPawnAIActComCtrlFlag`). *(inferred)* |
| 0x4c | `mPawnAIActComCtrlOrderID` | `u32` |  | The order id the command control answers to. *(inferred: the name)* |
| 0x50 | `mPawnAIActCancelFlag` | `cPawnAIActCancelFlag` | 4 | What cancels the action (`cPawnAIActCancelFlag`). *(inferred)* |
| 0x54 | `mEnableJobFlag` | `u32` |  | The jobs that may use the action, one bit per job. *(inferred: the name)* |
| 0x58 | `mPawnAIActComEnableFlag` | `cPawnAIActComCheckFlag` | 4 | Conditions that must hold for the action (`cPawnAIActComCheckFlag`). *(inferred)* |
| 0x5c | `mPawnAIActComDisableFlag` | `cPawnAIActComCheckFlag` | 4 | Conditions that forbid it (`cPawnAIActComCheckFlag`). *(inferred)* |
| 0x60 | `mUseRate` | `s32` |  | The weight with which the action is picked. *(inferred: the name)* |
| 0x64 | `mUseRangeMin` | `f32` |  | The smallest target distance for the action. *(inferred: the name)* |
| 0x68 | `mUseRangeMax` | `f32` |  | The largest target distance. *(inferred: the name)* |
| 0x6c | `mEnableJobCharge` | `u32` |  | The jobs for which the action is a charged action. *(inferred: the name)* |
| 0x70 | `mProperTargetType` | `u32` |  | The kind of target the action suits. *(inferred: the name)* |
| 0x74 | `mStaminaRateMin` | `f32` |  | The smallest stamina ratio at which the action is used. *(inferred: the name)* |
| 0x78 | `mStaminaRateMax` | `f32` |  | The largest stamina ratio. *(inferred: the name)* |
| 0x7c | `mUseRateFromStaminaVeryLow` | `f32` |  | The weight at very low stamina. *(inferred: the name)* |
| 0x80 | `mUseRateFromStaminaLow` | `f32` |  | The weight at low stamina. *(inferred: the name)* |
| 0x84 | `mUseRateFromStaminaMiddleLow` | `f32` |  | The weight at middle-low stamina. *(inferred: the name)* |
| 0x88 | `mUseRateFromStaminaMiddleHigh` | `f32` |  | The weight at middle-high stamina. *(inferred: the name)* |
| 0x8c | `mUseRateFromStaminaHigh` | `f32` |  | The weight at high stamina. *(inferred: the name)* |
| 0x90 | `mUseRateFromStaminaVeryHigh` | `f32` |  | The weight at very high stamina. *(inferred: the name)* |
| 0x94 | `mSupportHpRateMin` | `f32` |  | For a support action, the smallest HP ratio of the ally at which it is used. *(inferred: the name)* |
| 0x98 | `mSupportHpRateMax` | `f32` |  | The largest HP ratio. *(inferred: the name)* |
| 0x9c | `mSupportPawnActFlag` | `cAIPawnActSupportFlag` | 8 | The support kinds the action gives (`cAIPawnActSupportFlag`). *(inferred)* |
| 0xa4 | `mAIPawnGroupThinkID` | `u32` |  | The group-think id the action belongs to. *(inferred: the name)* |
| 0xa8 | `mJustRangeActNo` | `s32` |  | The action used when the target is at just the right range. *(inferred: the name)* |
| 0xac | `mJustRangeJob` | `s32` |  | The job that just-range action is for. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cPawnAIAction`; no value of `cPawnAIAction` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPrioThkCmd::addEnableActID` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::calcDoAction` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::getProperTarget` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportAfter` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportNearEm` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportPartyNoElmC` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportPartyNoEnchant` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportPre` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportSameElemWithOrder` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetActInter::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkCureArrow` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkCureSpot` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkJob10AreaSupport` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealArrow` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealArrow2` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealArrowCS13` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealingMe` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealingPointMiddle` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealingSpiritAreaMiddle` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealingSpiritBitMiddle` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetOrder::findPawnAIAction` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetStaminaHealAct::checkHealJob10NormalSup` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cpPawnThink::isPawnOrderTargetCure` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetEnchant` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetOn` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- and 7 more

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

## Sample

A file of [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/pwact_tbl.paa.json`](/client/02030004-v2/pawn/pw/pwact_tbl.paa.json).
