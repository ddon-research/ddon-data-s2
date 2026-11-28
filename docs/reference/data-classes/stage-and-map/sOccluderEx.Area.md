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
| 0x8 | `mAreaName` | `MtString` | 8 |  |
| 0x10 | `mPrio` | `u32` |  |  |
| 0x18 | `mShapeList` | `MtArray` | 32 |  |
| 0x38 | `mprOCC` | `rOccluder*` |  |  |
| 0x40 | `mbOCC` | `bool` |  |  |

## Where the code reads it

- `rOccluderEx::getArea` (`shared/rOccluderExt.cpp`)
- `rOccluderEx::getAreaShape` (`shared/rOccluderExt.cpp`)
- `rOccluderEx::getAreaShapeNum` (`shared/rOccluderExt.cpp`)
- `sOccluderEx::Area::MyDTI::newInstance` (`shared/sOccluderExt.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOccluderEx`](../../resource-classes/stage-and-map/rOccluderEx.md)

<!-- data-model:generated end -->
