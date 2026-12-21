# `cCharParamEnemy::cJumpAttackSpeed`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharParamEnemy::cJumpAttackSpeed : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cCharParamEnemy.h` |
| Held by | `cCharParamEnemy::mJumpAttackSpeed` |
| Reached from | [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIsValid` | `bool` |  | The entry is used. *(inferred: the name)* |
| 0xc | `mSpeedZ` | `f32` |  | The forward speed. *(inferred: the name)* |
| 0x10 | `mSpeedY` | `f32` |  | The upward speed. *(inferred: the name)* |
| 0x14 | `mGravity` | `f32` |  | The gravity during the jump. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 318 files of the resource classes that hold `cCharParamEnemy::cJumpAttackSpeed`; no value of `cCharParamEnemy::cJumpAttackSpeed` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: `MtObject`
- The resource class: [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.cpe.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.cpe.json).
