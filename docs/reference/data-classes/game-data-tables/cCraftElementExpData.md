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
| 0x8 | `mExp` | `u64` |  | The experience of the next rank; row `rank` of the file (`sCraftManager::getPawnCraftNextExp(res, rank)` reads it at offset 8). `craft_exp` is the pawns' craft rank (to 186,457), `craft_element_exp` and `craft_color_exp` the crest and colour ranks *(the files: their names and readers `getCraftElementExpData`, `getCraftColorExpData`)*. |
| 0x10 | `mPrice` | `u32` |  | The price at that rank, in gold *(inferred from the name)*: 100 to 30,000 in the crest and colour files, 0 or 1 in `craft_exp`. |

## Enums

### `cCraftElementExpData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCraftElementExpData` records: 615 records in 9 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mExp` | 0x8 | 615 | 62 | `0` | `186457` | `350` (399), `110` (6), `140` (6) |
| `mPrice` | 0x10 | 615 | 18 | `0` | `30000` | `30000` (291), `1` (147), `21000` (30) |

## Where the code reads it

- `rCraftElementExp::loadData` (`recompilation/src/DD_ONLINE/prog/rCraftElementExp.cpp`)
- `sCraftManager::getCraftColorExpData` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftColorGold` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftElementExpData` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftElementGold` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getPawnCraftNextExp` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftElementExp`, which the export leaves out
- `uGUIPopCraftDetail::setupCrestInfo` (`recompilation/src/DD_ONLINE/prog/uGUIPopCraftDetail.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rCraftElementExp`](../../resource-classes/game-data-tables/rCraftElementExp.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCraftElementExp`](../../resource-classes/game-data-tables/rCraftElementExp.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/craft_common/craft/craft_color_exp.cee.json`](/client/02030004-v2/craft_common/craft/craft_color_exp.cee.json).
