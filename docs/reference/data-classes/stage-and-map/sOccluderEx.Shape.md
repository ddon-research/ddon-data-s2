# `sOccluderEx::Shape`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `sOccluderEx::Shape : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/sOccluderExt.h` |
| Reached from | [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mbEnable` | `bool` |  | The shape is on. |
| 0xc | `mType` | `nZone::ShapeInfoBase::SHAPE_TYPE` |  | Its `nZone::ShapeInfoBase::SHAPE_TYPE`. |
| 0x10 | `mpZShape` | `nZone::ShapeInfoBase*` |  | The shape. |

## Values

No `sOccluderEx::Shape` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rOccluderEx::getAreaShape` (`shared/rOccluderExt.cpp`)
- `sOccluderEx::Area::getShape` (`shared/sOccluderExt.cpp`)
- `sOccluderEx::Shape::MyDTI::newInstance` (`shared/sOccluderExt.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md)

<!-- data-model:generated end -->
