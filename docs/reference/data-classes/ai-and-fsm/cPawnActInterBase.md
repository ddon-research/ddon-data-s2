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

No `cPawnActInterBase` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPawnActInterBase::MyDTI::newInstance` (`shared/cPawnActInterface.cpp`)
- `cPawnActInterface::addPawnActInter` (`shared/cPawnActInterface.cpp`)
- `cPawnActInterface::addPawnActInterPre` (`shared/cPawnActInterface.cpp`)
- `cPawnActInterface::getActiveActInter` (`shared/cPawnActInterface.cpp`)
- `~MtTypedArray` (`shared/cPawnActInterface.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md)

<!-- data-model:generated end -->
