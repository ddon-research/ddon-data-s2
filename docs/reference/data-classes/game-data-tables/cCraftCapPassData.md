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
| 0x8 | `mRecipeId` | `u32` |  | The recipe that raises the cap, a recipe number of the server's recipe list (`S2C_GET_CRAFT_RECIPE_RES`): the client has no recipe file, and only 4 of the 8 ids are also item ids in `itemlist.ipa`, so they are not items. Read by `cCraftRecipe::getCapRecipeFromCapLv` and `getCapRecipeFromLimit` (stubs). |
| 0xc | `mStartLv` | `u16` |  | The craft level at which this cap begins: `sCraftManager::getCraftCapDataFromStartLv` finds the row by it. 8 to 46. |
| 0xe | `mLvCap` | `u16` |  | The craft level cap the row sets: `getCraftCapDataFromCapLv` finds the row by it. 16 to 51, each row's cap the next row's start. |
| 0x10 | `mVer` | `u16` |  | The game version that raised the cap, version × 100 (100 = 1.0 to 230 = 2.3) *(inferred: the name and the values)*. |
| 0x12 | `mRound` | `u8` |  | The order of the raise, 1 to 8 *(inferred from the name)*. |
| 0x13 | `mType` | `u8` |  | The cap's kind; 1 in every row *(inferred from the name)*. |

## Enums

### `cCraftCapPassData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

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
