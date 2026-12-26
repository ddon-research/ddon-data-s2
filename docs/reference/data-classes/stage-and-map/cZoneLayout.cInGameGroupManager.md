# `cZoneLayout::cInGameGroupManager`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cZoneLayout::cInGameGroupManager : MtObject` |
| Size | 56 bytes (0x38), a class |
| Header | `recompilation/src/XFramework/cZoneLayout.h` |
| Held by | `cZoneLayout::mGroupManagerArray` |
| Reached from | [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIndex` | `u32` |  | The group's index. |
| 0x10 | `mpUserOwner` | `MtObject*` |  | The user object that owns the group *(inferred: the name)*. |
| 0x18 | `mpSystemOwner` | `cZoneLayout*` |  | The zone layout it belongs to. |
| 0x20 | `mpResourceGroupManager` | `rZone::cGroupManager*` |  | The resource's group it mirrors. |
| 0x28 | `mFlgEnable` | `bool` |  | The group is on. |
| 0x30 | `mpDynamicBvhMaster` | `cZoneLayout::cDynamicBVHMaster*` |  | The dynamic BVH it registers in. |

## Values

The reconstruction's own `load` ran over 3,141 files of the resource classes that hold `cZoneLayout::cInGameGroupManager`; no value of `cZoneLayout::cInGameGroupManager` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cZoneLayout::getGlobalLayoutElement` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGlobalLayoutElementNum` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromGroupID` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromGroupIDConst` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromIndex` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromIndexConst` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromLayout` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromLayoutConst` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::setLayoutEnableByGroupManager` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `nZone::cLayoutElement::isEnable` (`recompilation/src/XFramework/nZone.cpp`)
- `sZone::callbackHitFoundBroadPhaseMain` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::callbackHitFoundStaticShapeByGrid` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForGlobal` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntime` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGrid` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGroup` (`recompilation/src/XFramework/sZone.cpp`)
- `uSoundTrigger::clearZoneHit` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

## Sample

A file of [`rZone`](../../resource-classes/stage-and-map/rZone.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json`](/client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json).
