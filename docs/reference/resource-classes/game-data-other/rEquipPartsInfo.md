---
status: reconstructed
---

# rEquipPartsInfo

A list of equipment part numbers for the character editor, kept as one block *([inferred](../../glossary.md#inferred) from the layout and the file name `equip_parts`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.epi` |
| Version | 1 (`DATA_VERSION`): `HEADER::version`, `u32` at 0x4 after the magic `EPI\0` (0x495045); 1 in the one file |
| [DTI](../../glossary.md#dti) id | `0x346dc495` |
| [Base chain](../../glossary.md#base-chain) | `rEquipPartsInfo : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEquipPartsInfo.h`](/recompilation/src/DD_ONLINE/prog/rEquipPartsInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rEquipPartsInfo::load` (0x670cd0) allocates one block of the stream's length (16-byte aligned) as `mpHeader` (0x70) and reads the whole file into it. The block starts with a `HEADER`: `magic` (0x0), `version` (0x4), `parts_num` (0x8) and `parts` (0x10), an offset in the file that the load turns into an `s16*` by adding the block's address. Anything but the right magic and version 1 returns false. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Data model

Which meshes each equipment slot switches on the body. It is the twin of [rPlPartsInfo](rPlPartsInfo.md), for equipment instead of the body: the same header and lists of model part numbers, here 7, one per equipment slot. `rEquipPartsInfo::setEquipPartsDispFlag(parts, flag, pEquip)` maps a slot 0 to 6 through a fixed table to its list and sets or clears each listed part's bit in `cpEquip::mEquipPartsDisp`, the 512 display bits that `rPlPartsInfo::setParts` then copies to the model. The equipment component, its slots and the material controller it reaches are described on [rPlPartsInfo](rPlPartsInfo.md) and their own pages; [Equipment parts](../../../explanation/resources/equipment-parts.md) puts them together.

<!-- data-model:generated begin -->
The classes `rEquipPartsInfo` holds its data in: 65 types with 352 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEquipPartsInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cpEquip`](../../data-classes/game-data-other/cpEquip.md) | The equipment component: `setEquipPartsDispFlag` sets its part-display bits. | `cpComponent` | 21 |
| `rEquipPartsInfo::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rEquipPartsInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rEquipPartsInfo::HEADER*` |  | The whole file as one block: the `HEADER`, then the part lists. *(read: `load`)* |

### Nested types

#### `rEquipPartsInfo::HEADER`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | `EPI\0` (0x495045). *(read: `load`)* |
| 0x4 | `version` | `u32` |  | 1. *(read: `load`)* |
| 0x8 | `parts_num` | `u32` |  | The number of equipment slots the file lists, 7 in `equip_parts.epi`. |
| 0x10 | `parts` | `s16*` |  | The slot table: `parts_num` `s16` starts, each of a run of model part ids ended by -1; `setEquipPartsDispFlag(parts)` maps a slot 0 to 6 through a fixed table to an entry and sets or clears each listed id's bit in `cpEquip::mEquipPartsDisp`. |

#### `rEquipPartsInfo::MyDTI`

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
| `cWeaponResTable` | 13 | 96 | [`cWeaponResTable`](../../data-classes/shared/cWeaponResTable.md) |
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
- [`rDDOModelMontage`](../model-and-mesh/rDDOModelMontage.md)
- [`rDeformWeightMap`](../model-and-mesh/rDeformWeightMap.md)
- [`rEffectProvider`](../effect/rEffectProvider.md)
- `rEquipPartsInfo`
- [`rEquipPreset`](../game-data-tables/rEquipPreset.md)
- [`rItemList`](rItemList.md)
- [`rModel`](../model-and-mesh/rModel.md)
- [`rPlPartsInfo`](rPlPartsInfo.md)
- [`rSoundRequest`](../sound/rSoundRequest.md)
- [`rTexture`](../texture-and-material/rTexture.md)
- [`rWeaponResTable`](../game-data-tables/rWeaponResTable.md)

### Readers

- `aBase::final` (`recompilation/src/DD_ONLINE/prog/aBase.cpp`)
- `aInit::final` (`recompilation/src/DD_ONLINE/prog/aInit.cpp`)
- `aLobby::final` (`recompilation/src/DD_ONLINE/prog/aLobby.cpp`)
- `cAcquirement::cSkillDataBase::load` (`recompilation/src/DD_ONLINE/prog/cAcquirementData.cpp`)
- `cAcquirement::cSkillDataBase::release` (`recompilation/src/DD_ONLINE/prog/cAcquirementData.cpp`)
- `cAcquirement::cSkillDataBase::updateLoad` (`recompilation/src/DD_ONLINE/prog/cAcquirementData.cpp`)
- `cAsyncArc::cancelArc` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cBakeModelEx::drawIndexedPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::setTransparencySortPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cComponentManager::find` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::getComponent` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::setComponent` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cFSMUnit::getHp` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::isTouchActionFromPlayer` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateExitSetGoto` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateExitSetNeck` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateExitSetWaypoint` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateSetCallSeUnit` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateSetWait` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetDispMiniMap` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetDispWeapon` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetEyeClose` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetHeadCtrl` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetIK` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetShadowCast` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- and 119 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the [harness](../../glossary.md#harness) |

## Layout differences

On the PS4 `parts` is an 8-byte field at 0x10; the PC file stores it as a 32-bit offset. The host rewrites the header at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)) *(inferred from the [census](../../glossary.md#census)'s verdict, 32-bit record tables)*.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi` | 204 | `character_edit_common/obj/pl/pl000000/param/etc` |
| `character_edit_common.arc:obj\pl\pl000000\param\etc\equip_parts` | 168 packed, 204 unpacked | `.` |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
