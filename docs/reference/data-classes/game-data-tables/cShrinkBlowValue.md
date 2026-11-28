# `cShrinkBlowValue`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShrinkBlowValue : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rShrinkBlowValue`](../../resource-classes/game-data-tables/rShrinkBlowValue.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDamageType` | `u32` |  |  |
| 0xc | `mLv` | `u32` |  |  |
| 0x10 | `mSpeedXZ` | `f32` |  |  |
| 0x14 | `mAccelerateXZ` | `f32` |  |  |
| 0x18 | `mSpeedY` | `f32` |  |  |
| 0x1c | `mGravityY` | `f32` |  |  |

## Enums

### `cShrinkBlowValue::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cShrinkBlowValue::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rShrinkBlowValue::loadData` (`shared/rCalcDamage.cpp`)
- `sObjCollision::getShBlValue` (`shared/sObjCollision.cpp`)
- `save` (`derived/rShrinkBlowValue.save.cpp`)
- `uCharacter::makeDamageVec` (`shared/uCharacter.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShrinkBlowValue`](../../resource-classes/game-data-tables/rShrinkBlowValue.md)

<!-- data-model:generated end -->
