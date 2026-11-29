# `cCharParamEnemy::cGuardCounter`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharParamEnemy::cGuardCounter : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cCharParamEnemy.h` |
| Held by | `cCharParamEnemy::mGuardCounter` |
| Reached from | [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTimes` | `u8` |  | The guards before a counter. *(inferred: the name)* |
| 0x9 | `mPercent` | `u8` |  | The chance of the counter, percent. *(inferred: the name)* |

## Values

No `cCharParamEnemy::cGuardCounter` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCharParamEnemy::cGuardCounter::MyDTI::newInstance` (`rCharParamEnemy/cCharParamEnemy.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md)

<!-- data-model:generated end -->
