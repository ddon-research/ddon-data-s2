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
| 0x9d | `mMultiple` | `bool` |  | An object may be in several cells *(inferred: the name)*. |
| 0xa0 | `mPos` | `MtVector3` | 16 | The tree's origin *(inferred: the name)*. |
| 0xb0 | `mXZ` | `MtVector3` | 16 | Its extent in X and Z *(inferred: the name)*. |
| 0xc0 | `mpTempRegion` | `MtAABB*` |  | A work box while building *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 438 files of the resource classes that hold `cAIQuadTree`; no value of `cAIQuadTree` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAISvNavPathFinding::setTree` (`recompilation/src/XFramework/cAISvPathFinding.cpp`)
- `cAISvWayPathFinding::setTree` (`recompilation/src/XFramework/cAISvPathFinding.cpp`)
- `rNavigationMesh::loadNavigation` (`recompilation/src/XFramework/rNavigationMesh.cpp`)

## Related

- Base: [`cAITreeBase`](cAITreeBase.md)
- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->

## Sample

A file of [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json).
