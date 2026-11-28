# `cFurnitureItem`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFurnitureItem : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rFurnitureItem.h` |
| Reached from | [`rFurnitureItem`](../../resource-classes/game-data-tables/rFurnitureItem.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemId` | `u32` |  |  |
| 0xc | `mLayoutId` | `u32` |  |  |
| 0x10 | `mOmId` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cFurnitureItem::MyDTI::newInstance` (`shared/rFurnitureItem.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rFurnitureItem.cpp`)
- `getDataNum` (`shared/rFurnitureItem.cpp`)
- `load` (`shared/rFurnitureItem.cpp`)
- `loadCore` (`shared/rFurnitureItem.cpp`)
- `rFurnitureItem::loadData` (`shared/rFurnitureItem.cpp`)
- `save` (`derived/rFurnitureItem.save.cpp`)
- `~rTbl2` (`shared/rFurnitureItem.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rFurnitureItem`](../../resource-classes/game-data-tables/rFurnitureItem.md)

<!-- data-model:generated end -->
