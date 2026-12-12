# `cEquipPreset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEquipPreset : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEquipPreset.h` |
| Reached from | [`rEquipPreset`](../../resource-classes/game-data-tables/rEquipPreset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemId` | `u32` |  | One equipment piece of the preset, an item id of `itemlist.ipa` (0 for an empty slot): `job01` holds 9873 "Benefit Sword", 9874 "Benefit Shield", 9887 "Benefit Helm"; `coordinate02` 499 "Tunic", 9584 "Emblem Belt". 210 slots in 21 files. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEquipPreset` records: 210 records in 21 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemId` | 0x8 | 210 | 70 | `0` | `9902` (Benefit Cloak) | `0` (65), `997` (Limber Metal Hose) (7), `1012` (Wiseman Cloak) (4) |

The names come from the game's message files (`item_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `rEquipPreset::loadCore` (`recompilation/src/DD_ONLINE/prog/rEquipPreset.cpp`)
- `rEquipPreset::loadData` (`recompilation/src/DD_ONLINE/prog/rEquipPreset.cpp`)
- `rTbl2<cEquipPreset>::allocData` (`recompilation/src/DD_ONLINE/prog/rEquipPreset.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEquipPreset`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEquipPreset`](../../resource-classes/game-data-tables/rEquipPreset.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPreset`](../../resource-classes/game-data-tables/rEquipPreset.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/equip/coordinate01.equip_preset.json`](/client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/equip/coordinate01.equip_preset.json).
