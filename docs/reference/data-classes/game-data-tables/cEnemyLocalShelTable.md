# `cEnemyLocalShelTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyLocalShelTable : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyLocalShelTable.h` |
| Reached from | [`rEnemyLocalShelTable`](../../resource-classes/game-data-tables/rEnemyLocalShelTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIdx` | `u32` |  | The entry's number: `cpEnemyLocalShel::playResTableIdx(idx)` plays every row with it. |
| 0xc | `mShellNo` | `u32` |  | The shell (projectile) to fire; 22 in the one record *(inferred from the name)*. |
| 0x10 | `mSyncFlagMax32` | `u32` |  | Network sync flags *(inferred from the name)*; 0. |
| 0x14 | `mDieIsNoCall` | `bool` |  | The shell is not fired once the enemy is dead *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEnemyLocalShelTable` records: 1 record in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIdx` | 0x8 | 1 | 1 | `1` | `1` | `1` (1) |
| `mShellNo` | 0xc | 1 | 1 | `22` | `22` | `22` (1) |
| `mSyncFlagMax32` | 0x10 | 1 | 1 | `0` | `0` | `0` (1) |
| `mDieIsNoCall` | 0x14 | 1 | 1 |  |  | `true` (1) |

## Where the code reads it

- `cpEnemyLocalShel::play` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalShel.cpp`)
- `cpEnemyLocalShel::playResTableIdx` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalShel.cpp`)
- `rEnemyLocalShelTable::loadData` (`recompilation/src/DD_ONLINE/prog/rEnemyLocalShelTable.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyLocalShelTable`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEnemyLocalShelTable`](../../resource-classes/game-data-tables/rEnemyLocalShelTable.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEnemyLocalShelTable`](../../resource-classes/game-data-tables/rEnemyLocalShelTable.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011150/obj/em/em011150/params/em011150.esh.json`](/client/02030004-v2/EM/EM011150/obj/em/em011150/params/em011150.esh.json).
