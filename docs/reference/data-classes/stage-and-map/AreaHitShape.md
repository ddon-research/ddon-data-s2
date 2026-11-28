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
| 0x8 | `mName` | `MtString` | 8 |  |
| 0x10 | `mCheckAngle` | `f32` |  |  |
| 0x14 | `mCheckRange` | `f32` |  |  |
| 0x18 | `mCheckToward` | `f32` |  |  |
| 0x1c | `mAngleFlag` | `bool` |  |  |
| 0x1d | `mTowardFlag` | `bool` |  |  |
| 0x1e | `mIsDeleteZone` | `bool` |  |  |
| 0x20 | `mpZone` | `ZShape*` |  |  |
| 0x30 | `mZoneBoundingBox` | `MtAABB` | 32 |  |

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
