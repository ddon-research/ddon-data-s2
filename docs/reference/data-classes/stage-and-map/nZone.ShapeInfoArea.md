# `nZone::ShapeInfoArea`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::ShapeInfoArea : nZone::ShapeInfoBase : MtObject` |
| Size | 112 bytes (0x70), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `AreaHitShape::NativeAllocInfo::pShapeBoxArray` |
| Reached from | [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mHeight` | `f32` |  |  |
| 0x14 | `mBottom` | `f32` |  |  |
| 0x18 | `mConcaveStatus` | `u32` |  |  |
| 0x1c | `mFlgConvex` | `bool` |  |  |
| 0x20 | `mVertex` | `MtVector3[4]` | 64 |  |
| 0x60 | `mConcaveCrossPos` | `MtVector3` | 16 |  |

## Enums

### `nZone::ShapeInfoArea::CONCAVE_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CONCAVE_DEFAULT` | 0 |  |
| `CONCAVE_VERTEX_ROLL_INVERSE` | 1 |  |
| `CONCAVE_CROSS_0312` | 2 |  |
| `CONCAVE_CROSS_0123` | 3 |  |

## Where the code reads it

- `AreaHitShape::load` (`shared/cAreaHit.cpp`)
- `nZone::ShapeInfoArea::MyDTI::newInstance` (`shared/nZone.cpp`)
- `nZone::cLayoutElement::loadBeforeAllocateAlign16` (`shared/nZone.cpp`)
- `rGUIMapSetting::cData::setShapeType` (`rGUIMapSetting/rGUIMapSetting.cpp`)
- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)
- `sOccluderEx::Shape::setShapeType` (`shared/sOccluderExt.cpp`)

## Related

- Base: [`nZone::ShapeInfoBase`](nZone.ShapeInfoBase.md)
- The resource: [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
