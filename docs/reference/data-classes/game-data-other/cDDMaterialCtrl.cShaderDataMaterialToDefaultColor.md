# `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 104 bytes (0x68), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialMode_Default` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x28 | `mpDiffuseColor` | `MtVector3*` |  | The default diffuse colour to return to. *(inferred: the name)* |
| 0x30 | `mpSpecularColor` | `MtVector3*` |  | The default specular colour. *(inferred: the name)* |
| 0x38 | `mpAlbedoBlendColor` | `MtVector4*` |  | The default albedo blend colour. *(inferred: the name)* |
| 0x40 | `mpReflectiveColor` | `MtVector3*` |  | The default reflection colour. *(inferred: the name)* |
| 0x48 | `mpEmissionColor` | `MtVector3*` |  | The default glow colour. *(inferred: the name)* |
| 0x50 | `mpAlbedoColor` | `MtVector3*` |  | The default albedo colour. *(inferred: the name)* |
| 0x58 | `mPastFrame` | `f32` |  | The frames since the return began. *(inferred: the name)* |
| 0x5c | `mEndFrame` | `f32` |  | The frames the return takes. *(inferred: the name)* |
| 0x60 | `mForceEquip` | `bool` |  | Return on equipment too. *(inferred: the name)* |
| 0x61 | `mIsCreateEnchantColor` | `bool` |  | The enchantment colours were created. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor`; no value of `cDDMaterialCtrl::cShaderDataMaterialToDefaultColor` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::resetDataMaterialDefaultColors` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
