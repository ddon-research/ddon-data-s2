# `cOcdPriorityParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdPriorityParam : MtObject` |
| Size | 104 bytes (0x68), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cOcdPriority.h` |
| Reached from | [`rOcdPriorityParam`](../../resource-classes/game-data-tables/rOcdPriorityParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOcdUID` | `u32` |  |  |
| 0xc | `mOcdClass` | `u32` |  |  |
| 0x10 | `mOcdLank` | `u32` |  |  |
| 0x14 | `mIsMultiApply` | `bool` |  |  |
| 0x15 | `mIsMultiNumLimit` | `bool` |  |  |
| 0x18 | `mMultiApplyNum` | `u32` |  |  |
| 0x1c | `mIsAnnihilateGoodOcd` | `bool[27]` |  |  |
| 0x37 | `mIsAnnihilateBadOcd` | `bool[31]` |  |  |
| 0x56 | `mIsAnnihilateEnchantOcd` | `bool[5]` |  |  |
| 0x5b | `mIsAnnihilateHumanOcd` | `bool[9]` |  |  |
| 0x64 | `mIsAnnihilateEnemyOcd` | `bool[3]` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cOcdBase::setup` (`shared/cOcdBase.cpp`)
- `cOcdPriorityParam::MyDTI::newInstance` (`rOcdPriorityParam/cOcdPriority.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rOcdPriorityParam/rOcdPriority.cpp`)
- `getDataNum` (`rOcdPriorityParam/rOcdPriority.cpp`)
- `load` (`rOcdPriorityParam/rOcdPriority.cpp`)
- `loadCore` (`rOcdPriorityParam/rOcdPriority.cpp`)
- `rOcdPriorityParam::loadData` (`rOcdPriorityParam/rOcdPriority.cpp`)
- `sObjCondition::getPriorityData` (`shared/sObjCondition.cpp`)
- `save` (`derived/rOcdPriorityParam.save.cpp`)
- `~rTbl2` (`rOcdPriorityParam/rOcdPriority.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOcdPriorityParam`](../../resource-classes/game-data-tables/rOcdPriorityParam.md)

<!-- data-model:generated end -->
