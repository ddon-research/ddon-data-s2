# `cAIFSMCluster`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIFSMCluster : cAIResource : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/XFramework/rAIFSM.h` |
| Held by | `cAIFSMNode::mpSubCluster`, `rAIFSM::mpRootCluster` |
| Reached from | [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The cluster's id inside its file; the root cluster is 0. *(inferred: the name; the extractor's `Id`)* |
| 0xc | `mOwnerNodeUniqueId` | `u32` |  | The `mUniqueId` of the node that owns this cluster as its sub-cluster; 0 for the root cluster. *(inferred: the name and the extractor's export)* |
| 0x10 | `mInitialStateId` | `u32` |  | The `mId` of the node the machine enters when the cluster starts (an `MtProperty` of the class, `cAIFSMCluster::createProperty`). |
| 0x14 | `mNodeNum` | `u32` |  | The number of nodes in `mpNodeList`: 1 to 84 per file, 8 the median, counting sub-clusters (over the 1,826 `.fsm` files). |
| 0x18 | `mpNodeList` | `cAIFSMNode* *` |  | The cluster's states: an array of `mNodeNum` node pointers, filled by the XFS load (`cAIFSMCluster::createNodeList`, `setNode`). |

## Values

The reconstruction's own `load` ran over 1,826 files of the resource classes that hold `cAIFSMCluster`; no value of `cAIFSMCluster` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIFSM::Core::ClusterWork::setCluster` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSM::Core::checkNodeTransition` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSM::Core::createInfoFromResource` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSM::Core::pushCluster` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSMNode::copy` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `rAIFSM::getHierarchyDepth` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `sEventManager::setTagIdHaveOM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Events, cutscenes and the scenario](../../../explanation/features/events.md).

## Sample

A file of [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json`](/client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json).
