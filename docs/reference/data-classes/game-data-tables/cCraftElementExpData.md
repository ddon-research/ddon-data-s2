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
