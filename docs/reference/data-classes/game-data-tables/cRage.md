# `cRage`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cRage : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cpEnemyThink.h` |
| Reached from | [`rRageTable`](../../resource-classes/game-data-tables/rRageTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEnable` | `bool` |  | Run-time state: whether the band is on; not in the file. *(the load reads the four members after it only)* |
| 0xc | `mStatusStartHpPer` | `u32` |  | The HP percentage at which the enemy enrages: 85 the most common. *(inferred: the field name)* |
| 0x10 | `mStatusEndHpPer` | `u32` |  | The HP percentage at which the band ends: 0 the most common. *(inferred: the field name)* |
| 0x14 | `mMindStatus` | `u32` |  | The mind status entered, `cRage::MIND_TYPE`: 1 `MIND_ANGER` in 190 of 196, 0 `MIND_NORMAL`. *(enumerators)* |
| 0x18 | `mMindStatusFrameMax` | `f32` |  | The longest the status lasts, in frames: 0 (no limit) in 184, else 100, 1800 or 7200. *(inferred: the field name)* |
| 0x1c | `mMindStatusForced` | `bool` |  | Run-time state: whether the status was forced; not read from the file. *(inferred: the field name)* |
| 0x20 | `mMindStatusFrame` | `f32` |  | Run-time state: the frames spent in the status; not read from the file. *(inferred: the field name)* |
| 0x24 | `mNowMindStatus` | `u32` |  | Run-time state: the current mind status; not read from the file. *(inferred: the field name)* |

## Enums

### `cRage::MIND_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MIND_NORMAL` | 0 | The calm state. *(the enumerator)* |
| `MIND_ANGER` | 1 | The enraged state. *(the enumerator)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cRage::MyDTI::newInstance` (`shared/cpEnemyThink.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/cpEnemyThink.cpp`)
- `getDataNum` (`shared/cpEnemyThink.cpp`)
- `load` (`shared/cpEnemyThink.cpp`)
- `loadCore` (`shared/cpEnemyThink.cpp`)
- `rRageTable::loadData` (`shared/cpEnemyThink.cpp`)
- `save` (`derived/rRageTable.save.cpp`)
- `~MtTypedArray` (`shared/cpEnemyThink.cpp`)
- `~rTbl2` (`shared/cpEnemyThink.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rRageTable`](../../resource-classes/game-data-tables/rRageTable.md)

<!-- data-model:generated end -->
