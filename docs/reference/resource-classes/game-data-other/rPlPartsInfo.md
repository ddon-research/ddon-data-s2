---
status: reconstructed
---

# rPlPartsInfo

A list of the player model's part numbers, kept as one block; the same 242-byte file sits in the character editor's and the game's common folders *([inferred](../../glossary.md#inferred) from the layout and the file name `pl_parts`)*. Its layout matches [rEquipPartsInfo](rEquipPartsInfo.md).

## At a glance

| | |
| --- | --- |
| Extension | `.psi` |
| Version | 1 (`DATA_VERSION`): `HEADER::version`, `u32` at 0x4 after the magic `PSI\0` (0x495350); 1 in 2 of 2 files |
| [DTI](../../glossary.md#dti) id | `0x0ee4abcd` |
| [Base chain](../../glossary.md#base-chain) | `rPlPartsInfo : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPlPartsInfo.h`](/recompilation/src/DD_ONLINE/prog/rPlPartsInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 2 of 2 files |
| Save | own 0; derived 2 of 2 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rPlPartsInfo::load` (0x6cc280) allocates one block of the stream's length (16-byte aligned) as `mpHeader` (0x70) and reads the whole file into it. The block starts with a `HEADER`: `magic` (0x0), `version` (0x4), `parts_num` (0x8) and `parts` (0x10), an offset in the file that the load turns into an `s16*` by adding the block's address. Anything but the right magic and version 1 returns false. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/param/etc/pl_parts.psi` (242 bytes): one record. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `Header` | {PartsNum: 21, PartsOffset: 16} |
| `Parts` | [21 entries] |

## Data model

Which meshes of the player's body show. The file is a header and, for each of 21 body parts, a list of the model part numbers that make it up, each list ended by -1. What it serves is the character's equipment component, `cpEquip`, and that is why the closure below is large: the component holds the weapon and armour slots, the archives they load, the models and the material controller (`cDDMaterialCtrl` and its shader modes) that draw them. `rPlPartsInfo::setParts` turns a body part on or off on the model by setting the bits of its part numbers in `uModel::mPartsDisp`, taking each bit from `cpEquip::mEquipPartsDisp` when equipment decides it. The shared classes are described here once and linked from [rEquipPartsInfo](rEquipPartsInfo.md); the whole path from item to drawn model is [Equipment parts](../../../explanation/resources/equipment-parts.md).

<!-- data-model:generated begin -->
The classes `rPlPartsInfo` holds its data in: 69 types with 496 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPlPartsInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEditParam`](../../data-classes/game-data-other/cEditParam.md) |  | `MtObject` | 89 |
| [`cpCharacterEdit`](../../data-classes/game-data-other/cpCharacterEdit.md) |  | `cpComponent` | 49 |
| [`cpEquip`](../../data-classes/game-data-other/cpEquip.md) | The equipment component of a character: `setParts` takes it and copies its part-display bits into the model. | `cpComponent` | 21 |
| `rPlPartsInfo::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rPlPartsInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rPlPartsInfo::HEADER*` |  | The whole file as one block: the `HEADER`, then the part lists. *(read: `load`)* |

### Nested types

#### `rPlPartsInfo::HEADER`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | `PSI\0` (0x495350). *(read: `load`)* |
| 0x4 | `version` | `u32` |  | 1. *(read: `load`)* |
| 0x8 | `parts_num` | `u32` |  | The number of body parts the file lists, 21 in both files; `setParts` ignores a part number past it. |
| 0x10 | `parts` | `s16*` |  | The part table, at 0x10 in the file: `parts_num` `s16` entries, each the start (in `s16`s from the table) of that part's list of model part ids, a run ended by -1. Part 0 of `pl_parts.psi` lists ids 65 to 69. *(read: `setParts`)* |

#### `rPlPartsInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cArcLoaderBase` | 11 | 48 | [`cArcLoaderBase`](../../data-classes/game-data-other/cArcLoaderBase.md) |
| `cBakeModel` | 20 | 2992 | [`cBakeModel`](../../data-classes/shared/cBakeModel.md) |
| `cDDMaterialCtrl` | 69 | 4784 | [`cDDMaterialCtrl`](../../data-classes/game-data-other/cDDMaterialCtrl.md) |
| `cDDMaterialCtrl::cShaderData` | 4 | 40 | [`cDDMaterialCtrl::cShaderData`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderData.md) |
| `cDDMaterialCtrl::cShaderDataAnimation` | 1 | 72 | [`cDDMaterialCtrl::cShaderDataAnimation`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataAnimation.md) |
| `cDDMaterialCtrl::cShaderDataAnimation::cAnimData` | 4 | 280 | [`cDDMaterialCtrl::cShaderDataAnimation::cAnimData`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataAnimation.cAnimData.md) |
| `cDDMaterialCtrl::cShaderDataAnimationToDefault` | 0 | 72 | [`cDDMaterialCtrl::cShaderDataAnimationToDefault`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataAnimationToDefault.md) |
| `cDDMaterialCtrl::cShaderDataBloodStain` | 1 | 64 | [`cDDMaterialCtrl::cShaderDataBloodStain`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataBloodStain.md) |
| `cDDMaterialCtrl::cShaderDataConstantMaterialColor` | 0 | 96 | [`cDDMaterialCtrl::cShaderDataConstantMaterialColor`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataConstantMaterialColor.md) |
| `cDDMaterialCtrl::cShaderDataDamage` | 5 | 56 | [`cDDMaterialCtrl::cShaderDataDamage`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataDamage.md) |
| `cDDMaterialCtrl::cShaderDataDamageDrawOn` | 0 | 56 | [`cDDMaterialCtrl::cShaderDataDamageDrawOn`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataDamageDrawOn.md) |
| `cDDMaterialCtrl::cShaderDataDead` | 2 | 64 | [`cDDMaterialCtrl::cShaderDataDead`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataDead.md) |
| `cDDMaterialCtrl::cShaderDataEmission` | 7 | 128 | [`cDDMaterialCtrl::cShaderDataEmission`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataEmission.md) |
| `cDDMaterialCtrl::cShaderDataEmissionEye` | 0 | 128 | [`cDDMaterialCtrl::cShaderDataEmissionEye`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataEmissionEye.md) |
| `cDDMaterialCtrl::cShaderDataErosion` | 6 | 128 | [`cDDMaterialCtrl::cShaderDataErosion`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataErosion.md) |
| `cDDMaterialCtrl::cShaderDataFire` | 2 | 88 | [`cDDMaterialCtrl::cShaderDataFire`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataFire.md) |
| `cDDMaterialCtrl::cShaderDataFireDamage` | 0 | 56 | [`cDDMaterialCtrl::cShaderDataFireDamage`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataFireDamage.md) |
| `cDDMaterialCtrl::cShaderDataFreeze` | 0 | 80 | [`cDDMaterialCtrl::cShaderDataFreeze`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataFreeze.md) |
| `cDDMaterialCtrl::cShaderDataGeneral` | 1 | 88 | [`cDDMaterialCtrl::cShaderDataGeneral`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataGeneral.md) |
| `cDDMaterialCtrl::cShaderDataGold` | 2 | 96 | [`cDDMaterialCtrl::cShaderDataGold`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataGold.md) |
| `cDDMaterialCtrl::cShaderDataHakuryuStone` | 0 | 64 | [`cDDMaterialCtrl::cShaderDataHakuryuStone`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataHakuryuStone.md) |
| `cDDMaterialCtrl::cShaderDataMaterial` | 1 | 40 | [`cDDMaterialCtrl::cShaderDataMaterial`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterial.md) |
| `cDDMaterialCtrl::cShaderDataMaterialAlchemyShell` | 12 | 160 | [`cDDMaterialCtrl::cShaderDataMaterialAlchemyShell`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialAlchemyShell.md) |
| `cDDMaterialCtrl::cShaderDataMaterialColor` | 5 | 96 | [`cDDMaterialCtrl::cShaderDataMaterialColor`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialColor.md) |
| `cDDMaterialCtrl::cShaderDataMaterialDead` | 1 | 64 | [`cDDMaterialCtrl::cShaderDataMaterialDead`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialDead.md) |
| `cDDMaterialCtrl::cShaderDataMaterialElementEnemy` | 6 | 96 | [`cDDMaterialCtrl::cShaderDataMaterialElementEnemy`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialElementEnemy.md) |
| `cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark` | 0 | 96 | [`cDDMaterialCtrl::cShaderDataMaterialElementEnemyDark`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialElementEnemyDark.md) |
| `cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire` | 0 | 96 | [`cDDMaterialCtrl::cShaderDataMaterialElementEnemyFire`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialElementEnemyFire.md) |
| `cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly` | 0 | 96 | [`cDDMaterialCtrl::cShaderDataMaterialElementEnemyHoly`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialElementEnemyHoly.md) |
| `cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce` | 0 | 96 | [`cDDMaterialCtrl::cShaderDataMaterialElementEnemyIce`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialElementEnemyIce.md) |
| `cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder` | 0 | 96 | [`cDDMaterialCtrl::cShaderDataMaterialElementEnemyThunder`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialElementEnemyThunder.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchant` | 5 | 128 | [`cDDMaterialCtrl::cShaderDataMaterialEnchant`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchant.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantCraft` | 7 | 112 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantCraft`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantCraft.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark` | 6 | 160 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantCraftDark.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire` | 0 | 112 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantCraftFire`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantCraftFire.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly` | 0 | 112 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantCraftHoly`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantCraftHoly.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce` | 0 | 112 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantCraftIce`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantCraftIce.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder` | 0 | 112 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantCraftThunder`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantCraftThunder.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantDark` | 1 | 144 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantDark`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantDark.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantFire` | 0 | 128 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantFire`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantFire.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantHoly` | 0 | 128 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantHoly`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantHoly.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantIce` | 0 | 128 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantIce`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantIce.md) |
| `cDDMaterialCtrl::cShaderDataMaterialEnchantThunder` | 0 | 128 | [`cDDMaterialCtrl::cShaderDataMaterialEnchantThunder`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialEnchantThunder.md) |
| `cDDMaterialCtrl::cShaderDataMaterialOldData` | 1 | 48 | [`cDDMaterialCtrl::cShaderDataMaterialOldData`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialOldData.md) |
| `cDDMaterialCtrl::cShaderDataMaterialOmBlink` | 3 | 48 | [`cDDMaterialCtrl::cShaderDataMaterialOmBlink`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialOmBlink.md) |
| `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor` | 10 | 104 | [`cDDMaterialCtrl::cShaderDataMaterialToDefaultColor`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataMaterialToDefaultColor.md) |
| `cDDMaterialCtrl::cShaderDataOutline` | 7 | 96 | [`cDDMaterialCtrl::cShaderDataOutline`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataOutline.md) |
| `cDDMaterialCtrl::cShaderDataOutlineOn` | 0 | 96 | [`cDDMaterialCtrl::cShaderDataOutlineOn`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataOutlineOn.md) |
| `cDDMaterialCtrl::cShaderDataSdl` | 4 | 72 | [`cDDMaterialCtrl::cShaderDataSdl`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataSdl.md) |
| `cDDMaterialCtrl::cShaderDataSdlData` | 26 | 224 | [`cDDMaterialCtrl::cShaderDataSdlData`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataSdlData.md) |
| `cDDMaterialCtrl::cShaderDataStatusAilments` | 8 | 80 | [`cDDMaterialCtrl::cShaderDataStatusAilments`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataStatusAilments.md) |
| `cDDMaterialCtrl::cShaderDataStone` | 2 | 88 | [`cDDMaterialCtrl::cShaderDataStone`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataStone.md) |
| `cDDMaterialCtrl::cShaderDataWaterColor` | 3 | 64 | [`cDDMaterialCtrl::cShaderDataWaterColor`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataWaterColor.md) |
| `cDDMaterialCtrl::cShaderDataWetOil` | 3 | 96 | [`cDDMaterialCtrl::cShaderDataWetOil`](../../data-classes/game-data-other/cDDMaterialCtrl.cShaderDataWetOil.md) |
| `cDelegate_0<void>` | 0 | 24 | [`cDelegate_0<void>`](../../data-classes/game-data-other/cDelegate_0-void.md) |
| `cEditParam` | 89 | 2128 | [`cEditParam`](../../data-classes/game-data-other/cEditParam.md) |
| `cEditValue` | 6 | 32 | [`cEditValue`](../../data-classes/game-data-other/cEditValue.md) |
| `cWeaponResTable` | 13 | 96 | [`cWeaponResTable`](../../data-classes/shared/cWeaponResTable.md) |
| `cpCharacterEdit` | 49 | 1680 | [`cpCharacterEdit`](../../data-classes/game-data-other/cpCharacterEdit.md) |
| `cpComponent` | 9 | 80 | [`cpComponent`](../../data-classes/game-data-other/cpComponent.md) |
| `cpEquip` | 21 | 2536 | [`cpEquip`](../../data-classes/game-data-other/cpEquip.md) |
| `cpEquip::cEquipInfo` | 17 | 96 | [`cpEquip::cEquipInfo`](../../data-classes/game-data-other/cpEquip.cEquipInfo.md) |
| `cpEquip::stItemData` | 2 | 8 | [`cpEquip::stItemData`](../../data-classes/game-data-other/cpEquip.stItemData.md) |
| `cpEquip::stRequestArc` | 6 | 40 | [`cpEquip::stRequestArc`](../../data-classes/game-data-other/cpEquip.stRequestArc.md) |
| `rModel::BOUNDARY_INFO` | 5 | 144 | [`rModel::BOUNDARY_INFO`](../model-and-mesh/rModel.md) |
| `rModel::PRIMITIVE_INFO` | 26 | 56 | [`rModel::PRIMITIVE_INFO`](../model-and-mesh/rModel.md) |
| `sEffectExt::cStatusAilmentsTexture` | 3 | 24 | [`sEffectExt::cStatusAilmentsTexture`](../../data-classes/game-data-other/sEffectExt.cStatusAilmentsTexture.md) |

### Enums

#### `nWeapon::WEAPON_CATEGORY`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `HAND` | 0 |  |
| `WEPON_CATEGORY_TOP` | 1 |  |
| `SWORD` | 1 |  |
| `SHIELD` | 2 |  |
| `GSWORD` | 3 |  |
| `SHIELD_L` | 4 |  |
| `MACE` | 5 |  |
| `DAGGER` | 6 |  |
| `BOW` | 7 |  |
| `GUN` | 8 |  |
| `BOW_MG` | 9 |  |
| `QUIVER` | 10 |  |
| `WAND` | 11 |  |
| `WAND_DX` | 12 |  |
| `LANCE` | 13 |  |
| `WIRE` | 14 |  |
| `WEAPON_CATEGORY_NUM` | 15 |  |

### Other resources it names

- [`rArchive`](../archive-and-container/rArchive.md)
- [`rCharacterEdit`](rCharacterEdit.md)
- [`rCharacterEditColorDef`](../game-data-tables/rCharacterEditColorDef.md)
- [`rCharacterEditMuscle`](../game-data-tables/rCharacterEditMuscle.md)
- [`rDDOModelMontage`](../model-and-mesh/rDDOModelMontage.md)
- [`rDeformWeightMap`](../model-and-mesh/rDeformWeightMap.md)
- [`rEffectProvider`](../effect/rEffectProvider.md)
- [`rEquipPartsInfo`](rEquipPartsInfo.md)
- [`rEquipPreset`](../game-data-tables/rEquipPreset.md)
- [`rFacialEditJointPreset`](../animation-and-motion/rFacialEditJointPreset.md)
- [`rFatAdjust`](../game-data-tables/rFatAdjust.md)
- [`rItemList`](rItemList.md)
- [`rModel`](../model-and-mesh/rModel.md)
- `rPlPartsInfo`
- [`rSoundRequest`](../sound/rSoundRequest.md)
- [`rSoundStreamRequest`](../sound/rSoundStreamRequest.md)
- [`rTexture`](../texture-and-material/rTexture.md)
- [`rWeaponResTable`](../game-data-tables/rWeaponResTable.md)

### Readers

- `aBase::final` (`recompilation/src/DD_ONLINE/prog/aBase.cpp`)
- `aInit::final` (`recompilation/src/DD_ONLINE/prog/aInit.cpp`)
- `aInit::load` (`recompilation/src/DD_ONLINE/prog/aInit.cpp`)
- `aLobby::final` (`recompilation/src/DD_ONLINE/prog/aLobby.cpp`)
- `aLogo::final` (`recompilation/src/DD_ONLINE/prog/aLogo.cpp`)
- `aLogo::load` (`recompilation/src/DD_ONLINE/prog/aLogo.cpp`)
- `aMenu::load` (`recompilation/src/DD_ONLINE/prog/aMenu.cpp`)
- `aTitle::final` (`recompilation/src/DD_ONLINE/prog/aTitle.cpp`)
- `aTitle::load` (`recompilation/src/DD_ONLINE/prog/aTitle.cpp`)
- `cAcquirement::cSkillDataBase::load` (`recompilation/src/DD_ONLINE/prog/cAcquirementData.cpp`)
- `cAcquirement::cSkillDataBase::release` (`recompilation/src/DD_ONLINE/prog/cAcquirementData.cpp`)
- `cAcquirement::cSkillDataBase::updateLoad` (`recompilation/src/DD_ONLINE/prog/cAcquirementData.cpp`)
- `cAsyncArc::cancelArc` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cAsyncArc::releaseArc` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cBakeModelEx::drawIndexedPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::issueBakedSoftModel` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::setTransparencySortPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cCamImpLock::moveSub` (`recompilation/src/DD_ONLINE/prog/cCameraGameLock.cpp`)
- `cCamImpTps::moveSub` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cComponentManager::applyWorldOffset` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::find` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::getComponent` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::kill` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::move` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::setComponent` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- and 296 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 42 records in 2 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 42 | 21 | 21 | 21 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl#/param/etc/*.psi` | 1 | 21 |
| `nativePC/rom/game_common/obj/pl/pl#/param/etc/*.psi` | 1 | 21 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `` |  | 42 | 21 |  |  | `[100, 101, 102, 103, 104]` (2), `[105, 106, 107, 108, 109]` (2), `[10]` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_common/obj/pl/pl000000/param/etc/pl_parts.psi`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 2 loaded by the harness |

## Layout differences

On the PS4 `parts` is an 8-byte field at 0x10; the PC file stores it as a 32-bit offset. The host rewrites the header at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)) *(inferred from the [census](../../glossary.md#census)'s verdict, 32-bit record tables)*.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/param/etc/pl_parts.psi` | 242 | `character_edit_common/obj/pl/pl000000/param/etc` |
| `nativePC/rom/game_common/obj/pl/pl000000/param/etc/pl_parts.psi` | 242 | `game_common/obj/pl/pl000000/param/etc` |
| `game_common.arc:obj\pl\pl000000\param\etc\pl_parts` | 184 packed, 242 unpacked | `.` |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/pl_parts.psi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/pl_parts.psi.json).
