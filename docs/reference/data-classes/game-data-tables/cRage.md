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
| 0x8 | `mEnable` | `bool` |  |  |
| 0xc | `mStatusStartHpPer` | `u32` |  |  |
| 0x10 | `mStatusEndHpPer` | `u32` |  |  |
| 0x14 | `mMindStatus` | `u32` |  |  |
| 0x18 | `mMindStatusFrameMax` | `f32` |  |  |
| 0x1c | `mMindStatusForced` | `bool` |  |  |
| 0x20 | `mMindStatusFrame` | `f32` |  |  |
| 0x24 | `mNowMindStatus` | `u32` |  |  |

## Enums

### `cRage::MIND_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MIND_NORMAL` | 0 |  |
| `MIND_ANGER` | 1 |  |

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
