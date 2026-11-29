# `cDDMaterialCtrl::cShaderDataStatusAilments`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataStatusAilments : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mShaderData`, `cDDMaterialCtrl::mShaderMode_ModeDefault` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x28 | `mpTexture` | `sEffectExt::cStatusAilmentsTexture*` |  | The textures of the ailment's look. *(inferred: the name)* |
| 0x30 | `mApplicateA` | `f32` |  | The amount applied. *(inferred: the name)* |
| 0x34 | `mFactorN` | `f32` |  | The normal factor. *(inferred: the name)* |
| 0x38 | `mFactorS` | `f32` |  | The specular factor. *(inferred: the name)* |
| 0x3c | `mResetFactorS` | `f32` |  | The specular factor to reset to. *(inferred: the name)* |
| 0x40 | `mUVOffset` | `MtFloat2` | 8 | The UV offset. *(inferred: the name)* |
| 0x48 | `mUVScale` | `f32` |  | The UV scale. *(inferred: the name)* |
| 0x4c | `mIsEnd` | `bool` |  | The look has ended. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataStatusAilments` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataErosion::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::getShaderData` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setShaderData` (`shared/cDDMaterialCtrl.cpp`)
- `~MtTypedArray` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderData`](cDDMaterialCtrl.cShaderData.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
