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
| 0x8 | `mLv` | `u32` |  | The enemy level of the row: 1, 5, 10, 20, ... 100, the same 21 levels in every file; values between are interpolated (`cpEmLvUpCtrl::calcEmLvUpParam`). |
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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmLvUpParam` records: 6,513 records in 316 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLv` | 0x8 | 6,513 | 21 | `1` | `100` | `1` (316), `10` (316), `100` (316) |
| `mOcd_Cor` | 0x84 | 6,513 | 3 | `1` | `1.5` | `1` (4,776), `1.5` (1,544), `1.1` (193) |
| `mAttackWepPhys_Cor` | 0x88 | 6,513 | 21 | `1` | `27.66` | `1` (316), `1.4` (316), `1.92` (316) |
| `mAttackWepMagic_Cor` | 0x8c | 6,513 | 21 | `1` | `27.66` | `1` (316), `1.4` (316), `1.92` (316) |
| `mDefenceWepPhys_Cor` | 0x90 | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mDefenceWepMagic_Cor` | 0x94 | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mAttackBasePhys_Cor` | 0x98 | 6,513 | 21 | `1` | `5` | `1` (316), `1.22` (316), `1.45` (316) |
| `mAttackBaseMagic_Cor` | 0x9c | 6,513 | 21 | `1` | `5` | `1` (316), `1.22` (316), `1.45` (316) |
| `mDefenceBasePhys_Cor` | 0xa0 | 6,513 | 61 | `1` | `36.22` | `1` (316), `1.4` (175), `1.92` (175) |
| `mDefenceBaseMagic_Cor` | 0xa4 | 6,513 | 61 | `1` | `36.22` | `1` (316), `1.51` (166), `11.33` (166) |
| `mPower_Cor` | 0xa8 | 6,513 | 21 | `1` | `6.3` | `1` (316), `1.22` (316), `1.44` (316) |
| `mGuardDefBase_Cor` | 0xac | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mGuardDefWep_Cor` | 0xb0 | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mDownP_Cor` | 0xb4 | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mShakeP_Cor` | 0xb8 | 6,513 | 1 | `1` | `1` | `1` (6,513) |

## Where the code reads it

- `cpEmLvUpCtrl::calcEmLvUpParam` (`recompilation/src/DD_ONLINE/prog/cpEmLvUpCtrl.cpp`)
- `cpEmLvUpCtrl::cpEmLvUpCtrl` (`recompilation/src/DD_ONLINE/prog/cpEmLvUpCtrl.cpp`)
- `rEmLvUpParam::loadData` (`recompilation/src/DD_ONLINE/prog/rEmLvUpParam.cpp`)
- `rTbl2<cEmLvUpParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rEmLvUpParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmLvUpParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEmLvUpParam`](../../resource-classes/game-data-tables/rEmLvUpParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

A file of [`rEmLvUpParam`](../../resource-classes/game-data-tables/rEmLvUpParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/EmLvUp/s_phy_b_ma_c.lup.json`](/client/02030004-v2/EM/EM010100/obj/em/EmLvUp/s_phy_b_ma_c.lup.json).
