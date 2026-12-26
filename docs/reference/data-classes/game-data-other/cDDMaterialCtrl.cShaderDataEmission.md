# `cDDMaterialCtrl::cShaderDataEmission`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataEmission : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 128 bytes (0x80), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mEmissionData`, `cDDMaterialCtrl::mEmissionMode_None` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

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

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataEmission`; no value of `cDDMaterialCtrl::cShaderDataEmission` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::getEmissionData` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setEmissionData` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderData`](cDDMaterialCtrl.cShaderData.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
