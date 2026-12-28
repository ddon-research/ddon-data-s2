# `cAIFSMNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIFSMNode : cAIResource : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/XFramework/rAIFSM.h` |
| Held by | `cAIFSMCluster::mpNodeList` |
| Reached from | [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The node's id inside its cluster, the value `mInitialStateId` and `cAIFSMLink::mDestinationNodeId` name. |
| 0xc | `mUniqueId` | `u32` |  | The node's id across the whole file, which a sub-cluster's `mOwnerNodeUniqueId` names. *(inferred: the names)* |
| 0x10 | `mOwnerId` | `u32` |  | The `mId` of the cluster that holds the node. *(inferred: the name)* |
| 0x14 | `mLinkNum` | `u32` |  | The number of outgoing transitions in `mpLinkList`; 19,053 links over 21,115 nodes (over the 1,826 `.fsm` files). |
| 0x18 | `mpLinkList` | `cAIFSMLink* *` |  | The node's outgoing transitions, each a `cAIFSMLink`. |
| 0x20 | `mpSubCluster` | `cAIFSMCluster*` |  | A nested state machine the node runs while it is active, or none; 604 sub-clusters in the 1,826 files (over the 1,826 `.fsm` files). `cAIFSMNode::setup` sets it up after the node. |
| 0x28 | `mProcessNum` | `u32` |  | The number of processes in `mpProcessList`; 30,186 over 21,115 nodes (over the 1,826 `.fsm` files). |
| 0x30 | `mpProcessList` | `cAIFSMNodeProcess* *` |  | What the node does while it is the current state: `cAIFSMNodeProcess` entries, each naming a process container such as `SetMotion`, `SetNeck` or `CallMessage` (58 container names over the 1,826 `.fsm` files). |
| 0x38 | `mSetting` | `u32` |  | The node's `cAIFSMNode::SETTING` flags: `DEFAULT_SETTING` (1, `SET_AFTER_TRANSITION_CHECK`) on 20,878 nodes, 9 (that plus `SET_TRANSITION_FROM_ALL_ONCE`) on 231, 0 on 4, 3 on 2 (over the 1,826 `.fsm` files). An `MtProperty` of the class. |
| 0x3c | `mUserAttribute` | `u32` |  | A user attribute word; 0 on every node of the season-2 files (over the 1,826 `.fsm` files). *(inferred: the name)* |
| 0x40 | `(anonymous)` | `cAIFSMNode::anonymous_type` |  | The union of `mUIPos` with its bit-fields `mUIPosX` and `mUIPosY`. |
| 0x40 | `mUIPos` | `u32` |  | The node's position in the editor's graph view, as one word. *(inferred: the name)* |
| 0x40 | `(anonymous)` | `anonymous_type` |  | The union of `mUIPos` with its bit-fields `mUIPosX` and `mUIPosY`. |
| 0x40, bit 0 | `mUIPosX` | `u32 : 16` | 16 bits | The node's x position in the editor's graph view. *(inferred: the name; the extractor reads two `u16`)* |
| 0x40, bit 16 | `mUIPosY` | `u32 : 16` | 16 bits | The node's y position in the editor's graph view. *(inferred: the name)* |
| 0x44 | `mColorType` | `u8` |  | The node's colour in the editor's graph view, 0 to 7; 0 on 18,053 of 21,115 nodes (over the 1,826 `.fsm` files). *(inferred: the name)* |
| 0x45 | `mPad` | `u8[3]` |  | Padding. |
| 0x48 | `mExistConditionTrainsitionFromAll` | `bool` |  | Whether the node can be entered from any state when a condition holds (the spelling `Trainsition` is the game's); true on 260 nodes (over the 1,826 `.fsm` files). *(inferred: the name)* |
| 0x4c | `mConditionTrainsitionFromAllId` | `u32` |  | The condition tree index for that from-any-state transition. *(inferred: the name)* |

## Enums

### `cAIFSMNode::SETTING`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SET_AFTER_TRANSITION_CHECK` | 1 |  |
| `SET_IMMEDIATE_NEXT_MOVE` | 2 |  |
| `SET_GO_ON_BY_TRANSITION` | 4 |  |
| `SET_TRANSITION_FROM_ALL_ONCE` | 8 |  |
| `DEFAULT_SETTING` | 1 |  |
| `NO_SETTING` | 0 |  |

## Values

The reconstruction's own `load` ran over 1,826 files of the resource classes that hold `cAIFSMNode`; no value of `cAIFSMNode` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIFSM::Core::checkNodeTransition` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSM::Core::checkTransition` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSM::Core::setStatus` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSM::Core::updateNodeInClusterStack` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSMCluster::copy` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMCluster::createNodeList` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMCluster::getNode` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMCluster::searchNode` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMCluster::setNode` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `rAIFSM::getHierarchyDepth` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `sEventManager::setTagIdHaveOM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Events, cutscenes and the scenario](../../../explanation/features/events.md).

## Sample

A file of [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json`](/client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json).
