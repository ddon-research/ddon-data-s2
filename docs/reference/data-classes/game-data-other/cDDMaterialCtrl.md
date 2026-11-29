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
| 0x8 | `mBaseShaderData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataDamage>` | 32 | The base shader modes, one entry per mode (`mBaseShaderMode_*`). *(inferred: the name)* |
| 0x28 | `mShaderData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataStatusAilments>` | 32 | The status-ailment shader modes (`mShaderMode_*`). *(inferred: the name)* |
| 0x48 | `mOutlineData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataOutline>` | 32 | The outline modes (`mOutlineMode_*`). *(inferred: the name)* |
| 0x68 | `mEmissionData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataEmission>` | 32 | The emission modes (`mEmissionMode_*`). *(inferred: the name)* |
| 0x88 | `mClipData` | `MtTypedArray<cDDMaterialCtrl::cShaderData>` | 32 | The clip modes. *(inferred: the name)* |
| 0xa8 | `mTexBlendData` | `MtTypedArray<cDDMaterialCtrl::cShaderData>` | 32 | The texture-blend modes. *(inferred: the name)* |
| 0xc8 | `mMaterialData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataMaterial>` | 32 | The material-colour modes (`mMaterialMode_*`). *(inferred: the name)* |
| 0xe8 | `mAnimAdvData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataAnimation>` | 32 | The material animations that run forward. *(inferred: the name)* |
| 0x108 | `mAnimRetData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataAnimationToDefault>` | 32 | The material animations that return to the default. *(inferred: the name)* |
| 0x128 | `mOldData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataMaterialOldData>` | 32 | The saved material values to restore. *(inferred: the name)* |
| 0x148 | `mBaseShaderMode_DefaultDrawOff` | `cDDMaterialCtrl::cShaderDataDamage` | 56 | Base mode: the default, drawing off. *(inferred: the name)* |
| 0x180 | `mBaseShaderMode_DefaultDrawOn` | `cDDMaterialCtrl::cShaderDataDamageDrawOn` | 56 | Base mode: the default, drawing on. *(inferred: the name)* |
| 0x1b8 | `mBaseShaderMode_BurnEM` | `cDDMaterialCtrl::cShaderDataDead` | 64 | Base mode: an enemy burning away on death. *(inferred: the name)* |
| 0x1f8 | `mBaseShaderMode_BloodStain` | `cDDMaterialCtrl::cShaderDataBloodStain` | 64 | Base mode: blood stains. *(inferred: the name)* |
| 0x238 | `mBaseShaderMode_HakuryuStone` | `cDDMaterialCtrl::cShaderDataHakuryuStone` | 64 | Base mode: the Hakuryu stone look. *(inferred: the name)* |
| 0x278 | `mBaseShaderMode_FireDamage` | `cDDMaterialCtrl::cShaderDataFireDamage` | 56 | Base mode: fire damage. *(inferred: the name)* |
| 0x2b0 | `mShaderMode_ModeDefault` | `cDDMaterialCtrl::cShaderDataStatusAilments` | 80 | Status mode: none. *(inferred: the name)* |
| 0x300 | `mShaderMode_ModeFire` | `cDDMaterialCtrl::cShaderDataFire` | 88 | Status mode: burning. *(inferred: the name)* |
| 0x358 | `mShaderMode_ModeFreeze` | `cDDMaterialCtrl::cShaderDataFreeze` | 80 | Status mode: frozen. *(inferred: the name)* |
| 0x3a8 | `mShaderMode_ModeGeneral` | `cDDMaterialCtrl::cShaderDataGeneral` | 88 | Status mode: a general scrolling look. *(inferred: the name)* |
| 0x400 | `mShaderMode_ModeWetOil` | `cDDMaterialCtrl::cShaderDataWetOil` | 96 | Status mode: wet or tarred. *(inferred: the name)* |
| 0x460 | `mShaderMode_ModeStone` | `cDDMaterialCtrl::cShaderDataStone` | 88 | Status mode: petrified. *(inferred: the name)* |
| 0x4b8 | `mShaderMode_ModeGold` | `cDDMaterialCtrl::cShaderDataGold` | 96 | Status mode: turned to gold. *(inferred: the name)* |
| 0x518 | `mShaderMode_ModeErosion` | `cDDMaterialCtrl::cShaderDataErosion` | 128 | Status mode: corrupted (erosion). *(inferred: the name)* |
| 0x5a0 | `mOutlineMode_None` | `cDDMaterialCtrl::cShaderDataOutline` | 96 | Outline mode: none. *(inferred: the name)* |
| 0x600 | `mOutlineMode_Default` | `cDDMaterialCtrl::cShaderDataOutlineOn` | 96 | Outline mode: the default outline. *(inferred: the name)* |
| 0x660 | `mOutlineMode_Event` | `cDDMaterialCtrl::cShaderDataOutlineOn` | 96 | Outline mode: the outline in events. *(inferred: the name)* |
| 0x6c0 | `mEmissionMode_None` | `cDDMaterialCtrl::cShaderDataEmission` | 128 | Emission mode: none. *(inferred: the name)* |
| 0x740 | `mEmissionMode_Eye` | `cDDMaterialCtrl::cShaderDataEmissionEye` | 128 | Emission mode: glowing eyes. *(inferred: the name)* |
| 0x7c0 | `mMaterialMode_Default` | `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor` | 104 | Material mode: back to the default colours. *(inferred: the name)* |
| 0x830 | `mMaterialMode_Color` | `cDDMaterialCtrl::cShaderDataMaterialColor` | 96 | Material mode: a set colour. *(inferred: the name)* |
| 0x890 | `mMaterialMode_Dead` | `cDDMaterialCtrl::cShaderDataMaterialDead` | 64 | Material mode: dead. *(inferred: the name)* |
| 0x8d0 | `mMaterialMode_EnchantFire` | `cDDMaterialCtrl::cShaderDataMaterialEnchantFire` | 128 | Material mode: a fire enchantment on the weapon. *(inferred: the name)* |
| 0x950 | `mMaterialMode_EnchantIce` | `cDDMaterialCtrl::cShaderDataMaterialEnchantIce` | 128 | Material mode: an ice enchantment. *(inferred: the name)* |
| 0x9d0 | `mMaterialMode_EnchantThunder` | `cDDMaterialCtrl::cShaderDataMaterialEnchantThunder` | 128 | Material mode: a lightning enchantment. *(inferred: the name)* |
| 0xa50 | `mMaterialMode_EnchantHoly` | `cDDMaterialCtrl::cShaderDataMaterialEnchantHoly` | 128 | Material mode: a holy enchantment. *(inferred: the name)* |
| 0xad0 | `mMaterialMode_EnchantDark` | `cDDMaterialCtrl::cShaderDataMaterialEnchantDark` | 144 | Material mode: a dark enchantment. *(inferred: the name)* |
| 0xb60 | `mMaterialMode_WaterColor` | `cDDMaterialCtrl::cShaderDataWaterColor` | 64 | Material mode: water colours. *(inferred: the name)* |
| 0xba0 | `mMaterialMode_ConstantColor` | `cDDMaterialCtrl::cShaderDataConstantMaterialColor` | 96 | Material mode: a constant colour. *(inferred: the name)* |
| 0xc00 | `mMaterialMode_NoUse_Animation` | `cDDMaterialCtrl::cShaderDataMaterial` | 40 | Material mode: an animation, unused. *(inferred: the name)* |
| 0xc28 | `mMaterialMode_NoUse_AnimDefault` | `cDDMaterialCtrl::cShaderDataMaterial` | 40 | Material mode: an animation back to default, unused. *(inferred: the name)* |
| 0xc50 | `mMaterialMode_SDL` | `cDDMaterialCtrl::cShaderDataSdl` | 72 | Material mode: SDL material data (UV transforms and colours per material). *(inferred: the name)* |
| 0xca0 | `mMaterialMode_EnchantCraftFire` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire` | 112 | Material mode: a crafted fire enchantment. *(inferred: the name)* |
| 0xd10 | `mMaterialMode_EnchantCraftIce` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce` | 112 | Material mode: a crafted ice enchantment. *(inferred: the name)* |
| 0xd80 | `mMaterialMode_EnchantCraftThunder` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder` | 112 | Material mode: a crafted lightning enchantment. *(inferred: the name)* |
| 0xdf0 | `mMaterialMode_EnchantCraftHoly` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly` | 112 | Material mode: a crafted holy enchantment. *(inferred: the name)* |
| 0xe60 | `mMaterialMode_EnchantCraftDark` | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark` | 160 | Material mode: a crafted dark enchantment. *(inferred: the name)* |
| 0xf00 | `mMaterialMode_AlchemyShell` | `cDDMaterialCtrl::cShaderDataMaterialAlchemyShell` | 160 | Material mode: the alchemy shell look. *(inferred: the name)* |
| 0xfa0 | `mMaterialMode_ElementEmFire` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire` | 96 | Material mode: a fire-element enemy. *(inferred: the name)* |
| 0x1000 | `mMaterialMode_ElementEmIce` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce` | 96 | Material mode: an ice-element enemy. *(inferred: the name)* |
| 0x1060 | `mMaterialMode_ElementEmThunder` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder` | 96 | Material mode: a lightning-element enemy. *(inferred: the name)* |
| 0x10c0 | `mMaterialMode_ElementEmHoly` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly` | 96 | Material mode: a holy-element enemy. *(inferred: the name)* |
| 0x1120 | `mMaterialMode_ElementEmDark` | `cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark` | 96 | Material mode: a dark-element enemy. *(inferred: the name)* |
| 0x1180 | `mMaterialMode_OmBlink` | `cDDMaterialCtrl::cShaderDataMaterialOmBlink` | 48 | Material mode: an object blinking. *(inferred: the name)* |
| 0x11b0 | `mAnimAdvDataElement` | `cDDMaterialCtrl::cShaderDataAnimation` | 72 | The one forward material animation. *(inferred: the name)* |
| 0x11f8 | `mAnimRetDataElement` | `cDDMaterialCtrl::cShaderDataAnimationToDefault` | 72 | The one return-to-default animation. *(inferred: the name)* |
| 0x1240 | `mOldDataElement` | `cDDMaterialCtrl::cShaderDataMaterialOldData` | 48 | The one saved-values entry. *(inferred: the name)* |
| 0x1270 | `mControlEnable` | `u32` |  | Bits of the controls that run (`CONTROL_TYPE`). *(inferred: the name)* |
| 0x1274 | `mBaseShaderMode` | `u32` |  | The current base mode, an index into `mBaseShaderData`. *(inferred: the name)* |
| 0x1278 | `mShaderMode` | `u32` |  | The current status mode. *(inferred: the name)* |
| 0x127c | `mClipMode` | `u32` |  | The current clip mode. *(inferred: the name)* |
| 0x1280 | `mEmissionMode` | `u32` |  | The current emission mode. *(inferred: the name)* |
| 0x1284 | `mTexBlendMode` | `u32` |  | The current texture-blend mode. *(inferred: the name)* |
| 0x1288 | `mOutlineMode` | `u32` |  | The current outline mode. *(inferred: the name)* |
| 0x128c | `mMaterialMode` | `u32` |  | The current material mode. *(inferred: the name)* |
| 0x1290 | `mDefMaterialMode` | `u32` |  | The material mode to return to. *(inferred: the name)* |
| 0x1294 | `mOwnerModelKind` | `u32` |  | The kind of model that owns the controller. *(inferred: the name)* |
| 0x1298 | `mpOwner` | `uBaseModel*` |  | The model the controller drives. *(inferred: the name)* |
| 0x12a0 | `mpBakeModel` | `cBakeModel*` |  | The baked model, when the owner is baked. *(inferred: the name)* |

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

## Values

No `cDDMaterialCtrl` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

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

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).
