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
| 0x8 | `mID` | `u32` |  | The slot's id, 1 to 35; its names include Table Type, Balcony, Cabinet Type and Carpet Type. *(names: the GMD through ddon-extractor)* |
| 0xc | `mGroupId` | `u32` |  | The group the slot belongs to, a [`cFurnitureGroup`](cFurnitureGroup.md)`::mID`. *(inferred: the field name and the shared range)* |
| 0x10 | `mIsRemovable` | `bool` |  | Whether the furniture in the slot can be taken out: true in 26 of 35. *(inferred: the field name)* |
| 0x11 | `mSortNo` | `u8` |  | The order in the menu. *(inferred: the field name)* |
| 0x14 | `mGmdIdx` | `u32` |  | The index of the slot's name in its GMD message file. *(the names resolve through it in ddon-extractor)* |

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
