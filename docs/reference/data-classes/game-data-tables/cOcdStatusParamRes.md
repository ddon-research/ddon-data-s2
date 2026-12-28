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
| 0x10 | `mEndurance` | `f32` |  | How much buildup the condition takes, before the corrections for the enemy's level, its name and its immunity (`cpEmParamCtrl::calcOcdEnduranceMax`): 1000 the most common; -1 and 0 in about 3,700. |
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

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cOcdStatusParamRes` records: 27,893 records in 376 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mOcdUID` | 0x8 | 27,893 | 75 | `1` | `16387` | `1` (376), `10` (376), `11` (376) |
| `mIsEffective` | 0xc | 27,893 | 2 |  |  | `false` (14,822), `true` (13,071) |
| `mEndurance` | 0x10 | 27,893 | 29 | `-1` | `100000` | `1000` (17,974), `0` (2,118), `2000` (1,714) |
| `mIsTimeRecover` | 0x14 | 27,893 | 2 |  |  | `true` (18,805), `false` (9,088) |
| `mActiveTime` | 0x18 | 27,893 | 29 | `-9999` | `604800` | `60` (9,235), `120` (7,457), `0` (3,263) |
| `mCureWaitTime` | 0x1c | 27,893 | 5 | `-1` | `10` | `5` (17,134), `10` (6,773), `0` (3,168) |
| `mCureValue` | 0x20 | 27,893 | 4 | `-1` | `5` | `0.5` (23,905), `0` (3,613), `-1` (371) |
| `mFreeParam0` | 0x24 | 27,893 | 36 | `-9999` | `9999` | `0` (8,466), `45` (2,770), `0.5` (1,572) |
| `mFreeParam1` | 0x28 | 27,893 | 27 | `-9999` | `9999` | `0` (17,159), `1` (3,624), `-9999` (1,726) |
| `mEnduranceCheatCheck` | 0x2c | 27,893 | 29 | `-1` | `100000` | `1000` (17,974), `0` (2,118), `2000` (1,714) |
| `mActiveTimeCheatCheck` | 0x30 | 27,893 | 29 | `-9999` | `604800` | `60` (9,235), `120` (7,457), `0` (3,263) |
| `mCureValueCheatCheck` | 0x34 | 27,893 | 4 | `-1` | `5` | `0.5` (23,905), `0` (3,613), `-1` (371) |
| `mFreeParam0CheatCheck` | 0x38 | 27,893 | 36 | `-9999` | `9999` | `0` (8,466), `45` (2,770), `0.5` (1,572) |
| `mFreeParam1CheatCheck` | 0x3c | 27,893 | 27 | `-9999` | `9999` | `0` (17,159), `1` (3,624), `-9999` (1,726) |

## Where the code reads it

- `cContextPlayerInfo::calcBadStatus` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcGoodStatus` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cOcdBase::setStatusParamRes` (`recompilation/src/DD_ONLINE/prog/cOcdBase.cpp`)
- `cOcdInfo::setStatusParamRes` (`recompilation/src/DD_ONLINE/prog/cOcdInfo.cpp`)
- `cOcdStatusParam::setParamFromRes` (`recompilation/src/DD_ONLINE/prog/cOcdBase.cpp`)
- `cpEmParamCtrl::calcOcdEnduranceMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpOcdCtrl::getOcdStatusParamResData` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::setupStatusParam` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `rOcdStatusParamRes::loadData` (`recompilation/src/DD_ONLINE/prog/rOcdParam.cpp`)
- `sPlayerManager::getOcdStatusParamRes` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdStatusParamRes`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rOcdStatusParamRes`](../../resource-classes/game-data-tables/rOcdStatusParamRes.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOcdStatusParamRes`](../../resource-classes/game-data-tables/rOcdStatusParamRes.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_status.osp.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_status.osp.json).
