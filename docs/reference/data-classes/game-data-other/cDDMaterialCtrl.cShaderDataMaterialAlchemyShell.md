# `cDDMaterialCtrl::cShaderDataMaterialAlchemyShell`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterialAlchemyShell : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 160 bytes (0xa0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialMode_AlchemyShell` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x30 | `mAlbedoColor` | `MtVector3` | 16 | The albedo colour. *(inferred: the name)* |
| 0x40 | `mAlbedoBlendColor` | `MtVector4` | 16 | The albedo blend colour. *(inferred: the name)* |
| 0x50 | `mSpecularColor` | `MtVector3` | 16 | The specular colour. *(inferred: the name)* |
| 0x60 | `mReflectiveColor` | `MtVector3` | 16 | The reflection colour. *(inferred: the name)* |
| 0x70 | `mEmissionColor` | `MtVector3` | 16 | The glow colour. *(inferred: the name)* |
| 0x80 | `mAlbedoBlendIntensity` | `f32` |  | The albedo blend strength. *(inferred: the name)* |
| 0x84 | `mAlbedoIntensity` | `f32` |  | The albedo strength. *(inferred: the name)* |
| 0x88 | `mSpecularIntensity` | `f32` |  | The specular strength. *(inferred: the name)* |
| 0x8c | `mReflectiveIntensity` | `f32` |  | The reflection strength. *(inferred: the name)* |
| 0x90 | `mEmissionIntensity` | `f32` |  | The glow strength. *(inferred: the name)* |
| 0x94 | `mPastFrame` | `f32` |  | The frames since the mode began. *(inferred: the name)* |
| 0x98 | `mLevel` | `u32` |  | The shell's level. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataMaterialAlchemyShell`; no value of `cDDMaterialCtrl::cShaderDataMaterialAlchemyShell` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpDDMrlMgr::requestAlchemyShellLevel` (`recompilation/src/DD_ONLINE/prog/cpDDMrlMgr.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
