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

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/common/item_name.gmd` (`ITEM_NAME_12055`, `ITEM_NAME_12431`, `ITEM_NAME_12676`).

## Where the code reads it

- `allocData` (`rEquipPreset/rEquipPreset.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cEquipPreset::MyDTI::newInstance` (`rEquipPreset/rEquipPreset.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEquipPreset/rEquipPreset.cpp`)
- `getDataNum` (`rEquipPreset/rEquipPreset.cpp`)
- `load` (`rEquipPreset/rEquipPreset.cpp`)
- `loadCore` (`rEquipPreset/rEquipPreset.cpp`)
- `rEquipPreset::loadCore` (`rEquipPreset/rEquipPreset.cpp`)
- `rEquipPreset::loadData` (`rEquipPreset/rEquipPreset.cpp`)
- `save` (`derived/rEquipPreset.save.cpp`)
- `~rTbl2` (`rEquipPreset/rEquipPreset.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEquipPreset`](../../resource-classes/game-data-tables/rEquipPreset.md)

<!-- data-model:generated end -->
