# `cPawnActInterBase`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPawnActInterBase : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cPawnActInterface.h` |
| Held by | `cPawnAIActInter::mpCmdInter`, `nDDOUtility::cScopedPtr<cPawnActInterBase>::mpInst` |
| Reached from | [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLifeFrame` | `f32` |  | How many frames the interruption stays active. *(inferred: the name)* |
| 0xc | `mDisableNotice` | `u32` |  | Notices that turn the interruption off. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cPawnActInterBase`; no value of `cPawnActInterBase` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPawnAIAction::getEnableActInterRate` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnActInterface::addPawnActInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::addPawnActInterPre` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::getActiveActInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::reqBreakActInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::updateActInterfaceAfter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::updateActInterfaceCore` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::updateActInterfacePre` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md)

<!-- data-model:generated end -->

## Sample

A file of [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/pwact_tbl.paa.json`](/client/02030004-v2/pawn/pw/pwact_tbl.paa.json).
