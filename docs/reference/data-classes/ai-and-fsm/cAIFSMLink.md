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

The reconstruction's own `load` ran over 1,826 files of the resource classes that hold `cAIFSMLink`; no value of `cAIFSMLink` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIFSM::Core::checkNodeTransition` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSMNode::copy` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMNode::createLinkList` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMNode::getLink` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMNode::setLink` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMNode::~cAIFSMNode` (`recompilation/src/XFramework/rAIFSM.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json`](/client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json).
