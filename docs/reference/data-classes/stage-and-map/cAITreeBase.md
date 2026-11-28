# `cAITreeBase`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAITreeBase : cAITask : cAIObject : MtObject` |
| Size | 160 bytes (0xa0), a class |
| Header | `recompilation/src/XFramework/cAI.h` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x88 | `mNest` | `u8` |  |  |
| 0x89 | `mAxisPartition` | `u8` |  |  |
| 0x90 | `mpNode` | `cAITreeBase::Node*` |  |  |
| 0x98 | `mNumberOfNode` | `u32` |  |  |
| 0x9c | `mDelete` | `bool` |  |  |

## Where the code reads it

- `cAITreeBase::MyDTI::newInstance` (`shared/cAI.cpp`)

## Related

- Base: [`cAITask`](cAITask.md)
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
