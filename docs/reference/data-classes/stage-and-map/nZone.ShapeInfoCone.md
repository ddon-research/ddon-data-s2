# `nZone::ShapeInfoCone`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::ShapeInfoCone : nZone::ShapeInfoBase : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `AreaHitShape::NativeAllocInfo::pShapeConeArray` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mHeight` | `f32` |  | The cone's height *(inferred: the name)*. |
| 0x14 | `mTopRadius` | `f32` |  | The radius at the top *(inferred: the name)*. |
| 0x20 | `mPos` | `MtVector3` | 16 | The cone's base position *(inferred: the name)*. |
| 0x30 | `mBottomRadius` | `f32` |  | The radius at the bottom *(inferred: the name)*. |

## Values

No `nZone::ShapeInfoCone` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AreaHitShape::load` (`shared/cAreaHit.cpp`)
- `nZone::cLayoutElement::loadBeforeAllocateAlign16` (`shared/nZone.cpp`)
- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)

## Related

- Base: [`nZone::ShapeInfoBase`](nZone.ShapeInfoBase.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
