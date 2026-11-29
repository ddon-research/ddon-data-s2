# `cDmJobPawnAdjParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDmJobPawnAdjParam : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rDmJobPawnAdjParam`](../../resource-classes/game-data-tables/rDmJobPawnAdjParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJobType` | `u32` |  | The pawn's job, `nHuman::JOB_ENUM` 1 to 10 (Fighter to Spirit Lancer); `getDmJobPawnAdjParam(jobID)` finds the row by it. |
| 0xc | `mBaseAttackAdj` | `f32` |  | A pawn's multiplier on base physical attack, 2 or 3 *(inferred from the name)*. |
| 0x10 | `mBaseMagicAttackAdj` | `f32` |  | A pawn's multiplier on base magic attack, 2 or 3. |
| 0x14 | `mBaseBlowShrinkAdj` | `f32` |  | A pawn's bonus to stagger and knock-back (the `mPawnAdjShrinkBlowAt` the base shrink and blow attacks add) *(inferred: the name)*; 1.75 (Seeker) to 7 (Warrior). |

## Enums

### `cDmJobPawnAdjParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cDmJobPawnAdjParam` records: 10 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJobType` | 0x8 | 10 | 10 | `1` | `10` | `1` (1), `10` (1), `2` (1) |
| `mBaseAttackAdj` | 0xc | 10 | 2 | `2` | `3` | `3` (7), `2` (3) |
| `mBaseMagicAttackAdj` | 0x10 | 10 | 2 | `2` | `3` | `2` (5), `3` (5) |
| `mBaseBlowShrinkAdj` | 0x14 | 10 | 5 | `1.75` | `7` | `3.5` (4), `2.625` (2), `5.25` (2) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cDmJobPawnAdjParam::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rDmJobPawnAdjParam::loadData` (`shared/rCalcDamage.cpp`)
- `sObjCollision::getDmJobPawnAdjParam` (`shared/sObjCollision.cpp`)
- `save` (`derived/rDmJobPawnAdjParam.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rDmJobPawnAdjParam`](../../resource-classes/game-data-tables/rDmJobPawnAdjParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md) and [Pawns](../../../explanation/features/pawns.md).
