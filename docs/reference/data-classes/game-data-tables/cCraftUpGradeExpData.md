# `cCraftUpGradeExpData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCraftUpGradeExpData : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftUpGradeExp.h` |
| Reached from | [`rCraftUpGradeExp`](../../resource-classes/game-data-tables/rCraftUpGradeExp.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mExpMax` | `u64` |  |  |

## Enums

### `cCraftUpGradeExpData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftUpGradeExpData::MyDTI::newInstance` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `getDataNum` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `load` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `loadCore` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `rCraftUpGradeExp::loadData` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `sCraftManager::getCraftUpGradeExpMax` (`shared/sCraftManager.cpp`)
- `save` (`derived/rCraftUpGradeExp.save.cpp`)
- `~rTbl2` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCraftUpGradeExp`](../../resource-classes/game-data-tables/rCraftUpGradeExp.md)

<!-- data-model:generated end -->
