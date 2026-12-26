# `cDDMaterialCtrl::cShaderDataSdl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataSdl : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 72 bytes (0x48), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialMode_SDL` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x22 | `mTargetMaterialAll` | `bool` |  | Apply to every material. *(inferred: the name)* |
| 0x23 | `mTargetChildAll` | `bool` |  | Apply to every child model. *(inferred: the name)* |
| 0x24 | `mUVTransformEnable` | `bool` |  | The UV transforms are on. *(inferred: the name)* |
| 0x28 | `mSdlData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataSdlData>` | 32 | The per-material values. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataSdl`; no value of `cDDMaterialCtrl::cShaderDataSdl` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
