# `cAIFSMNodeProcess`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIFSMNodeProcess : cAIUserProcessReference : cAIResource : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/XFramework/rAIFSM.h` |
| Held by | `cAIFSMNode::mpProcessList` |
| Reached from | [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x18 | `mpParameter` | `cAICopiableParameter*` |  |  |
| 0x20 | `mpUpdateProcess` | `cAIUserProcess*` |  |  |
| 0x28 | `mpStateProcess` | `cAIUserProcess*` |  |  |
| 0x30 | `mpExitProcess` | `cAIUserProcess*` |  |  |
| 0x38 | `mpStatusChangeProcess` | `cAIUserProcess*` |  |  |
| 0x40 | `mpExportProcess` | `cAIUserProcess*` |  |  |
| 0x48 | `mpImportProcess` | `cAIUserProcess*` |  |  |

## Where the code reads it

- `cAIFSM::Core::setStatus` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSMNode::createProcessList` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::getProcess` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::setProcess` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::~cAIFSMNode` (`shared/rAIFSM.cpp`)
- `cAIFSMNodeProcess::MyDTI::newInstance` (`shared/rAIFSM.cpp`)

## Related

- Base: [`cAIUserProcessReference`](cAIUserProcessReference.md)
- The resource: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->
