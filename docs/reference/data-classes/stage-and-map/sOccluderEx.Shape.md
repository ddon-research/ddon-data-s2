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

The reconstruction's own `load` ran over 17 files of the resource classes that hold `sOccluderEx::Shape`; no value of `sOccluderEx::Shape` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rOccluderEx::getAreaShape` (`recompilation/src/DD_ONLINE/prog/rOccluderExt.cpp`)
- `sOccluderEx::Area::getShape` (`recompilation/src/DD_ONLINE/prog/sOccluderExt.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00.oce.json`](/client/02030004-v2/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00.oce.json).
