# `cAICopiableParameter`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAICopiableParameter : cAIResource : MtObject` |
| Size | 8 bytes (0x8), a class |
| Header | `recompilation/src/XFramework/cAIUserProcess.h` |
| Held by | `cAIFSMNodeProcess::mpParameter` |
| Reached from | [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md) |

## Fields

No data members.

## Values

The reconstruction's own `load` ran over 1,826 files of the resource classes that hold `cAICopiableParameter`; no value of `cAICopiableParameter` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIFSM::Core::ClearTransitionFromAllOnceParam::copy` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSMNodeProcess::copy` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cFSMOrderParamCallEvent::copy` (`recompilation/src/DD_ONLINE/prog/cFSMOrderParam.cpp`)
- `cFSMOrderParamSetEnemy::copy` (`recompilation/src/DD_ONLINE/prog/cFSMOrderParam.cpp`)
- `sEventManager::setTagIdHaveOM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json`](/client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json).
