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
| 0x8 | `mItemId` | `u32` |  | The item that is this piece of furniture, an item id of the item list (11760: Arisen's Desk; 13225: Mini Table; 13226: Cabinet). *(names: the item list through ddon-extractor)* |
| 0xc | `mLayoutId` | `u32` |  | The slot it goes in, a [`cFurnitureLayout`](cFurnitureLayout.md)`::mID`: Arisen's Desk goes in slot 1, Table Type, of the Study group. *(names: the GMD through ddon-extractor)* |
| 0x10 | `mOmId` | `u32` |  | The object placed for it, an `Om` id (502930 up); 999999 in 12 records. *(inferred: the field name; what 999999 stands for is not traced)* |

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
