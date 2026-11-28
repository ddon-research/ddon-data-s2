# `cpEquip`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cpEquip : cpComponent : MtObject` |
| Size | 2536 bytes (0x9e8), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cpEquip.h` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x50 | `mReqestArc` | `cpEquip::stRequestArc[15]` | 600 |  |
| 0x2a8 | `mFlag` | `u32` |  |  |
| 0x2b0 | `mpModel` | `uModel*` |  |  |
| 0x2b8 | `mWeapon` | `cpEquip::cEquipInfo[4]` | 384 |  |
| 0x438 | `mArmor` | `cpEquip::cEquipInfo[7]` | 672 |  |
| 0x6d8 | `mEquipPartsDisp` | `u32[16]` |  |  |
| 0x718 | `mHair` | `cpEquip::cEquipInfo` | 96 |  |
| 0x778 | `mMakeup` | `cpEquip::cEquipInfo` | 96 |  |
| 0x7d8 | `mBeard` | `cpEquip::cEquipInfo` | 96 |  |
| 0x838 | `mUnderwear` | `cpEquip::cEquipInfo` | 96 |  |
| 0x898 | `mUnderwear2` | `cpEquip::cEquipInfo` | 96 |  |
| 0x8f8 | `mLantern` | `cpEquip::cEquipInfo` | 96 |  |
| 0x958 | `mNpcItem` | `cpEquip::cEquipInfo` | 96 |  |
| 0x9b8 | `mpItemList` | `rItemList*` |  |  |
| 0x9c0 | `mpWeaponResTable` | `rWeaponResTable*` |  |  |
| 0x9c8 | `mpEquipPresetRes` | `rEquipPreset*` |  |  |
| 0x9d0 | `mpPartsInfo` | `rPlPartsInfo*` |  |  |
| 0x9d8 | `mpEquipPartsInfo` | `rEquipPartsInfo*` |  |  |
| 0x9e0 | `mUpdate` | `bool` |  |  |
| 0x9e1 | `mUpdateEquipPresetReq` | `bool` |  |  |
| 0x9e4 | `mPresetOption` | `u32` |  |  |

## Enums

### `cpEquip::BAKE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `BAKE_TYPE_NONE` | 0 |  |
| `BAKE_TYPE_SOLID` | 1 |  |
| `BAKE_TYPE_SOFT` | 2 |  |

## Where the code reads it

- `cpDDMrlMgr::getTargetModelArray` (`shared/cpDDMrlMgr.cpp`)
- `cpEquip::cEquipInfo::move` (`shared/cpEquip.cpp`)
- `rEquipPartsInfo::setEquipPartsDispFlag` (`rEquipPartsInfo/rEquipPartsInfo.cpp`)
- `rPlPartsInfo::setParts` (`rPlPartsInfo/rPlPartsInfo.cpp`)
- `rPlPartsInfo::setScar` (`rPlPartsInfo/rPlPartsInfo.cpp`)
- `uDDOActorModelPl::createComponent` (`shared/uDDOActorModelPl.cpp`)
- `uDDOModel::setupComponentPtr` (`shared/uDDOModel.cpp`)
- `uMockUpModel::setupComponentPtr` (`shared/uMockUpModel.cpp`)

## Related

- Base: [`cpComponent`](cpComponent.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
