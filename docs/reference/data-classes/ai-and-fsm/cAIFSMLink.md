# `cAIFSMLink`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIFSMLink : cAIResource : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/XFramework/rAIFSM.h` |
| Held by | `cAIFSMNode::mpLinkList` |
| Reached from | [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDestinationNodeId` | `u32` |  |  |
| 0xc | `mExistCondition` | `bool` |  |  |
| 0x10 | `mConditionId` | `u32` |  |  |

## Where the code reads it

- `cAIFSMLink::MyDTI::newInstance` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::createLinkList` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::getLink` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::setLink` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::~cAIFSMNode` (`shared/rAIFSM.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->
