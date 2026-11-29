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

No `nZone::ShapeInfoBase` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cSoundLayoutInfo::getOriginalShape` (`shared/uSoundZoneBase.cpp`)
- `cZoneMultiStack::isContactShape` (`shared/cZoneListenerMulti.cpp`)
- `nSoundZone::getShapeFromZoneLayout` (`shared/nSoundZone.cpp`)
- `nZone::ShapeInfoAABB::copy` (`shared/nZone.cpp`)
- `nZone::ShapeInfoAABB::movePosition` (`shared/nZone.cpp`)
- `nZone::ShapeInfoAABB::mulMatrix` (`shared/nZone.cpp`)
- `nZone::ShapeInfoArea::copy` (`shared/nZone.cpp`)
- `nZone::ShapeInfoArea::movePosition` (`shared/nZone.cpp`)
- `nZone::ShapeInfoArea::mulMatrix` (`shared/nZone.cpp`)
- `nZone::ShapeInfoArea::mulMatrixByRotTransXYZ` (`shared/nZone.cpp`)
- `nZone::ShapeInfoArea::rotation` (`shared/nZone.cpp`)
- `nZone::ShapeInfoArea::rotationAngle` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCapsule::copy` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCapsule::movePosition` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCapsule::mulMatrix` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCapsule::rotation` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCone::copy` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCone::movePosition` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCone::mulMatrix` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCylinder::copy` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCylinder::movePosition` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCylinder::mulMatrix` (`shared/nZone.cpp`)
- `nZone::ShapeInfoCylinder::rotation` (`shared/nZone.cpp`)
- `nZone::ShapeInfoLine::copy` (`shared/nZone.cpp`)
- `nZone::ShapeInfoLine::movePosition` (`shared/nZone.cpp`)
- and 25 more

## Related

- Base: `MtObject`
- The resource: [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)
- The resource: [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md)
- The resource: [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md)
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
