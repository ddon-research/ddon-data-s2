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
| 0x8 | `mExpMax` | `u64` |  | The experience an equipment upgrade needs at rank `i`, row `i`: `sCraftManager::getCraftUpGradeExpMax(rank)`. In file order 0, 350, 700, 1000, 1500, 800. |

## Enums

### `cCraftUpGradeExpData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCraftUpGradeExpData` records: 18 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mExpMax` | 0x8 | 18 | 6 | `0` | `1500` | `0` (3), `1000` (3), `1500` (3) |

## Where the code reads it

- `rCraftUpGradeExp::loadData` (`recompilation/src/DD_ONLINE/prog/rCraftUpGradeExp.cpp`)
- `sCraftManager::getCraftUpGradeExpMax` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftUpGradeExp`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCraftUpGradeExp`](../../resource-classes/game-data-tables/rCraftUpGradeExp.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCraftUpGradeExp`](../../resource-classes/game-data-tables/rCraftUpGradeExp.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/craft_common/craft/craft_upgrade_exp.cuex.json`](/client/02030004-v2/craft_common/craft/craft_upgrade_exp.cuex.json).
