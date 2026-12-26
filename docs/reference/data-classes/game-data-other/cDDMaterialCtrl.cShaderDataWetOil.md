# `cDDMaterialCtrl::cShaderDataWetOil`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataWetOil : cDDMaterialCtrl::cShaderDataStatusAilments : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mShaderMode_ModeWetOil` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x50 | `mUVScrSpeed` | `f32` |  | The UV scroll speed of the wet or tarred look. *(inferred: the name)* |
| 0x54 | `mDefApplicateA` | `f32` |  | The default amount applied. *(inferred: the name)* |
| 0x58 | `mDefFactorN` | `f32` |  | The default normal factor. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataWetOil`; no value of `cDDMaterialCtrl::cShaderDataWetOil` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: [`cDDMaterialCtrl::cShaderDataStatusAilments`](cDDMaterialCtrl.cShaderDataStatusAilments.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
