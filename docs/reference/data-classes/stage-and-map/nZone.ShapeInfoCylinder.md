# `nZone::ShapeInfoCylinder`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::ShapeInfoCylinder : nZone::ShapeInfoBase : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `AreaHitShape::NativeAllocInfo::pShapeCylinderArray` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mCylinder` | `MtCylinder` | 48 | The cylinder: two end points and a radius. `AreaHitShape::load` first sets (0,0,0) to (0,100,0), radius 50, then the shape's own `loadBinary` reads it. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `nZone::ShapeInfoCylinder`; no value of `nZone::ShapeInfoCylinder` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AreaHitShape::createShape` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::getCenter` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::load` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `nZone::cLayoutElement::loadBeforeAllocateAlign16` (`recompilation/src/XFramework/nZone.cpp`)
- `rLayoutGroupParamList::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `sOccluderEx::Shape::setShapeType` (`recompilation/src/DD_ONLINE/prog/sOccluderExt.cpp`)

## Related

- Base: [`nZone::ShapeInfoBase`](nZone.ShapeInfoBase.md)
- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
