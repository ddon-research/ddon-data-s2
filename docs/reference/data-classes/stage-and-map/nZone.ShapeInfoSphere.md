# `nZone::ShapeInfoSphere`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::ShapeInfoSphere : nZone::ShapeInfoBase : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `AreaHitShape::NativeAllocInfo::pShapeSphereArray` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mSphere` | `MtSphere` | 16 | The sphere: centre and radius, in world units. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `nZone::ShapeInfoSphere`; no value of `nZone::ShapeInfoSphere` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AreaHitShape::createShape` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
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
