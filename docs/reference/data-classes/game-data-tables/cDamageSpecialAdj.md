# `cDamageSpecialAdj`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDamageSpecialAdj : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rDamageSpecialAdj`](../../resource-classes/game-data-tables/rDamageSpecialAdj.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDamageRate` | `f32` |  | A damage multiplier per `nObjCollision::DAMAGE_SPECIAL_ADJ`: row 0 `NONE` = 1, row 1 `VER2` = 0.5 (`sObjCollision::getDamageSpecialAdj(adjType)` indexes the rows by it). |

## Enums

### `cDamageSpecialAdj::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cDamageSpecialAdj` records: 2 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mDamageRate` | 0x8 | 2 | 2 | `0.5` | `1` | `0.5` (1), `1` (1) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cDamageSpecialAdj::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rDamageSpecialAdj::loadData` (`shared/rCalcDamage.cpp`)
- `sObjCollision::getDamageSpecialAdj` (`shared/sObjCollision.cpp`)
- `save` (`derived/rDamageSpecialAdj.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rDamageSpecialAdj`](../../resource-classes/game-data-tables/rDamageSpecialAdj.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).
