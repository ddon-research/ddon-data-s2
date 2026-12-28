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
| 0xc | `mAttackBasePhys` | `f32` |  | The base physical attack (40 for the goblin). *(values: ddon-extractor)* |
| 0x10 | `mAttackBaseMagic` | `f32` |  | The base magic attack (40). *(values: ddon-extractor)* |
| 0x14 | `mAttackWepPhys` | `f32` |  | The weapon's physical attack (120). *(values: ddon-extractor)* |
| 0x18 | `mAttackWepMagic` | `f32` |  | The weapon's magic attack (120). *(values: ddon-extractor)* |
| 0x1c | `mDefenceBasePhys` | `f32` |  | The base physical defence (120). *(values: ddon-extractor)* |
| 0x20 | `mDefenceBaseMagic` | `f32` |  | The base magic defence (90). *(values: ddon-extractor)* |
| 0x24 | `mDefenceWepPhys` | `f32` |  | The equipment's physical defence. *(inferred: the name)* |
| 0x28 | `mDefenceWepMagic` | `f32` |  | The equipment's magic defence. *(inferred: the name)* |
| 0x2c | `mPower` | `f32` |  | The strength behind knock-backs (50). *(inferred: the name)* |
| 0x30 | `mWeight` | `f32` |  | The body weight (10). *(inferred: the name)* |
| 0x34 | `mGuardAttackBase` | `f32` |  | The attack of a guard. *(inferred: the name)* |
| 0x38 | `mGuardDefenceBase` | `f32` |  | The defence while guarding (330). *(inferred: the name)* |
| 0x3c | `mGuardDefenceWep` | `f32` |  | The weapon's part of the guard defence. *(inferred: the name)* |
| 0x40 | `mWeaponTypeSe` | `u32` |  | The sound set of its weapon hits. *(inferred: the name)* |
| 0x44 | `mEnemyBodySizeSe` | `u32` |  | The sound set of its body size. *(inferred: the name)* |
| 0x48 | `mPushGroup` | `u32` |  | The group for pushing between bodies. *(inferred: the name)* |
| 0x4c | `mScrAdjustType` | `u32` |  | How it adjusts to the scenery. *(inferred: the name)* |
| 0x50 | `mScrAdjustSize` | `u32` |  | The size it adjusts with. *(inferred: the name)* |
| 0x54 | `mShakeCureRateRage` | `f32` |  | The rate it shakes off a hold when enraged. *(inferred: the name)* |
| 0x58 | `mJumpAttackSpeed` | `cCharParamEnemy::cJumpAttackSpeed[4]` | 96 | The speeds and the gravity of four jump attacks; a valid one replaces the action's own (`cEmActAtkJump::setSpeedParam`). |
| 0xb8 | `mFallDamageCheckHeight` | `f32` |  | The fall height from which it takes damage (1,000). *(inferred: the name)* |
| 0xbc | `mUseMotionBlendNum` | `u32` |  | The motions blended at once. *(inferred: the name)* |
| 0xc0 | `mUseMotionHistory` | `bool` |  | It keeps a motion history. *(inferred: the name)* |
| 0xc4 | `mUseMotionHistoryNum` | `u32` |  | The length of the history. *(inferred: the name)* |
| 0xc8 | `mReturnTerritoryContTime` | `f32` |  | The time before it returns to its territory (5,400, frames). *(inferred: the name and the value)* |
| 0xcc | `mBeardownEffective` | `u8` |  | Whether a bear-down (pin) works on it. *(inferred: the name)* |
| 0xd0 | `mGuardCounter` | `cCharParamEnemy::cGuardCounter[10]` | 160 | Ten counter rules: after `mTimes` guarded hits in a row the enemy counters with `mPercent` per cent chance. Of the rules that fit, the one with the most hits counts (`uEnemy::callbackGuard_apply`). |
| 0x170 | `mGuardReactionCheckType` | `u32` |  | How it checks its reaction to a guard. *(inferred: the name)* |
| 0x174 | `mEnemyScaleBase` | `f32` |  | The model's base scale (1), multiplied by the named enemy's scale; a value outside 0.1 to 3 is ignored (`uEnemy::setupEnemyScale`). |
| 0x178 | `mEnemyScaleThinkTable` | `f32` |  | The scale for its AI tables. *(inferred: the name)* |
| 0x17c | `mIsShakedActionEnemy` | `bool` |  | It can be shaken off. *(inferred: the name)* |
| 0x180 | `mHangdType` | `u32` |  | How it can be hung on (climbed). *(inferred: the name)* |
| 0x184 | `mcThinkMgrScaleParam` | `f32` |  | The scale of the AI's think table, multiplied by the named enemy's scale (`uEnemy::setupEnemyScale`). |
| 0x188 | `mEnemyLinkRadiusA` | `f32` |  | The radius in which it links with other enemies (1,000). *(inferred: the name)* |
| 0x18c | `mEnemyLinkRadiusBOn` | `bool` |  | The second link radius is on. *(inferred: the name)* |
| 0x190 | `mEnemyLinkRadiusB` | `f32` |  | The second link radius. *(inferred: the name)* |
| 0x194 | `mEvaluationPLJobs` | `f32[10]` |  | Its threat weight for each of the 10 player jobs. *(inferred: the name)* |
| 0x1bc | `mEvaluationPLSex` | `f32[2]` |  | Its threat weight for each sex. *(inferred: the name)* |
| 0x1c4 | `mDownPerformanceOff` | `bool` |  | No down performance. *(inferred: the name)* |
| 0x1c5 | `mIsDispDownGuage` | `bool` |  | It shows a down gauge. *(inferred: the name)* |
| 0x1c6 | `mIsNoneAdbantageBGM` | `bool` |  | It plays no advantage music. *(inferred: the name)* |
| 0x1c7 | `mIsUseEnchant` | `bool` |  | It uses enchantments. *(inferred: the name)* |
| 0x1c8 | `mEnchantType` | `u32` |  | The enchantment kind. *(inferred: the name)* |
| 0x1cc | `mDamageSpecialAdjType` | `u32` |  | A special damage adjustment. *(inferred: the name)* |
| 0x1d0 | `mDamageBounisFlag` | `u32` |  | Damage bonus flags. *(inferred: the name)* |
| 0x1d4 | `mShrinkBounisShakeRate` | `f32` |  | The shake-off bonus when shrunk. *(inferred: the name)* |
| 0x1d8 | `mShakeRateSequence` | `f32` |  | The shake-off rate in a sequence. *(inferred: the name)* |
| 0x1dc | `mScaleDispGui` | `f32` |  | The scale shown in the interface. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 318 files of the resource classes that hold `cCharParamEnemy`; no value of `cCharParamEnemy` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cEmActAtkJump::setSpeedParam` (`recompilation/src/DD_ONLINE/prog/cEmActAttack.cpp`)
- `cpAltitudeFallCtrl::setCharParamEnemy` (`recompilation/src/DD_ONLINE/prog/cpAltitudeFallCtrl.cpp`)
- `cpEmParamCtrl::update` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpFlightCtrl::setCharParamEnemyFly` (`recompilation/src/DD_ONLINE/prog/cpFlightCtrl.cpp`)
- `cpHpDamageCtrl::calcFinalAttack` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpJob02::checkReplaceInfo` (`recompilation/src/DD_ONLINE/prog/cpJob02.cpp`)
- `rCharParamEnemy::load` (`recompilation/src/DD_ONLINE/prog/rCharParamEnemy.cpp`)
- `uEnemy::callbackAttackBefore` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::callbackChanceDown` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::callbackGuard_apply` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::getCharaParamEnemyObj` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::getEnemyGuiDispRate` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::setEmParamFromResToContext` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::setupEnemyScale` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

## Related

- Base: [`cCharParam`](cCharParam.md)
- The resource class: [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.cpe.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.cpe.json).
