# `nJobParam::cJobInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nJobParam::cJobInfo : MtObject` |
| Size | 112 bytes (0x70), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nJobParam.h` |
| Reached from | [`rHumanEnemyParam`](../../resource-classes/game-data-tables/rHumanEnemyParam.md), [`rJobBaseParam`](../../resource-classes/game-data-tables/rJobBaseParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLv_pri` | `u16` |  |  |
| 0x10 | `mExp_pri` | `u64` |  |  |
| 0x18 | `mAtk_pri` | `u32` |  |  |
| 0x1c | `mDef_pri` | `u32` |  |  |
| 0x20 | `mMAtk_pri` | `u32` |  |  |
| 0x24 | `mMDef_pri` | `u32` |  |  |
| 0x28 | `mStrength_pri` | `u32` |  |  |
| 0x2c | `mDownPower_pri` | `u32` |  |  |
| 0x30 | `mShakePower_pri` | `u32` |  |  |
| 0x34 | `mStanPower_pri` | `u32` |  |  |
| 0x38 | `mConstitution_pri` | `u32` |  |  |
| 0x3c | `mGuts_pri` | `u32` |  |  |
| 0x40 | `mJobPoint_pri` | `u64` |  |  |
| 0x48 | `mFireResist_pri` | `s16` |  |  |
| 0x4a | `mIceResist_pri` | `s16` |  |  |
| 0x4c | `mThunderResist_pri` | `s16` |  |  |
| 0x4e | `mHolyResist_pri` | `s16` |  |  |
| 0x50 | `mDarkResist_pri` | `s16` |  |  |
| 0x52 | `mSpreadResist_pri` | `u8` |  |  |
| 0x53 | `mFreezeResist_pri` | `u8` |  |  |
| 0x54 | `mShockResist_pri` | `u8` |  |  |
| 0x55 | `mAbsorbResist_pri` | `u8` |  |  |
| 0x56 | `mDarkElmResist_pri` | `u8` |  |  |
| 0x57 | `mPoisonResist_pri` | `u8` |  |  |
| 0x58 | `mSlowResist_pri` | `u8` |  |  |
| 0x59 | `mSleepResist_pri` | `u8` |  |  |
| 0x5a | `mStunResist_pri` | `u8` |  |  |
| 0x5b | `mWetResist_pri` | `u8` |  |  |
| 0x5c | `mOilResist_pri` | `u8` |  |  |
| 0x5d | `mSealResist_pri` | `u8` |  |  |
| 0x5e | `mCurseResist_pri` | `u8` |  |  |
| 0x5f | `mSoftResist_pri` | `u8` |  |  |
| 0x60 | `mStoneResist_pri` | `u8` |  |  |
| 0x61 | `mGoldResist_pri` | `u8` |  |  |
| 0x62 | `mFireReduceResist_pri` | `u8` |  |  |
| 0x63 | `mIceReduceResist_pri` | `u8` |  |  |
| 0x64 | `mThunderReduceResist_pri` | `u8` |  |  |
| 0x65 | `mHolyReduceResist_pri` | `u8` |  |  |
| 0x66 | `mDarkReduceResist_pri` | `u8` |  |  |
| 0x67 | `mAtkDownResist_pri` | `u8` |  |  |
| 0x68 | `mDefDownResist_pri` | `u8` |  |  |
| 0x69 | `mMAtkDownResist_pri` | `u8` |  |  |
| 0x6a | `mMDefDownResist_pri` | `u8` |  |  |
| 0x6b | `mErosionResist_pri` | `u8` |  |  |
| 0x6c | `mItemSealResist_pri` | `u8` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cContextPlayerInfo::applyAbility` (`shared/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcBadStatus` (`shared/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcGoodStatus` (`shared/cContextPlayerInfo.cpp`)
- `cNetGameServer::copyJobData` (`shared/cNetGameServer.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rTbl2.cpp`)
- `getDataNum` (`shared/rTbl2.cpp`)
- `load` (`shared/rTbl2.cpp`)
- `loadCore` (`shared/rTbl2.cpp`)
- `nJobParam::cJobInfo::MyDTI::newInstance` (`shared/nJobParam.cpp`)
- `rJobBaseParam::loadData` (`shared/cContextPlayerInfo.cpp`)
- `sNpcManager::calcJobParam` (`rLayout/sNpcManager.cpp`)
- `save` (`derived/rJobBaseParam.save.cpp`)
- `uGUIArisenCard::initStatus` (`shared/uGUIArisenCard.cpp`)
- `uGUIBase::setExpGauge` (`shared/uGUIBase.cpp`)
- `~rTbl2` (`shared/rTbl2.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rHumanEnemyParam`](../../resource-classes/game-data-tables/rHumanEnemyParam.md)
- The resource: [`rJobBaseParam`](../../resource-classes/game-data-tables/rJobBaseParam.md)

<!-- data-model:generated end -->
