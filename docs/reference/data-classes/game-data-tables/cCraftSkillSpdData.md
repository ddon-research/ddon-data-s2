# `cCraftSkillSpdData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCraftSkillSpdData : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftSkillSpd.h` |
| Reached from | [`rCraftSkillSpd`](../../resource-classes/game-data-tables/rCraftSkillSpd.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSpdRate1` | `u32` |  | The craft time rate of kind 0, per mille, at the row's level: `cCraftSkill::getSpdRate(type, Lv)` takes row `Lv`, and `cCraftSkillSpdData::getRate(type)` returns `mSpdRate1` for type 0. 1000 at level 0 falling to 400 at 120. |
| 0xc | `mSpdRate2` | `u32` |  | The rate of kind 1 (`getRate(1)`): 995 falling to 40. |

## Enums

### `cCraftSkillSpdData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 3 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCraftSkillSpdData` records: 363 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSpdRate1` | 0x8 | 363 | 121 | `400` | `1000` | `1000` (3), `400` (3), `406` (3) |
| `mSpdRate2` | 0xc | 363 | 111 | `40` | `995` | `78` (6), `79` (6), `80` (6) |

## Where the code reads it

- `cCraftSkill::getSpdRate` (`recompilation/src/DD_ONLINE/prog/cCraftSkill.cpp`)
- `rCraftSkillSpd::loadData` (`recompilation/src/DD_ONLINE/prog/rCraftSkillSpd.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftSkillSpd`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCraftSkillSpd`](../../resource-classes/game-data-tables/rCraftSkillSpd.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCraftSkillSpd`](../../resource-classes/game-data-tables/rCraftSkillSpd.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/craft_common/craft/craftskill_spd.cks.json`](/client/02030004-v2/craft_common/craft/craftskill_spd.cks.json).
