# `cHumanEnemyCustomSkill`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cHumanEnemyCustomSkill : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyCustomSkill.h` |
| Reached from | [`rHumanEnemyCustomSkill`](../../resource-classes/game-data-tables/rHumanEnemyCustomSkill.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The list's id, which a [`cHumanEnemyPreset`](cHumanEnemyPreset.md)`::mCustomSkillListId` names. *(inferred: the field names)* |
| 0xc | `mCustomSkill0` | `u32` |  | The first custom skill, a skill number of the job (0: none). *(inferred: the field name)* |
| 0x10 | `mCustomSkill1` | `u32` |  | The second custom skill. *(inferred: the field name)* |
| 0x14 | `mCustomSkill2` | `u32` |  | The third custom skill; 0 in 21 of 56. *(inferred: the field name)* |
| 0x18 | `mCustomSkill3` | `u32` |  | The fourth custom skill; 0 in 34 of 56. *(inferred: the field name)* |
| 0x1c | `mCustomLevel0` | `u32` |  | The first skill's level: 0, 3, 5, 7 or 10. *(inferred: the field name)* |
| 0x20 | `mCustomLevel1` | `u32` |  | The second skill's level. *(inferred: the field name)* |
| 0x24 | `mCustomLevel2` | `u32` |  | The third skill's level. *(inferred: the field name)* |
| 0x28 | `mCustomLevel3` | `u32` |  | The fourth skill's level. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cHumanEnemyCustomSkill` records: 56 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mId` | 0x8 | 56 | 56 | `1` | `57` | `1` (1), `10` (1), `11` (1) |
| `mCustomSkill0` | 0xc | 56 | 11 | `0` | `12` | `1` (15), `2` (11), `4` (7) |
| `mCustomSkill1` | 0x10 | 56 | 10 | `0` | `10` | `1` (9), `8` (9), `0` (8) |
| `mCustomSkill2` | 0x14 | 56 | 9 | `0` | `11` | `0` (21), `8` (10), `5` (8) |
| `mCustomSkill3` | 0x18 | 56 | 7 | `0` | `8` | `0` (34), `5` (7), `4` (6) |
| `mCustomLevel0` | 0x1c | 56 | 5 | `0` | `10` | `3` (19), `5` (15), `7` (13) |
| `mCustomLevel1` | 0x20 | 56 | 5 | `0` | `10` | `3` (17), `5` (14), `7` (13) |
| `mCustomLevel2` | 0x24 | 56 | 5 | `0` | `10` | `0` (21), `5` (11), `3` (10) |
| `mCustomLevel3` | 0x28 | 56 | 5 | `0` | `10` | `0` (35), `7` (9), `5` (5) |

## Where the code reads it

- `cContextPlayerInfo::setHumanEnemyCustomSkill` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `rHumanEnemyCustomSkill::loadData` (`recompilation/src/DD_ONLINE/prog/rHumanEnemyCustomSkill.cpp`)
- `sEnemyManager::getHumanEnemyCustomSkill` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHumanEnemyCustomSkill`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rHumanEnemyCustomSkill`](../../resource-classes/game-data-tables/rHumanEnemyCustomSkill.md)

<!-- data-model:generated end -->

## Sample

A file of [`rHumanEnemyCustomSkill`](../../resource-classes/game-data-tables/rHumanEnemyCustomSkill.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/hmem/customlist.hmcs.json`](/client/02030004-v2/game_common/param/hmem/customlist.hmcs.json).
