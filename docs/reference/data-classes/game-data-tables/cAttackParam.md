# `cAttackParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAttackParam : MtObject` |
| Size | 288 bytes (0x120), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAttackParam.h` |
| Reached from | [`rAttackParam`](../../resource-classes/game-data-tables/rAttackParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIndex` | `u16` |  |  |
| 0xa | `mPhysAttack2` | `u16` |  |  |
| 0xc | `mPhysAttackRate` | `f32` |  |  |
| 0x10 | `mAttackType2` | `u8` |  |  |
| 0x11 | `mElementType2` | `u8` |  |  |
| 0x12 | `mMgcAttack2` | `u16` |  |  |
| 0x14 | `mWeaponBadStatusRate` | `f32` |  |  |
| 0x18 | `mMgcAttackRate` | `f32` |  |  |
| 0x1c | `mElement` | `f32` |  |  |
| 0x20 | `mShrinkRate` | `f32` |  |  |
| 0x24 | `mShrinkType2` | `u8` |  |  |
| 0x25 | `mBlowType2` | `u8` |  |  |
| 0x26 | `mClimbAttackFlag2` | `u8` |  |  |
| 0x27 | `mSPReactionType2` | `u8` |  |  |
| 0x28 | `mBlowRate` | `f32` |  |  |
| 0x2c | `mDownRate` | `f32` |  |  |
| 0x30 | `mShakesRate` | `f32` |  |  |
| 0x34 | `mClimbBonusRate` | `f32` |  |  |
| 0x38 | `mClimbBonusRateShrink` | `f32` |  |  |
| 0x3c | `mClimbBonusRateBlow` | `f32` |  |  |
| 0x40 | `mClimbBonusRateShake` | `f32` |  |  |
| 0x44 | `mClimbBonusRateDown` | `f32` |  |  |
| 0x48 | `mHpUp` | `f32` |  |  |
| 0x4c | `mHpUpRate` | `f32` |  |  |
| 0x50 | `mStaminaUp` | `f32` |  |  |
| 0x54 | `mStaminaUpRate` | `f32` |  |  |
| 0x58 | `mWindReactionLv2` | `u8` |  |  |
| 0x59 | `mRangeType2` | `u8` |  |  |
| 0x5a | `mGroundShrinkLv2` | `u8` |  |  |
| 0x5b | `mHitStopFlag2` | `u8` |  |  |
| 0x5c | `mWindReactionSpeedZ` | `f32` |  |  |
| 0x60 | `mWindReactionAccelerateZ` | `f32` |  |  |
| 0x64 | `mWindReactionSpeedY` | `f32` |  |  |
| 0x68 | `mWindReactionGravityY` | `f32` |  |  |
| 0x6c | `mWork2` | `u16` |  |  |
| 0x6e | `mAttackID` | `u16` |  |  |
| 0x70 | `mHitStopTime` | `f32` |  |  |
| 0x74 | `mHitSlowRate` | `f32` |  |  |
| 0x78 | `mDamageAngle` | `f32` |  |  |
| 0x7c | `mDamageFlag` | `u32` |  |  |
| 0x80 | `mGroundShrinkSpeedZ` | `f32` |  |  |
| 0x84 | `mGroundShrinkAccelerateZ` | `f32` |  |  |
| 0x88 | `mGroundShrinkSpeedY` | `f32` |  |  |
| 0x8c | `mGroundShrinkGravityY` | `f32` |  |  |
| 0x90 | `mAirShrinkLv2` | `u8` |  |  |
| 0x91 | `mGroundBlowLv2` | `u8` |  |  |
| 0x92 | `mAirBlowLv2` | `u8` |  |  |
| 0x93 | `mCatchFlag2` | `u8` |  |  |
| 0x94 | `mAirShrinkSpeedZ` | `f32` |  |  |
| 0x98 | `mAirShrinkAccelerateZ` | `f32` |  |  |
| 0x9c | `mAirShrinkSpeedY` | `f32` |  |  |
| 0xa0 | `mAirShrinkGravityY` | `f32` |  |  |
| 0xa4 | `mGroundBlowSpeedZ` | `f32` |  |  |
| 0xa8 | `mGroundBlowAccelerateZ` | `f32` |  |  |
| 0xac | `mGroundBlowSpeedY` | `f32` |  |  |
| 0xb0 | `mGroundBlowGravityY` | `f32` |  |  |
| 0xb4 | `mAirBlowSpeedZ` | `f32` |  |  |
| 0xb8 | `mAirBlowAccelerateZ` | `f32` |  |  |
| 0xbc | `mAirBlowSpeedY` | `f32` |  |  |
| 0xc0 | `mAirBlowGravityY` | `f32` |  |  |
| 0xc4 | `mBadOcdUID_1` | `u32` |  |  |
| 0xc8 | `mBadOcdUID_2` | `u32` |  |  |
| 0xcc | `mBadOcdUID_3` | `u32` |  |  |
| 0xd0 | `mBadOcdUID_4` | `u32` |  |  |
| 0xd4 | `mBadOcdUID_5` | `u32` |  |  |
| 0xd8 | `mGoodStatusFlag` | `u32` |  |  |
| 0xdc | `mOcdEndurance_2` | `u16` |  |  |
| 0xde | `mOcdEndurance_1` | `u16` |  |  |
| 0xe0 | `mOcdEndurance_3` | `u16` |  |  |
| 0xe2 | `mOcdEndurance_4` | `u16` |  |  |
| 0xe4 | `mOcdEndurance_5` | `u16` |  |  |
| 0xe6 | `mGuardDefence2` | `u16` |  |  |
| 0xe8 | `mGuardFlag2` | `u8` |  |  |
| 0xe9 | `mGuardAttackerReaction2` | `u8` |  |  |
| 0xea | `mMultiHitResetTime2` | `u16` |  |  |
| 0xec | `mGuardAngle` | `u32` |  |  |
| 0xf0 | `mGuardActionRate` | `f32` |  |  |
| 0xf4 | `mHitCollisionFlag2` | `u16` |  |  |
| 0xf6 | `mEffectFlag2` | `u16` |  |  |
| 0xf8 | `mEffectType2` | `u8` |  |  |
| 0xf9 | `mEffectAngle2` | `u8` |  |  |
| 0xfa | `mSeType2` | `u8` |  |  |
| 0xfb | `mSeSize2` | `u8` |  |  |
| 0xfc | `mWepCategory2` | `u8` |  |  |
| 0xfd | `mCatchType` | `u8` |  |  |
| 0xfe | `mSeFlag2` | `u16` |  |  |
| 0x100 | `mFlag3` | `u64` |  |  |
| 0x108 | `mCorePointDispTime2` | `u16` |  |  |
| 0x10a | `mDamageMin2` | `u16` |  |  |
| 0x10c | `mAbilityAttackFlag` | `u32` |  |  |
| 0x110 | `mBadStatusFlag2` | `u64` |  |  |
| 0x118 | `mFreeBit` | `u8` |  |  |
| 0x119 | `mIsPhysAttackOnly` | `bool` |  |  |
| 0x11a | `mMultiHit` | `bool` |  |  |
| 0x11c | `mFlag2` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rAttackParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAttackParam::MyDTI::newInstance` (`shared/rAttackParam.cpp`)
- `cBlowShrinkDmInfo::calcBaseBlowAttack` (`shared/cBlowShrinkDmInfo.cpp`)
- `cBlowShrinkDmInfo::calcBaseShrinkAttack` (`shared/cBlowShrinkDmInfo.cpp`)
- `cHitInfo::getAttackParam` (`shared/cpObjCollision.cpp`)
- `cHitInfo::getDefendParam` (`shared/cpObjCollision.cpp`)
- `cHitInfo::setAttackParam` (`shared/cpObjCollision.cpp`)
- `cHitNode::cHitNode` (`shared/cHitNode.cpp`)
- `cHitNode::getAttackParamFromAttackNo` (`shared/cHitNode.cpp`)
- `cHitNode::setAttackParam` (`shared/cHitNode.cpp`)
- `cHitNode::setAttackParamFromAttackNo` (`shared/cHitNode.cpp`)
- `cpCatchCtrl::catchHitGroupOther` (`shared/cpCatchCtrl.cpp`)
- `cpCatchCtrl::catchHitGroupPlayer` (`shared/cpCatchCtrl.cpp`)
- `cpEnemyReact::checkCountConditions` (`shared/cpEnemyReact.cpp`)
- `cpHpDamageCtrl::makeDamageAdj` (`shared/cpHpDamageCtrl.cpp`)
- `cpJob02::callbackAttackTest` (`shared/cpJob02.cpp`)
- `cpJob02::callbackCatch_Shl` (`shared/cpJob02.cpp`)
- `cpJob02::callbackCatch_sub` (`shared/cpJob02.cpp`)
- `cpJob07::replaceHitInfo_CUSTOM_14` (`shared/cpJob07.cpp`)
- `cpObjCollisionBase::createNodeCore` (`shared/cpObjCollision.cpp`)
- `cpObjCollisionBase::createNodeFromIndex` (`shared/cpObjCollision.cpp`)
- `cpOcdCtrl::callbackDamageAfter_apply` (`shared/cpOcdCtrl.cpp`)
- `cpShakeCtrl::shake` (`shared/cpShakeCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- and 23 more

## Related

- Base: `MtObject`
- The resource: [`rAttackParam`](../../resource-classes/game-data-tables/rAttackParam.md)

<!-- data-model:generated end -->
