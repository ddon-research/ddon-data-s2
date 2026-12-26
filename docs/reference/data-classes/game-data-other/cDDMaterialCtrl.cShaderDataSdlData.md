# `cDDMaterialCtrl::cShaderDataSdlData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataSdlData : MtObject` |
| Size | 224 bytes (0xe0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::cShaderDataSdl::mSdlData` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTargetMaterialId` | `u32` |  | The material the values apply to. *(inferred: the name)* |
| 0x10 | `mUVTransForm0Offset` | `MtVector2` | 8 | The UV offset of texture set 0. *(inferred: the name)* |
| 0x18 | `mUVTransForm1Offset` | `MtVector2` | 8 | The UV offset of texture set 1. *(inferred: the name)* |
| 0x20 | `mUVTransForm2Offset` | `MtVector2` | 8 | The UV offset of texture set 2. *(inferred: the name)* |
| 0x28 | `mUVTransForm0Scale` | `MtVector2` | 8 | The UV scale of texture set 0. *(inferred: the name)* |
| 0x30 | `mUVTransForm1Scale` | `MtVector2` | 8 | The UV scale of texture set 1. *(inferred: the name)* |
| 0x38 | `mUVTransForm2Scale` | `MtVector2` | 8 | The UV scale of texture set 2. *(inferred: the name)* |
| 0x40 | `mDetailNormalUVScale` | `f32` |  | The UV scale of the detail normal map. *(inferred: the name)* |
| 0x44 | `mDetailNormalPower` | `f32` |  | The strength of the detail normal map. *(inferred: the name)* |
| 0x48 | `mTransparency` | `f32` |  | The transparency. *(inferred: the name)* |
| 0x4c | `mShininess` | `f32` |  | The shininess. *(inferred: the name)* |
| 0x50 | `mVtxDispStart` | `f32` |  | Where the vertex displacement starts. *(inferred: the name)* |
| 0x54 | `mVtxDispScale` | `f32` |  | The scale of the vertex displacement. *(inferred: the name)* |
| 0x60 | `mAlbedoColor` | `MtVector3` | 16 | The albedo colour. *(inferred: the name)* |
| 0x70 | `mDiffuseColor` | `MtVector3` | 16 | The diffuse colour. *(inferred: the name)* |
| 0x80 | `mSpecularColor` | `MtVector3` | 16 | The specular colour. *(inferred: the name)* |
| 0x90 | `mEmissionColor` | `MtVector3` | 16 | The glow colour. *(inferred: the name)* |
| 0xa0 | `mReflectiveColor` | `MtVector3` | 16 | The reflection colour. *(inferred: the name)* |
| 0xb0 | `mBAlphaClipThreshold` | `f32` |  | The alpha-clip threshold of the base shader. *(inferred: the name)* |
| 0xb4 | `mBBlendAlphaBand` | `f32` |  | The base shader's blend band. *(inferred: the name)* |
| 0xb8 | `mBBlendAlphaThreshold` | `f32` |  | The base shader's blend threshold. *(inferred: the name)* |
| 0xbc | `mBAlbedoBlendRate` | `f32` |  | The base shader's albedo blend rate. *(inferred: the name)* |
| 0xc0 | `mBBlendMapColor` | `MtVector3` | 16 | The base shader's blend-map colour. *(inferred: the name)* |
| 0xd0 | `mBEmissionFactor` | `f32` |  | The base shader's emission factor. *(inferred: the name)* |
| 0xd4 | `mVtxDispStart2` | `f32` |  | Where the second vertex displacement starts. *(inferred: the name)* |
| 0xd8 | `mVtxDispScale2` | `f32` |  | The scale of the second vertex displacement. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataSdlData`; no value of `cDDMaterialCtrl::cShaderDataSdlData` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataSdl::getSdlData` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataSdl::setSdlData` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
