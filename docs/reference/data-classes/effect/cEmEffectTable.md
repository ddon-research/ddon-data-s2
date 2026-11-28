# `cEmEffectTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmEffectTable : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmEffectTable.h` |
| Reached from | [`rEmEffectTable`](../../resource-classes/effect/rEmEffectTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIdx` | `u32` |  |  |
| 0xc | `mEffectSyncBitNo` | `u32` |  |  |
| 0x10 | `mEffectResNo` | `u32` |  |  |
| 0x14 | `mEffectEndType` | `s32` |  |  |
| 0x18 | `mEffectIndexNo` | `s32` |  |  |
| 0x1c | `mEffectElementNo` | `s32` |  |  |
| 0x20 | `mDieNoCall` | `bool` |  |  |
| 0x24 | `mBoneNo` | `u32` |  |  |
| 0x30 | `mOffsetPos` | `MtVector3` | 16 |  |

## Where the code reads it

- `cEmEffectTable::MyDTI::newInstance` (`rEmEffectTable/rEmEffectTable.cpp`)
- `cpEnemyEffect::playEffect` (`shared/cpEnemyEffect.cpp`)
- `cpEnemyEffect::playEffectResTableIdx` (`shared/cpEnemyEffect.cpp`)
- `rEmEffectTable::loadData` (`rEmEffectTable/rEmEffectTable.cpp`)
- `rEmEffectTable::saveData` (`rEmEffectTable/rEmEffectTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmEffectTable`](../../resource-classes/effect/rEmEffectTable.md)

<!-- data-model:generated end -->
