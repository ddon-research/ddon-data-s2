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
| 0x10 | `mHeight` | `f32` |  | The prism's top, the height above its bottom *(inferred: the name)*. |
| 0x14 | `mBottom` | `f32` |  | The prism's bottom height *(inferred: the name)*. |
| 0x18 | `mConcaveStatus` | `u32` |  | A `CONCAVE_STATUS`: how the four points form a concave quad, if they do. |
| 0x1c | `mFlgConvex` | `bool` |  | The four points form a convex quad *(inferred: the name)*. |
| 0x20 | `mVertex` | `MtVector3[4]` | 64 | The four ground points of the area, in world units. |
| 0x60 | `mConcaveCrossPos` | `MtVector3` | 16 | Where the diagonals of a concave quad cross *(inferred: the name and `CONCAVE_CROSS_*`)*. |

## Enums

### `nZone::ShapeInfoArea::CONCAVE_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CONCAVE_DEFAULT` | 0 | Convex: no special handling *(inferred: the name)*. |
| `CONCAVE_VERTEX_ROLL_INVERSE` | 1 | The points wind the other way *(inferred: the name)*. |
| `CONCAVE_CROSS_0312` | 2 | Concave: split along the diagonal 0-3-1-2 *(inferred: the name)*. |
| `CONCAVE_CROSS_0123` | 3 | Concave: split along the diagonal 0-1-2-3 *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 2,286 files of the resource classes that hold `nZone::ShapeInfoArea`; no value of `nZone::ShapeInfoArea` is recorded from them. Generated from the client's files; do not edit by hand.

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
