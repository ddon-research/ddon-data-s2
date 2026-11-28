# `cDmLvPawnAdjParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDmLvPawnAdjParam : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rDmLvPawnAdjParam`](../../resource-classes/game-data-tables/rDmLvPawnAdjParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKeyLv` | `u32` |  | The pawn's level, 1 to 80, one row each; `getDmLvPawnAdjParam(lv)` finds the row by it. |
| 0xc | `mLvAdjRateBase` | `f32` |  | A pawn's level multiplier on base stats; 2 to 10 *(inferred from the name)*. |
| 0x10 | `mLvAdjRateWep` | `f32` |  | A pawn's level multiplier on weapon stats; 2 to 10. |

## Enums

### `cDmLvPawnAdjParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cDmLvPawnAdjParam::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rDmLvPawnAdjParam::loadData` (`shared/rCalcDamage.cpp`)
- `sObjCollision::getDmLvPawnAdjParam` (`shared/sObjCollision.cpp`)
- `save` (`derived/rDmLvPawnAdjParam.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rDmLvPawnAdjParam`](../../resource-classes/game-data-tables/rDmLvPawnAdjParam.md)

<!-- data-model:generated end -->
