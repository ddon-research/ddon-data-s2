# `nZone::ShapeInfoOBB`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::ShapeInfoOBB : nZone::ShapeInfoBase : MtObject` |
| Size | 112 bytes (0x70), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `AreaHitShape::NativeAllocInfo::pShapeOBBArray` |
| Reached from | [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mOBB` | `MtOBB` | 80 |  |
| 0x60 | `mDecayY` | `f32` |  |  |
| 0x64 | `mDecayZ` | `f32` |  |  |
| 0x68 | `mIsEnableExtendedDecay` | `bool` |  |  |

## Where the code reads it

- `AreaHitShape::load` (`shared/cAreaHit.cpp`)
- `nZone::ShapeInfoOBB::MyDTI::newInstance` (`shared/nZone.cpp`)
- `nZone::cLayoutElement::loadBeforeAllocateAlign16` (`shared/nZone.cpp`)
- `rGUIMapSetting::cData::setShapeType` (`rGUIMapSetting/rGUIMapSetting.cpp`)
- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)
- `sOccluderEx::Shape::setShapeType` (`shared/sOccluderExt.cpp`)

## Related

- Base: [`nZone::ShapeInfoBase`](nZone.ShapeInfoBase.md)
- The resource: [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
