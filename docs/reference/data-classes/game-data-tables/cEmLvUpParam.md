# `cEmLvUpParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmLvUpParam : MtObject` |
| Size | 192 bytes (0xc0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmLvUpParam.h` |
| Reached from | [`rEmLvUpParam`](../../resource-classes/game-data-tables/rEmLvUpParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLv` | `u32` |  |  |
| 0xc | `mHp_Cor` | `f32[10]` |  |  |
| 0x34 | `mShP_Cor` | `f32[10]` |  |  |
| 0x5c | `mBlP_Cor` | `f32[10]` |  |  |
| 0x84 | `mOcd_Cor` | `f32` |  |  |
| 0x88 | `mAttackWepPhys_Cor` | `f32` |  |  |
| 0x8c | `mAttackWepMagic_Cor` | `f32` |  |  |
| 0x90 | `mDefenceWepPhys_Cor` | `f32` |  |  |
| 0x94 | `mDefenceWepMagic_Cor` | `f32` |  |  |
| 0x98 | `mAttackBasePhys_Cor` | `f32` |  |  |
| 0x9c | `mAttackBaseMagic_Cor` | `f32` |  |  |
| 0xa0 | `mDefenceBasePhys_Cor` | `f32` |  |  |
| 0xa4 | `mDefenceBaseMagic_Cor` | `f32` |  |  |
| 0xa8 | `mPower_Cor` | `f32` |  |  |
| 0xac | `mGuardDefBase_Cor` | `f32` |  |  |
| 0xb0 | `mGuardDefWep_Cor` | `f32` |  |  |
| 0xb4 | `mDownP_Cor` | `f32` |  |  |
| 0xb8 | `mShakeP_Cor` | `f32` |  |  |

## Enums

### `cEmLvUpParam::RES_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 7 |  |

## Where the code reads it

- `allocData` (`rEmLvUpParam/rEmLvUpParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cpEmLvUpCtrl::cpEmLvUpCtrl` (`shared/cpEmLvUpCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmLvUpParam/rEmLvUpParam.cpp`)
- `getDataNum` (`rEmLvUpParam/rEmLvUpParam.cpp`)
- `load` (`rEmLvUpParam/rEmLvUpParam.cpp`)
- `loadCore` (`rEmLvUpParam/rEmLvUpParam.cpp`)
- `rEmLvUpParam::loadData` (`rEmLvUpParam/rEmLvUpParam.cpp`)
- `save` (`derived/rEmLvUpParam.save.cpp`)
- `~rTbl2` (`rEmLvUpParam/rEmLvUpParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmLvUpParam`](../../resource-classes/game-data-tables/rEmLvUpParam.md)

<!-- data-model:generated end -->
