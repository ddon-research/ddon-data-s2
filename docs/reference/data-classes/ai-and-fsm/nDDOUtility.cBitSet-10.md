# `nDDOUtility::cBitSet<10>`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nDDOUtility::cBitSet<10>` |
| Size | 4 bytes (0x4), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nDDOUtility.h` |
| Held by | `cAIPawnAutoMotionNode::mEnableSituation`, `cPawnAIAction::mPawnAIActComDisableFlag`, `cPawnAIAction::mPawnAIActComEnableFlag` |
| Reached from | [`rAIPawnAutoMotionTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md), [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mBit` | `u32[1]` |  | The bits, 32 to a word; this set holds 10. |

## Values

The reconstruction's own `load` ran over 2 files of the resource classes that hold `nDDOUtility::cBitSet<10>`; no value of `nDDOUtility::cBitSet<10>` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPawnAIAction::isEnableActInterPre` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::load` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cpPawnThink::updateEnableActInterface` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `updatePawnAIActComCheckFlag` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)

## Related

- The resource classes: [`rAIPawnAutoMotionTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md), [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIPawnAutoMotionTbl`](../../resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/talk_m.pam.json`](/client/02030004-v2/game_common/pw/talk_m.pam.json).
