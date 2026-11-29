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

No `nZone::cLayoutElement` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cSoundGeneratorLayoutInfo::setContentsIndex` (`shared/uSoundGenerator.cpp`)
- `cSoundGeneratorListener::notified` (`shared/uSoundGenerator.cpp`)
- `cSoundOcclusionLayoutInfo::setContentsIndex` (`shared/uSoundOcclusion.cpp`)
- `cSoundOcclusionListener::notified` (`shared/uSoundOcclusion.cpp`)
- `cSoundTriggerLayoutInfo::checkSetPanelType` (`shared/uSoundTrigger.cpp`)
- `cSoundTriggerLayoutInfo::setContentsIndex` (`shared/uSoundTrigger.cpp`)
- `cSoundTriggerListener::notified` (`shared/uSoundTrigger.cpp`)
- `cZoneLayout::cDynamicBVHMaster::requestUpdateDBVT` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::cInGameGroupManager::getGroupLayoutElementFromIndex` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::cInGameGroupManager::requestUpdateDBVT` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getGlobalLayoutElement` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromLayout` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getGroupManagerFromLayoutConst` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getLayoutElement` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::getLayoutElementFromUniqueID` (`shared/cZoneLayout.cpp`)
- `cZoneLayout::requestUpdateDBVT` (`shared/cZoneLayout.cpp`)
- `cZoneListenerEffectColor::notified` (`shared/cZoneListenerEffect.cpp`)
- `cZoneListenerEffectEFL::getLayoutElement` (`shared/cZoneListenerEffect.cpp`)
- `cZoneListenerEffectEFL::notified` (`shared/cZoneListenerEffect.cpp`)
- `cZoneListenerLight::notified` (`rLayout/cZoneListenerLight.cpp`)
- `cZoneMultiListener::notified` (`shared/cZoneListenerMulti.cpp`)
- `cZoneMultiStack::createZoneContactInfo` (`shared/cZoneListenerMulti.cpp`)
- `cZoneUnitCtrl::callbackNotified` (`shared/cZoneUnitCtrl.cpp`)
- `nSoundZone::getContentsFromLayout` (`shared/nSoundZone.cpp`)
- `nSoundZone::getLayoutInfoFromZoneLayout` (`shared/nSoundZone.cpp`)
- and 22 more

## Related

- Base: `MtObject`
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).
