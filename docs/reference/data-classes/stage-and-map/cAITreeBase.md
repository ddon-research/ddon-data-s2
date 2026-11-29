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
| 0x88 | `mNest` | `u8` |  | The tree's depth *(inferred: the name)*. |
| 0x89 | `mAxisPartition` | `u8` |  | How many ways a cell splits per axis *(inferred: the name)*. |
| 0x90 | `mpNode` | `cAITreeBase::Node*` |  | The cells. |
| 0x98 | `mNumberOfNode` | `u32` |  | How many cells. |
| 0x9c | `mDelete` | `bool` |  | The tree owns and frees its cells *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 438 files of the resource classes that hold `cAITreeBase`; no value of `cAITreeBase` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: [`cAITask`](cAITask.md)
- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
