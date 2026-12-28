# `cNamedParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cNamedParam : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rNamedParam.h` |
| Reached from | [`rNamedParam`](../../resource-classes/game-data-tables/rNamedParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mID` | `u32` |  | The name's id, 47 to 1713; the extractor resolves it to the name text in `named_param.gmd` ("Training", "Bounty", "Final Training", "Treasure Guard", "Mutated", "Dangerous"). *(names: the GMD through ddon-extractor)* |
| 0xc | `mType` | `u32` |  | How the name joins the enemy's own name, `NAMED_TYPE`: prefix (760), replace (349), suffix (61), none (4). *(enumerators)* |
| 0x10 | `mHpRate` | `u32` |  | The main body's HP, in per cent of the enemy's own (`cpEmParamCtrl::calcHpMax`): 20 to 1000, 100 the most common; the load turns 0 into 1. |
| 0x14 | `mExperience` | `u16` |  | The experience as a percentage: 0 to 1000. *(inferred: the field name)* |
| 0x16 | `mAttackBasePhys` | `u16` |  | The base physical attack, in percent: 0 to 380. *(inferred: the field name)* |
| 0x18 | `mAttackWepPhys` | `u16` |  | The weapon physical attack, in percent. *(inferred: the field name)* |
| 0x1a | `mDefenceBasePhys` | `u16` |  | The base physical defence, in percent. *(inferred: the field name)* |
| 0x1c | `mDefenceWepPhys` | `u16` |  | The weapon physical defence, in percent. *(inferred: the field name)* |
| 0x1e | `mAttackBaseMagic` | `u16` |  | The base magic attack, in percent. *(inferred: the field name)* |
| 0x20 | `mAttackWepMagic` | `u16` |  | The weapon magic attack, in percent. *(inferred: the field name)* |
| 0x22 | `mDefenceBaseMagic` | `u16` |  | The base magic defence, in percent. *(inferred: the field name)* |
| 0x24 | `mDefenceWepMagic` | `u16` |  | The weapon magic defence, in percent. *(inferred: the field name)* |
| 0x26 | `mPower` | `u16` |  | Power, in percent: 100 in every record. *(inferred: the field name)* |
| 0x28 | `mGuardDefenceBase` | `u16` |  | The base guard defence, in percent. *(inferred: the field name)* |
| 0x2a | `mGuardDefenceWep` | `u16` |  | The weapon guard defence, in percent: 100 in every record. *(inferred: the field name)* |
| 0x2c | `mShrinkEnduranceMain` | `u16` |  | The main body's endurance against flinching, in percent. *(inferred: the field name)* |
| 0x2e | `mBlowEnduranceMain` | `u16` |  | The main body's endurance against knock-back. *(inferred: the field name)* |
| 0x30 | `mDownEnduranceMain` | `u16` |  | The main body's down gauge, in per cent of the enemy's own (`cpEmParamCtrl::calcDownMax`). |
| 0x32 | `mShakeEnduranceMain` | `u16` |  | The main body's shake gauge, in per cent of the enemy's own (`cpEmParamCtrl::calcShakeMax`). |
| 0x34 | `mHpSub` | `u16` |  | The HP of the other regions, in per cent of their own (`cpEmParamCtrl::calcHpMax`). |
| 0x36 | `mShrinkEnduranceSub` | `u16` |  | The sub parts' endurance against flinching. *(inferred: the field name)* |
| 0x38 | `mBlowEnduranceSub` | `u16` |  | The sub parts' endurance against knock-back. *(inferred: the field name)* |
| 0x3a | `mOcdEndurance` | `u16` |  | How much buildup a condition (`Ocd`) takes, in per cent of the enemy's own (`cpEmParamCtrl::calcOcdEnduranceMax`). |
| 0x3c | `mAilmentDamage` | `u16` |  | The damage of ailments, in percent. *(inferred: the field name)* |

## Enums

### `cNamedParam::NAMED_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `NAMED_TYPE_NONE` | 1 | No name added. *(the enumerator)* |
| `NAMED_TYPE_PREFIX` | 2 | The name goes before the enemy's ("Bounty ..."). *(the enumerator; names through ddon-extractor)* |
| `NAMED_TYPE_SUFFIX` | 3 | The name goes after it ("... (Extra)"). *(the enumerator)* |
| `NAMED_TYPE_REPLACE` | 4 | The name replaces the enemy's. *(the enumerator)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cNamedParam` records: 1,174 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 1,174 | 1,174 | `47` | `1713` | `1000` (1), `1001` (1), `1002` (1) |
| `mType` | 0xc | 1,174 | 4 | `1` | `4` | `2` (760), `4` (349), `3` (61) |
| `mHpRate` | 0x10 | 1,174 | 49 | `20` | `1000` | `100` (669), `110` (76), `80` (63) |
| `mExperience` | 0x14 | 1,174 | 16 | `0` | `1000` | `100` (679), `0` (267), `200` (155) |
| `mAttackBasePhys` | 0x16 | 1,174 | 37 | `0` | `380` | `100` (775), `110` (112), `120` (85) |
| `mAttackWepPhys` | 0x18 | 1,174 | 16 | `0` | `150` | `100` (1,129), `120` (20), `110` (4) |
| `mDefenceBasePhys` | 0x1a | 1,174 | 30 | `25` | `1000` | `100` (994), `60` (37), `80` (28) |
| `mDefenceWepPhys` | 0x1c | 1,174 | 13 | `50` | `1000` | `100` (1,146), `300` (8), `120` (4) |
| `mAttackBaseMagic` | 0x1e | 1,174 | 32 | `15` | `500` | `100` (887), `120` (75), `110` (49) |
| `mAttackWepMagic` | 0x20 | 1,174 | 14 | `45` | `150` | `100` (1,140), `120` (15), `104` (3) |
| `mDefenceBaseMagic` | 0x22 | 1,174 | 28 | `25` | `1000` | `100` (975), `60` (37), `80` (31) |
| `mDefenceWepMagic` | 0x24 | 1,174 | 14 | `50` | `1000` | `100` (1,142), `300` (11), `80` (6) |
| `mPower` | 0x26 | 1,174 | 1 | `100` | `100` | `100` (1,174) |
| `mGuardDefenceBase` | 0x28 | 1,174 | 2 | `100` | `120` | `100` (1,173), `120` (1) |
| `mGuardDefenceWep` | 0x2a | 1,174 | 1 | `100` | `100` | `100` (1,174) |
| `mShrinkEnduranceMain` | 0x2c | 1,174 | 32 | `10` | `1000` | `100` (942), `200` (53), `150` (24) |
| `mBlowEnduranceMain` | 0x2e | 1,174 | 30 | `10` | `1000` | `100` (958), `200` (53), `150` (24) |
| `mDownEnduranceMain` | 0x30 | 1,174 | 30 | `5` | `1000` | `100` (956), `125` (26), `200` (25) |
| `mShakeEnduranceMain` | 0x32 | 1,174 | 32 | `10` | `1000` | `100` (934), `120` (37), `75` (36) |
| `mHpSub` | 0x34 | 1,174 | 37 | `0` | `1000` | `100` (913), `200` (43), `50` (29) |
| `mShrinkEnduranceSub` | 0x36 | 1,174 | 30 | `10` | `1000` | `100` (1,019), `200` (46), `150` (17) |
| `mBlowEnduranceSub` | 0x38 | 1,174 | 30 | `10` | `1000` | `100` (1,028), `200` (44), `150` (16) |
| `mOcdEndurance` | 0x3a | 1,174 | 29 | `10` | `700` | `100` (958), `150` (67), `200` (23) |
| `mAilmentDamage` | 0x3c | 1,174 | 22 | `10` | `350` | `100` (1,007), `150` (57), `30` (39) |

## Where the code reads it

- `cCycle04QuestManager::cCycle04QuestManager` (`recompilation/src/DD_ONLINE/prog/cCycle04QuestManager.cpp`)
- `cCycle04QuestManager::getRaidBossEnemyParam` (`recompilation/src/DD_ONLINE/prog/cCycle04QuestManager.cpp`)
- `cpEmParamCtrl::calcDownMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcHpMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcOcdEnduranceMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcShakeMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `rNamedParam::loadData` (`recompilation/src/DD_ONLINE/prog/rNamedParam.cpp`)
- `sQuestManagerExt::getRaidBossEnemyParam` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- `sSetManager::getNamedData` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::getNamedMessage` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::loadCmnResource` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNamedParam`, which the export leaves out
- `uCharacter::getNamedParam` (`recompilation/src/DD_ONLINE/prog/uCharacter.cpp`)
- `uCharacter::makeOcdAttackInfoCom` (`recompilation/src/DD_ONLINE/prog/uCharacter.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rNamedParam`](../../resource-classes/game-data-tables/rNamedParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rNamedParam`](../../resource-classes/game-data-tables/rNamedParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/named_param.ndp.json`](/client/02030004-v2/game_common/param/named_param.ndp.json).
