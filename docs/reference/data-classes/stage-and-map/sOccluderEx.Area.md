# `sOccluderEx::Area`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `sOccluderEx::Area : MtObject` |
| Size | 72 bytes (0x48), a class |
| Header | `recompilation/src/DD_ONLINE/prog/sOccluderExt.h` |
| Reached from | [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAreaName` | `MtString` | 8 | The area's name. |
| 0x10 | `mPrio` | `u32` |  | Its priority where areas overlap *(inferred: the name)*. |
| 0x18 | `mShapeList` | `MtArray` | 32 | Its shapes. |
| 0x38 | `mprOCC` | `rOccluder*` |  | The occluders that apply inside it (`rOccluder`). |
| 0x40 | `mbOCC` | `bool` |  | The occluders are on *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 17 files of the resource classes that hold `sOccluderEx::Area`; no value of `sOccluderEx::Area` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rOccluderEx::getArea` (`recompilation/src/DD_ONLINE/prog/rOccluderExt.cpp`)
- `rOccluderEx::getAreaShape` (`recompilation/src/DD_ONLINE/prog/rOccluderExt.cpp`)
- `rOccluderEx::getAreaShapeNum` (`recompilation/src/DD_ONLINE/prog/rOccluderExt.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00.oce.json`](/client/02030004-v2/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00.oce.json).
