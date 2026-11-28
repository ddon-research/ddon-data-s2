# `cStartPosArea`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStartPosArea : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStartPosArea.h` |
| Reached from | [`rStartPosArea`](../../resource-classes/stage-and-map/rStartPosArea.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStartPosNo` | `u16` |  |  |
| 0xa | `mAreaId` | `u16` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cStartPosArea::MyDTI::newInstance` (`rStartPosArea/rStartPosArea.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rStartPosArea/rStartPosArea.cpp`)
- `getDataNum` (`rStartPosArea/rStartPosArea.cpp`)
- `load` (`rStartPosArea/rStartPosArea.cpp`)
- `loadCore` (`rStartPosArea/rStartPosArea.cpp`)
- `rStartPosArea::loadData` (`rStartPosArea/rStartPosArea.cpp`)
- `save` (`derived/rStartPosArea.save.cpp`)
- `~rTbl2` (`rStartPosArea/rStartPosArea.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStartPosArea`](../../resource-classes/stage-and-map/rStartPosArea.md)

<!-- data-model:generated end -->
