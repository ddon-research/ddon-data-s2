# `cEmWorkRateTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmWorkRateTable : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmWorkRateTable.h` |
| Reached from | [`rEmWorkRateTable`](../../resource-classes/game-data-tables/rEmWorkRateTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mWorkRate` | `f32` |  | The enemy's animation and action speed multiplier in that status (`cpWorkRate::setSpeed(getWorkRate(), STATUS_CHEANGE)` in `cEmWorkRateCtrl::changeWorkRateNo`); 0.5 to 1.5. |
| 0xc | `mWorkRateStatus` | `u32` |  | The status the row belongs to, `nStatusEnemy::WORKRATE_STATUS_TYPE`: 2 script (311), 3 normal, 4 rage; `changeWorkRateNo` casts it to that enum and skips `WORKRATE_STATUS_INVALID`. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmWorkRateTable` records: 329 records in 165 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mWorkRate` | 0x8 | 329 | 16 | `0.5` | `1.5` | `1` (132), `1.2` (76), `1.1` (43) |
| `mWorkRateStatus` | 0xc | 329 | 3 | `2` | `4` | `2` (311), `3` (12), `4` (6) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmWorkRateCtrl::changeWorkRateNo` (`shared/cEmWorkRateCtrl.cpp`)
- `cEmWorkRateTable::MyDTI::newInstance` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `getDataNum` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `load` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `loadCore` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `rEmWorkRateTable::loadData` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `save` (`derived/rEmWorkRateTable.save.cpp`)
- `~rTbl2` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmWorkRateTable`](../../resource-classes/game-data-tables/rEmWorkRateTable.md)

<!-- data-model:generated end -->
