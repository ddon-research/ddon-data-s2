# `cDDMaterialCtrl::cShaderDataMaterialEnchant`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterialEnchant : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 128 bytes (0x80), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x30 | `mFoundationAlbedoBlendColor` | `MtVector4` | 16 | The weapon's albedo blend colour under the enchantment. *(inferred: the name)* |
| 0x40 | `mFoundationSpecularColor` | `MtVector3` | 16 | Its specular colour under the enchantment. *(inferred: the name)* |
| 0x50 | `mFoundationReflectiveColor` | `MtVector3` | 16 | Its reflection colour under the enchantment. *(inferred: the name)* |
| 0x60 | `mFoundationEmissionColor` | `MtVector3` | 16 | Its glow colour under the enchantment. *(inferred: the name)* |
| 0x70 | `mPassageFrame` | `f32` |  | The frames since the mode began. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataMaterialEnchant`; no value of `cDDMaterialCtrl::cShaderDataMaterialEnchant` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
