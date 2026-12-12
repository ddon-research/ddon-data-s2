# `cBVHCollision::NodeQuad`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::NodeQuad : cBVHCollision::NodeQuadBase` |
| Size | 112 bytes (0x70), a struct |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::mpRootNodeQuad` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `NodeAABB` | `MtAABB4` | 96 | The four children's boxes, in one `MtAABB4` for a four-wide test. |

## Values

The reconstruction's own `load` ran over 3,350 files of the resource classes that hold `cBVHCollision::NodeQuad`; no value of `cBVHCollision::NodeQuad` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCollision`, which the export leaves out

## Related

- Base: [`cBVHCollision::NodeQuadBase`](cBVHCollision.NodeQuadBase.md)
- The resource class: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
