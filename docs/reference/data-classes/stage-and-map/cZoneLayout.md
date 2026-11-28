# `cZoneLayout`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cZoneLayout : MtObject` |
| Size | 272 bytes (0x110), a class |
| Header | `recompilation/src/XFramework/cZoneLayout.h` |
| Held by | `cZoneLayout::cInGameGroupManager::mpSystemOwner`, `nZone::cLayoutElement::mpOwner` |
| Reached from | [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIndex` | `u32` |  |  |
| 0x10 | `mpNativeResource` | `rZone*` |  |  |
| 0x20 | `mWorldOffset` | `MtVector3` | 16 |  |
| 0x30 | `mQuaternion` | `MtQuaternion` | 16 |  |
| 0x40 | `mWorldMatrix` | `MtMatrix` | 64 |  |
| 0x80 | `mWorldInverseMatrix` | `MtMatrix` | 64 |  |
| 0xc0 | `mpLayoutElementArray` | `nZone::cLayoutElement*` |  |  |
| 0xc8 | `mLayoutElementNum` | `u32` |  |  |
| 0xd0 | `mpContentsPool` | `nZone::cContentsPool*` |  |  |
| 0xd8 | `mpGroupManagerDTI` | `const MtDTI*` |  |  |
| 0xe0 | `mGroupManagerArray` | `MtTypedArray<cZoneLayout::cInGameGroupManager>` | 32 |  |
| 0x100 | `mpDynamicBvhMaster` | `cZoneLayout::cDynamicBVHMaster*` |  |  |
| 0x108 | `mFlgActive` | `bool` |  |  |
| 0x109 | `mFlgEnableApplyOffset` | `bool` |  |  |
| 0x10a | `mFlgEnableQuaternion` | `bool` |  |  |

## Where the code reads it

- `cZoneListener::registerTargetZoneLayout` (`shared/cZoneListener.cpp`)
- `nSoundZone::getContentsFromZoneLayout` (`shared/nSoundZone.cpp`)
- `nSoundZone::getLayoutInfoFromZoneLayout` (`shared/nSoundZone.cpp`)
- `nSoundZone::getShapeFromZoneLayout` (`shared/nSoundZone.cpp`)
- `nZone::cLayoutElement::copyFromSystem` (`shared/nZone.cpp`)
- `sZone::addZoneLayout` (`shared/sZone.cpp`)
- `sZone::applyWorldOffset` (`shared/sZone.cpp`)
- `sZone::createZoneLayout` (`shared/sZone.cpp`)
- `sZone::move` (`shared/sZone.cpp`)
- `sZone::moveListenerMainForGlobal` (`shared/sZone.cpp`)
- `sZone::moveListenerMainForNonBroadPhase` (`shared/sZone.cpp`)
- `sZone::moveListenerMainForRuntime` (`shared/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeAll` (`shared/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGrid` (`shared/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGroup` (`shared/sZone.cpp`)
- `sZone::setQuaternion` (`shared/sZone.cpp`)
- `uSoundGenerator::allStopNowRequestCommon` (`shared/uSoundGenerator.cpp`)
- `uSoundGenerator::generate` (`shared/uSoundGenerator.cpp`)
- `uSoundOcclusion::cBoundingBox::calcSetAABB` (`shared/uSoundOcclusion.cpp`)
- `uSoundOcclusion::cBoundingBox::createAllBoundingBox` (`shared/uSoundOcclusion.cpp`)
- `uSoundOcclusion::cBoundingBox::createBoundingBox` (`shared/uSoundOcclusion.cpp`)
- `uSoundOcclusion::cBoundingBox::createPairWork` (`shared/uSoundOcclusion.cpp`)
- `uSoundOcclusion::checkHitHollow` (`shared/uSoundOcclusion.cpp`)
- `uSoundOcclusion::errorCheckZoneLayout` (`shared/uSoundOcclusion.cpp`)
- `uSoundTrigger::clearZoneHit` (`shared/uSoundTrigger.cpp`)
- and 8 more

## Related

- Base: `MtObject`
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
