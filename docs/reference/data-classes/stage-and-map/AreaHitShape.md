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

The reconstruction's own `load` ran over 2,440 files of the resource classes that hold `AreaHitShape`; no value of `AreaHitShape` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AHShapeBox::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeBoxRotate::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeCone::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeCylinder::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapePolygon::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeSphere::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeTriangle::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `cAreaHit::applyWorldOffset` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `cAreaHit::copyShape` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `cGroupParam::cLifeArea::copy` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::cLifeArea::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::cLifeArea::save` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::distNearLifeAreaCenter` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::initAreaHit` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::isKillAreaInside` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::isLifeAreaInside` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::isLoadAreaInside` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::setAreaOffset` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cScenario::copyData` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- `cScenario::getAreaShape` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- `cScenario::setAreaShape` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- `cScenario::setName` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- `rGUIMapSetting::cData::load` (`recompilation/src/DD_ONLINE/prog/rGUIMapSetting.cpp`)
- `rGUIMapSetting::cData::save` (`recompilation/src/DD_ONLINE/prog/rGUIMapSetting.cpp`)
- and 3 more

## Related

- Base: `MtObject`
- The resource classes: [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp.json`](/client/02030004-v2/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp.json).
