# `AreaHitShape`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `AreaHitShape : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cAreaHit.h` |
| Held by | `cAreaHit::mpShape`, `cGroupParam::mAreaHitShapeList`, `cGroupParam::mKillAreaList`, `cGroupParam::cLifeArea::mShapeList`, `nLayoutGroupParam::NativeAllocInfo::pAreaHitShapeArray`, `rGUIMapSetting::cData::mpShape`, `rStageCustomPartsEx::AreaParam::mAreaHitShapeList` |
| Reached from | [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mName` | `MtString` | 8 | The shape's name, a length-prefixed string; first read of `AreaHitShape::load`. |
| 0x10 | `mCheckAngle` | `f32` |  | The angle a target must face within to count as inside, tested when `mAngleFlag` is set *(read by `load`; the test from the name, inferred)*. |
| 0x14 | `mCheckRange` | `f32` |  | The range of that angle test *(read by `load`; inferred: the name)*. |
| 0x18 | `mCheckToward` | `f32` |  | The direction the target must move toward, tested when `mTowardFlag` is set *(read by `load`; inferred: the name)*. |
| 0x1c | `mAngleFlag` | `bool` |  | Turns the angle test on *(read by `load`; inferred: the name)*. |
| 0x1d | `mTowardFlag` | `bool` |  | Turns the toward test on *(read by `load`; inferred: the name)*. |
| 0x1e | `mIsDeleteZone` | `bool` |  | Not in the file: `load` sets it true when it allocates the zone shape itself and false when the shape comes from the shared buffer (`NativeAllocInfo`), so the destructor frees only its own. |
| 0x20 | `mpZone` | `ZShape*` |  | The zone shape. After the six fields above, `load` reads an `s32` `AREAHIT_SHAPE_TYPE_ENUM` and creates the matching kind: box → `nZone::ShapeInfoArea`, sphere, cylinder, cone, AABB or OBB; then the shape's own `loadBinary`. Type none leaves it null. |
| 0x30 | `mZoneBoundingBox` | `MtAABB` | 32 | Not in the file: the shape's bounding box, `mpZone->getAABB()` after the load. |

## Values

No `AreaHitShape` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AHShapeBox::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeBoxRotate::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeCone::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeCylinder::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapePolygon::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeSphere::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeTriangle::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AreaHitShape::MyDTI::newInstance` (`shared/cAreaHit.cpp`)
- `cAreaHit::copyShape` (`shared/cAreaHit.cpp`)
- `cGroupParam::cLifeArea::load` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::cLifeArea::save` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::isKillAreaInside` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::load` (`shared/rLayoutGroupParam.cpp`)
- `cScenario::copyData` (`shared/cScenario.cpp`)
- `cScenario::getAreaShape` (`shared/cScenario.cpp`)
- `cScenario::setAreaShape` (`shared/cScenario.cpp`)
- `nDDOIO::readMtArray` (`shared/rStageCustomPartsEx.cpp`)
- `rGUIMapSetting::cData::load` (`rGUIMapSetting/rGUIMapSetting.cpp`)
- `rGUIMapSetting::cData::save` (`rGUIMapSetting/rGUIMapSetting.cpp`)
- `rLayoutGroupParamList::destruct` (`shared/rLayoutGroupParam.cpp`)
- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)
- `~MtTypedArray` (`rStageConnect/cPartsGroupList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)
- The resource: [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md)

<!-- data-model:generated end -->
