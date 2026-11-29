# `cDDMaterialCtrl::cShaderData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mClipData`, `cDDMaterialCtrl::mTexBlendData` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpOwner` | `uBaseModel*` |  | The model the mode acts on. *(inferred: the name)* |
| 0x10 | `mpBakeModel` | `cBakeModel*` |  | The baked model, when there is one. *(inferred: the name)* |
| 0x18 | `mpMaterialCtrl` | `cDDMaterialCtrl*` |  | The controller that owns the mode. *(inferred: the name)* |
| 0x20 | `mIsCacheNone` | `bool` |  | No cached material values. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderData` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderData::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataErosion::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataSdl::copy` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataStatusAilments::copy` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setCacheNone` (`shared/cDDMaterialCtrl.cpp`)
- `~MtTypedArray` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
