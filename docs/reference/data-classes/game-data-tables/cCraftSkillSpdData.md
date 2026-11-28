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
| 0x8 | `mSpdRate1` | `u32` |  |  |
| 0xc | `mSpdRate2` | `u32` |  |  |

## Enums

### `cCraftSkillSpdData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 3 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftSkill::getSpdRate` (`shared/cCraftSkill.cpp`)
- `cCraftSkillSpdData::MyDTI::newInstance` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `getDataNum` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `load` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `loadCore` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `rCraftSkillSpd::loadData` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `save` (`derived/rCraftSkillSpd.save.cpp`)
- `~rTbl2` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCraftSkillSpd`](../../resource-classes/game-data-tables/rCraftSkillSpd.md)

<!-- data-model:generated end -->
