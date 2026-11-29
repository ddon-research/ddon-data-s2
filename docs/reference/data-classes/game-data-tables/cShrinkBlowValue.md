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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cShrinkBlowValue` records: 48 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mDamageType` | 0x8 | 48 | 13 | `0` | `261` | `2` (4), `258` (4), `259` (4) |
| `mLv` | 0xc | 48 | 4 | `1` | `4` | `1` (13), `2` (13), `3` (13) |
| `mSpeedXZ` | 0x10 | 48 | 12 | `0` | `68.3` | `3` (14), `0` (13), `22.2` (6) |
| `mAccelerateXZ` | 0x14 | 48 | 3 | `-3.25` | `0` | `-0.1` (26), `0` (13), `-3.25` (9) |
| `mSpeedY` | 0x18 | 48 | 14 | `-100` | `68.25` | `0` (18), `15` (6), `24.9` (6) |
| `mGravityY` | 0x1c | 48 | 2 | `-4` | `-3.25` | `-3.25` (36), `-4` (12) |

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

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).
