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
| 0x8 | `mRecipeId` | `u32` |  | The recipe that raises the cap, a recipe number of the server's recipe list (`S2C_GET_CRAFT_RECIPE_RES`): the client has no recipe file, and only 4 of the 8 ids are also item ids in `itemlist.ipa`, so they are not items. `cCraftRecipe::getCapRecipeFromCapLv` and `getCapRecipeFromLimit` look the recipe up by it. |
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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCraftCapPassData` records: 24 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mRecipeId` | 0x8 | 24 | 8 | `1406` | `2283` | `1406` (3), `1488` (3), `1490` (3) |
| `mStartLv` | 0xc | 24 | 8 | `8` | `46` | `16` (3), `21` (3), `26` (3) |
| `mLvCap` | 0xe | 24 | 8 | `16` | `51` | `16` (3), `21` (3), `26` (3) |
| `mVer` | 0x10 | 24 | 8 | `100` | `230` | `100` (3), `110` (3), `120` (3) |
| `mRound` | 0x12 | 24 | 8 | `1` | `8` | `1` (3), `2` (3), `3` (3) |
| `mType` | 0x13 | 24 | 1 | `1` | `1` | `1` (24) |

## Where the code reads it

- `cCraftRecipe::getCapRecipeFromCapLv` (`recompilation/src/DD_ONLINE/prog/cCraftRecipe.cpp`)
- `cCraftRecipe::getCapRecipeFromLimit` (`recompilation/src/DD_ONLINE/prog/cCraftRecipe.cpp`)
- `rCraftCapPass::loadData` (`recompilation/src/DD_ONLINE/prog/rCraftCapPass.cpp`)
- `sCraftManager::getCapPassNum` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCapRecipeToPawnId` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftCapDataFromCapLv` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftCapDataFromStartLv` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftCapPass`, which the export leaves out
- `uGUICraft::setupExamSub` (`recompilation/src/DD_ONLINE/prog/uGUICraft.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rCraftCapPass`](../../resource-classes/game-data-tables/rCraftCapPass.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

## Sample

A file of [`rCraftCapPass`](../../resource-classes/game-data-tables/rCraftCapPass.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/craft_common/craft/craf_cap.ccp.json`](/client/02030004-v2/craft_common/craft/craf_cap.ccp.json).
