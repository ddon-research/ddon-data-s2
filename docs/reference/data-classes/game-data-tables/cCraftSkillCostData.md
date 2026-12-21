# `cCraftSkillCostData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCraftSkillCostData : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftSkillCost.h` |
| Reached from | [`rCraftSkillCost`](../../resource-classes/game-data-tables/rCraftSkillCost.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTotal` | `u32` |  | The pawn's total craft skill points, the row's key: rows 0 to 181 *(inferred from the name)*. |
| 0xc | `mCostRate1` | `f32` |  | The cost rate in percent at that total, for cost level 1: 100 falling to 6.2 *(inferred from the name)*. |
| 0x10 | `mCostRate2` | `f32` |  | The same for level 2: 95 to 4.2. |
| 0x14 | `mCostRate3` | `f32` |  | The same for level 3: 85 to 2.7. |
| 0x18 | `mCostRate4` | `f32` |  | The same for level 4: 84.5 to 2.6. |

## Enums

### `cCraftSkillCostData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCraftSkillCostData` records: 546 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mTotal` | 0x8 | 546 | 182 | `0` | `181` | `0` (3), `1` (3), `10` (3) |
| `mCostRate1` | 0xc | 546 | 182 | `6.2` | `100` | `10.1` (3), `10.4` (3), `10.7` (3) |
| `mCostRate2` | 0x10 | 546 | 182 | `4.2` | `95` | `10` (3), `10.3` (3), `10.6` (3) |
| `mCostRate3` | 0x14 | 546 | 181 | `2.7` | `85` | `65` (6), `10.2` (3), `10.5` (3) |
| `mCostRate4` | 0x18 | 546 | 182 | `2.6` | `84.5` | `10.1` (3), `10.4` (3), `10.7` (3) |

## Where the code reads it

- `cCraftSkill::getCostRate` (`recompilation/src/DD_ONLINE/prog/cCraftSkill.cpp`)
- `rCraftSkillCost::loadData` (`recompilation/src/DD_ONLINE/prog/rCraftSkillCost.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftSkillCost`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCraftSkillCost`](../../resource-classes/game-data-tables/rCraftSkillCost.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

## Sample

A file of [`rCraftSkillCost`](../../resource-classes/game-data-tables/rCraftSkillCost.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/craft_common/craft/craftskill_cost.ckc.json`](/client/02030004-v2/craft_common/craft/craftskill_cost.ckc.json).
