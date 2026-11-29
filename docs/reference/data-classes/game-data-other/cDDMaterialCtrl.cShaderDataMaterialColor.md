# `cDDMaterialCtrl::cShaderDataMaterialColor`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterialColor : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialMode_Color` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x22 | `mTargetAll` | `bool` |  | Apply to every material. *(inferred: the name)* |
| 0x30 | `mDiffuseColor` | `MtVector4` | 16 | The diffuse colour to set. *(inferred: the name)* |
| 0x40 | `mSpecularColor` | `MtVector4` | 16 | The specular colour to set. *(inferred: the name)* |
| 0x50 | `mDiffuseColorRate` | `f32` |  | How much of the diffuse colour to apply. *(inferred: the name)* |
| 0x54 | `mSpecularColorRate` | `f32` |  | How much of the specular colour to apply. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataMaterialColor` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataMaterialColor::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
