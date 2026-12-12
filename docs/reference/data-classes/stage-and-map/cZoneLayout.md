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

The reconstruction's own `load` ran over 3,141 files of the resource classes that hold `cZoneLayout`; no value of `cZoneLayout` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cZoneListener::registerTargetZoneLayout` (`recompilation/src/XFramework/cZoneListener.cpp`)
- `nSoundZone::getContentsFromZoneLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- `nSoundZone::getLayoutInfoFromZoneLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- `nSoundZone::getShapeFromZoneLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- `nZone::cLayoutElement::copyFromSystem` (`recompilation/src/XFramework/nZone.cpp`)
- `sZone::addZoneLayout` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::applyWorldOffset` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::createZoneLayout` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::move` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForGlobal` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForNonBroadPhase` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntime` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeAll` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGrid` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGroup` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::setQuaternion` (`recompilation/src/XFramework/sZone.cpp`)
- `uSoundGenerator::allStopNowRequestCommon` (`recompilation/src/DD_ONLINE/prog/uSoundGenerator.cpp`)
- `uSoundGenerator::generate` (`recompilation/src/DD_ONLINE/prog/uSoundGenerator.cpp`)
- `uSoundOcclusion::cBoundingBox::calcSetAABB` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `uSoundOcclusion::cBoundingBox::createAllBoundingBox` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `uSoundOcclusion::cBoundingBox::createBoundingBox` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `uSoundOcclusion::cBoundingBox::createPairWork` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `uSoundOcclusion::checkHitHollow` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `uSoundOcclusion::errorCheckZoneLayout` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `uSoundTrigger::clearZoneHit` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- and 7 more

## Related

- Base: `MtObject`
- The resource class: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

## Sample

A file of [`rZone`](../../resource-classes/stage-and-map/rZone.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json`](/client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json).
