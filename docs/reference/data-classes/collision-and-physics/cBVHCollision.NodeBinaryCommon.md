# `cBVHCollision::NodeBinaryCommon`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::NodeBinaryCommon` |
| Size | 6 bytes (0x6), a class |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::NodeBinaryBasic::NodeCommon`, `cBVHCollision::NodeBinaryOptimize::NodeCommon` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `ChildIndex` | `u16[2]` |  | The two children, node or leaf indices *(inferred: `Status` tells which)*. |
| 0x4 | `Status` | `u8` |  | Which children are leaves *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 3,350 files of the resource classes that hold `cBVHCollision::NodeBinaryCommon`; no value of `cBVHCollision::NodeBinaryCommon` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
