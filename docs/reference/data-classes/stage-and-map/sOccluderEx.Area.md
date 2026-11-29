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

No `sOccluderEx::Area` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rOccluderEx::getArea` (`shared/rOccluderExt.cpp`)
- `rOccluderEx::getAreaShape` (`shared/rOccluderExt.cpp`)
- `rOccluderEx::getAreaShapeNum` (`shared/rOccluderExt.cpp`)
- `sOccluderEx::Area::MyDTI::newInstance` (`shared/sOccluderExt.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md)

<!-- data-model:generated end -->
