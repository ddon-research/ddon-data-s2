# `cStatusCheck`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStatusCheck : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStatusCheck.h` |
| Reached from | [`rStatusCheck`](../../resource-classes/game-data-tables/rStatusCheck.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGroup` | `s32` |  | The group the check belongs to; -1 none. *(inferred: the field name)* |
| 0xc | `mType` | `u32` |  | The kind of check: 3, 9, 12 or 16. *(inferred: the field name; the kinds are not resolved)* |
| 0x10 | `mSystemParam` | `f32[3]` |  | Three parameters of the check. *(inferred: the field name)* |
| 0x1c | `mResultOver` | `bool` |  | Whether the result overrides: true in 53 of 394. *(inferred: the field name)* |
| 0x1d | `mResultAdd` | `bool` |  | Whether the result adds; false in every record. *(inferred: the field name)* |
| 0x20 | `mResult` | `s32` |  | The result value; -1 none. *(inferred: the field name)* |
| 0x24 | `mTypeReverse` | `bool` |  | Whether the check is negated: true in 116. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cStatusCheck::MyDTI::newInstance` (`rStatusCheck/rStatusCheck.cpp`)
- `cpStatusCheck::checkType` (`shared/cpStatusCheck.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rStatusCheck/rStatusCheck.cpp`)
- `getDataNum` (`rStatusCheck/rStatusCheck.cpp`)
- `load` (`rStatusCheck/rStatusCheck.cpp`)
- `loadCore` (`rStatusCheck/rStatusCheck.cpp`)
- `rStatusCheck::loadData` (`rStatusCheck/rStatusCheck.cpp`)
- `save` (`derived/rStatusCheck.save.cpp`)
- `~rTbl2` (`rStatusCheck/rStatusCheck.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStatusCheck`](../../resource-classes/game-data-tables/rStatusCheck.md)

<!-- data-model:generated end -->
