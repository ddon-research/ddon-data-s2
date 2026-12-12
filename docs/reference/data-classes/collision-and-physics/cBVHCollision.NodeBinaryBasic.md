# `cBVHCollision::NodeBinaryBasic`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::NodeBinaryBasic` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::mpRootNodeBinary`, `cBVHCollision::JobParamOfLine::pRootNode`, `cBVHCollision::NodeBinaryBasic::pChild` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `ThisAABB` | `MtAABB` | 32 | The node's box. |
| 0x20 | `NodeCommon` | `cBVHCollision::NodeBinaryCommon` | 6 | The child indices and status. |
| 0x26 | `aFlgDelete` | `bool[2]` |  | Per child: free it with the node. |
| 0x28 | `pChild` | `cBVHCollision::NodeBinaryBasic* [2]` |  | The two children. |

## Values

The reconstruction's own `load` ran over 3,350 files of the resource classes that hold `cBVHCollision::NodeBinaryBasic`; no value of `cBVHCollision::NodeBinaryBasic` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cBVHCollision::deleteNodeBinaryBaseCore` (`recompilation/src/XFramework/cBVHCollision.cpp`)

## Related

- The resource class: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
