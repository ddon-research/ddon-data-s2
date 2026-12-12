# `cAdjLimitParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAdjLimitParam : MtObject` |
| Size | 816 bytes (0x330), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rAdjLimitParam`](../../resource-classes/game-data-tables/rAdjLimitParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGuardAtkAdjMax` | `f32[5]` |  | The upper bound of each guard attack adjustment, one per slot of `nObjCollision::GUARD_ATTACK_ADJ_TYPE` (ability, item, quest, status, sum: `_TYPE_NUM_MAX` = 5) *(the slots: the enum's size matches the array)*. |
| 0x1c | `mGuardAtkAdjMin` | `f32[5]` |  | The lower bound of each guard attack adjustment, per `GUARD_ATTACK_ADJ_TYPE` slot. |
| 0x30 | `mGuardDefAdjMax` | `f32[5]` |  | The upper bound of each guard defence adjustment, per `nObjCollision::GUARD_DEFENCE_ADJ_TYPE` slot. |
| 0x44 | `mGuardDefAdjMin` | `f32[5]` |  | The lower bound of each guard defence adjustment, per `GUARD_DEFENCE_ADJ_TYPE` slot. |
| 0x58 | `mStaminaDamageAdjMax` | `f32[5]` |  | The upper bound of each stamina damage adjustment, per `nObjCollision::STAMINA_DAMAGE_ADJ_TYPE` slot. |
| 0x6c | `mStaminaDamageAdjMin` | `f32[5]` |  | The lower bound of each stamina damage adjustment, per `STAMINA_DAMAGE_ADJ_TYPE` slot. |
| 0x80 | `mHpDamageAtkAdjMax` | `f32[7]` |  | The upper bound of each HP damage attack adjustment, per `nObjCollision::HP_DAMAGE_ATTACK_ADJ_TYPE` slot (ability, item, quest, status, physical, magic, sum: `_TYPE_NUM_MAX` = 7). |
| 0x9c | `mHpDamageAtkAdjMin` | `f32[7]` |  | The lower bound of each HP damage attack adjustment, per `HP_DAMAGE_ATTACK_ADJ_TYPE` slot. |
| 0xb8 | `mHpDamageDefAdjMax` | `f32[7]` |  | The upper bound of each HP damage defence adjustment, per `nObjCollision::HP_DAMAGE_DEFENCE_ADJ_TYPE` slot (7). |
| 0xd4 | `mHpDamageDefAdjMin` | `f32[7]` |  | The lower bound of each HP damage defence adjustment, per `HP_DAMAGE_DEFENCE_ADJ_TYPE` slot. |
| 0xf0 | `mShrinkAtkAdjMax` | `f32[5]` |  | The upper bound of each stagger (shrink) attack adjustment, per `nObjCollision::SHRINK_ATTACK_ADJ_TYPE` slot. |
| 0x104 | `mShrinkAtkAdjMin` | `f32[5]` |  | The lower bound of each shrink attack adjustment, per `SHRINK_ATTACK_ADJ_TYPE` slot. |
| 0x118 | `mShrinkDefAdjMax` | `f32[5]` |  | The upper bound of each shrink defence adjustment, per `nObjCollision::SHRINK_DEFENCE_ADJ_TYPE` slot. |
| 0x12c | `mShrinkDefAdjMin` | `f32[5]` |  | The lower bound of each shrink defence adjustment, per `SHRINK_DEFENCE_ADJ_TYPE` slot. |
| 0x140 | `mBlowAtkAdjMax` | `f32[5]` |  | The upper bound of each knock-back (blow) attack adjustment, per `nObjCollision::BLOW_ATTACK_ADJ_TYPE` slot. |
| 0x154 | `mBlowAtkAdjMin` | `f32[5]` |  | The lower bound of each blow attack adjustment, per `BLOW_ATTACK_ADJ_TYPE` slot. |
| 0x168 | `mBlowDefAdjMax` | `f32[5]` |  | The upper bound of each blow defence adjustment, per `nObjCollision::BLOW_DEFENCE_ADJ_TYPE` slot. |
| 0x17c | `mBlowDefAdjMin` | `f32[5]` |  | The lower bound of each blow defence adjustment, per `BLOW_DEFENCE_ADJ_TYPE` slot. |
| 0x190 | `mShakeAtkAdjMax` | `f32[5]` |  | The upper bound of each shake attack adjustment (shaking a clinging player off), per `nObjCollision::SHAKE_ATTACK_ADJ_TYPE` slot. |
| 0x1a4 | `mShakeAtkAdjMin` | `f32[5]` |  | The lower bound of each shake attack adjustment, per `SHAKE_ATTACK_ADJ_TYPE` slot. |
| 0x1b8 | `mShakeDefAdjMax` | `f32[5]` |  | The upper bound of each shake defence adjustment, per `nObjCollision::SHAKE_DEFENCE_ADJ_TYPE` slot. |
| 0x1cc | `mShakeDefAdjMin` | `f32[5]` |  | The lower bound of each shake defence adjustment, per `SHAKE_DEFENCE_ADJ_TYPE` slot. |
| 0x1e0 | `mDownAtkAdjMax` | `f32[5]` |  | The upper bound of each knock-down attack adjustment, per `nObjCollision::DOWN_ATTACK_ADJ_TYPE` slot. |
| 0x1f4 | `mDownAtkAdjMin` | `f32[5]` |  | The lower bound of each down attack adjustment, per `DOWN_ATTACK_ADJ_TYPE` slot. |
| 0x208 | `mDownDefAdjMax` | `f32[5]` |  | The upper bound of each down defence adjustment, per `nObjCollision::DOWN_DEFENCE_ADJ_TYPE` slot. |
| 0x21c | `mDownDefAdjMin` | `f32[5]` |  | The lower bound of each down defence adjustment, per `DOWN_DEFENCE_ADJ_TYPE` slot. |
| 0x230 | `mOcdAtkAdjMax` | `f32[5]` |  | The upper bound of each status-condition (ocd) attack adjustment, per `nObjCollision::OCD_ATTACK_ADJ_TYPE` slot. |
| 0x244 | `mOcdAtkAdjMin` | `f32[5]` |  | The lower bound of each ocd attack adjustment, per `OCD_ATTACK_ADJ_TYPE` slot. |
| 0x258 | `mOcdDefAdjMax` | `f32[5]` |  | The upper bound of each ocd defence adjustment, per `nObjCollision::OCD_DEFENCE_ADJ_TYPE` slot. |
| 0x26c | `mOcdDefAdjMin` | `f32[5]` |  | The lower bound of each ocd defence adjustment, per `OCD_DEFENCE_ADJ_TYPE` slot. |
| 0x280 | `mHpHealAtkAdjMax` | `f32[5]` |  | The upper bound of each HP healing adjustment of the healer, per `nObjCollision::HP_HEAL_ATTACK_ADJ_TYPE` slot. |
| 0x294 | `mHpHealAtkAdjMin` | `f32[5]` |  | The lower bound of each HP healing adjustment of the healer, per `HP_HEAL_ATTACK_ADJ_TYPE` slot. |
| 0x2a8 | `mHpHealDefAdjMax` | `f32[5]` |  | The upper bound of each HP healing adjustment of the healed, per `nObjCollision::HP_HEAL_DEFENCE_ADJ_TYPE` slot. |
| 0x2bc | `mHpHealDefAdjMin` | `f32[5]` |  | The lower bound of each HP healing adjustment of the healed, per `HP_HEAL_DEFENCE_ADJ_TYPE` slot. |
| 0x2d0 | `mStaminaHealAtkAdjMax` | `f32[5]` |  | The upper bound of each stamina healing adjustment of the healer, per `nObjCollision::STAMINA_HEAL_ATTACK_ADJ_TYPE` slot. |
| 0x2e4 | `mStaminaHealAtkAdjMin` | `f32[5]` |  | The lower bound of each stamina healing adjustment of the healer, per `STAMINA_HEAL_ATTACK_ADJ_TYPE` slot. |
| 0x2f8 | `mStaminaHealDefAdjMax` | `f32[5]` |  | The upper bound of each stamina healing adjustment of the healed, per `nObjCollision::STAMINA_HEAL_DEFENCE_ADJ_TYPE` slot. |
| 0x30c | `mStaminaHealDefAdjMin` | `f32[5]` |  | The lower bound of each stamina healing adjustment of the healed, per `STAMINA_HEAL_DEFENCE_ADJ_TYPE` slot. |
| 0x320 | `mHolyAbsorpMax` | `u16` |  | The upper bound of the holy-absorption condition's value (`OCD_BAD_HOLY_ABSORP`); 3000 in the one file *(inferred from the name)*. |
| 0x322 | `mHolyAbsorpMin` | `u16` |  | The lower bound of the holy-absorption value; 0 in the one file *(inferred from the name)*. |
| 0x324 | `mDamageMax` | `f32` |  | The largest damage one hit can deal; 9999 in the one file *(inferred: the name, and combat's `getHpDamageMax` cap)*. |
| 0x328 | `mDamageMin` | `f32` |  | The smallest damage of a hit; 0 in the one file *(inferred from the name)*. |

## Enums

### `cAdjLimitParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 5 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAdjLimitParam` records: 1 record in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mHolyAbsorpMax` | 0x320 | 1 | 1 | `3000` | `3000` | `3000` (1) |
| `mHolyAbsorpMin` | 0x322 | 1 | 1 | `0` | `0` | `0` (1) |
| `mDamageMax` | 0x324 | 1 | 1 | `9999` | `9999` | `9999` (1) |
| `mDamageMin` | 0x328 | 1 | 1 | `0` | `0` | `0` (1) |

## Where the code reads it

- `rAdjLimitParam::loadData` (`recompilation/src/DD_ONLINE/prog/rCalcDamage.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAdjLimitParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rAdjLimitParam`](../../resource-classes/game-data-tables/rAdjLimitParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

## Sample

A file of [`rAdjLimitParam`](../../resource-classes/game-data-tables/rAdjLimitParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/dmAdjLimitParam.alp.json`](/client/02030004-v2/game_common/etc/dmAdjLimitParam.alp.json).
