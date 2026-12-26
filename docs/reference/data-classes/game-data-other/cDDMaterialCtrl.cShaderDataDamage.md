# `cDDMaterialCtrl::cShaderDataDamage`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataDamage : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 56 bytes (0x38), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mBaseShaderData`, `cDDMaterialCtrl::mBaseShaderMode_DefaultDrawOff` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x24 | `mAlphaClipThreshold` | `f32` |  | The alpha below which pixels are cut. *(inferred: the name)* |
| 0x28 | `mBlendAlphaThreshold` | `f32` |  | The threshold of the alpha blend. *(inferred: the name)* |
| 0x2c | `mBlendAlphaBand` | `f32` |  | The width of the blend's band. *(inferred: the name)* |
| 0x30 | `mAlbedoBlendRate` | `f32` |  | How much the damage colour blends into the albedo. *(inferred: the name)* |
| 0x34 | `mEmissionFactor` | `f32` |  | The emission strength. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cDDMaterialCtrl::cShaderDataDamage`; no value of `cDDMaterialCtrl::cShaderDataDamage` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::getBaseShaderData` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setBaseShaderData` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cpDDMrlMgr::isEndDeadShader` (`recompilation/src/DD_ONLINE/prog/cpDDMrlMgr.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderData`](cDDMaterialCtrl.cShaderData.md)
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
