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
| 0x8 | `mId` | `u32` |  |  |
| 0xc | `mOwnerNodeUniqueId` | `u32` |  |  |
| 0x10 | `mInitialStateId` | `u32` |  |  |
| 0x14 | `mNodeNum` | `u32` |  |  |
| 0x18 | `mpNodeList` | `cAIFSMNode* *` |  |  |

## Where the code reads it

- `cAIFSM::Core::ClusterWork::setCluster` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSM::Core::pushCluster` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSMCluster::MyDTI::newInstance` (`shared/rAIFSM.cpp`)
- `rAIFSM::getHierarchyDepth` (`shared/rAIFSM.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->
