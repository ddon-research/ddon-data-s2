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
| 0x8 | `mIndex` | `u16` |  | The attack's number within its file, which a hit node names (`cHitNode::getAttackParamFromAttackNo`) *(inferred: the reader's name)*; 0 to 184, and 0 in 15,956 of the 19,892 records. |
| 0xa | `mPhysAttack2` | `u16` |  | A fixed physical attack power; non-zero in 11 records (100 to 190) *(inferred from the name)*. |
| 0xc | `mPhysAttackRate` | `f32` |  | The physical attack's multiplier on the attacker's strength; 0 to 129, most 0, 1, 0.8 or 1.5 *(inferred from the name and its partner `mMgcAttackRate`)*. |
| 0x10 | `mAttackType2` | `u8` |  | The attack's type, 0 to 3; it indexes the four-slot physical arrays of the struck region (`cChildRegionStatusParam::mAttackTolerance[4]`) *(inferred: the range matches the arrays)*. |
| 0x11 | `mElementType2` | `u8` |  | The attack's element, `nDDOGame::ELEMENT_TYPE`: 1 none (18,177 records), 2 fire, 3 ice, 4 thunder, 5 holy, 6 dark, 0 invalid. |
| 0x12 | `mMgcAttack2` | `u16` |  | A fixed magic attack power; non-zero in 22 records *(inferred from the name)*. |
| 0x14 | `mWeaponBadStatusRate` | `f32` |  | The multiplier on the weapon's status-condition power *(inferred from the name)*; 0 to 22.4. |
| 0x18 | `mMgcAttackRate` | `f32` |  | The magic attack's multiplier on the attacker's magick; 0 to 100 *(inferred from the name)*. |
| 0x1c | `mElement` | `f32` |  | The element's own power; 0 to 1000, non-zero in 1,347 records *(inferred from the name)*. |
| 0x20 | `mShrinkRate` | `f32` |  | The stagger (shrink) power's multiplier: `cBlowShrinkDmInfo::calcBaseShrinkAttack` returns `mShrinkRate × (power + shrink weapon value)`, plus the pawn bonus when positive. |
| 0x24 | `mShrinkType2` | `u8` |  | The stagger kind, 0 to 2 *(inferred: the name; 0 none, then `SHRINK_BLOW_TYPE_SHRINK_S` and `_L`?)*. |
| 0x25 | `mBlowType2` | `u8` |  | The knock-back kind, 0 to 4 *(inferred: the name, beside `SHRINK_BLOW_TYPE`'s blow, launch, slam and collapse)*. |
| 0x26 | `mClimbAttackFlag2` | `u8` |  | Bit 0: the attack earns the climbing bonus. `cpHpDamageCtrl::makeDamageAdj` tests it, and on a region with `mIsClimbBonus` adds the five `mClimbBonusRate*` values. |
| 0x27 | `mSPReactionType2` | `u8` |  | A special reaction the hit causes, 0 to 2 *(inferred from the name)*. |
| 0x28 | `mBlowRate` | `f32` |  | The knock-back power's multiplier: `calcBaseBlowAttack` returns `mBlowRate × (power + blow weapon value)`, plus the pawn bonus when positive. |
| 0x2c | `mDownRate` | `f32` |  | The knock-down power's multiplier *(inferred: the name, as `mShrinkRate` and `mBlowRate`)*. |
| 0x30 | `mShakesRate` | `f32` |  | The multiplier on the hit's shake power, but not on the enchantment's (`cpHpDamageCtrl::calcShakeDamageCore`). |
| 0x34 | `mClimbBonusRate` | `f32` |  | The HP damage adjustment added on a climbing hit (`HP_DAMAGE_ATTACK_ADJ_STATUS`, `makeDamageAdj`); 0, 0.3, 1 or 2. |
| 0x38 | `mClimbBonusRateShrink` | `f32` |  | Added to the status shrink attack adjustment on a climbing hit (`makeDamageAdj`). |
| 0x3c | `mClimbBonusRateBlow` | `f32` |  | Added to the status blow attack adjustment on a climbing hit (`makeDamageAdj`). |
| 0x40 | `mClimbBonusRateShake` | `f32` |  | Added to the status shake attack adjustment on a climbing hit (`makeDamageAdj`). |
| 0x44 | `mClimbBonusRateDown` | `f32` |  | Added to the status down attack adjustment on a climbing hit (`makeDamageAdj`). |
| 0x48 | `mHpUp` | `f32` |  | HP the hit restores, a fixed amount added to `mHpUpRate`'s share (`cpHpDamageCtrl::callbackHealedAfter_calc`); non-zero in 110 records (up to 525). |
| 0x4c | `mHpUpRate` | `f32` |  | HP the hit restores, as a share of the healer's base magick plus its weapon's blow (knock-back) power, `mBlowWep`, which the function reads where the weapon's magick would be expected (`cpHpDamageCtrl::callbackHealedAfter_calc`); 0 to 1. |
| 0x50 | `mStaminaUp` | `f32` |  | Stamina the hit restores, a fixed amount added to `mStaminaUpRate`'s share. |
| 0x54 | `mStaminaUpRate` | `f32` |  | Stamina the hit restores, as a share of the same sum as for `mHpUpRate` (`cpHpDamageCtrl::callbackHealedAfter_calc`); 0.05 in 20 records. |
| 0x58 | `mWindReactionLv2` | `u8` |  | The strength of the wind reaction, 0 to 3 *(inferred from the name)*. |
| 0x59 | `mRangeType2` | `u8` |  | Whether the attack is near or far, 0 to 2 *(inferred from the name)*. |
| 0x5a | `mGroundShrinkLv2` | `u8` |  | The stagger level on a standing target, 0 to 5 *(inferred from the name)*. |
| 0x5b | `mHitStopFlag2` | `u8` |  | Which hit stop applies, 0 to 3 *(inferred from the name)*. |
| 0x5c | `mWindReactionSpeedZ` | `f32` |  | The wind reaction's forward speed; 0 in every record *(inferred from the name)*. |
| 0x60 | `mWindReactionAccelerateZ` | `f32` |  | The wind reaction's forward acceleration; 0 in every record. |
| 0x64 | `mWindReactionSpeedY` | `f32` |  | The wind reaction's upward speed; 0 in every record. |
| 0x68 | `mWindReactionGravityY` | `f32` |  | The wind reaction's gravity; 0 in every record. |
| 0x6c | `mWork2` | `u16` |  | A free work value, 0 to 146 *(inferred from the name)*. |
| 0x6e | `mAttackID` | `u16` |  | An attack id, 0 to 71, that other code tests for a particular attack *(inferred from the name)*. |
| 0x70 | `mHitStopTime` | `f32` |  | How long the hit stop freezes both units, in frames *(inferred: the name; 0 to 23)*. |
| 0x74 | `mHitSlowRate` | `f32` |  | The speed during hit slow, a fraction (0 to 1) *(inferred from the name)*. |
| 0x78 | `mDamageAngle` | `f32` |  | The direction the hit pushes, in degrees (-180 to 180) *(inferred from the name and range)*. |
| 0x7c | `mDamageFlag` | `u32` |  | Damage bit flags, 0 to 8 *(inferred from the name)*. |
| 0x80 | `mGroundShrinkSpeedZ` | `f32` |  | A standing target's stagger: its forward speed *(inferred from the name)*. |
| 0x84 | `mGroundShrinkAccelerateZ` | `f32` |  | A standing target's stagger: its forward acceleration (≤ 0, a deceleration). |
| 0x88 | `mGroundShrinkSpeedY` | `f32` |  | A standing target's stagger: its upward speed. |
| 0x8c | `mGroundShrinkGravityY` | `f32` |  | A standing target's stagger: its gravity (≤ 0). |
| 0x90 | `mAirShrinkLv2` | `u8` |  | The stagger level on an airborne target, 0 to 5 *(inferred from the name)*. |
| 0x91 | `mGroundBlowLv2` | `u8` |  | The knock-back level on a standing target, 0 to 5 *(inferred from the name)*. |
| 0x92 | `mAirBlowLv2` | `u8` |  | The knock-back level on an airborne target, 0 to 5 *(inferred from the name)*. |
| 0x93 | `mCatchFlag2` | `u8` |  | Bit 0: the hit lands on a caught unit with the caught-damage rate; `makeDamageAdj` then adds `sObjCollision::getCaughtDamageRate(catch type)` ([rCaughtDamageRateTbl](../../resource-classes/game-data-tables/rCaughtDamageRateTbl.md)). |
| 0x94 | `mAirShrinkSpeedZ` | `f32` |  | An airborne target's stagger: its forward speed *(inferred from the name)*. |
| 0x98 | `mAirShrinkAccelerateZ` | `f32` |  | An airborne target's stagger: its forward acceleration. |
| 0x9c | `mAirShrinkSpeedY` | `f32` |  | An airborne target's stagger: its upward speed. |
| 0xa0 | `mAirShrinkGravityY` | `f32` |  | An airborne target's stagger: its gravity (≤ 0). |
| 0xa4 | `mGroundBlowSpeedZ` | `f32` |  | A standing target's knock-back: its forward speed *(inferred from the name)*. |
| 0xa8 | `mGroundBlowAccelerateZ` | `f32` |  | A standing target's knock-back: its forward acceleration. |
| 0xac | `mGroundBlowSpeedY` | `f32` |  | A standing target's knock-back: its upward speed. |
| 0xb0 | `mGroundBlowGravityY` | `f32` |  | A standing target's knock-back: its gravity (≤ 0). |
| 0xb4 | `mAirBlowSpeedZ` | `f32` |  | An airborne target's knock-back: its forward speed *(inferred from the name)*. |
| 0xb8 | `mAirBlowAccelerateZ` | `f32` |  | An airborne target's knock-back: its forward acceleration. |
| 0xbc | `mAirBlowSpeedY` | `f32` |  | An airborne target's knock-back: its upward speed. |
| 0xc0 | `mAirBlowGravityY` | `f32` |  | An airborne target's knock-back: its gravity (≤ 0). |
| 0xc4 | `mBadOcdUID_1` | `u32` |  | The first status condition the hit carries, `nOcdMsg` `OCD_BAD_*` (4097 poison to 4127 item seal; 0 none): over all files 4100 `OCD_BAD_FAINT` (633), 4098 `_SLOW`, 4123 `_EROSION_LV1`, 4099 `_SLEEP` *(the enum: the values fall in its range)*. |
| 0xc8 | `mBadOcdUID_2` | `u32` |  | The second condition, as `mBadOcdUID_1`: 4119 to 4123 (the stat-down conditions and erosion). |
| 0xcc | `mBadOcdUID_3` | `u32` |  | The third condition: 4120 `OCD_BAD_MGC_ATK` in 20 records. |
| 0xd0 | `mBadOcdUID_4` | `u32` |  | The fourth condition: 4121 `OCD_BAD_MGC_DEF` in 20 records. |
| 0xd4 | `mBadOcdUID_5` | `u32` |  | The fifth condition; 0 in every record. |
| 0xd8 | `mGoodStatusFlag` | `u32` |  | Beneficial conditions the hit grants, bit flags; 0 in every record *(inferred from the name)*. |
| 0xdc | `mOcdEndurance_2` | `u16` |  | The power the second condition adds toward its endurance *(inferred: [combat](../../../explanation/features/combat.md#how-a-hit-resolves) step 4)*. |
| 0xde | `mOcdEndurance_1` | `u16` |  | The power the first condition adds toward its endurance, 0 to 7000 *(inferred as `mOcdEndurance_2`)*. |
| 0xe0 | `mOcdEndurance_3` | `u16` |  | The power of the third condition (600 in 20 records). |
| 0xe2 | `mOcdEndurance_4` | `u16` |  | The power of the fourth condition (600 in 20 records). |
| 0xe4 | `mOcdEndurance_5` | `u16` |  | The power of the fifth condition; 0 in every record. |
| 0xe6 | `mGuardDefence2` | `u16` |  | The defence a guard against this attack gets; 0 in every record *(inferred from the name)*. |
| 0xe8 | `mGuardFlag2` | `u8` |  | How a guard can take the attack, 0 or 2 *(inferred from the name)*. |
| 0xe9 | `mGuardAttackerReaction2` | `u8` |  | The attacker's reaction when guarded, 0 or 2 *(inferred from the name)*. |
| 0xea | `mMultiHitResetTime2` | `u16` |  | How long before a multi-hit attack can hit the same target again, in frames *(inferred: the name, beside `mMultiHit`)*. |
| 0xec | `mGuardAngle` | `u32` |  | `nObjCollision::GUARD_ANGLE_TYPE`: 0 normal (guardable from the front), 1 all range, 2 cannot be guarded *(the enum: its three values match the range)*. |
| 0xf0 | `mGuardActionRate` | `f32` |  | The multiplier on the guard's action when it blocks; 0 to 2 *(inferred from the name)*. |
| 0xf4 | `mHitCollisionFlag2` | `u16` |  | Collision flags of the hit, 0, 2, 16 or 32 *(inferred from the name)*. |
| 0xf6 | `mEffectFlag2` | `u16` |  | Hit-effect flags, 0 to 7 *(inferred from the name)*. |
| 0xf8 | `mEffectType2` | `u8` |  | The hit effect's kind, 0 to 3 *(inferred from the name)*. |
| 0xf9 | `mEffectAngle2` | `u8` |  | The hit effect's direction, 0 to 9 *(inferred from the name)*. |
| 0xfa | `mSeType2` | `u8` |  | The hit sound's kind, 0 to 2 *(inferred from the name)*. |
| 0xfb | `mSeSize2` | `u8` |  | The hit sound's size, 0 to 4 *(inferred from the name)*. |
| 0xfc | `mWepCategory2` | `u8` |  | The weapon category of the attack, 0 to 2 *(inferred from the name)*. |
| 0xfd | `mCatchType` | `u8` |  | The catch the attack starts, `nCatch::CATCH_TYPE`: 0 none (19,822), 10 `BIND_ANCHOR`, 17 `JOB03_CS14`, 18 `02_00_BOSS`, 8 `ORC`, 7 `HARPY` *(the enum: the field's name and range)*. |
| 0xfe | `mSeFlag2` | `u16` |  | Hit-sound flags, 0 to 3 *(inferred from the name)*. |
| 0x100 | `mFlag3` | `u64` |  | 64 bit flags of the attack (values up to 2^28) *(inferred from the name)*. |
| 0x108 | `mCorePointDispTime2` | `u16` |  | How long the struck core point shows, in frames; 450 in 8,786 records *(inferred from the name)*. |
| 0x10a | `mDamageMin2` | `u16` |  | The attack's damage floor: the final damage is at least this ([combat](../../../explanation/features/combat.md#how-a-hit-resolves) step 2); 0 in every record. |
| 0x10c | `mAbilityAttackFlag` | `u32` |  | The ability category the attack counts as, one bit set (2 to 8192) *(inferred from the name and values)*. |
| 0x110 | `mBadStatusFlag2` | `u64` |  | 64 bit flags of conditions; 1024 in 10 records *(inferred from the name)*. |
| 0x118 | `mFreeBit` | `u8` |  | Spare bits, 0 to 12 *(inferred from the name)*. |
| 0x119 | `mIsPhysAttackOnly` | `bool` |  | The hit deals only physical damage (true in 3,440 records) *(inferred from the name)*. |
| 0x11a | `mMultiHit` | `bool` |  | The attack can hit a target more than once (true in 1,451 records) *(inferred from the name)*. |
| 0x11c | `mFlag2` | `u32` |  | *Not in the file:* `rAttackParam::loadData` does not read it, and the constructor sets 0. More flags *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAttackParam` records: 19,892 records in 1,305 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIndex` | 0x8 | 19,892 | 185 | `0` | `184` | `0` (15,956), `1` (110), `2` (98) |
| `mPhysAttack2` | 0xa | 19,892 | 11 | `0` | `190` | `0` (19,881), `100` (2), `110` (1) |
| `mPhysAttackRate` | 0xc | 19,892 | 685 | `0` | `129` | `0` (14,396), `1` (471), `0.8` (231) |
| `mAttackType2` | 0x10 | 19,892 | 4 | `0` | `3` | `3` (9,730), `0` (6,631), `1` (2,482) |
| `mElementType2` | 0x11 | 19,892 | 7 | `0` | `6` | `1` (18,177), `5` (439), `4` (422) |
| `mMgcAttack2` | 0x12 | 19,892 | 4 | `0` | `100` | `0` (19,870), `5` (20), `1` (1) |
| `mWeaponBadStatusRate` | 0x14 | 19,892 | 549 | `0` | `22.4` | `0` (9,641), `1` (5,442), `1.5` (155) |
| `mMgcAttackRate` | 0x18 | 19,892 | 415 | `0` | `100` | `0` (18,359), `1` (227), `0.5` (88) |
| `mElement` | 0x1c | 19,892 | 82 | `0` | `1000` | `0` (18,545), `40` (278), `150` (179) |
| `mShrinkRate` | 0x20 | 19,892 | 669 | `0` | `150` | `0` (10,250), `1` (4,056), `1.5` (302) |
| `mShrinkType2` | 0x24 | 19,892 | 3 | `0` | `2` | `0` (10,005), `1` (7,302), `2` (2,585) |
| `mBlowType2` | 0x25 | 19,892 | 5 | `0` | `4` | `0` (12,650), `1` (6,079), `2` (701) |
| `mClimbAttackFlag2` | 0x26 | 19,892 | 2 | `0` | `1` | `0` (19,561), `1` (331) |
| `mSPReactionType2` | 0x27 | 19,892 | 3 | `0` | `2` | `0` (19,580), `2` (205), `1` (107) |
| `mBlowRate` | 0x28 | 19,892 | 594 | `0` | `150` | `0` (12,556), `1` (3,622), `1.5` (228) |
| `mDownRate` | 0x2c | 19,892 | 671 | `0` | `26.25` | `0` (10,418), `1` (4,420), `0.5` (148) |
| `mShakesRate` | 0x30 | 19,892 | 575 | `0` | `26.25` | `0` (14,013), `1` (859), `0.5` (150) |
| `mClimbBonusRate` | 0x34 | 19,892 | 4 | `0` | `2` | `0` (11,286), `1` (8,026), `0.3` (375) |
| `mClimbBonusRateShrink` | 0x38 | 19,892 | 3 | `0` | `2` | `0` (19,312), `0.3` (375), `2` (205) |
| `mClimbBonusRateBlow` | 0x3c | 19,892 | 3 | `0` | `2` | `0` (19,312), `0.3` (375), `2` (205) |
| `mClimbBonusRateShake` | 0x40 | 19,892 | 3 | `0` | `2` | `0` (19,322), `0.3` (375), `2` (195) |
| `mClimbBonusRateDown` | 0x44 | 19,892 | 3 | `0` | `2` | `0` (19,312), `0.3` (375), `2` (205) |
| `mHpUp` | 0x48 | 19,892 | 54 | `0` | `525` | `0` (19,782), `45` (20), `500` (20) |
| `mHpUpRate` | 0x4c | 19,892 | 53 | `0` | `1` | `0` (19,802), `0.0666` (20), `1` (10) |
| `mStaminaUp` | 0x50 | 19,892 | 3 | `0` | `30` | `0` (19,862), `30` (20), `1.2` (10) |
| `mStaminaUpRate` | 0x54 | 19,892 | 2 | `0` | `0.05` | `0` (19,872), `0.05` (20) |
| `mWindReactionLv2` | 0x58 | 19,892 | 4 | `0` | `3` | `0` (12,244), `1` (7,288), `2` (328) |
| `mRangeType2` | 0x59 | 19,892 | 3 | `0` | `2` | `1` (8,712), `0` (8,399), `2` (2,781) |
| `mGroundShrinkLv2` | 0x5a | 19,892 | 5 | `0` | `5` | `0` (8,665), `1` (8,018), `2` (1,776) |
| `mHitStopFlag2` | 0x5b | 19,892 | 4 | `0` | `3` | `0` (19,067), `2` (615), `1` (155) |
| `mWindReactionSpeedZ` | 0x5c | 19,892 | 1 | `0` | `0` | `0` (19,892) |
| `mWindReactionAccelerateZ` | 0x60 | 19,892 | 1 | `0` | `0` | `0` (19,892) |
| `mWindReactionSpeedY` | 0x64 | 19,892 | 1 | `0` | `0` | `0` (19,892) |
| `mWindReactionGravityY` | 0x68 | 19,892 | 1 | `0` | `0` | `0` (19,892) |
| `mWork2` | 0x6c | 19,892 | 65 | `0` | `146` | `0` (18,807), `12` (295), `14` (140) |
| `mAttackID` | 0x6e | 19,892 | 20 | `0` | `71` | `0` (18,670), `22` (205), `63` (170) |
| `mHitStopTime` | 0x70 | 19,892 | 18 | `0` | `23` | `0` (16,103), `3` (1,390), `1` (835) |
| `mHitSlowRate` | 0x74 | 19,892 | 20 | `0` | `1` | `0` (19,733), `0.02` (20), `0.11` (15) |
| `mDamageAngle` | 0x78 | 19,892 | 14 | `-180` | `180` | `0` (19,673), `-30` (40), `30` (40) |
| `mDamageFlag` | 0x7c | 19,892 | 7 | `0` | `8` | `0` (17,658), `1` (935), `2` (870) |
| `mGroundShrinkSpeedZ` | 0x80 | 19,892 | 39 | `-40` | `87.75` | `0` (11,132), `5` (7,632), `43` (165) |
| `mGroundShrinkAccelerateZ` | 0x84 | 19,892 | 15 | `-5` | `0` | `0` (11,122), `-0.1` (7,853), `-1` (270) |
| `mGroundShrinkSpeedY` | 0x88 | 19,892 | 5 | `-3.25` | `120` | `0` (19,817), `120` (30), `20` (20) |
| `mGroundShrinkGravityY` | 0x8c | 19,892 | 3 | `-3.25` | `0` | `0` (11,154), `-2` (8,081), `-3.25` (657) |
| `mAirShrinkLv2` | 0x90 | 19,892 | 5 | `0` | `5` | `0` (8,670), `1` (8,079), `2` (1,646) |
| `mGroundBlowLv2` | 0x91 | 19,892 | 6 | `0` | `5` | `0` (10,200), `1` (6,915), `2` (1,154) |
| `mAirBlowLv2` | 0x92 | 19,892 | 6 | `0` | `5` | `0` (10,125), `1` (6,981), `2` (1,134) |
| `mCatchFlag2` | 0x93 | 19,892 | 2 | `0` | `1` | `1` (13,813), `0` (6,079) |
| `mAirShrinkSpeedZ` | 0x94 | 19,892 | 39 | `-40` | `60` | `0` (11,042), `5` (7,693), `12.5` (230) |
| `mAirShrinkAccelerateZ` | 0x98 | 19,892 | 11 | `-3.7` | `0.2` | `0` (18,900), `-0.1` (585), `-3.25` (177) |
| `mAirShrinkSpeedY` | 0x9c | 19,892 | 24 | `0` | `60` | `0` (10,782), `5` (7,888), `15` (342) |
| `mAirShrinkGravityY` | 0xa0 | 19,892 | 12 | `-35` | `0` | `0` (10,742), `-2` (7,903), `-3.25` (872) |
| `mGroundBlowSpeedZ` | 0xa4 | 19,892 | 51 | `-13` | `68.5` | `0` (10,660), `20` (8,143), `3` (145) |
| `mGroundBlowAccelerateZ` | 0xa8 | 19,892 | 8 | `-3.25` | `0` | `0` (10,630), `-1` (8,303), `-0.1` (854) |
| `mGroundBlowSpeedY` | 0xac | 19,892 | 48 | `0` | `105` | `0` (18,783), `30` (290), `35` (90) |
| `mGroundBlowGravityY` | 0xb0 | 19,892 | 18 | `-7` | `0` | `0` (10,655), `-2` (8,138), `-3.25` (457) |
| `mAirBlowSpeedZ` | 0xb4 | 19,892 | 52 | `-13` | `68.5` | `0` (10,695), `20` (8,138), `3` (145) |
| `mAirBlowAccelerateZ` | 0xb8 | 19,892 | 8 | `-3.25` | `0` | `0` (10,710), `-1` (8,283), `-0.1` (789) |
| `mAirBlowSpeedY` | 0xbc | 19,892 | 55 | `-80` | `102.5` | `0` (10,645), `20` (8,128), `30` (255) |
| `mAirBlowGravityY` | 0xc0 | 19,892 | 18 | `-7` | `0` | `0` (10,635), `-2` (8,128), `-3.25` (452) |

And 35 fields more.

## Where the code reads it

- `cBlowShrinkDmInfo::calcBaseBlowAttack` (`recompilation/src/DD_ONLINE/prog/cBlowShrinkDmInfo.cpp`)
- `cBlowShrinkDmInfo::calcBaseShrinkAttack` (`recompilation/src/DD_ONLINE/prog/cBlowShrinkDmInfo.cpp`)
- `cDamageMsg::makeInfoFromHitNode` (`recompilation/src/DD_ONLINE/prog/cDamageMsg.cpp`)
- `cHitInfo::getAttackParam` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cHitInfo::getDefendParam` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cHitInfo::setAttackParam` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cHitInfoAfterCommon::makeInfoFromDmMsg` (`recompilation/src/DD_ONLINE/prog/cHitInfoAfter.cpp`)
- `cHitNode::cHitNode` (`recompilation/src/DD_ONLINE/prog/cHitNode.cpp`)
- `cHitNode::getAttackParamFromAttackNo` (`recompilation/src/DD_ONLINE/prog/cHitNode.cpp`)
- `cHitNode::setAttackParam` (`recompilation/src/DD_ONLINE/prog/cHitNode.cpp`)
- `cHitNode::setAttackParamFromAttackNo` (`recompilation/src/DD_ONLINE/prog/cHitNode.cpp`)
- `cpActionManager::checkPriority` (`recompilation/src/DD_ONLINE/prog/cpActionManager.cpp`)
- `cpCatchCtrl::callbackCatchHit` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::catchHitGroupOther` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::catchHitGroupPlayer` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpEnemyReact::checkCountConditions` (`recompilation/src/DD_ONLINE/prog/cpEnemyReact.cpp`)
- `cpEnemyReact::checkPlayType` (`recompilation/src/DD_ONLINE/prog/cpEnemyReact.cpp`)
- `cpErosionEnemy::callbackDamageAfter_apply` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- `cpHpDamageCtrl::calcBlowShrink` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::calcFinalAttack` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::calcShakeDamageCore` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::callbackHealedAfter_calc` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::checkShrinkBlow` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::makeDamageAdj` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::makeDamageEffectInfo` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- and 63 more

## Related

- Base: `MtObject`
- The resource class: [`rAttackParam`](../../resource-classes/game-data-tables/rAttackParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

## Sample

A file of [`rAttackParam`](../../resource-classes/game-data-tables/rAttackParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010160/obj/em/em010160/collision/em010160_level0.atk.json`](/client/02030004-v2/EM/EM010160/obj/em/em010160/collision/em010160_level0.atk.json).
