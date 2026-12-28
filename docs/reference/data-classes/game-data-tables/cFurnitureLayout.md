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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cFurnitureLayout` records: 35 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 35 | 35 | `1` | `38` | `1` (1), `10` (1), `11` (1) |
| `mGroupId` | 0xc | 35 | 9 | `1` | `11` | `2` (8), `1` (6), `4` (6) |
| `mIsRemovable` | 0x10 | 35 | 2 |  |  | `true` (26), `false` (9) |
| `mSortNo` | 0x11 | 35 | 34 | `11` | `94` | `33` (2), `11` (1), `12` (1) |
| `mGmdIdx` | 0x14 | 35 | 35 | `0` | `34` | `0` (1), `1` (1), `10` (1) |

## Where the code reads it

- `cFurniture::change` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::add` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::getItemListIndex` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::getItemListSize` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::getItemString` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `rFurnitureLayout::loadData` (`recompilation/src/DD_ONLINE/prog/rFurnitureItem.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFurnitureLayout`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rFurnitureLayout`](../../resource-classes/game-data-tables/rFurnitureLayout.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

## Sample

A file of [`rFurnitureLayout`](../../resource-classes/game-data-tables/rFurnitureLayout.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/param/furniture_layout.fnl.json`](/client/02030004-v2/MyRoom/param/furniture_layout.fnl.json).
