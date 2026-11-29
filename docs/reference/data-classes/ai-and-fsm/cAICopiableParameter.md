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

No `cAICopiableParameter` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAICopiableParameter::MyDTI::newInstance` (`shared/cAIUserProcess.cpp`)
- `cAIFSM::Core::ClearTransitionFromAllOnceParam::copy` (`rAIFSM/cAIFSM.cpp`)
- `cFSMOrderParamCallEvent::copy` (`rAIFSM/cFSMOrderParam.cpp`)
- `cFSMOrderParamSetEnemy::copy` (`rAIFSM/cFSMOrderParam.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->
