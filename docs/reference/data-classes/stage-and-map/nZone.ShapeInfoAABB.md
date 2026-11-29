# `nZone::ShapeInfoAABB`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::ShapeInfoAABB : nZone::ShapeInfoBase : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `AreaHitShape::NativeAllocInfo::pShapeAABBArray` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mAABB` | `MtAABB` | 32 | The box, minimum and maximum corners in world units. |
| 0x30 | `mDecayY` | `f32` |  | The fade distance along Y, with `mIsEnableExtendedDecay` *(inferred: the name)*. |
| 0x34 | `mDecayZ` | `f32` |  | The fade distance along Z, with `mIsEnableExtendedDecay` *(inferred: the name)*. |
| 0x38 | `mIsEnableExtendedDecay` | `bool` |  | Use a fade distance per axis instead of the one `mDecay` *(inferred: the name)*. |

## Values

No `nZone::ShapeInfoAABB` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AreaHitShape::load` (`shared/cAreaHit.cpp`)
- `nZone::ShapeInfoAABB::MyDTI::newInstance` (`shared/nZone.cpp`)
- `nZone::cLayoutElement::loadBeforeAllocateAlign16` (`shared/nZone.cpp`)
- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)
- `sOccluderEx::Shape::setShapeType` (`shared/sOccluderExt.cpp`)

## Related

- Base: [`nZone::ShapeInfoBase`](nZone.ShapeInfoBase.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
