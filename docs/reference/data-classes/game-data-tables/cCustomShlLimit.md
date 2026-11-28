# `cCustomShlLimit`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCustomShlLimit : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShlLimit.h` |
| Reached from | [`rCustimShlLimit`](../../resource-classes/game-data-tables/rCustimShlLimit.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLimitId` | `s32` |  |  |
| 0xc | `mShlMaxNum` | `u32` |  |  |
| 0x10 | `mLimitType` | `u32` |  |  |
| 0x14 | `mKillType` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCustomShlLimit::MyDTI::newInstance` (`shared/rShlLimit.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rShlLimit.cpp`)
- `getDataNum` (`shared/rShlLimit.cpp`)
- `load` (`shared/rShlLimit.cpp`)
- `loadCore` (`shared/rShlLimit.cpp`)
- `rCustimShlLimit::loadData` (`shared/rShlLimit.cpp`)
- `sShlManager::progCustomLimit` (`rPriorityThink/sShlManager.cpp`)
- `save` (`derived/rCustimShlLimit.save.cpp`)
- `~rTbl2` (`shared/rShlLimit.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCustimShlLimit`](../../resource-classes/game-data-tables/rCustimShlLimit.md)

<!-- data-model:generated end -->
