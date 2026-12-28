# `nZone::ShapeInfoBase`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::ShapeInfoBase : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `AreaHitShape::mpZone`, `nZone::cLayoutElement::mpShapeInfo`, `sOccluderEx::Shape::mpZShape` |
| Reached from | [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md), [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md), [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDecay` | `f32` |  | How far the zone's effect fades past its edge, in world units *(inferred: the name; the unit a lead)*. |
| 0xc | `mIsNativeData` | `bool` |  | The shape lives in a resource's buffer rather than its own allocation *(inferred: the name, as `AreaHitShape::mIsDeleteZone`)*. |

## Enums

### `nZone::ShapeInfoBase::SHAPE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHAPE_TYPE_NONE` | 0 | No shape. |
| `SHAPE_TYPE_AREA` | 1 | A vertical prism over four ground points: `ShapeInfoArea`. |
| `SHAPE_TYPE_AABB` | 2 | An axis-aligned box: `ShapeInfoAABB`. |
| `SHAPE_TYPE_OBB` | 3 | An oriented box: `ShapeInfoOBB`. |
| `SHAPE_TYPE_SPHERE` | 4 | A sphere: `ShapeInfoSphere`. |
| `SHAPE_TYPE_CAPSULE` | 5 | A capsule *(no class of it in this closure)*. |
| `SHAPE_TYPE_CYLINDER` | 6 | A cylinder: `ShapeInfoCylinder`. |
| `SHAPE_TYPE_POINT` | 7 | A point *(no class of it in this closure)*. |
| `SHAPE_TYPE_LINE` | 8 | A line *(no class of it in this closure)*. |
| `SHAPE_TYPE_PANEL` | 9 | A panel *(no class of it in this closure)*. |
| `SHAPE_TYPE_CONE` | 10 | A cone: `ShapeInfoCone`. |
| `SHAPE_TYPE_GLOBAL` | 11 | The whole space *(inferred: the name)*. |
| `SHAPE_TYPE_NUM` | 12 | The count of shape types. |
| `SHAPE_TYPE_INVALID` | -1 | An invalid type. |

## Values

The reconstruction's own `load` ran over 5,598 files of the resource classes that hold `nZone::ShapeInfoBase`; no value of `nZone::ShapeInfoBase` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AreaHitShape::createShape` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::getZone` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::setZone` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `cGroupParam::isLoadAreaInside` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cSoundLayoutInfo::getOriginalShape` (`recompilation/src/DD_ONLINE/prog/uSoundZoneBase.cpp`)
- `cZoneLayout::cDynamicBVHMaster::update` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneMultiStack::isContactShape` (`recompilation/src/DD_ONLINE/prog/cZoneListenerMulti.cpp`)
- `nSoundZone::getShapeFromZoneLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- `nZone::ShapeInfoAABB::copy` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoAABB::movePosition` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoAABB::mulMatrix` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::copy` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::movePosition` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::mulMatrix` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::mulMatrixByRotTransXYZ` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::rotation` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::rotationAngle` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCapsule::copy` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCapsule::movePosition` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCapsule::mulMatrix` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCapsule::rotation` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCone::copy` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCone::movePosition` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCone::mulMatrix` (`recompilation/src/XFramework/nZone.cpp`)
- and 43 more

## Related

- Base: `MtObject`
- The resource classes: [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md), [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md), [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp.json`](/client/02030004-v2/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp.json).
