# `cAIQuadTree`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIQuadTree : cAITreeBase : cAITask : cAIObject : MtObject` |
| Size | 208 bytes (0xd0), a class |
| Header | `recompilation/src/XFramework/cAI.h` |
| Held by | `rNavigationMesh::mpQuadTree` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x9d | `mMultiple` | `bool` |  |  |
| 0xa0 | `mPos` | `MtVector3` | 16 |  |
| 0xb0 | `mXZ` | `MtVector3` | 16 |  |
| 0xc0 | `mpTempRegion` | `MtAABB*` |  |  |

## Where the code reads it

- `cAISvNavPathFinding::setTree` (`shared/cAISvPathFinding.cpp`)
- `rNavigationMesh::loadNavigation` (`shared/rNavigationMesh.cpp`)

## Related

- Base: [`cAITreeBase`](cAITreeBase.md)
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
