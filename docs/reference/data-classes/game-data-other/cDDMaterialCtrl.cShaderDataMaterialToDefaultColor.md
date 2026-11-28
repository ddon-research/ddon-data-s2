# `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 104 bytes (0x68), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialMode_Default` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x28 | `mpDiffuseColor` | `MtVector3*` |  |  |
| 0x30 | `mpSpecularColor` | `MtVector3*` |  |  |
| 0x38 | `mpAlbedoBlendColor` | `MtVector4*` |  |  |
| 0x40 | `mpReflectiveColor` | `MtVector3*` |  |  |
| 0x48 | `mpEmissionColor` | `MtVector3*` |  |  |
| 0x50 | `mpAlbedoColor` | `MtVector3*` |  |  |
| 0x58 | `mPastFrame` | `f32` |  |  |
| 0x5c | `mEndFrame` | `f32` |  |  |
| 0x60 | `mForceEquip` | `bool` |  |  |
| 0x61 | `mIsCreateEnchantColor` | `bool` |  |  |

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::resetDataMaterialDefaultColors` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
