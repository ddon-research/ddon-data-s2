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

The reconstruction's own `load` ran over 2,038 files of the resource classes that hold `cBakeModel`; no value of `cBakeModel` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderData::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDead::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataErosion::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFire::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFreeze::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataGeneral::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataGold::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterial::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialDead::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialElementEnemy::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialEnchantCraft::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialOldData::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialOmBlink::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataSdl::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataStatusAilments::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataStone::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWaterColor::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWetOil::init` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cpEquip::cEquipInfo::getBakeModel` (`recompilation/src/DD_ONLINE/prog/cpEquip.cpp`)
- `rDDOModelMontage::applyColorBJ` (`recompilation/src/DD_ONLINE/prog/rDDOModelMontage.cpp`)
- `rDDOModelMontage::applyColorBJ_NPC` (`recompilation/src/DD_ONLINE/prog/rDDOModelMontage.cpp`)
- `rDDOModelMontage::applyCoreColorBJ` (`recompilation/src/DD_ONLINE/prog/rDDOModelMontage.cpp`)
- and 1 more

## Related

- Base: `MtObject`
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

## Sample

A file of [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/armor/aa200000_00/obj/aa/aa200000/model/aa200000_00.dmt.json`](/client/02030004-v2/armor/aa200000_00/obj/aa/aa200000/model/aa200000_00.dmt.json).
