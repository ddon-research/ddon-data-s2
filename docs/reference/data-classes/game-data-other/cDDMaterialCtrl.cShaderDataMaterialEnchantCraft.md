# `cDDMaterialCtrl::cShaderDataMaterialEnchantCraft`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterialEnchantCraft : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 112 bytes (0x70), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x30 | `mAlbedoBlendColor` | `MtVector4` | 16 | The albedo blend colour of the crafted enchantment. *(inferred: the name)* |
| 0x40 | `mEmissionColor` | `MtVector3` | 16 | Its glow colour. *(inferred: the name)* |
| 0x50 | `mAlbedoIntensity` | `f32` |  | The albedo strength. *(inferred: the name)* |
| 0x54 | `mEmissionIntensity` | `f32` |  | The glow strength. *(inferred: the name)* |
| 0x58 | `mChangeFrame` | `f32` |  | The frames of the change. *(inferred: the name)* |
| 0x5c | `mStayFrame` | `f32` |  | The frames it stays. *(inferred: the name)* |
| 0x60 | `mPastFrame` | `f32` |  | The frames since the mode began. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataMaterialEnchantCraft`; no value of `cDDMaterialCtrl::cShaderDataMaterialEnchantCraft` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
