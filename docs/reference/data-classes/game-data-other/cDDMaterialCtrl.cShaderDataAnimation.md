# `cDDMaterialCtrl::cShaderDataAnimation`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataAnimation : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 72 bytes (0x48), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mAnimAdvData`, `cDDMaterialCtrl::mAnimAdvDataElement` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x28 | `mAnimData` | `MtTypedArray<cDDMaterialCtrl::cShaderDataAnimation::cAnimData>` | 32 | The animations to run. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataAnimation`; no value of `cDDMaterialCtrl::cShaderDataAnimation` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpDDMrlMgr::updateMaterialAnimation` (`recompilation/src/DD_ONLINE/prog/cpDDMrlMgr.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
