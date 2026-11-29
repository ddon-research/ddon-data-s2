# `cDDMaterialCtrl::cShaderDataSdl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataSdl : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 72 bytes (0x48), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialMode_SDL` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x22 | `mTargetMaterialAll` | `bool` |  | Apply to every material. *(inferred: the name)* |
| 0x23 | `mTargetChildAll` | `bool` |  | Apply to every child model. *(inferred: the name)* |
| 0x24 | `mUVTransformEnable` | `bool` |  | The UV transforms are on. *(inferred: the name)* |
| 0x28 | `mSdlData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataSdlData>` | 32 | The per-material values. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataSdl` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
