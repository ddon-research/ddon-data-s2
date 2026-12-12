# `cBVHCollision::JobParamOfLine`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::JobParamOfLine` |
| Size | 32 bytes (0x20), a struct |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::cWorkBuildOnlineFast::mpStackOnlineBuild`, `cBVHCollision::cWorkBuildOnlineFast::mpStackOnlineBuildAll` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `handle` | `JOBHANDLE` |  | The build job's handle. |
| 0x8 | `pRootNode` | `cBVHCollision::NodeBinaryBasic*` |  | The subtree the job builds. |
| 0x10 | `LeafOffset` | `u32` |  | Its first leaf. |
| 0x14 | `LeafNum` | `u32` |  | Its leaves. |
| 0x18 | `Nest` | `u32` |  | Its depth. |

## Values

The reconstruction's own `load` ran over 3,350 files of the resource classes that hold `cBVHCollision::JobParamOfLine`; no value of `cBVHCollision::JobParamOfLine` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
