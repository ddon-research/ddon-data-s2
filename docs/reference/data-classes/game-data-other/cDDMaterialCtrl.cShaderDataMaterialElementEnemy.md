# `cDDMaterialCtrl::cShaderDataMaterialElementEnemy`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterialElementEnemy : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x30 | `mEmissionColor` | `MtVector3` | 16 | The element's glow colour. *(inferred: the name)* |
| 0x40 | `mStartEmissionIntensity` | `f32` |  | The glow strength at the start. *(inferred: the name)* |
| 0x44 | `mEndEmissionIntensity` | `f32` |  | The glow strength at the end. *(inferred: the name)* |
| 0x48 | `mPastFrame` | `f32` |  | The frames since the mode began. *(inferred: the name)* |
| 0x4c | `mAnimationFrame` | `f32` |  | The length of the glow's cycle. *(inferred: the name)* |
| 0x50 | `mInterpolateFrame` | `f32` |  | The frames of the blend in. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataMaterialElementEnemy` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataMaterialElementEnemy::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
