# `cDDMaterialCtrl::cShaderDataAnimation`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataAnimation : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 72 bytes (0x48), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mAnimAdvData`, `cDDMaterialCtrl::mAnimAdvDataElement` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x28 | `mAnimData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataAnimation::cAnimData>` | 32 | The animations to run. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataAnimation` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `~MtTypedArray` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
