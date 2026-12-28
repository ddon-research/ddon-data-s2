# `cpEquip`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cpEquip : cpComponent : MtObject` |
| Size | 2536 bytes (0x9e8), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cpEquip.h` |
| Held by | `cpCharacterEdit::mpEquip` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x50 | `mReqestArc` | `cpEquip::stRequestArc[15]` | 600 | The 15 archive requests of the equipment being loaded, one per equipment slot. *(inferred: the name)* |
| 0x2a8 | `mFlag` | `u32` |  | State flags of the component. *(inferred: the name)* |
| 0x2b0 | `mpModel` | `uModel*` |  | The character model the equipment dresses. *(inferred: the name)* |
| 0x2b8 | `mWeapon` | `cpEquip::cEquipInfo[4]` | 384 | The four weapon slots (main, sub and their sheathed forms). *(inferred: the name and the count)* |
| 0x438 | `mArmor` | `cpEquip::cEquipInfo[7]` | 672 | The seven armour slots; `rEquipPartsInfo` names its parts by seven slots too. *(inferred)* |
| 0x6d8 | `mEquipPartsDisp` | `u32[16]` |  | 512 display bits, one per model part id: which parts of the body the equipment shows; `rEquipPartsInfo::setEquipPartsDispFlag` writes it and `rPlPartsInfo::setParts` copies it to `uModel::mPartsDisp`. |
| 0x718 | `mHair` | `cpEquip::cEquipInfo` | 96 | The hair model. *(inferred: the name)* |
| 0x778 | `mMakeup` | `cpEquip::cEquipInfo` | 96 | The make-up model. *(inferred: the name)* |
| 0x7d8 | `mBeard` | `cpEquip::cEquipInfo` | 96 | The beard model. *(inferred: the name)* |
| 0x838 | `mUnderwear` | `cpEquip::cEquipInfo` | 96 | The underwear model. *(inferred: the name)* |
| 0x898 | `mUnderwear2` | `cpEquip::cEquipInfo` | 96 | The second underwear model. *(inferred: the name)* |
| 0x8f8 | `mLantern` | `cpEquip::cEquipInfo` | 96 | The lantern model. *(inferred: the name)* |
| 0x958 | `mNpcItem` | `cpEquip::cEquipInfo` | 96 | An item an NPC holds. *(inferred: the name)* |
| 0x9b8 | `mpItemList` | `rItemList*` |  | The item list: an item's weapon or armour record gives the model tag, colour and parts. *(inferred: `rItemList::getItemListByArcTagNo`)* |
| 0x9c0 | `mpWeaponResTable` | `rWeaponResTable*` |  | The weapon resource table. *(inferred: the name)* |
| 0x9c8 | `mpEquipPresetRes` | `rEquipPreset*` |  | The equipment presets. *(inferred: the name)* |
| 0x9d0 | `mpPartsInfo` | `rPlPartsInfo*` |  | The body's part lists, `pl_parts.psi`. *(inferred: the name)* |
| 0x9d8 | `mpEquipPartsInfo` | `rEquipPartsInfo*` |  | The equipment slots' part lists, `equip_parts.epi`. *(inferred: the name)* |
| 0x9e0 | `mUpdate` | `bool` |  | Set when the equipment changed and the models need an update. *(inferred: the name)* |
| 0x9e1 | `mUpdateEquipPresetReq` | `bool` |  | A preset change is asked for. *(inferred: the name)* |
| 0x9e4 | `mPresetOption` | `u32` |  | The option of the requested preset. *(inferred: the name)* |

## Enums

### `cpEquip::BAKE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `BAKE_TYPE_NONE` | 0 |  |
| `BAKE_TYPE_SOLID` | 1 |  |
| `BAKE_TYPE_SOFT` | 2 |  |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cpEquip`; no value of `cpEquip` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cOcdEnchant::callEnchantEffect` (`recompilation/src/DD_ONLINE/prog/cOcdEnchant.cpp`)
- `cOcdLanthanumHuman::move` (`recompilation/src/DD_ONLINE/prog/cOcdGoodStatusHuman.cpp`)
- `cpBakeJointHuman::initBake` (`recompilation/src/DD_ONLINE/prog/cpBakeJointHuman.cpp`)
- `cpBakeJointHuman::setRenewalEnvelope` (`recompilation/src/DD_ONLINE/prog/cpBakeJointHuman.cpp`)
- `cpDDMrlMgr::getTargetModelArray` (`recompilation/src/DD_ONLINE/prog/cpDDMrlMgr.cpp`)
- `cpEfcWeaponAfterimage::callbackSequenceRelease` (`recompilation/src/DD_ONLINE/prog/cpEfcWeaponAfterimage.cpp`)
- `cpEfcWeaponAfterimage::callbackSequenceTrigger` (`recompilation/src/DD_ONLINE/prog/cpEfcWeaponAfterimage.cpp`)
- `cpResetCtrl::move` (`recompilation/src/DD_ONLINE/prog/cpResetCtrl.cpp`)
- `rDDOModelMontage::applyCoreParts` (`recompilation/src/DD_ONLINE/prog/rDDOModelMontage.cpp`)
- `rEquipPartsInfo::setEquipPartsDispFlag` (`recompilation/src/DD_ONLINE/prog/rEquipPartsInfo.cpp`)
- `rPlPartsInfo::setParts` (`recompilation/src/DD_ONLINE/prog/rPlPartsInfo.cpp`)
- `rPlPartsInfo::setScar` (`recompilation/src/DD_ONLINE/prog/rPlPartsInfo.cpp`)
- `uControlNpc::updateDispWeapon` (`recompilation/src/DD_ONLINE/prog/uControlNpc.cpp`)
- `uDDOActorModelPl::createComponent` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uDDOActorModelPl::setWeaponDisp` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uDDOActorModelPl::uDDOActorModelPl` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uDDOModel::setupComponentPtr` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)
- `uHuman::createComponent` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uMockUpModel::createComponent` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)
- `uMockUpModel::setupComponentPtr` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)

## Related

- Base: [`cpComponent`](cpComponent.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
