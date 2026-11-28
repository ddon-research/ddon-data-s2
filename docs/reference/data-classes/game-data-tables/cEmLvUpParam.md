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
| 0x8 | `mLv` | `u32` |  | The enemy level of the row: 1, 5, 10, 20, ... 100, the same 21 levels in every file; values between are interpolated *(inferred: the sparse keys)*. |
| 0xc | `mHp_Cor` | `f32[10]` |  | HP multipliers at that level, one per region kind *(inferred from the name)*. |
| 0x34 | `mShP_Cor` | `f32[10]` |  | Stagger (shrink) resistance multipliers *(inferred from the name)*. |
| 0x5c | `mBlP_Cor` | `f32[10]` |  | Knock-back (blow) resistance multipliers *(inferred from the name)*. |
| 0x84 | `mOcd_Cor` | `f32` |  | The condition resistance multiplier; 1, 1.1 or 1.5. |
| 0x88 | `mAttackWepPhys_Cor` | `f32` |  | The weapon physical attack multiplier; 1 at level 1 to 27.66 at 100. |
| 0x8c | `mAttackWepMagic_Cor` | `f32` |  | The weapon magic attack multiplier; the same curve. |
| 0x90 | `mDefenceWepPhys_Cor` | `f32` |  | The weapon physical defence multiplier; 1 in every row. |
| 0x94 | `mDefenceWepMagic_Cor` | `f32` |  | The weapon magic defence multiplier; 1 in every row. |
| 0x98 | `mAttackBasePhys_Cor` | `f32` |  | The base physical attack multiplier; 1 to 5. |
| 0x9c | `mAttackBaseMagic_Cor` | `f32` |  | The base magic attack multiplier; 1 to 5. |
| 0xa0 | `mDefenceBasePhys_Cor` | `f32` |  | The base physical defence multiplier; 1 to 36.22, varying with the file (`phy_a`, `_b`, `_c`) *(inferred: the file names)*. |
| 0xa4 | `mDefenceBaseMagic_Cor` | `f32` |  | The base magic defence multiplier; 1 to 36.22, varying with the file (`ma_a`, `_b`, `_c`). |
| 0xa8 | `mPower_Cor` | `f32` |  | The power (stagger and knock-back strength) multiplier; 1 to 6.3 *(inferred: `cBlowShrinkDmInfo::mPower`)*. |
| 0xac | `mGuardDefBase_Cor` | `f32` |  | The base guard defence multiplier; 1 in every row. |
| 0xb0 | `mGuardDefWep_Cor` | `f32` |  | The weapon guard defence multiplier; 1 in every row. |
| 0xb4 | `mDownP_Cor` | `f32` |  | The knock-down resistance multiplier; 1 in every row. |
| 0xb8 | `mShakeP_Cor` | `f32` |  | The shake-off resistance multiplier; 1 in every row. |

## Enums

### `cEmLvUpParam::RES_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 7 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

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
