# `cAITreeBase::Node`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAITreeBase::Node : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/XFramework/cAI.h` |
| Held by | `cAITreeBase::mpNode` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNumberOfObject` | `u32` |  | How many objects are in the cell. |
| 0x10 | `mpObjectList` | `cAITreeBase::Node::ObjectList*` |  | The objects in it. |

## Values

No `cAITreeBase::Node` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIQuadTree::getNode` (`shared/cAI.cpp`)
- `cAITreeBase::Node::MyDTI::newInstance` (`shared/cAI.cpp`)
- `rNavigationMesh::loadNavigation` (`shared/rNavigationMesh.cpp`)
- `rNavigationMesh::saveNavigation` (`shared/rNavigationMesh.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
