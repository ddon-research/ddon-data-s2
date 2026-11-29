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

The reconstruction's own `load` ran over 438 files of the resource classes that hold `cAITreeBase::Node`; no value of `cAITreeBase::Node` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIQuadTree::getNode` (`recompilation/src/XFramework/cAI.cpp`)
- `rNavigationMesh::loadNavigation` (`recompilation/src/XFramework/rNavigationMesh.cpp`)
- `rNavigationMesh::saveNavigation` (`recompilation/src/XFramework/rNavigationMesh.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
