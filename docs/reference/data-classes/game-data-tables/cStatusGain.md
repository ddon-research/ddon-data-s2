# `cStatusGain`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStatusGain : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStatusGainTable.h` |
| Reached from | [`rStatusGainTable`](../../resource-classes/game-data-tables/rStatusGainTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRequiedDogma` | `u32` |  | The dogma (a currency) needed: 3 to 250. *(inferred: the field name; `Requied` is DWARF's spelling)* |
| 0xc | `mUpStatusValue` | `u32` |  | How much the status rises: 1, 30, 80 or 150, one value per file. *(inferred: the field name and values)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cStatusGain::MyDTI::newInstance` (`rStatusGainTable/rStatusGainTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rStatusGainTable/rStatusGainTable.cpp`)
- `getDataNum` (`rStatusGainTable/rStatusGainTable.cpp`)
- `load` (`rStatusGainTable/rStatusGainTable.cpp`)
- `loadCore` (`rStatusGainTable/rStatusGainTable.cpp`)
- `rStatusGainTable::loadData` (`rStatusGainTable/rStatusGainTable.cpp`)
- `save` (`derived/rStatusGainTable.save.cpp`)
- `~rTbl2` (`rStatusGainTable/rStatusGainTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStatusGainTable`](../../resource-classes/game-data-tables/rStatusGainTable.md)

<!-- data-model:generated end -->
