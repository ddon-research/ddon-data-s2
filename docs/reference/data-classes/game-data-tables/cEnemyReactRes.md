# `cEnemyReactRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyReactRes : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyReactResEx.h` |
| Reached from | [`rEnemyReactResEx`](../../resource-classes/game-data-tables/rEnemyReactResEx.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCountStart` | `u32` |  | The hit count from which the reaction may fire *(inferred: `cpEnemyReact::checkCountConditions` reads the attack's table)*; 1 to 31. |
| 0xc | `mCountEnd` | `u32` |  | The hit count at which it stops; 0 for no end *(inferred from the name)*. |
| 0x10 | `mPercent` | `f32` |  | The chance it fires, in percent *(inferred from the name)*; 0 to 100. |
| 0x14 | `mParam0` | `s32` |  | A parameter; 0 in every record. |
| 0x18 | `mParam1` | `s32` |  | A parameter; 0 in every record. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEnemyReactRes` records: 82 records in 68 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCountStart` | 0x8 | 82 | 14 | `1` | `31` | `2` (38), `4` (8), `5` (8) |
| `mCountEnd` | 0xc | 82 | 9 | `0` | `30` | `0` (62), `5` (5), `11` (3) |
| `mPercent` | 0x10 | 82 | 10 | `0` | `100` | `30` (31), `10` (9), `20` (9) |
| `mParam0` | 0x14 | 82 | 1 | `0` | `0` | `0` (82) |
| `mParam1` | 0x18 | 82 | 1 | `0` | `0` | `0` (82) |

## Where the code reads it

- `rEnemyReactResEx::loadCore` (`recompilation/src/DD_ONLINE/prog/rEnemyReactResEx.cpp`)
- `rEnemyReactResEx::loadData` (`recompilation/src/DD_ONLINE/prog/rEnemyReactResEx.cpp`)
- `rTbl2<cEnemyReactRes>::allocData` (`recompilation/src/DD_ONLINE/prog/rEnemyReactResEx.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyReactResEx`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEnemyReactResEx`](../../resource-classes/game-data-tables/rEnemyReactResEx.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEnemyReactResEx`](../../resource-classes/game-data-tables/rEnemyReactResEx.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_at00.era.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_at00.era.json).
