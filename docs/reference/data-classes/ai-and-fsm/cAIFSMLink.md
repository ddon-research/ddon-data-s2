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
| 0x8 | `mDestinationNodeId` | `u32` |  | The `mId` of the node this transition leads to (`cAIFSMLink::createProperty`, `copy`). |
| 0xc | `mExistCondition` | `bool` |  | Whether the transition waits on a condition; true on all 19,053 links of the season-2 files (over the 1,826 `.fsm` files). |
| 0x10 | `mConditionId` | `u32` |  | The condition that fires the transition: an index into the file's `rAIConditionTree` tree list (`mpConditionTree`), whose trees test FSM variables such as `cFSMUnit::IsEndSetMotion` or `cFSMEvent::IsEndMessage`. *(inferred: the name; the tree list's entries carry ids, `AIDEnum` in the extractor's export)* |

## Values

No `cAIFSMLink` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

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
