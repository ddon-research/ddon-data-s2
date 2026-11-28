# `cCharParamEnemy`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharParamEnemy : cCharParam : MtObject` |
| Size | 480 bytes (0x1e0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cCharParamEnemy.h` |
| Held by | `rCharParamEnemy::mpCharParamEnemy` |
| Reached from | [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0xc | `mAttackBasePhys` | `f32` |  |  |
| 0x10 | `mAttackBaseMagic` | `f32` |  |  |
| 0x14 | `mAttackWepPhys` | `f32` |  |  |
| 0x18 | `mAttackWepMagic` | `f32` |  |  |
| 0x1c | `mDefenceBasePhys` | `f32` |  |  |
| 0x20 | `mDefenceBaseMagic` | `f32` |  |  |
| 0x24 | `mDefenceWepPhys` | `f32` |  |  |
| 0x28 | `mDefenceWepMagic` | `f32` |  |  |
| 0x2c | `mPower` | `f32` |  |  |
| 0x30 | `mWeight` | `f32` |  |  |
| 0x34 | `mGuardAttackBase` | `f32` |  |  |
| 0x38 | `mGuardDefenceBase` | `f32` |  |  |
| 0x3c | `mGuardDefenceWep` | `f32` |  |  |
| 0x40 | `mWeaponTypeSe` | `u32` |  |  |
| 0x44 | `mEnemyBodySizeSe` | `u32` |  |  |
| 0x48 | `mPushGroup` | `u32` |  |  |
| 0x4c | `mScrAdjustType` | `u32` |  |  |
| 0x50 | `mScrAdjustSize` | `u32` |  |  |
| 0x54 | `mShakeCureRateRage` | `f32` |  |  |
| 0x58 | `mJumpAttackSpeed` | `cCharParamEnemy::cJumpAttackSpeed[4]` | 96 |  |
| 0xb8 | `mFallDamageCheckHeight` | `f32` |  |  |
| 0xbc | `mUseMotionBlendNum` | `u32` |  |  |
| 0xc0 | `mUseMotionHistory` | `bool` |  |  |
| 0xc4 | `mUseMotionHistoryNum` | `u32` |  |  |
| 0xc8 | `mReturnTerritoryContTime` | `f32` |  |  |
| 0xcc | `mBeardownEffective` | `u8` |  |  |
| 0xd0 | `mGuardCounter` | `cCharParamEnemy::cGuardCounter[10]` | 160 |  |
| 0x170 | `mGuardReactionCheckType` | `u32` |  |  |
| 0x174 | `mEnemyScaleBase` | `f32` |  |  |
| 0x178 | `mEnemyScaleThinkTable` | `f32` |  |  |
| 0x17c | `mIsShakedActionEnemy` | `bool` |  |  |
| 0x180 | `mHangdType` | `u32` |  |  |
| 0x184 | `mcThinkMgrScaleParam` | `f32` |  |  |
| 0x188 | `mEnemyLinkRadiusA` | `f32` |  |  |
| 0x18c | `mEnemyLinkRadiusBOn` | `bool` |  |  |
| 0x190 | `mEnemyLinkRadiusB` | `f32` |  |  |
| 0x194 | `mEvaluationPLJobs` | `f32[10]` |  |  |
| 0x1bc | `mEvaluationPLSex` | `f32[2]` |  |  |
| 0x1c4 | `mDownPerformanceOff` | `bool` |  |  |
| 0x1c5 | `mIsDispDownGuage` | `bool` |  |  |
| 0x1c6 | `mIsNoneAdbantageBGM` | `bool` |  |  |
| 0x1c7 | `mIsUseEnchant` | `bool` |  |  |
| 0x1c8 | `mEnchantType` | `u32` |  |  |
| 0x1cc | `mDamageSpecialAdjType` | `u32` |  |  |
| 0x1d0 | `mDamageBounisFlag` | `u32` |  |  |
| 0x1d4 | `mShrinkBounisShakeRate` | `f32` |  |  |
| 0x1d8 | `mShakeRateSequence` | `f32` |  |  |
| 0x1dc | `mScaleDispGui` | `f32` |  |  |

## Where the code reads it

- `cpAltitudeFallCtrl::setCharParamEnemy` (`shared/cpAltitudeFallCtrl.cpp`)
- `cpEmParamCtrl::update` (`shared/cpEmParamCtrl.cpp`)
- `rCharParamEnemy::load` (`rCharParamEnemy/rCharParamEnemy.cpp`)
- `uEnemy::callbackAttackBefore` (`shared/uEnemy.cpp`)
- `uEnemy::getCharaParamEnemyObj` (`shared/uEnemy.cpp`)
- `uEnemy::setEmParamFromResToContext` (`shared/uEnemy.cpp`)

## Related

- Base: [`cCharParam`](cCharParam.md)
- The resource: [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md)

<!-- data-model:generated end -->
