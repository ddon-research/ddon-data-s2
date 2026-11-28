# `cEmDamageDirInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmDamageDirInfo : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmDamageDirInfo.h` |
| Reached from | [`rEmDamageDirInfo`](../../resource-classes/game-data-tables/rEmDamageDirInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEmCategory` | `u32` |  |  |
| 0xc | `mDmReactionType` | `u32` |  |  |
| 0x10 | `mDirJudgeType` | `u32` |  |  |
| 0x14 | `mIsAdjustDir` | `bool` |  |  |
| 0x15 | `mIsWeightSpeedXZ` | `bool` |  |  |
| 0x16 | `mIsWeightSpeedY` | `bool` |  |  |
| 0x17 | `mIsWeightAccXZ` | `bool` |  |  |
| 0x18 | `mIsWeightAccY` | `bool` |  |  |

## Enums

### `cEmDamageDirInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmDamageDirInfo::MyDTI::newInstance` (`rEmDamageDirInfo/rEmDamageDirInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmDamageDirInfo/rEmDamageDirInfo.cpp`)
- `getDataNum` (`rEmDamageDirInfo/rEmDamageDirInfo.cpp`)
- `load` (`rEmDamageDirInfo/rEmDamageDirInfo.cpp`)
- `loadCore` (`rEmDamageDirInfo/rEmDamageDirInfo.cpp`)
- `rEmDamageDirInfo::loadData` (`rEmDamageDirInfo/rEmDamageDirInfo.cpp`)
- `sObjCollision::getEmDamageDirBlowInfo` (`shared/sObjCollision.cpp`)
- `sObjCollision::getEmDamageDirShrinkInfo` (`shared/sObjCollision.cpp`)
- `sObjCollision::getEmDamageDirStormInfo` (`shared/sObjCollision.cpp`)
- `save` (`derived/rEmDamageDirInfo.save.cpp`)
- `~rTbl2` (`rEmDamageDirInfo/rEmDamageDirInfo.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmDamageDirInfo`](../../resource-classes/game-data-tables/rEmDamageDirInfo.md)

<!-- data-model:generated end -->
