# `cOcdStatusParamRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdStatusParamRes : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cOcdParamRes.h` |
| Reached from | [`rOcdStatusParamRes`](../../resource-classes/game-data-tables/rOcdStatusParamRes.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOcdUID` | `u32` |  |  |
| 0xc | `mIsEffective` | `bool` |  |  |
| 0x10 | `mEndurance` | `f32` |  |  |
| 0x14 | `mIsTimeRecover` | `bool` |  |  |
| 0x18 | `mActiveTime` | `f32` |  |  |
| 0x1c | `mCureWaitTime` | `f32` |  |  |
| 0x20 | `mCureValue` | `f32` |  |  |
| 0x24 | `mFreeParam0` | `f32` |  |  |
| 0x28 | `mFreeParam1` | `f32` |  |  |
| 0x2c | `mEnduranceCheatCheck` | `f32` |  |  |
| 0x30 | `mActiveTimeCheatCheck` | `f32` |  |  |
| 0x34 | `mCureValueCheatCheck` | `f32` |  |  |
| 0x38 | `mFreeParam0CheatCheck` | `f32` |  |  |
| 0x3c | `mFreeParam1CheatCheck` | `f32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cOcdBase::setStatusParamRes` (`shared/cOcdBase.cpp`)
- `cOcdInfo::setStatusParamRes` (`shared/cOcdInfo.cpp`)
- `cOcdStatusParam::setParamFromRes` (`shared/cOcdBase.cpp`)
- `cOcdStatusParamRes::MyDTI::newInstance` (`shared/cOcdParamRes.cpp`)
- `cpOcdCtrl::getOcdStatusParamResData` (`shared/cpOcdCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rOcdParam.cpp`)
- `getDataNum` (`shared/rOcdParam.cpp`)
- `load` (`shared/rOcdParam.cpp`)
- `loadCore` (`shared/rOcdParam.cpp`)
- `rOcdStatusParamRes::loadData` (`shared/rOcdParam.cpp`)
- `sPlayerManager::getOcdStatusParamRes` (`shared/sPlayerManager.cpp`)
- `save` (`derived/rOcdStatusParamRes.save.cpp`)
- `~rTbl2` (`shared/rOcdParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOcdStatusParamRes`](../../resource-classes/game-data-tables/rOcdStatusParamRes.md)

<!-- data-model:generated end -->
