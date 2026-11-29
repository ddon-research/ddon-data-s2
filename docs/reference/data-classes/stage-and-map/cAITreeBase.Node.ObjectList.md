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

No `cAITreeBase::Node::ObjectList` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
