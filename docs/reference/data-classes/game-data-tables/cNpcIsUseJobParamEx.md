# `cNpcIsUseJobParamEx`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cNpcIsUseJobParamEx : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcIsUseJobParamEx.h` |
| Reached from | [`rNpcIsUseJobParamEx`](../../resource-classes/game-data-tables/rNpcIsUseJobParamEx.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u16` |  | The stage (500 Hidell Catacombs, 508 Shrine of Resentment, ...): 44 dungeons. *(names: the stage list)* |
| 0xa | `mGroupNo` | `u16` |  | The set group: 1 in 40 of 44. *(inferred: the field name)* |
| 0xc | `mUnitNo` | `u8` |  | The unit in the group. *(inferred: the field name)* |
| 0x10 | `mQuestId` | `u32` |  | The quest (60200100: "Skill Augmentation: Fighter Trial 1", and the other trials). *(names: the quest list through ddon-extractor)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cNpcIsUseJobParamEx::MyDTI::newInstance` (`rNpcIsUseJobParamEx/rNpcIsUseJobParamEx.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rNpcIsUseJobParamEx/rNpcIsUseJobParamEx.cpp`)
- `getDataNum` (`rNpcIsUseJobParamEx/rNpcIsUseJobParamEx.cpp`)
- `load` (`rNpcIsUseJobParamEx/rNpcIsUseJobParamEx.cpp`)
- `loadCore` (`rNpcIsUseJobParamEx/rNpcIsUseJobParamEx.cpp`)
- `rNpcIsUseJobParamEx::loadData` (`rNpcIsUseJobParamEx/rNpcIsUseJobParamEx.cpp`)
- `save` (`derived/rNpcIsUseJobParamEx.save.cpp`)
- `~rTbl2` (`rNpcIsUseJobParamEx/rNpcIsUseJobParamEx.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNpcIsUseJobParamEx`](../../resource-classes/game-data-tables/rNpcIsUseJobParamEx.md)

<!-- data-model:generated end -->
