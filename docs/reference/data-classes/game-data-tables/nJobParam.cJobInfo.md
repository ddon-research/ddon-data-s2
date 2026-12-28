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
| 0x8 | `mLv_pri` | `u16` |  | The level; 0 in every base record. *(inferred: the field name)* |
| 0x10 | `mExp_pri` | `u64` |  | The experience. *(inferred: the field name)* |
| 0x18 | `mAtk_pri` | `u32` |  | Physical attack. *(inferred: the field name)* |
| 0x1c | `mDef_pri` | `u32` |  | Physical defence. *(inferred: the field name)* |
| 0x20 | `mMAtk_pri` | `u32` |  | Magic attack. *(inferred: the field name)* |
| 0x24 | `mMDef_pri` | `u32` |  | Magic defence. *(inferred: the field name)* |
| 0x28 | `mStrength_pri` | `u32` |  | Strength. *(inferred: the field name)* |
| 0x2c | `mDownPower_pri` | `u32` |  | The power to knock down: 30 for every job. *(inferred: the field name)* |
| 0x30 | `mShakePower_pri` | `u32` |  | The power to shake off: 30 for every job. *(inferred: the field name)* |
| 0x34 | `mStanPower_pri` | `u32` |  | The stun power: 1, 9 or 10. *(inferred: the field name; `Stan` is DWARF's spelling)* |
| 0x38 | `mConstitution_pri` | `u32` |  | Constitution. *(inferred: the field name)* |
| 0x3c | `mGuts_pri` | `u32` |  | Guts: 50 for every job. *(inferred: the field name)* |
| 0x40 | `mJobPoint_pri` | `u64` |  | Job points. *(inferred: the field name)* |
| 0x48 | `mFireResist_pri` | `s16` |  | Fire resistance. *(inferred: the field name)* |
| 0x4a | `mIceResist_pri` | `s16` |  | Ice resistance. *(inferred: the field name)* |
| 0x4c | `mThunderResist_pri` | `s16` |  | Thunder resistance. *(inferred: the field name)* |
| 0x4e | `mHolyResist_pri` | `s16` |  | Holy (light) resistance. *(inferred: the field name)* |
| 0x50 | `mDarkResist_pri` | `s16` |  | Dark resistance. *(inferred: the field name)* |
| 0x52 | `mSpreadResist_pri` | `u8` |  | Resistance to the spread condition (`OCD_BAD_SPREAD`). *(inferred: the field name and the enumerator)* |
| 0x53 | `mFreezeResist_pri` | `u8` |  | Resistance to freezing (`OCD_BAD_FREEZE`). *(inferred: the field name and the enumerator)* |
| 0x54 | `mShockResist_pri` | `u8` |  | Resistance to shock (`OCD_BAD_ELECTRIC`). *(inferred: the field name)* |
| 0x55 | `mAbsorbResist_pri` | `u8` |  | Resistance to holy absorption (`OCD_BAD_HOLY_ABSORP`). *(inferred: the field name)* |
| 0x56 | `mDarkElmResist_pri` | `u8` |  | Resistance to the dark element's condition. *(inferred: the field name)* |
| 0x57 | `mPoisonResist_pri` | `u8` |  | Resistance to poison (`OCD_BAD_POISON`). *(inferred: the field name and the enumerator)* |
| 0x58 | `mSlowResist_pri` | `u8` |  | Resistance to slow (`OCD_BAD_SLOW`). *(inferred: the field name and the enumerator)* |
| 0x59 | `mSleepResist_pri` | `u8` |  | Resistance to sleep (`OCD_BAD_SLEEP`). *(inferred: the field name and the enumerator)* |
| 0x5a | `mStunResist_pri` | `u8` |  | Resistance to stun (`OCD_BAD_FAINT`): 3, 5 or 10. *(inferred: the field name)* |
| 0x5b | `mWetResist_pri` | `u8` |  | Resistance to drenching (`OCD_BAD_WET`). *(inferred: the field name and the enumerator)* |
| 0x5c | `mOilResist_pri` | `u8` |  | Resistance to tar (`OCD_BAD_OIL`). *(inferred: the field name and the enumerator)* |
| 0x5d | `mSealResist_pri` | `u8` |  | Resistance to skill seal (`OCD_BAD_SEAL`). *(inferred: the field name and the enumerator)* |
| 0x5e | `mCurseResist_pri` | `u8` |  | Resistance to curse (`OCD_BAD_CURSE`). *(inferred: the field name and the enumerator)* |
| 0x5f | `mSoftResist_pri` | `u8` |  | Resistance to softening (`OCD_BAD_SOFT_BODY`). *(inferred: the field name and the enumerator)* |
| 0x60 | `mStoneResist_pri` | `u8` |  | Resistance to petrification (`OCD_BAD_STONE`). *(inferred: the field name and the enumerator)* |
| 0x61 | `mGoldResist_pri` | `u8` |  | Resistance to gilding (`OCD_BAD_GOLD`). *(inferred: the field name and the enumerator)* |
| 0x62 | `mFireReduceResist_pri` | `u8` |  | Resistance to fire-defence loss (`OCD_BAD_FIRE_DEF`). *(inferred: the field name and the enumerator)* |
| 0x63 | `mIceReduceResist_pri` | `u8` |  | Resistance to ice-defence loss (`OCD_BAD_ICE_DEF`). *(inferred: the field name and the enumerator)* |
| 0x64 | `mThunderReduceResist_pri` | `u8` |  | Resistance to thunder-defence loss. *(inferred: the field name and the enumerator)* |
| 0x65 | `mHolyReduceResist_pri` | `u8` |  | Resistance to holy-defence loss. *(inferred: the field name and the enumerator)* |
| 0x66 | `mDarkReduceResist_pri` | `u8` |  | Resistance to dark-defence loss. *(inferred: the field name and the enumerator)* |
| 0x67 | `mAtkDownResist_pri` | `u8` |  | Resistance to attack loss (`OCD_BAD_PHYS_ATK`). *(inferred: the field name and the enumerator)* |
| 0x68 | `mDefDownResist_pri` | `u8` |  | Resistance to defence loss (`OCD_BAD_PHYS_DEF`). *(inferred: the field name and the enumerator)* |
| 0x69 | `mMAtkDownResist_pri` | `u8` |  | Resistance to magic-attack loss (`OCD_BAD_MGC_ATK`). *(inferred: the field name and the enumerator)* |
| 0x6a | `mMDefDownResist_pri` | `u8` |  | Resistance to magic-defence loss (`OCD_BAD_MGC_DEF`). *(inferred: the field name and the enumerator)* |
| 0x6b | `mErosionResist_pri` | `u8` |  | Resistance to erosion (`OCD_BAD_EROSION_LV*`). *(inferred: the field name and the enumerator)* |
| 0x6c | `mItemSealResist_pri` | `u8` |  | Resistance to item seal (`OCD_BAD_ITEM_SEAL`). *(inferred: the field name and the enumerator)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `nJobParam::cJobInfo` records: 9 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLv_pri` | 0x8 | 9 | 1 | `0` | `0` | `0` (9) |
| `mExp_pri` | 0x10 | 9 | 1 | `0` | `0` | `0` (9) |
| `mAtk_pri` | 0x18 | 9 | 4 | `0` | `30` | `0` (3), `18` (2), `27` (2) |
| `mDef_pri` | 0x1c | 9 | 5 | `3` | `30` | `3` (4), `6` (2), `27` (1) |
| `mMAtk_pri` | 0x20 | 9 | 5 | `0` | `30` | `0` (5), `18` (1), `24` (1) |
| `mMDef_pri` | 0x24 | 9 | 6 | `3` | `30` | `27` (2), `30` (2), `6` (2) |
| `mStrength_pri` | 0x28 | 9 | 3 | `18` | `30` | `30` (5), `27` (3), `18` (1) |
| `mDownPower_pri` | 0x2c | 9 | 1 | `30` | `30` | `30` (9) |
| `mShakePower_pri` | 0x30 | 9 | 1 | `30` | `30` | `30` (9) |
| `mStanPower_pri` | 0x34 | 9 | 3 | `1` | `10` | `1` (5), `10` (3), `9` (1) |
| `mConstitution_pri` | 0x38 | 9 | 6 | `9` | `30` | `9` (4), `18` (1), `21` (1) |
| `mGuts_pri` | 0x3c | 9 | 1 | `50` | `50` | `50` (9) |
| `mJobPoint_pri` | 0x40 | 9 | 1 | `0` | `0` | `0` (9) |
| `mFireResist_pri` | 0x48 | 9 | 1 | `0` | `0` | `0` (9) |
| `mIceResist_pri` | 0x4a | 9 | 1 | `0` | `0` | `0` (9) |
| `mThunderResist_pri` | 0x4c | 9 | 1 | `0` | `0` | `0` (9) |
| `mHolyResist_pri` | 0x4e | 9 | 1 | `0` | `0` | `0` (9) |
| `mDarkResist_pri` | 0x50 | 9 | 1 | `0` | `0` | `0` (9) |
| `mSpreadResist_pri` | 0x52 | 9 | 1 | `0` | `0` | `0` (9) |
| `mFreezeResist_pri` | 0x53 | 9 | 1 | `0` | `0` | `0` (9) |
| `mShockResist_pri` | 0x54 | 9 | 1 | `0` | `0` | `0` (9) |
| `mAbsorbResist_pri` | 0x55 | 9 | 1 | `0` | `0` | `0` (9) |
| `mDarkElmResist_pri` | 0x56 | 9 | 1 | `0` | `0` | `0` (9) |
| `mPoisonResist_pri` | 0x57 | 9 | 1 | `0` | `0` | `0` (9) |
| `mSlowResist_pri` | 0x58 | 9 | 1 | `0` | `0` | `0` (9) |
| `mSleepResist_pri` | 0x59 | 9 | 1 | `0` | `0` | `0` (9) |
| `mStunResist_pri` | 0x5a | 9 | 3 | `3` | `10` | `10` (3), `3` (3), `5` (3) |
| `mWetResist_pri` | 0x5b | 9 | 1 | `0` | `0` | `0` (9) |
| `mOilResist_pri` | 0x5c | 9 | 1 | `0` | `0` | `0` (9) |
| `mSealResist_pri` | 0x5d | 9 | 1 | `0` | `0` | `0` (9) |
| `mCurseResist_pri` | 0x5e | 9 | 1 | `0` | `0` | `0` (9) |
| `mSoftResist_pri` | 0x5f | 9 | 1 | `0` | `0` | `0` (9) |
| `mStoneResist_pri` | 0x60 | 9 | 1 | `0` | `0` | `0` (9) |
| `mGoldResist_pri` | 0x61 | 9 | 1 | `0` | `0` | `0` (9) |
| `mFireReduceResist_pri` | 0x62 | 9 | 1 | `0` | `0` | `0` (9) |
| `mIceReduceResist_pri` | 0x63 | 9 | 1 | `0` | `0` | `0` (9) |
| `mThunderReduceResist_pri` | 0x64 | 9 | 1 | `0` | `0` | `0` (9) |
| `mHolyReduceResist_pri` | 0x65 | 9 | 1 | `0` | `0` | `0` (9) |
| `mDarkReduceResist_pri` | 0x66 | 9 | 1 | `0` | `0` | `0` (9) |
| `mAtkDownResist_pri` | 0x67 | 9 | 1 | `0` | `0` | `0` (9) |
| `mDefDownResist_pri` | 0x68 | 9 | 1 | `0` | `0` | `0` (9) |
| `mMAtkDownResist_pri` | 0x69 | 9 | 1 | `0` | `0` | `0` (9) |
| `mMDefDownResist_pri` | 0x6a | 9 | 1 | `0` | `0` | `0` (9) |
| `mErosionResist_pri` | 0x6b | 9 | 1 | `0` | `0` | `0` (9) |
| `mItemSealResist_pri` | 0x6c | 9 | 1 | `0` | `0` | `0` (9) |

## Where the code reads it

- `cContextPlayerInfo::applyAbility` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcBadStatus` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcGoodStatus` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::reset` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cEnemyThinkName::cEnemyThink::checkEmLevel` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cNetGameServer::copyJobData` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cNetGameServer::updatePawnLvup` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_ABILITY_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_NORMAL_SKILL_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_ABILITY_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_SKILL_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_SKILL_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `rJobBaseParam::loadData` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `sNpcManager::calcJobParam` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJobBaseParam`, which the export leaves out
- `uControlNpc::setJobParam` (`recompilation/src/DD_ONLINE/prog/uControlNpc.cpp`)
- `uGUIArisenCard::initStatus` (`recompilation/src/DD_ONLINE/prog/uGUIArisenCard.cpp`)
- `uGUIBase::setExpGauge` (`recompilation/src/DD_ONLINE/prog/uGUIBase.cpp`)
- `uGUICharacter::setupAbilityInfo` (`recompilation/src/DD_ONLINE/prog/uGUICharacter.cpp`)
- and 8 more

## Related

- Base: `MtObject`
- The resource classes: [`rHumanEnemyParam`](../../resource-classes/game-data-tables/rHumanEnemyParam.md), [`rJobBaseParam`](../../resource-classes/game-data-tables/rJobBaseParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

## Sample

A file of [`rHumanEnemyParam`](../../resource-classes/game-data-tables/rHumanEnemyParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam.json`](/client/02030004-v2/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam.json).
