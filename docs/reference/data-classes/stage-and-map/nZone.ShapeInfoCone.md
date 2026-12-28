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

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `nZone::ShapeInfoCone`; no value of `nZone::ShapeInfoCone` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AreaHitShape::createShape` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::getCenter` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::load` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `nZone::cLayoutElement::loadBeforeAllocateAlign16` (`recompilation/src/XFramework/nZone.cpp`)
- `rLayoutGroupParamList::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)

## Related

- Base: [`nZone::ShapeInfoBase`](nZone.ShapeInfoBase.md)
- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
