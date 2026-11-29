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
| 0x8 | `mDamageAtkAdj` | `f32` |  | Added to the enemy's status HP damage adjustment while it rages: `uEnemy::makeDamageStatusAdj` adds it under `HP_DAMAGE_ATTACK_ADJ_STATUS` when `mIsRage`. 0.1 to 0.2. |
| 0xc | `mShrinkAtkAdj` | `f32` |  | Added to the status shrink attack adjustment while raging; 0.2. |
| 0x10 | `mBlowAtkAdj` | `f32` |  | Added to the status blow attack adjustment while raging; 0.2. |
| 0x14 | `mStaminaDamageAtkAdj` | `f32` |  | The stamina damage adjustment while raging, 0.4 to 1.3 (read by `makeGuardAttackInfo`) *(inferred: the name)*. |
| 0x18 | `mOcdAtkAdj` | `f32` |  | Added to the status ocd attack adjustment of each of the 31 conditions while raging (`makeDamageStatusAdj`); 0.15 to 0.5. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmStatusAdj` records: 96 records in 96 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mDamageAtkAdj` | 0x8 | 96 | 3 | `0.1` | `0.2` | `0.2` (87), `0.1` (5), `0.15` (4) |
| `mShrinkAtkAdj` | 0xc | 96 | 1 | `0.2` | `0.2` | `0.2` (96) |
| `mBlowAtkAdj` | 0x10 | 96 | 1 | `0.2` | `0.2` | `0.2` (96) |
| `mStaminaDamageAtkAdj` | 0x14 | 96 | 4 | `0.4` | `1.3` | `0.5` (87), `0.4` (4), `1` (4) |
| `mOcdAtkAdj` | 0x18 | 96 | 3 | `0.15` | `0.5` | `0.3` (88), `0.15` (4), `0.5` (4) |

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
