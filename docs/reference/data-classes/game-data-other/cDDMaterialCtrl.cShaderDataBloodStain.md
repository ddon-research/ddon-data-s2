# `cDDMaterialCtrl::cShaderDataBloodStain`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataBloodStain : cDDMaterialCtrl::cShaderDataDamage : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mBaseShaderMode_BloodStain` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x38 | `mPhase` | `u32` |  | The stage of the blood stain. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataBloodStain` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataBloodStain::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataDamage`](cDDMaterialCtrl.cShaderDataDamage.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
