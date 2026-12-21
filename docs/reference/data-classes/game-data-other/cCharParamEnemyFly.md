# `cCharParamEnemyFly`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharParamEnemyFly : cCharParamEnemy : cCharParam : MtObject` |
| Size | 520 bytes (0x208), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cCharParamEnemyFly.h` |
| Reached from | [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x1e0 | `mHoverSpeed` | `f32` |  | The hover speed. *(inferred: the name)* |
| 0x1e4 | `mHoverAltitude` | `f32[4]` |  | The altitudes of four hover levels. *(inferred: the name)* |
| 0x1f4 | `mHoverLevelMax` | `s32` |  | The highest hover level. *(inferred: the name)* |
| 0x1f8 | `mFlySpeed` | `f32` |  | The flight speed. *(inferred: the name)* |
| 0x1fc | `mFlyAltitude` | `f32` |  | The flight altitude. *(inferred: the name)* |
| 0x200 | `mHoverLevelRange` | `s32` |  | The range of hover levels. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 318 files of the resource classes that hold `cCharParamEnemyFly`; no value of `cCharParamEnemyFly` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpFlightCtrl::setCharParamEnemyFly` (`recompilation/src/DD_ONLINE/prog/cpFlightCtrl.cpp`)
- `rCharParamEnemy::load` (`recompilation/src/DD_ONLINE/prog/rCharParamEnemy.cpp`)
- `rCharParamEnemy::save` (`recompilation/src/DD_ONLINE/prog/rCharParamEnemy.cpp`)

## Related

- Base: [`cCharParamEnemy`](cCharParamEnemy.md)
- The resource class: [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.cpe.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.cpe.json).
