# `cDDMaterialCtrl::cShaderDataWaterColor`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataWaterColor : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialMode_WaterColor` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x28 | `mpDefWaterColorBottom` | `MtVector3*` |  | The default colour at the water's bottom. *(inferred: the name)* |
| 0x30 | `mpDefReflectiveColor` | `MtVector3*` |  | The default reflection colour. *(inferred: the name)* |
| 0x38 | `mpDefWaterColorTop` | `MtVector3*` |  | The default colour at the water's top. *(inferred: the name)* |

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataWaterColor::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
