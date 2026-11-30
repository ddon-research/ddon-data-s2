---
icon: lucide/box
---

# Collision and physics

The world's collision geometry ([rCollision](../collision-and-physics/rCollision.md), the `.sbc` files, with its nodes and indices), the game's object collision ([rObjCollision](../collision-and-physics/rObjCollision.md)), push rates between characters ([rPushRate](../collision-and-physics/rPushRate.md)), and rigid bodies for physics ([rRigidBody](../collision-and-physics/rRigidBody.md)). 7 classes: the 6 of the [resource graph](../../glossary.md#resource-graph), 4 resource classes the game loads and 2 that live inside collision files, and [rCollGeom](rCollGeom.md), which lives inside rCollNode's records.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rCollGeom](rCollGeom.md) | `coll_geom` | Partial: not a root, no files measured | Collision shapes of a node, inside `.col` files |
| [rCollIndex](rCollIndex.md) | `coll_idx` | Partial: not a [root](../../glossary.md#root), no files measured | Collision entries to nodes and attack data, inside `.col` files |
| [rCollision](rCollision.md) | `.sbc` | Reconstructed | Static collision geometry in parts, with BVH or grid lookup |
| [rCollNode](rCollNode.md) | `coll_node` | Partial: not a root, no files measured | Collision nodes with their geometry, inside `.col` files |
| [rObjCollision](rObjCollision.md) | `.col` | Reconstructed | A character's or object's hit collision: index, nodes, attacks |
| [rPushRate](rPushRate.md) | `.push_rate` | Reconstructed | How strongly bodies push one another |
| [rRigidBody](rRigidBody.md) | `.rbd` | Reconstructed | The rigid bodies of a breakable object |

Purposes rest on member names unless the page says otherwise.
