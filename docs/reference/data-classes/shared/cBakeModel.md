# `cBakeModel`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBakeModel : MtObject` |
| Size | 2992 bytes (0xbb0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cBakeModel.h` |
| Held by | `cDDMaterialCtrl::mpBakeModel`, `cDDMaterialCtrl::cShaderData::mpBakeModel` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStat` | `u32` |  |  |
| 0x10 | `mpModel` | `rModel*` |  |  |
| 0x18 | `mpVertexBuffer` | `nDraw::VertexBuffer*` |  |  |
| 0x20 | `mpIndexBuffer` | `nDraw::IndexBuffer*` |  |  |
| 0x28 | `mpTempVertexBuffer` | `u8*` |  |  |
| 0x30 | `mTempVertexBufferSize` | `u32` |  |  |
| 0x38 | `mpPrimitiveInfo` | `rModel::PRIMITIVE_INFO*` |  |  |
| 0x40 | `mPrimitiveInfoNum` | `u32` |  |  |
| 0x48 | `mpaMaterials` | `nDraw::Material* *` |  |  |
| 0x50 | `mpaNukiMaterials` | `nDraw::Material* *` |  |  |
| 0x58 | `mMaterialNum` | `u32` |  |  |
| 0x60 | `mAABB` | `MtAABB` | 32 |  |
| 0x80 | `mQuantPosScale` | `f32` |  |  |
| 0x90 | `mOrgToMod` | `u8[256]` |  |  |
| 0x190 | `mQuantPosOffset` | `MtVector4` | 16 |  |
| 0x1a0 | `mConvertJointForCE` | `f32[256]` |  |  |
| 0x5a0 | `mIsHair` | `bool` |  |  |
| 0x5a8 | `mpCommandCache` | `nDraw::CommandCache* [96]` |  |  |
| 0x8a8 | `mCacheLOD` | `u32[96]` |  |  |
| 0xa28 | `mCacheThread` | `s32[96]` |  |  |

## Enums

### `cBakeModel::STAT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `S_BUILD_START` | 1 |  |
| `S_BAKED` | 2 |  |
| `S_POLY_NORMAL` | 4 |  |
| `S_PART_QUANT` | 8 |  |
| `S_UNIT_QUANT` | 16 |  |
| `S_MASTER` | 32 |  |

## Values

No `cBakeModel` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cBakeModel::MyDTI::newInstance` (`shared/cBakeModel.cpp`)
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
- `cDDMaterialCtrl::setCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cpEquip::cEquipInfo::getBakeModel` (`shared/cpEquip.cpp`)
- `rDDOModelMontage::applyColorBJ` (`shared/rDDOModelMontage.cpp`)
- `rDDOModelMontage::applyColorBJ_NPC` (`shared/rDDOModelMontage.cpp`)
- and 2 more

## Related

- Base: `MtObject`
- The resource: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).
