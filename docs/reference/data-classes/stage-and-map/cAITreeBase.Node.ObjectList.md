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

- `cAISvNavPathFinding::setTree` (`recompilation/src/XFramework/cAISvPathFinding.cpp`)
- `cAISvWayPathFinding::setTree` (`recompilation/src/XFramework/cAISvPathFinding.cpp`)

## Related

- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->

## Sample

A file of [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json).
