# `cDDMaterialCtrl::cShaderDataErosion`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataErosion : cDDMaterialCtrl::cShaderDataStatusAilments : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 128 bytes (0x80), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mShaderMode_ModeErosion` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x50 | `mLevel` | `s32` |  | The corruption level, an index into the three tables. *(inferred: the name)* |
| 0x54 | `mApplicateATbl` | `f32[3]` |  | The amount applied per level. *(inferred: the name)* |
| 0x60 | `mFactorNTbl` | `f32[3]` |  | The normal factor per level. *(inferred: the name)* |
| 0x6c | `mFactorSTbl` | `f32[3]` |  | The specular factor per level. *(inferred: the name)* |
| 0x78 | `USE_FRAME` | `f32` |  | The frames the change takes. *(inferred: the name)* |
| 0x7c | `mPassageFrame` | `f32` |  | The frames since the mode began. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataErosion`; no value of `cDDMaterialCtrl::cShaderDataErosion` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpDDMrlMgr::setErosionLevel` (`recompilation/src/DD_ONLINE/prog/cpDDMrlMgr.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataStatusAilments`](cDDMaterialCtrl.cShaderDataStatusAilments.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
