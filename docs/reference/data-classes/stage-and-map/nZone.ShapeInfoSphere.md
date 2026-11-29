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

No `nZone::ShapeInfoSphere` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AreaHitShape::load` (`shared/cAreaHit.cpp`)
- `nZone::ShapeInfoSphere::MyDTI::newInstance` (`shared/nZone.cpp`)
- `nZone::cLayoutElement::loadBeforeAllocateAlign16` (`shared/nZone.cpp`)
- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)
- `sOccluderEx::Shape::setShapeType` (`shared/sOccluderExt.cpp`)

## Related

- Base: [`nZone::ShapeInfoBase`](nZone.ShapeInfoBase.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
