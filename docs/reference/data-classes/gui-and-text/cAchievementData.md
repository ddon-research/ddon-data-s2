# `cAchievementData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAchievementData : cUIResource : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAchievement.h` |
| Reached from | [`rAchievement`](../../resource-classes/gui-and-text/rAchievement.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mID` | `u32` |  | The achievement's id (450 for "The Slumbering God", the first of 1,318 in `achievement.acv`). *(inferred: the name)* |
| 0xc | `mTargetNum` | `u32` |  | How many times the condition must be met (1 for a quest clear). *(inferred: the name and the extractor's export)* |
| 0x10 | `mMessageIndex` | `u32` |  | The achievement's texts: the same message index into `achievement_name.gmd` (its name) and `achievement_info.gmd` (its condition, such as "Clear quest …"), through the extractor's lookup. *(inferred)* |
| 0x14 | `mCategory` | `u8` |  | The category, the `ACHIEVEMENT_CATEGORY_<n>` key of `achievement_category.gmd` (1 is "Adventure"). *(inferred: the extractor's lookup)* |
| 0x15 | `mTrophy` | `u8` |  | The trophy grade (4 in the first rows). *(inferred: the name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cAchievementData::MyDTI::newInstance` (`shared/rAchievement.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAchievement.cpp`)
- `getDataNum` (`shared/rAchievement.cpp`)
- `load` (`shared/rAchievement.cpp`)
- `loadCore` (`shared/rAchievement.cpp`)
- `rAchievement::loadData` (`shared/rAchievement.cpp`)
- `sGUIExt::getAchievementData` (`shared/sGUIExt.cpp`)
- `save` (`derived/rAchievement.save.cpp`)
- `~rTbl2` (`shared/rAchievement.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rAchievement`](../../resource-classes/gui-and-text/rAchievement.md)

<!-- data-model:generated end -->
