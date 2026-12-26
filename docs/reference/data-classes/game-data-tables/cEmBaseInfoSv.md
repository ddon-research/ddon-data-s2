# `cEmBaseInfoSv`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmBaseInfoSv : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmBaseInfoSv.h` |
| Reached from | [`rEmBaseInfoSv`](../../resource-classes/game-data-tables/rEmBaseInfoSv.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEnemyID` | `u32` |  | The enemy, an enemy id of `enemy_group.emg` (65792 "Goblin", 65793 "Goblin Fighter", ...): 388 ids. |
| 0xc | `mEmCategory` | `u32` |  | The enemy's categories, bit `1 << nEnemy::EM_CATEGORY`: 2 demi-human (Goblin), 4 beast, 4096 human, 65536 erosion, ... (the enum; ddon-extractor's decode agrees). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmBaseInfoSv` records: 388 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEnemyID` | 0x8 | 388 | 388 | `65792` (Goblin) | `1048837` (Spirit Dragon Willmia) | `100096` (1), `100352` (Spider) (1), `102400` (Chicken) (1) |
| `mEmCategory` | 0xc | 388 | 17 | `2` | `131070` | `2` (50), `4096` (44), `4` (36) |

The names come from the game's message files (`enemy_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `rEmBaseInfoSv::loadData` (`recompilation/src/DD_ONLINE/prog/rEmBaseInfoSv.cpp`)
- `sEnemyManager::isCategoryActive` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmBaseInfoSv`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEmBaseInfoSv`](../../resource-classes/game-data-tables/rEmBaseInfoSv.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEmBaseInfoSv`](../../resource-classes/game-data-tables/rEmBaseInfoSv.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/emBaseInfo.ebi_sv.json`](/client/02030004-v2/em_common/obj/em/emParams/emBaseInfo.ebi_sv.json).
