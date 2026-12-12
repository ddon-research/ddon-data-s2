# `cGatheringItem`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGatheringItem : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rGatheringItem.h` |
| Reached from | [`rGatheringItem`](../../resource-classes/game-data-tables/rGatheringItem.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemNo` | `u32` |  | The tool item, an item id of the item list: 57 Pickaxe, 58 Lumber Knife, 9401 Enhanced Pickaxe, 9402 Enhanced Lumber Knife, 9403 Enhanced Lockpick, 9404 Artisan's Pickaxe, 9405 Artisan's Lumber Knife, 9406 All-Purpose Lockpick. *(names: the item list)* |
| 0xc | `mType` | `u32` |  | The kind of gathering point the tool works on, 1 to 13. *(inferred: the field name and the tools named; the gathering-point kinds are not resolved)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cGatheringItem` records: 24 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemNo` | 0x8 | 24 | 9 | `57` (Pickaxe) | `9406` (All-Purpose Lockpick) | `9404` (Artisan's Pickaxe) (6), `9401` (Enhanced Pickaxe) (4), `9405` (Artisan's Lumber Knife) (3) |
| `mType` | 0xc | 24 | 12 | `1` | `14` | `1` (3), `12` (3), `5` (3) |

The names come from the game's message files (`item_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `rGatheringItem::loadData` (`recompilation/src/DD_ONLINE/prog/rGatheringItem.cpp`)
- `sOmManager::getGatheringItem` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGatheringItem`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rGatheringItem`](../../resource-classes/game-data-tables/rGatheringItem.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGatheringItem`](../../resource-classes/game-data-tables/rGatheringItem.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/gathering_item.gat.json`](/client/02030004-v2/game_common/param/gathering_item.gat.json).
