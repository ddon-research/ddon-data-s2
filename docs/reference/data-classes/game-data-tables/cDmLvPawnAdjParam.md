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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cDmLvPawnAdjParam` records: 80 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyLv` | 0x8 | 80 | 80 | `1` | `80` | `1` (1), `10` (1), `11` (1) |
| `mLvAdjRateBase` | 0xc | 80 | 9 | `2` | `10` | `2` (45), `4` (15), `3` (10) |
| `mLvAdjRateWep` | 0x10 | 80 | 9 | `2` | `10` | `4` (39), `3` (13), `5` (13) |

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

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md) and [Pawns](../../../explanation/features/pawns.md).
