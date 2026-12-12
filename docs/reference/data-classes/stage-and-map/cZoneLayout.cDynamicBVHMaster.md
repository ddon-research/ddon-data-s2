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

The reconstruction's own `load` ran over 3,141 files of the resource classes that hold `cZoneLayout::cDynamicBVHMaster`; no value of `cZoneLayout::cDynamicBVHMaster` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: `MtObject`
- The resource class: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

## Sample

A file of [`rZone`](../../resource-classes/stage-and-map/rZone.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json`](/client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json).
