# `cFurnitureLayout`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFurnitureLayout : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rFurnitureItem.h` |
| Reached from | [`rFurnitureLayout`](../../resource-classes/game-data-tables/rFurnitureLayout.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mID` | `u32` |  |  |
| 0xc | `mGroupId` | `u32` |  |  |
| 0x10 | `mIsRemovable` | `bool` |  |  |
| 0x11 | `mSortNo` | `u8` |  |  |
| 0x14 | `mGmdIdx` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cFurnitureLayout::MyDTI::newInstance` (`shared/rFurnitureItem.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rFurnitureItem.cpp`)
- `getDataNum` (`shared/rFurnitureItem.cpp`)
- `load` (`shared/rFurnitureItem.cpp`)
- `loadCore` (`shared/rFurnitureItem.cpp`)
- `rFurnitureLayout::loadData` (`shared/rFurnitureItem.cpp`)
- `save` (`derived/rFurnitureLayout.save.cpp`)
- `~rTbl2` (`shared/rFurnitureItem.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rFurnitureLayout`](../../resource-classes/game-data-tables/rFurnitureLayout.md)

<!-- data-model:generated end -->
