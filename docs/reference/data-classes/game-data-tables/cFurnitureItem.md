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
| 0x10 | `mOmId` | `u32` |  | The object placed for it, an `Om` id (502930 up). 999999, in 12 records, stands for a piece that has no place in [`cFurnitureData`](cFurnitureData.md) (`cFurniture::setFurnitureLayout`). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cFurnitureItem` records: 90 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemId` | 0x8 | 90 | 90 | `11760` (Arisen's Desk) | `17105` (PlayStation® Awards Trophy) | `11760` (Arisen's Desk) (1), `13225` (Mini Table) (1), `13226` (Cabinet) (1) |
| `mLayoutId` | 0xc | 90 | 34 | `1` | `38` | `17` (8), `4` (8), `14` (5) |
| `mOmId` | 0x10 | 90 | 79 | `502930` | `999999` | `999999` (12), `502930` (1), `502931` (1) |

The names come from the game's message files (`item_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `cFurniture::setFurnitureLayout` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `rFurnitureItem::loadData` (`recompilation/src/DD_ONLINE/prog/rFurnitureItem.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFurnitureItem`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rFurnitureItem`](../../resource-classes/game-data-tables/rFurnitureItem.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

## Sample

A file of [`rFurnitureItem`](../../resource-classes/game-data-tables/rFurnitureItem.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/param/furniture_item.fni.json`](/client/02030004-v2/MyRoom/param/furniture_item.fni.json).
