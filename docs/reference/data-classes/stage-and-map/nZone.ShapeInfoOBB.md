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
| 0x10 | `mOBB` | `MtOBB` | 80 | The box: a transform and half extents. |
| 0x60 | `mDecayY` | `f32` |  | The fade distance along the box's Y, with `mIsEnableExtendedDecay` *(inferred: the name)*. |
| 0x64 | `mDecayZ` | `f32` |  | The fade distance along the box's Z, with `mIsEnableExtendedDecay` *(inferred: the name)*. |
| 0x68 | `mIsEnableExtendedDecay` | `bool` |  | Use a fade distance per axis instead of the one `mDecay` *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 2,286 files of the resource classes that hold `nZone::ShapeInfoOBB`; no value of `nZone::ShapeInfoOBB` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AreaHitShape::createShape` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::getCenter` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::load` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `nZone::cLayoutElement::loadBeforeAllocateAlign16` (`recompilation/src/XFramework/nZone.cpp`)
- `rGUIMapSetting::cData::setShapeType` (`recompilation/src/DD_ONLINE/prog/rGUIMapSetting.cpp`)
- `rLayoutGroupParamList::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `sOccluderEx::Shape::setShapeType` (`recompilation/src/DD_ONLINE/prog/sOccluderExt.cpp`)

## Related

- Base: [`nZone::ShapeInfoBase`](nZone.ShapeInfoBase.md)
- The resource classes: [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUIMapSetting`](../../resource-classes/stage-and-map/rGUIMapSetting.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp.json`](/client/02030004-v2/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp.json).
