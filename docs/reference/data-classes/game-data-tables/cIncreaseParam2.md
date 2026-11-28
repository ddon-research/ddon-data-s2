# `cIncreaseParam2`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cIncreaseParam2 : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJobLevelUpTbl.h` |
| Reached from | [`rJobLevelUpTbl2`](../../resource-classes/game-data-tables/rJobLevelUpTbl2.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLv` | `u32` |  |  |
| 0xc | `mAtk` | `u32` |  |  |
| 0x10 | `mDef` | `u32` |  |  |
| 0x14 | `mMAtk` | `u32` |  |  |
| 0x18 | `mMDef` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cIncreaseParam2::MyDTI::newInstance` (`shared/rJobLevelUpTbl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rJobLevelUpTbl.cpp`)
- `getDataNum` (`shared/rJobLevelUpTbl.cpp`)
- `load` (`shared/rJobLevelUpTbl.cpp`)
- `loadCore` (`shared/rJobLevelUpTbl.cpp`)
- `rJobLevelUpTbl2::loadData` (`shared/rJobLevelUpTbl.cpp`)
- `save` (`derived/rJobLevelUpTbl2.save.cpp`)
- `~rTbl2` (`shared/rJobLevelUpTbl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rJobLevelUpTbl2`](../../resource-classes/game-data-tables/rJobLevelUpTbl2.md)

<!-- data-model:generated end -->
