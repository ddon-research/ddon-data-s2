# `cShotReqInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShotReqInfo : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShotReqInfo.h` |
| Reached from | [`rShotReqInfo`](../../resource-classes/game-data-tables/rShotReqInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mShotGroup` | `u32` |  |  |
| 0xc | `mShotIndex` | `u32` |  |  |
| 0x10 | `mSetTarget` | `u32` |  |  |
| 0x14 | `mJointNo` | `u32` |  |  |
| 0x18 | `mIsConst` | `bool` |  |  |
| 0x20 | `mOffsetPos` | `MtVector3` | 16 |  |
| 0x30 | `mOffsetDir` | `MtVector3` | 16 |  |
| 0x40 | `mIsLockOnTarget` | `bool` |  |  |

## Where the code reads it

- `allocData` (`rShotReqInfo/rShotReqInfo.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cShotReqInfo::MyDTI::newInstance` (`rShotReqInfo/rShotReqInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rShotReqInfo/rShotReqInfo.cpp`)
- `getDataNum` (`rShotReqInfo/rShotReqInfo.cpp`)
- `load` (`rShotReqInfo/rShotReqInfo.cpp`)
- `loadCore` (`rShotReqInfo/rShotReqInfo.cpp`)
- `rShotReqInfo::loadData` (`rShotReqInfo/rShotReqInfo.cpp`)
- `save` (`derived/rShotReqInfo.save.cpp`)
- `~rTbl2` (`rShotReqInfo/rShotReqInfo.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShotReqInfo`](../../resource-classes/game-data-tables/rShotReqInfo.md)

<!-- data-model:generated end -->
