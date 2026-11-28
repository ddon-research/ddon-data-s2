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
| 0x8 | `mpOwner` | `cZoneLayout*` |  |  |
| 0x10 | `mPriority` | `s32` |  |  |
| 0x18 | `mpShapeInfo` | `nZone::ShapeInfoBase*` |  |  |
| 0x20 | `mContentsPoolID` | `s32` |  |  |
| 0x24 | `mContentsPoolGroupID` | `s32` |  |  |
| 0x28 | `mIsEnable` | `bool` |  |  |
| 0x29 | `mIsDynamic` | `bool` |  |  |
| 0x2a | `mFlgShallowCopyShape` | `bool` |  |  |
| 0x2c | `mIndex` | `u32` |  |  |
| 0x30 | `mLayoutGroupIndex` | `u32` |  |  |
| 0x34 | `mIndexOfLayoutGroup` | `u32` |  |  |
| 0x38 | `mpExtendObj` | `MtObject*` |  |  |
| 0x40 | `mUniqueID` | `u32` |  |  |
| 0x44 | `mGroupID` | `s32` |  |  |
| 0x48 | `mpDynamicBVHNode` | `cDynamicBVHCollision::Node*` |  |  |
| 0x50 | `mpContentsPool` | `nZone::cContentsPool*` |  |  |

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
