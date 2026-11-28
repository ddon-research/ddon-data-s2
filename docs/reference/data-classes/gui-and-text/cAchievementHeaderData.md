# `cAchievementHeaderData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAchievementHeaderData : cUIResource : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAchievement.h` |
| Reached from | [`rAchievementHeader`](../../resource-classes/gui-and-text/rAchievementHeader.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNum` | `u32` |  | A number of achievements, one row per group (45, 280, … in `AchievementTotalInfo.ach`). *(inferred: the name and the file name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cAchievementHeaderData::MyDTI::newInstance` (`shared/rAchievement.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAchievement.cpp`)
- `getDataNum` (`shared/rAchievement.cpp`)
- `load` (`shared/rAchievement.cpp`)
- `loadCore` (`shared/rAchievement.cpp`)
- `rAchievementHeader::loadData` (`shared/rAchievement.cpp`)
- `save` (`derived/rAchievementHeader.save.cpp`)
- `~rTbl2` (`shared/rAchievement.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rAchievementHeader`](../../resource-classes/gui-and-text/rAchievementHeader.md)

<!-- data-model:generated end -->
