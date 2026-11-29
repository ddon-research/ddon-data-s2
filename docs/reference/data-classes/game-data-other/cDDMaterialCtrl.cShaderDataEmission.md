# `cDDMaterialCtrl::cShaderDataEmission`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataEmission : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 128 bytes (0x80), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mEmissionData`, `cDDMaterialCtrl::mEmissionMode_None` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x30 | `mEmissionColor` | `MtVector3` | 16 | The glow colour. *(inferred: the name)* |
| 0x40 | `mEmissionBlendColor` | `MtVector3` | 16 | The colour it blends to. *(inferred: the name)* |
| 0x50 | `mEmissionBlendFactor` | `f32` |  | The blend amount. *(inferred: the name)* |
| 0x54 | `mEmissionIntensity` | `f32` |  | The glow strength. *(inferred: the name)* |
| 0x58 | `mDiffuseBlendFactor` | `f32` |  | The diffuse blend amount. *(inferred: the name)* |
| 0x60 | `mDiffuseColor` | `MtVector3` | 16 | The diffuse colour. *(inferred: the name)* |
| 0x70 | `mDiffuseBlendColor` | `MtVector3` | 16 | The diffuse colour it blends to. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataEmission` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataEmission::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::getEmissionData` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setEmissionData` (`shared/cDDMaterialCtrl.cpp`)
- `~MtTypedArray` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderData`](cDDMaterialCtrl.cShaderData.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
