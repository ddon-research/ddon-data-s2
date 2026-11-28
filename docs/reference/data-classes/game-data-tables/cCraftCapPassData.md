# `cCraftCapPassData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCraftCapPassData : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftCapPass.h` |
| Reached from | [`rCraftCapPass`](../../resource-classes/game-data-tables/rCraftCapPass.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRecipeId` | `u32` |  |  |
| 0xc | `mStartLv` | `u16` |  |  |
| 0xe | `mLvCap` | `u16` |  |  |
| 0x10 | `mVer` | `u16` |  |  |
| 0x12 | `mRound` | `u8` |  |  |
| 0x13 | `mType` | `u8` |  |  |

## Enums

### `cCraftCapPassData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftCapPassData::MyDTI::newInstance` (`rCraftCapPass/rCraftCapPass.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftCapPass/rCraftCapPass.cpp`)
- `getDataNum` (`rCraftCapPass/rCraftCapPass.cpp`)
- `load` (`rCraftCapPass/rCraftCapPass.cpp`)
- `loadCore` (`rCraftCapPass/rCraftCapPass.cpp`)
- `rCraftCapPass::loadData` (`rCraftCapPass/rCraftCapPass.cpp`)
- `sCraftManager::getCraftCapDataFromCapLv` (`shared/sCraftManager.cpp`)
- `sCraftManager::getCraftCapDataFromStartLv` (`shared/sCraftManager.cpp`)
- `save` (`derived/rCraftCapPass.save.cpp`)
- `~rTbl2` (`rCraftCapPass/rCraftCapPass.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCraftCapPass`](../../resource-classes/game-data-tables/rCraftCapPass.md)

<!-- data-model:generated end -->
