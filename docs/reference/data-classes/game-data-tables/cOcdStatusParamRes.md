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
| 0x8 | `mOcdUID` | `u32` |  | The condition, an object-condition id (see [`cOcdImmuneParamRes`](cOcdImmuneParamRes.md)). *(values)* |
| 0xc | `mIsEffective` | `bool` |  | Whether the condition takes effect on this character at all: true in 13,071 of 27,893. *(inferred: the field name)* |
| 0x10 | `mEndurance` | `f32` |  | How much buildup it takes: 1000 the most common; -1 and 0 in about 3,700. *(inferred: the field name)* |
| 0x14 | `mIsTimeRecover` | `bool` |  | Whether the buildup recovers over time. *(inferred: the field name)* |
| 0x18 | `mActiveTime` | `f32` |  | How long the condition lasts once active: 60 and 120 the most common. *(inferred: the field name; seconds is not traced)* |
| 0x1c | `mCureWaitTime` | `f32` |  | The wait before the buildup cures: 5 or 10. *(inferred: the field name)* |
| 0x20 | `mCureValue` | `f32` |  | How much it cures by: 0.5 in 23,905. *(inferred: the field name)* |
| 0x24 | `mFreeParam0` | `f32` |  | A parameter the condition interprets (45, 0.5, 0.2, -9999). *(inferred: the field name)* |
| 0x28 | `mFreeParam1` | `f32` |  | A second such parameter. *(inferred: the field name)* |
| 0x2c | `mEnduranceCheatCheck` | `f32` |  | A copy of `mEndurance`, set with it whenever `cOcdParamRes` sets it (the default 1000 too), to detect tampering; not in the file. *(read in the code; the purpose inferred from the field name)* |
| 0x30 | `mActiveTimeCheatCheck` | `f32` |  | A copy of `mActiveTime`, set with it (default 120). *(read in the code)* |
| 0x34 | `mCureValueCheatCheck` | `f32` |  | A copy of `mCureValue`, set with it (default 0.5). *(read in the code)* |
| 0x38 | `mFreeParam0CheatCheck` | `f32` |  | A copy of `mFreeParam0`, set with it. *(read in the code)* |
| 0x3c | `mFreeParam1CheatCheck` | `f32` |  | A copy of `mFreeParam1`, set with it. *(read in the code)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cOcdStatusParamRes` records: 27893 records in 376 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mOcdUID` | 0x8 | 27893 | 75 | `1` | `16387` | `1` (376), `10` (376), `11` (376) |
| `mIsEffective` | 0xc | 27893 | 2 |  |  | `false` (14822), `true` (13071) |
| `mEndurance` | 0x10 | 27893 | 29 | `-1` | `100000` | `1000` (17974), `0` (2118), `2000` (1714) |
| `mIsTimeRecover` | 0x14 | 27893 | 2 |  |  | `true` (18805), `false` (9088) |
| `mActiveTime` | 0x18 | 27893 | 29 | `-9999` | `604800` | `60` (9235), `120` (7457), `0` (3263) |
| `mCureWaitTime` | 0x1c | 27893 | 5 | `-1` | `10` | `5` (17134), `10` (6773), `0` (3168) |
| `mCureValue` | 0x20 | 27893 | 4 | `-1` | `5` | `0.5` (23905), `0` (3613), `-1` (371) |
| `mFreeParam0` | 0x24 | 27893 | 36 | `-9999` | `9999` | `0` (8466), `45` (2770), `0.5` (1572) |
| `mFreeParam1` | 0x28 | 27893 | 27 | `-9999` | `9999` | `0` (17159), `1` (3624), `-9999` (1726) |
| `mEnduranceCheatCheck` | 0x2c | 27893 | 29 | `-1` | `100000` | `1000` (17974), `0` (2118), `2000` (1714) |
| `mActiveTimeCheatCheck` | 0x30 | 27893 | 29 | `-9999` | `604800` | `60` (9235), `120` (7457), `0` (3263) |
| `mCureValueCheatCheck` | 0x34 | 27893 | 4 | `-1` | `5` | `0.5` (23905), `0` (3613), `-1` (371) |
| `mFreeParam0CheatCheck` | 0x38 | 27893 | 36 | `-9999` | `9999` | `0` (8466), `45` (2770), `0.5` (1572) |
| `mFreeParam1CheatCheck` | 0x3c | 27893 | 27 | `-9999` | `9999` | `0` (17159), `1` (3624), `-9999` (1726) |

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
