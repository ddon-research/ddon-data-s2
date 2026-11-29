# `cDDMaterialCtrl::cShaderDataDead`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataDead : cDDMaterialCtrl::cShaderDataDamage : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mBaseShaderMode_BurnEM` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x38 | `mPassageFrame` | `f32` |  | The frames since the mode began. *(inferred: the name)* |
| 0x3c | `mIsEnd` | `bool` |  | The effect has ended. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataDead` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataDead::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataDamage`](cDDMaterialCtrl.cShaderDataDamage.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
