# `cShlLimit`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShlLimit : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShlLimit.h` |
| Reached from | [`rShlLimit`](../../resource-classes/game-data-tables/rShlLimit.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mShlMaxNum` | `u32` |  | The most shells of the kind alive at once: 1 in 24 of 34. *(inferred: the field name)* |
| 0xc | `mLimitType` | `u32` |  | The kind of limit, 0 or 1. *(inferred: the field name)* |
| 0x10 | `mCustomShlLimitId` | `s32` |  | The custom limit in `rCustimShlLimit`; -1 none, 0 in six. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cShlLimit::MyDTI::newInstance` (`shared/rShlLimit.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rShlLimit.cpp`)
- `getDataNum` (`shared/rShlLimit.cpp`)
- `load` (`shared/rShlLimit.cpp`)
- `loadCore` (`shared/rShlLimit.cpp`)
- `rShlLimit::loadData` (`shared/rShlLimit.cpp`)
- `save` (`derived/rShlLimit.save.cpp`)
- `~rTbl2` (`shared/rShlLimit.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShlLimit`](../../resource-classes/game-data-tables/rShlLimit.md)

<!-- data-model:generated end -->
