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
| 0x8 | `mDamageType` | `u32` |  | The damage type, `SHRINK_BLOW_TYPE_*`: blow, launch, slam, collapse and their air forms (2 to 5, 258 to 261, ...). *(names: the enum through ddon-extractor)* |
| 0xc | `mLv` | `u32` |  | The level, `BLOW_SHRINK_LV_LOW` 1, `_MIDDLE` 2, `_HIGH` 3, `_VERY_HIGH` 4. *(names: the enum through ddon-extractor)* |
| 0x10 | `mSpeedXZ` | `f32` |  | The horizontal speed of the knock-back: 0 to 47.75. *(inferred: the field name)* |
| 0x14 | `mAccelerateXZ` | `f32` |  | Its horizontal acceleration: -0.1, 0 or -3.25. *(inferred: the field name)* |
| 0x18 | `mSpeedY` | `f32` |  | The vertical speed: 0 to 46.25. *(inferred: the field name)* |
| 0x1c | `mGravityY` | `f32` |  | The gravity: -3.25 or -4. *(inferred: the field name)* |

## Enums

### `cShrinkBlowValue::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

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
