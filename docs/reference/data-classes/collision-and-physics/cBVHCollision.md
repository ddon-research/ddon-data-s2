# `cBVHCollision`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision : MtObject` |
| Size | 128 bytes (0x80), a class |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `rCollision::mpBvh`, `rCollision::PartsInfo::pBvh` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mHeader` | `cBVHCollision::Header` | 64 | The tree's header: magic, version, type, box and counts. |
| 0x50 | `mpRootNodeBinary` | `cBVHCollision::NodeBinaryBasic*` |  | The root of the binary tree, for types that build one at run time *(inferred: the name)*. |
| 0x58 | `mpRootNodeBinaryOptimize` | `cBVHCollision::NodeBinaryOptimize*` |  | The root of the optimised binary tree, each node holding its two children's boxes. |
| 0x60 | `mpRootNodeQuad` | `cBVHCollision::NodeQuad*` |  | The root of the four-way tree, each node holding four boxes. |
| 0x68 | `mpLeafIndexArray` | `u16*` |  | The leaves in tree order, `u16` indices. |
| 0x70 | `mpBuildOnlineWork` | `cBVHCollision::cWorkBuildOnlineFast*` |  | Work memory for building the tree at run time. |

## Values

The reconstruction's own `load` ran over 3,350 files of the resource classes that hold `cBVHCollision`; no value of `cBVHCollision` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rCollision::bulkAllocateMemoryAll` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollision::clear` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollision::loadCore` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollision::releasePartsBroadPhaseData` (`recompilation/src/XFramework/rCollision.cpp`)
- `sCollision::enumDynamicSbcContactCallback` (`recompilation/src/XFramework/sCollisionFuncScrCollisionCommon.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCollision`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
