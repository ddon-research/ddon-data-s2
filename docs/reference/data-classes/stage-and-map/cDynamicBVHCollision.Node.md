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

No `cDynamicBVHCollision::Node` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDynamicBVHCollision::Node::MyDTI::newInstance` (`shared/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::applyWorldOffsetCore` (`shared/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::createNewNodeForNode` (`shared/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::deleteTreeAllCore` (`shared/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::insertLeaf` (`shared/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::removeLeaf` (`shared/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::splitAndStockNode` (`shared/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::unregistAllCore` (`shared/cDynamicBVHCollision.cpp`)
- `cDynamicBVHCollision::updateLeaf` (`shared/cDynamicBVHCollision.cpp`)
- `nCollision::cCollisionNodeGroup::registDynamicBVHNode` (`shared/nCollisionNode.cpp`)
- `sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixIdentity` (`shared/sCollision.cpp`)
- `sCollision::cSbcSkinMesh::runUnregisterUnitReserveAll` (`shared/sCollision.cpp`)
- `sScene::attachNode` (`shared/sScene.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
