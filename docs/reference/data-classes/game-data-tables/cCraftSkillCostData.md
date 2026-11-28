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

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftSkillCostData::MyDTI::newInstance` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `getDataNum` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `load` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `loadCore` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `rCraftSkillCost::loadData` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `save` (`derived/rCraftSkillCost.save.cpp`)
- `~rTbl2` (`rCraftSkillCost/rCraftSkillCost.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCraftSkillCost`](../../resource-classes/game-data-tables/rCraftSkillCost.md)

<!-- data-model:generated end -->
