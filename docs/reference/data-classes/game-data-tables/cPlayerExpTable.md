# `cPlayerExpTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPlayerExpTable : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPlayerExpTable.h` |
| Reached from | [`rPlayerExpTable`](../../resource-classes/game-data-tables/rPlayerExpTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNeedExp` | `u32` |  | The total experience needed for the level: 0, 300, 800, 1600, rising over 80 levels. *(values)* |
| 0xc | `mGainJobPoint` | `u32` |  | The job points gained at the level: 10000 or 20000 at the top levels. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cPlayerExpTable` records: 80 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNeedExp` | 0x8 | 80 | 80 | `0` | `42539000` | `0` (1), `100300` (1), `10510900` (1) |
| `mGainJobPoint` | 0xc | 80 | 31 | `0` | `20000` | `20000` (20), `10000` (19), `200` (2) |

## Where the code reads it

- `cContextPlayerInfo::getNeedExp` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `rPlayerExpTable::loadData` (`recompilation/src/DD_ONLINE/prog/rPlayerExpTable.cpp`)
- `sGame::getPlayerExpTable` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rPlayerExpTable`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rPlayerExpTable`](../../resource-classes/game-data-tables/rPlayerExpTable.md)

<!-- data-model:generated end -->

## Sample

A file of [`rPlayerExpTable`](../../resource-classes/game-data-tables/rPlayerExpTable.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/PlayerExpTable.exp.json`](/client/02030004-v2/game_common/param/PlayerExpTable.exp.json).
