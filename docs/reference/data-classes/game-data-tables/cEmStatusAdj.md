# `cEmStatusAdj`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmStatusAdj : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmStatusAdj.h` |
| Reached from | [`rEmStatusAdj`](../../resource-classes/game-data-tables/rEmStatusAdj.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDamageAtkAdj` | `f32` |  |  |
| 0xc | `mShrinkAtkAdj` | `f32` |  |  |
| 0x10 | `mBlowAtkAdj` | `f32` |  |  |
| 0x14 | `mStaminaDamageAtkAdj` | `f32` |  |  |
| 0x18 | `mOcdAtkAdj` | `f32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmStatusAdj::MyDTI::newInstance` (`rEmStatusAdj/rEmStatusAdj.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmStatusAdj/rEmStatusAdj.cpp`)
- `getDataNum` (`rEmStatusAdj/rEmStatusAdj.cpp`)
- `load` (`rEmStatusAdj/rEmStatusAdj.cpp`)
- `loadCore` (`rEmStatusAdj/rEmStatusAdj.cpp`)
- `rEmStatusAdj::loadData` (`rEmStatusAdj/rEmStatusAdj.cpp`)
- `save` (`derived/rEmStatusAdj.save.cpp`)
- `uEnemy::callbackGuard_make` (`shared/uEnemy.cpp`)
- `uEnemy::makeDamageStatusAdj` (`shared/uEnemy.cpp`)
- `uEnemy::makeGuardAttackInfo` (`shared/uEnemy.cpp`)
- `~rTbl2` (`rEmStatusAdj/rEmStatusAdj.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmStatusAdj`](../../resource-classes/game-data-tables/rEmStatusAdj.md)

<!-- data-model:generated end -->
