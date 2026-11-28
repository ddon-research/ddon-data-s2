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
| 0x8 | `mID` | `u32` |  |  |
| 0xc | `mType` | `u32` |  |  |
| 0x10 | `mHpRate` | `u32` |  |  |
| 0x14 | `mExperience` | `u16` |  |  |
| 0x16 | `mAttackBasePhys` | `u16` |  |  |
| 0x18 | `mAttackWepPhys` | `u16` |  |  |
| 0x1a | `mDefenceBasePhys` | `u16` |  |  |
| 0x1c | `mDefenceWepPhys` | `u16` |  |  |
| 0x1e | `mAttackBaseMagic` | `u16` |  |  |
| 0x20 | `mAttackWepMagic` | `u16` |  |  |
| 0x22 | `mDefenceBaseMagic` | `u16` |  |  |
| 0x24 | `mDefenceWepMagic` | `u16` |  |  |
| 0x26 | `mPower` | `u16` |  |  |
| 0x28 | `mGuardDefenceBase` | `u16` |  |  |
| 0x2a | `mGuardDefenceWep` | `u16` |  |  |
| 0x2c | `mShrinkEnduranceMain` | `u16` |  |  |
| 0x2e | `mBlowEnduranceMain` | `u16` |  |  |
| 0x30 | `mDownEnduranceMain` | `u16` |  |  |
| 0x32 | `mShakeEnduranceMain` | `u16` |  |  |
| 0x34 | `mHpSub` | `u16` |  |  |
| 0x36 | `mShrinkEnduranceSub` | `u16` |  |  |
| 0x38 | `mBlowEnduranceSub` | `u16` |  |  |
| 0x3a | `mOcdEndurance` | `u16` |  |  |
| 0x3c | `mAilmentDamage` | `u16` |  |  |

## Enums

### `cNamedParam::NAMED_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `NAMED_TYPE_NONE` | 1 |  |
| `NAMED_TYPE_PREFIX` | 2 |  |
| `NAMED_TYPE_SUFFIX` | 3 |  |
| `NAMED_TYPE_REPLACE` | 4 |  |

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
