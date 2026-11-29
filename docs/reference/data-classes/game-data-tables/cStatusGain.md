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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cStatusGain` records: 35 records in 4 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mRequiedDogma` | 0x8 | 35 | 8 | `3` | `250` | `7` (10), `5` (9), `3` (8) |
| `mUpStatusValue` | 0xc | 35 | 4 | `1` | `150` | `150` (10), `30` (10), `80` (10) |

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
