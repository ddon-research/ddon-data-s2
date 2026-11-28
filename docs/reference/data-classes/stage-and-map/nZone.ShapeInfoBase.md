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
| 0x8 | `mDecay` | `f32` |  |  |
| 0xc | `mIsNativeData` | `bool` |  |  |

## Enums

### `nZone::ShapeInfoBase::SHAPE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHAPE_TYPE_NONE` | 0 |  |
| `SHAPE_TYPE_AREA` | 1 |  |
| `SHAPE_TYPE_AABB` | 2 |  |
| `SHAPE_TYPE_OBB` | 3 |  |
| `SHAPE_TYPE_SPHERE` | 4 |  |
| `SHAPE_TYPE_CAPSULE` | 5 |  |
| `SHAPE_TYPE_CYLINDER` | 6 |  |
| `SHAPE_TYPE_POINT` | 7 |  |
| `SHAPE_TYPE_LINE` | 8 |  |
| `SHAPE_TYPE_PANEL` | 9 |  |
| `SHAPE_TYPE_CONE` | 10 |  |
| `SHAPE_TYPE_GLOBAL` | 11 |  |
| `SHAPE_TYPE_NUM` | 12 |  |
| `SHAPE_TYPE_INVALID` | -1 |  |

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
