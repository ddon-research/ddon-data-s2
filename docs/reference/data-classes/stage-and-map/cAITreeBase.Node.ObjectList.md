# `cAITreeBase::Node::ObjectList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAITreeBase::Node::ObjectList` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/XFramework/cAI.h` |
| Held by | `cAITreeBase::Node::mpObjectList` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mParam` | `u32` |  | A value kept with the object *(inferred: a navigation node's index)*. |
| 0x8 | `mpObj` | `MtObject*` |  | The object. |

## Values

The reconstruction's own `load` ran over 438 files of the resource classes that hold `cAITreeBase::Node::ObjectList`; no value of `cAITreeBase::Node::ObjectList` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
