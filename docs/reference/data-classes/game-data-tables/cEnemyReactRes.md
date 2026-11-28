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

## Where the code reads it

- `allocData` (`rEnemyReactResEx/rEnemyReactResEx.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyReactRes::MyDTI::newInstance` (`rEnemyReactResEx/rEnemyReactResEx.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyReactResEx/rEnemyReactResEx.cpp`)
- `getDataNum` (`rEnemyReactResEx/rEnemyReactResEx.cpp`)
- `load` (`rEnemyReactResEx/rEnemyReactResEx.cpp`)
- `loadCore` (`rEnemyReactResEx/rEnemyReactResEx.cpp`)
- `rEnemyReactResEx::loadCore` (`rEnemyReactResEx/rEnemyReactResEx.cpp`)
- `rEnemyReactResEx::loadData` (`rEnemyReactResEx/rEnemyReactResEx.cpp`)
- `save` (`derived/rEnemyReactResEx.save.cpp`)
- `~rTbl2` (`rEnemyReactResEx/rEnemyReactResEx.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyReactResEx`](../../resource-classes/game-data-tables/rEnemyReactResEx.md)

<!-- data-model:generated end -->
