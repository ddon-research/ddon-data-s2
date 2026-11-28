# `cDDMaterialCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl : MtObject` |
| Size | 4784 bytes (0x12b0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::cShaderData::mpMaterialCtrl`, `cpEquip::cEquipInfo::mpDDMrlCtrl` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBaseShaderData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataDamage>` | 32 |  |
| 0x28 | `mShaderData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataStatusAilments>` | 32 |  |
| 0x48 | `mOutlineData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataOutline>` | 32 |  |
| 0x68 | `mEmissionData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataEmission>` | 32 |  |
| 0x88 | `mClipData` | `MtTypedArray<cDDMaterialCtrl::cShaderData>` | 32 |  |
| 0xa8 | `mTexBlendData` | `MtTypedArray<cDDMaterialCtrl::cShaderData>` | 32 |  |
| 0xc8 | `mMaterialData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataMaterial>` | 32 |  |
| 0xe8 | `mAnimAdvData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataAnimation>` | 32 |  |
| 0x108 | `mAnimRetData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataAnimationToDefault>` | 32 |  |
| 0x128 | `mOldData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataMaterialOldData>` | 32 |  |
| 0x148 | `mBaseShaderMode_DefaultDrawOff` | `cDDMaterialCtrl::cShaderDataDamage` | 56 |  |
| 0x180 | `mBaseShaderMode_DefaultDrawOn` | `cDDMaterialCtrl::cShaderDataDamageDrawOn` | 56 |  |
| 0x1b8 | `mBaseShaderMode_BurnEM` | `cDDMaterialCtrl::cShaderDataDead` | 64 |  |
| 0x1f8 | `mBaseShaderMode_BloodStain` | `cDDMaterialCtrl::cShaderDataBloodStain` | 64 |  |
| 0x238 | `mBaseShaderMode_HakuryuStone` | `cDDMaterialCtrl::cShaderDataHakuryuStone` | 64 |  |
| 0x278 | `mBaseShaderMode_FireDamage` | `cDDMaterialCtrl::cShaderDataFireDamage` | 56 |  |
| 0x2b0 | `mShaderMode_ModeDefault` | `cDDMaterialCtrl::cShaderDataStatusAilments` | 80 |  |
| 0x300 | `mShaderMode_ModeFire` | `cDDMaterialCtrl::cShaderDataFire` | 88 |  |
| 0x358 | `mShaderMode_ModeFreeze` | `cDDMaterialCtrl::cShaderDataFreeze` | 80 |  |
| 0x3a8 | `mShaderMode_ModeGeneral` | `cDDMaterialCtrl::cShaderDataGeneral` | 88 |  |
| 0x400 | `mShaderMode_ModeWetOil` | `cDDMaterialCtrl::cShaderDataWetOil` | 96 |  |
| 0x460 | `mShaderMode_ModeStone` | `cDDMaterialCtrl::cShaderDataStone` | 88 |  |
| 0x4b8 | `mShaderMode_ModeGold` | `cDDMaterialCtrl::cShaderDataGold` | 96 |  |
| 0x518 | `mShaderMode_ModeErosion` | `cDDMaterialCtrl::cShaderDataErosion` | 128 |  |
| 0x5a0 | `mOutlineMode_None` | `cDDMaterialCtrl::cShaderDataOutline` | 96 |  |
| 0x600 | `mOutlineMode_Default` | `cDDMaterialCtrl::cShaderDataOutlineOn` | 96 |  |
| 0x660 | `mOutlineMode_Event` | `cDDMaterialCtrl::cShaderDataOutlineOn` | 96 |  |
| 0x6c0 | `mEmissionMode_None` | `cDDMaterialCtrl::cShaderDataEmission` | 128 |  |
| 0x740 | `mEmissionMode_Eye` | `cDDMaterialCtrl::cShaderDataEmissionEye` | 128 |  |
| 0x7c0 | `mMaterialMode_Default` | `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor` | 104 |  |
| 0x830 | `mMaterialMode_Color` | `cDDMaterialCtrl::cShaderDataMaterialColor` | 96 |  |
| 0x890 | `mMaterialMode_Dead` | `cDDMaterialCtrl::cShaderDataMaterialDead` | 64 |  |
| 0x8d0 | `mMaterialMode_EnchantFire` | `cDDMaterialCtrl::cShaderDataMaterialEnchantFire` | 128 |  |
| 0x950 | `mMaterialMode_EnchantIce` | `cDDMaterialCtrl::cShaderDataMaterialEnchantIce` | 128 |  |
| 0x9d0 | `mMaterialMode_EnchantThunder` | `cDDMaterialCtrl::cShaderDataMaterialEnchantThunder` | 128 |  |
| 0xa50 | `mMaterialMode_EnchantHoly` | `cDDMaterialCtrl::cShaderDataMaterialEnchantHoly` | 128 |  |
| 0xad0 | `mMaterialMode_EnchantDark` | `cDDMaterialCtrl::cShaderDataMaterialEnchantDark` | 144 |  |
| 0xb60 | `mMaterialMode_WaterColor` | `cDDMaterialCtrl::cShaderDataWaterColor` | 64 |  |
| 0xba0 | `mMaterialMode_ConstantColor` | `cDDMaterialCtrl::cShaderDataConstantMaterialColor` | 96 |  |
| 0xc00 | `mMaterialMode_NoUse_Animation` | `cDDMaterialCtrl::cShaderDataMaterial` | 40 |  |
| 0xc28 | `mMaterialMode_NoUse_AnimDefault` | `cDDMaterialCtrl::cShaderDataMaterial` | 40 |  |
| 0xc50 | `mMaterialMode_SDL` | `cDDMaterialCtrl::cShaderDataSdl` | 72 |  |
| 0xca0 | `mMaterialMode_EnchantCraftFire` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire` | 112 |  |
| 0xd10 | `mMaterialMode_EnchantCraftIce` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce` | 112 |  |
| 0xd80 | `mMaterialMode_EnchantCraftThunder` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder` | 112 |  |
| 0xdf0 | `mMaterialMode_EnchantCraftHoly` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly` | 112 |  |
| 0xe60 | `mMaterialMode_EnchantCraftDark` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark` | 160 |  |
| 0xf00 | `mMaterialMode_AlchemyShell` | `cDDMaterialCtrl::cShaderDataMaterialAlchemyShell` | 160 |  |
| 0xfa0 | `mMaterialMode_ElementEmFire` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire` | 96 |  |
| 0x1000 | `mMaterialMode_ElementEmIce` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce` | 96 |  |
| 0x1060 | `mMaterialMode_ElementEmThunder` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder` | 96 |  |
| 0x10c0 | `mMaterialMode_ElementEmHoly` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly` | 96 |  |
| 0x1120 | `mMaterialMode_ElementEmDark` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark` | 96 |  |
| 0x1180 | `mMaterialMode_OmBlink` | `cDDMaterialCtrl::cShaderDataMaterialOmBlink` | 48 |  |
| 0x11b0 | `mAnimAdvDataElement` | `cDDMaterialCtrl::cShaderDataAnimation` | 72 |  |
| 0x11f8 | `mAnimRetDataElement` | `cDDMaterialCtrl::cShaderDataAnimationToDefault` | 72 |  |
| 0x1240 | `mOldDataElement` | `cDDMaterialCtrl::cShaderDataMaterialOldData` | 48 |  |
| 0x1270 | `mControlEnable` | `u32` |  |  |
| 0x1274 | `mBaseShaderMode` | `u32` |  |  |
| 0x1278 | `mShaderMode` | `u32` |  |  |
| 0x127c | `mClipMode` | `u32` |  |  |
| 0x1280 | `mEmissionMode` | `u32` |  |  |
| 0x1284 | `mTexBlendMode` | `u32` |  |  |
| 0x1288 | `mOutlineMode` | `u32` |  |  |
| 0x128c | `mMaterialMode` | `u32` |  |  |
| 0x1290 | `mDefMaterialMode` | `u32` |  |  |
| 0x1294 | `mOwnerModelKind` | `u32` |  |  |
| 0x1298 | `mpOwner` | `uBaseModel*` |  |  |
| 0x12a0 | `mpBakeModel` | `cBakeModel*` |  |  |

## Enums

### `cDDMaterialCtrl::CONTROL_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CONTROL_TYPE_BURN` | 1 |  |
| `CONTROL_TYPE_FREEZE` | 2 |  |
| `CONTROL_TYPE_CLIP` | 4 |  |
| `CONTROL_TYPE_EMISSION` | 8 |  |
| `CONTROL_TYPE_TEXBLEND` | 16 |  |
| `CONTROL_TYPE_OUTLINE` | 32 |  |
| `CONTROL_TYPE_MATERIAL` | 64 |  |
| `CONTROL_TYPE_ALL` | -1 |  |

## Where the code reads it

- `cDDMaterialCtrl::cShaderData::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDead::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataErosion::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFire::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFreeze::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataGeneral::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataGold::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterial::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialDead::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialElementEnemy::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialOldData::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialOmBlink::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataSdl::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataStatusAilments::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataStone::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWaterColor::init` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWetOil::init` (`shared/cDDMaterialCtrl.cpp`)
- `cpDDMrlMgr::releaseDDMrlCtrlEquip` (`shared/cpDDMrlMgr.cpp`)
- `cpDDMrlMgr::setDDMrlCtrl` (`shared/cpDDMrlMgr.cpp`)
- `cpDDMrlMgr::setDDMrlCtrlEquip` (`shared/cpDDMrlMgr.cpp`)
- `uSkyWaterModel::moveAfter` (`shared/uSkyWaterModel.cpp`)
- `uSkyWaterModel::setup` (`shared/uSkyWaterModel.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
