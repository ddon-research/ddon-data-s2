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
| 0x8 | `mTotal` | `u32` |  |  |
| 0xc | `mCostRate1` | `f32` |  |  |
| 0x10 | `mCostRate2` | `f32` |  |  |
| 0x14 | `mCostRate3` | `f32` |  |  |
| 0x18 | `mCostRate4` | `f32` |  |  |

## Enums

### `cCraftSkillCostData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 |  |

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
