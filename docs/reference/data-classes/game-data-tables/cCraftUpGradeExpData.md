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
