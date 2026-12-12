# `nZone::cLayoutElement`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::cLayoutElement : MtObject` |
| Size | 88 bytes (0x58), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `cZoneLayout::mpLayoutElementArray`, `cZoneLayout::cDynamicBVHMaster::mDBVTUpdateArray`, `rZone::mpLayoutElements` |
| Reached from | [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpOwner` | `cZoneLayout*` |  | The zone layout that holds it at run time. |
| 0x10 | `mPriority` | `s32` |  | Which element wins where two overlap *(inferred: the name)*. |
| 0x18 | `mpShapeInfo` | `nZone::ShapeInfoBase*` |  | The element's shape, of the kind its `cLayoutInfo::mShapeType` names. |
| 0x20 | `mContentsPoolID` | `s32` |  | The contents list it carries, an index into the zone's `cContentsPool`. |
| 0x24 | `mContentsPoolGroupID` | `s32` |  | The group of those contents *(inferred: the name)*. |
| 0x28 | `mIsEnable` | `bool` |  | The element is on. |
| 0x29 | `mIsDynamic` | `bool` |  | The element moves, so it sits in a dynamic BVH *(inferred: `mpDynamicBVHNode`)*. |
| 0x2a | `mFlgShallowCopyShape` | `bool` |  | The shape is shared with the resource, not copied *(inferred: the name)*. |
| 0x2c | `mIndex` | `u32` |  | Its index in the zone. |
| 0x30 | `mLayoutGroupIndex` | `u32` |  | The group it belongs to *(inferred: the name)*. |
| 0x34 | `mIndexOfLayoutGroup` | `u32` |  | Its index within that group *(inferred: the name)*. |
| 0x38 | `mpExtendObj` | `MtObject*` |  | An object a user attaches *(inferred: the name)*. |
| 0x40 | `mUniqueID` | `u32` |  | Its unique id, from the zone's `mpUniqueIDTable` *(inferred: the names)*. |
| 0x44 | `mGroupID` | `s32` |  | Its group's id. |
| 0x48 | `mpDynamicBVHNode` | `cDynamicBVHCollision::Node*` |  | Its node in the dynamic BVH, when dynamic. |
| 0x50 | `mpContentsPool` | `nZone::cContentsPool*` |  | The contents pool it reads from. |

## Values

The reconstruction's own `load` ran over 3,141 files of the resource classes that hold `nZone::cLayoutElement`; no value of `nZone::cLayoutElement` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cSoundGeneratorLayoutInfo::setContentsIndex` (`recompilation/src/DD_ONLINE/prog/uSoundGenerator.cpp`)
- `cSoundGeneratorListener::notified` (`recompilation/src/DD_ONLINE/prog/uSoundGenerator.cpp`)
- `cSoundOcclusionLayoutInfo::setContentsIndex` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `cSoundOcclusionListener::notified` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `cSoundTriggerLayoutInfo::checkSetPanelType` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `cSoundTriggerLayoutInfo::setContentsIndex` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `cSoundTriggerListener::notified` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `cZoneLayout::cDynamicBVHMaster::requestUpdateDBVT` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::cInGameGroupManager::getGroupLayoutElementFromIndex` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::cInGameGroupManager::requestUpdateDBVT` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGlobalLayoutElement` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromLayout` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromLayoutConst` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getLayoutElement` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::getLayoutElementFromUniqueID` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneLayout::requestUpdateDBVT` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneListenerEffectColor::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerEffect.cpp`)
- `cZoneListenerEffectEFL::getLayoutElement` (`recompilation/src/DD_ONLINE/prog/cZoneListenerEffect.cpp`)
- `cZoneListenerEffectEFL::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerEffect.cpp`)
- `cZoneListenerLight::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerLight.cpp`)
- `cZoneMultiListener::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerMulti.cpp`)
- `cZoneMultiStack::createZoneContactInfo` (`recompilation/src/DD_ONLINE/prog/cZoneListenerMulti.cpp`)
- `cZoneUnitCtrl::callbackNotified` (`recompilation/src/DD_ONLINE/prog/cZoneUnitCtrl.cpp`)
- `nSoundZone::getContentsFromLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- `nSoundZone::getLayoutInfoFromZoneLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- and 21 more

## Related

- Base: `MtObject`
- The resource class: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

## Sample

A file of [`rZone`](../../resource-classes/stage-and-map/rZone.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json`](/client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json).
