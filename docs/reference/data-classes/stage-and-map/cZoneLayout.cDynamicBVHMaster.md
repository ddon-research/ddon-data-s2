# `cZoneLayout::cDynamicBVHMaster`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cZoneLayout::cDynamicBVHMaster : MtObject` |
| Size | 320 bytes (0x140), a class |
| Header | `recompilation/src/XFramework/cZoneLayout.h` |
| Held by | `cZoneLayout::mpDynamicBvhMaster`, `cZoneLayout::cInGameGroupManager::mpDynamicBvhMaster` |
| Reached from | [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDynamicBVH` | `cDynamicBVHCollision` | 112 | The BVH of the moving elements. |
| 0x78 | `mDynamicBVHRequestNum` | `s32` |  | Pending update requests *(inferred: the name)*. |
| 0x80 | `mDBVTUpdateArray` | `MtTypedArray<nZone::cLayoutElement>[6]` | 192 | Six lists of elements waiting for a BVH update *(inferred: the name)*. |

## Values

No `cZoneLayout::cDynamicBVHMaster` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- Base: `MtObject`
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
