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

No `cZoneLayout::cInGameGroupManager` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cZoneLayout::cInGameGroupManager::MyDTI::newInstance` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getGlobalLayoutElement` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getGlobalLayoutElementNum` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromGroupID` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromIndex` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromLayout` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromLayoutConst` (`shared/cZoneLayout.cpp`)
- `nZone::cLayoutElement::isEnable` (`shared/nZone.cpp`)
- `sZone::moveListenerMainForGlobal` (`shared/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGrid` (`shared/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGroup` (`shared/sZone.cpp`)
- `uSoundTrigger::clearZoneHit` (`shared/uSoundTrigger.cpp`)
- `~MtTypedArray` (`shared/cZoneLayout.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
