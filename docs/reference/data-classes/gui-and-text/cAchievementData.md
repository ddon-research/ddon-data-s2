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
| 0x8 | `mID` | `u32` |  |  |
| 0xc | `mTargetNum` | `u32` |  |  |
| 0x10 | `mMessageIndex` | `u32` |  |  |
| 0x14 | `mCategory` | `u8` |  |  |
| 0x15 | `mTrophy` | `u8` |  |  |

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
