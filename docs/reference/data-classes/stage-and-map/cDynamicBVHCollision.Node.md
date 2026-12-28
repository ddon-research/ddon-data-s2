# `cDynamicBVHCollision::Node`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDynamicBVHCollision::Node : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/XFramework/cDynamicBVHCollision.h` |
| Held by | `cDynamicBVHCollision::mpReservedNodeArray`, `cDynamicBVHCollision::mpRoot`, `cDynamicBVHCollision::mppReservedNodeNoUseArray`, `cDynamicBVHCollision::Node::mpChild`, `cDynamicBVHCollision::Node::mpParent`, `nZone::cLayoutElement::mpDynamicBVHNode` |
| Reached from | [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpParent` | `cDynamicBVHCollision::Node*` |  | The parent node. |
| 0x10 | `(anonymous)` | `cDynamicBVHCollision::Node::anonymous_type` |  | A union: two children for an inner node, a leaf object for a leaf. |
| 0x10 | `(anonymous)` | `anonymous_type` |  | A union: two children for an inner node, a leaf object for a leaf. |
| 0x10 | `mpChild` | `cDynamicBVHCollision::Node* [2]` |  | The two children of an inner node. |
| 0x10 | `mpLeaf` | `MtObject*` |  | The object of a leaf, a layout element. |
| 0x20 | `mAABB` | `MtAABB` | 32 | The box around the node's subtree. |

## Values

The reconstruction's own `load` ran over 3,141 files of the resource classes that hold `cDynamicBVHCollision::Node`; no value of `cDynamicBVHCollision::Node` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDynamicBVHCollision::applyWorldOffsetCore` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::createNewNodeForLeaf` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::createNewNodeForNode` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::deleteTreeAllCore` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::insertLeaf` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::isReservedNode` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::removeLeaf` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::splitAndStockNode` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::traverseByRecursiveConstCore` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::traverseByRecursiveCore` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::unregistAllCore` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::updateLeaf` (`recompilation/src/XFramework/cDynamicBVHCollision.cpp`)
- `cZoneLayout::cDynamicBVHMaster::update` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `nCollision::cCollisionNodeGroup::registDynamicBVHNode` (`recompilation/src/XFramework/nCollisionNode.cpp`)
- `sCollision::ColliderPassiveNodeInfo::getDBVTNode` (`recompilation/src/XFramework/sCollisionCollider.cpp`)
- `sCollision::ColliderPassiveNodeInfo::getDBVTNode` (`recompilation/src/XFramework/sCollisionDynamicSbc.cpp`)
- `sCollision::ColliderPassiveNodeInfo::getDBVTNode` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::ColliderPassiveNodeInfo::getDBVTNode` (`recompilation/src/XFramework/sCollisionSbcObject.cpp`)
- `sCollision::ColliderPassiveNodeInfo::setDBVTNode` (`recompilation/src/XFramework/sCollisionCollider.cpp`)
- `sCollision::ColliderPassiveNodeInfo::setDBVTNode` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::NodeList::setupContinuousData_Add` (`recompilation/src/XFramework/sCollisionCollider.cpp`)
- `sCollision::NodeList::setupContinuousData_Remove` (`recompilation/src/XFramework/sCollisionCollider.cpp`)
- `sCollision::NodeList::setupContinuousData_Update` (`recompilation/src/XFramework/sCollisionCollider.cpp`)
- `sCollision::NodeList::setupNodeGroup` (`recompilation/src/XFramework/sCollisionCollider.cpp`)
- `sCollision::Sbc::Parts::setDBVTNode` (`recompilation/src/XFramework/sCollisionCollider.cpp`)
- and 22 more

## Related

- Base: `MtObject`
- The resource class: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

## Sample

A file of [`rZone`](../../resource-classes/stage-and-map/rZone.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json`](/client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json).
