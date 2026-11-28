# `cFurnitureGroup`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFurnitureGroup : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rFurnitureItem.h` |
| Reached from | [`rFurnitureGroup`](../../resource-classes/game-data-tables/rFurnitureGroup.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mID` | `u32` |  | The group's id, 1 to 11; the extractor's names for the nine groups: Study, Kitchen, Bed, Table, Bath, Interior Decoration, Furniture, Loungewear and one more. *(names: the furniture GMD through ddon-extractor)* |
| 0xc | `mCameraNo` | `u32` |  | The camera that shows the group in the room, 120 to 128. *(inferred: the field name)* |
| 0x10 | `mGmdIdx` | `u32` |  | The index of the group's name in its GMD message file, 0 to 8. *(the names resolve through it in ddon-extractor)* |
| 0x14 | `mSortNo` | `u8` |  | The order in the menu: 1 to 80. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cFurnitureGroup::MyDTI::newInstance` (`shared/rFurnitureItem.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rFurnitureItem.cpp`)
- `getDataNum` (`shared/rFurnitureItem.cpp`)
- `load` (`shared/rFurnitureItem.cpp`)
- `loadCore` (`shared/rFurnitureItem.cpp`)
- `rFurnitureGroup::loadData` (`shared/rFurnitureItem.cpp`)
- `save` (`derived/rFurnitureGroup.save.cpp`)
- `~rTbl2` (`shared/rFurnitureItem.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rFurnitureGroup`](../../resource-classes/game-data-tables/rFurnitureGroup.md)

<!-- data-model:generated end -->
