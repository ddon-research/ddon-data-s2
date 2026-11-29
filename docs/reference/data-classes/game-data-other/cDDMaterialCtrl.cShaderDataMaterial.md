# `cDDMaterialCtrl::cShaderDataMaterial`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialData`, `cDDMaterialCtrl::mMaterialMode_NoUse_AnimDefault`, `cDDMaterialCtrl::mMaterialMode_NoUse_Animation` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x21 | `mIsEnd` | `bool` |  | The mode has ended. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataMaterial` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataMaterial::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::getMaterialData` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setMaterialData` (`shared/cDDMaterialCtrl.cpp`)
- `cpDDMrlMgr::isEndDeadShader` (`shared/cpDDMrlMgr.cpp`)
- `~MtTypedArray` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderData`](cDDMaterialCtrl.cShaderData.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
