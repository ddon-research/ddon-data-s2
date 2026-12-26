# `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark : cDDMaterialCtrl::cShaderDataMaterialEnchantCraft : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 160 bytes (0xa0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialMode_EnchantCraftDark` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x64 | `mSpecularIntencity` | `f32` |  | The specular strength. *(inferred: the name)* |
| 0x68 | `mReflectiveIntencity` | `f32` |  | The reflection strength. *(inferred: the name)* |
| 0x6c | `mAlbedoIntencity` | `f32` |  | The albedo strength. *(inferred: the name)* |
| 0x70 | `mSpecularColor` | `MtVector3` | 16 | The specular colour. *(inferred: the name)* |
| 0x80 | `mReflectiveColor` | `MtVector3` | 16 | The reflection colour. *(inferred: the name)* |
| 0x90 | `mAlbedoColor` | `MtVector3` | 16 | The albedo colour. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark`; no value of `cDDMaterialCtrl::cShaderDataMaterialEnchantCraftDark` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterialEnchantCraft`](cDDMaterialCtrl.cShaderDataMaterialEnchantCraft.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
