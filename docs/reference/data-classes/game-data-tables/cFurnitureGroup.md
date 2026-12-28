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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cFurnitureGroup` records: 9 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 9 | 9 | `1` | `11` | `1` (1), `10` (1), `11` (1) |
| `mCameraNo` | 0xc | 9 | 9 | `120` | `128` | `120` (1), `121` (1), `122` (1) |
| `mGmdIdx` | 0x10 | 9 | 9 | `0` | `8` | `0` (1), `1` (1), `2` (1) |
| `mSortNo` | 0x14 | 9 | 9 | `1` | `80` | `1` (1), `10` (1), `20` (1) |

## Where the code reads it

- `nFurnitureMenuFlow::cFurnitureGroupListItems::getCameraNo` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureGroupListItems::getItemString` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureGroupListItems::init` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `rFurnitureGroup::loadData` (`recompilation/src/DD_ONLINE/prog/rFurnitureItem.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFurnitureGroup`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rFurnitureGroup`](../../resource-classes/game-data-tables/rFurnitureGroup.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

## Sample

A file of [`rFurnitureGroup`](../../resource-classes/game-data-tables/rFurnitureGroup.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/param/furniture_group.fng.json`](/client/02030004-v2/MyRoom/param/furniture_group.fng.json).
