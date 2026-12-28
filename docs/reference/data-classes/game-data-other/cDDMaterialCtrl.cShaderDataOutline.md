# `cDDMaterialCtrl::cShaderDataOutline`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataOutline : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mOutlineData`, `cDDMaterialCtrl::mOutlineMode_None` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x24 | `mBlendType` | `u32` |  | How the outline blends. *(inferred: the name)* |
| 0x30 | `mOColor` | `MtVector4` | 16 | The outer outline colour. *(inferred: the name)* |
| 0x40 | `mIColor` | `MtVector4` | 16 | The inner outline colour. *(inferred: the name)* |
| 0x50 | `mColorType` | `u32` |  | The kind of outline colour. *(inferred: the name)* |
| 0x54 | `mBalanceOffset` | `f32` |  | The offset of the inner-outer balance. *(inferred: the name)* |
| 0x58 | `mBalanceScale` | `f32` |  | The scale of the balance. *(inferred: the name)* |
| 0x5c | `mBalance` | `f32` |  | The balance between the inner and outer colour. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataOutline`; no value of `cDDMaterialCtrl::cShaderDataOutline` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::getOutlineData` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setOutlineData` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cpDDMrlMgr::setOutlineColor` (`recompilation/src/DD_ONLINE/prog/cpDDMrlMgr.cpp`)
- `cpDDMrlMgr::setOutlineParam` (`recompilation/src/DD_ONLINE/prog/cpDDMrlMgr.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderData`](cDDMaterialCtrl.cShaderData.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
