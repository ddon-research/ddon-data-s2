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

- `rStatusGainTable::loadData` (`recompilation/src/DD_ONLINE/prog/rStatusGainTable.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStatusGainTable`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rStatusGainTable`](../../resource-classes/game-data-tables/rStatusGainTable.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStatusGainTable`](../../resource-classes/game-data-tables/rStatusGainTable.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/pl/pl000000/param/etc/ability_gain_table.sg_tbl.json`](/client/02030004-v2/base/obj/pl/pl000000/param/etc/ability_gain_table.sg_tbl.json).
