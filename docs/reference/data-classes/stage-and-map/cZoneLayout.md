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
| 0x8 | `mIndex` | `u32` |  | The layout's index *(inferred: the name)*. |
| 0x10 | `mpNativeResource` | `rZone*` |  | The `rZone` it places. |
| 0x20 | `mWorldOffset` | `MtVector3` | 16 | Where the zone is placed in the world, for a zone that comes with an object or a stage part *(inferred: the name)*. |
| 0x30 | `mQuaternion` | `MtQuaternion` | 16 | Its rotation, used with `mFlgEnableQuaternion`. |
| 0x40 | `mWorldMatrix` | `MtMatrix` | 64 | The placement as a matrix. |
| 0x80 | `mWorldInverseMatrix` | `MtMatrix` | 64 | Its inverse, to test points in the zone's space. |
| 0xc0 | `mpLayoutElementArray` | `nZone::cLayoutElement*` |  | The placed copies of the zone's layout elements. |
| 0xc8 | `mLayoutElementNum` | `u32` |  | How many. |
| 0xd0 | `mpContentsPool` | `nZone::cContentsPool*` |  | The zone's contents pool. |
| 0xd8 | `mpGroupManagerDTI` | `const MtDTI*` |  | The class of the group managers it makes. |
| 0xe0 | `mGroupManagerArray` | `MtTypedArray<cZoneLayout::cInGameGroupManager>` | 32 | One in-game group manager per resource group. |
| 0x100 | `mpDynamicBvhMaster` | `cZoneLayout::cDynamicBVHMaster*` |  | The dynamic BVH for moving elements. |
| 0x108 | `mFlgActive` | `bool` |  | The layout is active. |
| 0x109 | `mFlgEnableApplyOffset` | `bool` |  | Apply `mWorldOffset`. |
| 0x10a | `mFlgEnableQuaternion` | `bool` |  | Apply `mQuaternion`. |

## Values

No `cZoneLayout` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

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

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).
