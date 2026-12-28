# `cpEquip::cEquipInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cpEquip::cEquipInfo : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cpEquip.h` |
| Held by | `cpEquip::mArmor`, `cpEquip::mBeard`, `cpEquip::mHair`, `cpEquip::mLantern`, `cpEquip::mMakeup`, `cpEquip::mNpcItem`, `cpEquip::mUnderwear`, `cpEquip::mUnderwear2`, `cpEquip::mWeapon` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mUpdate` | `bool` |  | The slot changed and needs an update. *(inferred: the name)* |
| 0x10 | `mpModel` | `uModel*` |  | The slot's model unit. *(inferred: the name)* |
| 0x18 | `mpModelRes` | `rModel*` |  | The slot's model resource. *(inferred: the name)* |
| 0x20 | `mpOwner` | `uModel*` |  | The character model it attaches to. *(inferred: the name)* |
| 0x28 | `mpWepResData` | `cWeaponResTable*` |  | The weapon's row in the weapon resource table. *(inferred: the name)* |
| 0x30 | `mPartsPatern` | `u8` |  | The model part pattern (the item's `mModelParts`). *(inferred)* |
| 0x31 | `mColorPatern` | `s8` |  | The colour pattern (the item's `mColorNo`). *(inferred)* |
| 0x32 | `mModelType` | `u8` |  | The kind of model. *(inferred: the name)* |
| 0x33 | `mOtherInfo` | `u8` |  | Other per-slot data. *(inferred: the name)* |
| 0x34 | `mHideInfo` | `u32` |  | Bits of what the slot hides. *(inferred: the name)* |
| 0x38 | `mpMontage` | `rDDOModelMontage*` |  | The model montage the slot is built from. *(inferred: the name)* |
| 0x40 | `mMontageType` | `u32` |  | The montage's kind. *(inferred: the name)* |
| 0x44 | `mWepCategory` | `nWeapon::WEAPON_CATEGORY` |  | The weapon kind, `nWeapon::WEAPON_CATEGORY`. *(inferred: the name)* |
| 0x48 | `mBakeType` | `cpEquip::BAKE_TYPE` |  | How the slot's model is baked into the body (`BAKE_TYPE`). *(inferred: the name)* |
| 0x4c | `mBakeIndex` | `u8` |  | The slot's index among the baked models. *(inferred: the name)* |
| 0x50 | `mBakeHandle` | `sBakingJointOrder::BAKE_HANDLE` |  | The handle of the baked joint order. *(inferred: the name)* |
| 0x58 | `mpDDMrlCtrl` | `cDDMaterialCtrl*` |  | The material controller of the slot's model. *(inferred: the name)* |

## Enums

### `nWeapon::WEAPON_CATEGORY`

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

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cpEquip::cEquipInfo`; no value of `cpEquip::cEquipInfo` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpBakeJointHuman::initBake` (`recompilation/src/DD_ONLINE/prog/cpBakeJointHuman.cpp`)
- `cpEfcWeaponAfterimage::callbackSequenceRelease` (`recompilation/src/DD_ONLINE/prog/cpEfcWeaponAfterimage.cpp`)
- `cpEfcWeaponAfterimage::callbackSequenceTrigger` (`recompilation/src/DD_ONLINE/prog/cpEfcWeaponAfterimage.cpp`)

## Related

- Base: `MtObject`
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
