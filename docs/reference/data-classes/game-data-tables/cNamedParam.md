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
| 0x10 | `mHpRate` | `u32` |  | The HP as a percentage of the enemy's own: 20 to 1000, 100 the most common; the load turns 0 into 1. *(inferred: the field name; the 0 rule read in the code)* |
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
| 0x30 | `mDownEnduranceMain` | `u16` |  | The main body's endurance against knock-down. *(inferred: the field name)* |
| 0x32 | `mShakeEnduranceMain` | `u16` |  | The main body's endurance against being shaken off. *(inferred: the field name)* |
| 0x34 | `mHpSub` | `u16` |  | The HP of the sub parts (the regions), in percent. *(inferred: the field name)* |
| 0x36 | `mShrinkEnduranceSub` | `u16` |  | The sub parts' endurance against flinching. *(inferred: the field name)* |
| 0x38 | `mBlowEnduranceSub` | `u16` |  | The sub parts' endurance against knock-back. *(inferred: the field name)* |
| 0x3a | `mOcdEndurance` | `u16` |  | The endurance against conditions (`Ocd`), in percent. *(inferred: the field name)* |
| 0x3c | `mAilmentDamage` | `u16` |  | The damage of ailments, in percent. *(inferred: the field name)* |

## Enums

### `cNamedParam::NAMED_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `NAMED_TYPE_NONE` | 1 | No name added. *(the enumerator)* |
| `NAMED_TYPE_PREFIX` | 2 | The name goes before the enemy's ("Bounty ..."). *(the enumerator; names through ddon-extractor)* |
| `NAMED_TYPE_SUFFIX` | 3 | The name goes after it ("... (Extra)"). *(the enumerator)* |
| `NAMED_TYPE_REPLACE` | 4 | The name replaces the enemy's. *(the enumerator)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCycle04QuestManager::cCycle04QuestManager` (`shared/cCycle04QuestManager.cpp`)
- `cCycle04QuestManager::getRaidBossEnemyParam` (`shared/cCycle04QuestManager.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rNamedParam/rNamedParam.cpp`)
- `getDataNum` (`rNamedParam/rNamedParam.cpp`)
- `load` (`rNamedParam/rNamedParam.cpp`)
- `loadCore` (`rNamedParam/rNamedParam.cpp`)
- `rNamedParam::loadData` (`rNamedParam/rNamedParam.cpp`)
- `sQuestManagerExt::getRaidBossEnemyParam` (`shared/sQuestManagerExt.cpp`)
- `sSetManager::getNamedData` (`shared/sSetManager.cpp`)
- `sSetManager::getNamedMessage` (`shared/sSetManager.cpp`)
- `save` (`derived/rNamedParam.save.cpp`)
- `uCharacter::getNamedParam` (`shared/uCharacter.cpp`)
- `~rTbl2` (`rNamedParam/rNamedParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNamedParam`](../../resource-classes/game-data-tables/rNamedParam.md)

<!-- data-model:generated end -->
