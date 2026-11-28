# `cCraftElementExpData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCraftElementExpData : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftElementExp.h` |
| Reached from | [`rCraftElementExp`](../../resource-classes/game-data-tables/rCraftElementExp.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mExp` | `u64` |  |  |
| 0x10 | `mPrice` | `u32` |  |  |

## Enums

### `cCraftElementExpData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftElementExpData::MyDTI::newInstance` (`rCraftElementExp/rCraftElementExp.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftElementExp/rCraftElementExp.cpp`)
- `getDataNum` (`rCraftElementExp/rCraftElementExp.cpp`)
- `load` (`rCraftElementExp/rCraftElementExp.cpp`)
- `loadCore` (`rCraftElementExp/rCraftElementExp.cpp`)
- `rCraftElementExp::loadData` (`rCraftElementExp/rCraftElementExp.cpp`)
- `sCraftManager::getCraftColorExpData` (`shared/sCraftManager.cpp`)
- `sCraftManager::getCraftElementExpData` (`shared/sCraftManager.cpp`)
- `sCraftManager::getPawnCraftNextExp` (`shared/sCraftManager.cpp`)
- `save` (`derived/rCraftElementExp.save.cpp`)
- `~rTbl2` (`rCraftElementExp/rCraftElementExp.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCraftElementExp`](../../resource-classes/game-data-tables/rCraftElementExp.md)

<!-- data-model:generated end -->
