# `sEffectExt::cStatusAilmentsTexture`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `sEffectExt::cStatusAilmentsTexture` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/sEffectExt.h` |
| Held by | `cDDMaterialCtrl::cShaderDataStatusAilments::mpTexture` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpAlbedoMap` | `rTexture*` |  | The colour texture of a status-ailment look. *(inferred: the name)* |
| 0x8 | `mpNormalMap` | `rTexture*` |  | Its normal map. *(inferred: the name)* |
| 0x10 | `mpSpecularMap` | `rTexture*` |  | Its specular map. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `sEffectExt::cStatusAilmentsTexture`; no value of `sEffectExt::cStatusAilmentsTexture` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataErosion::MyDTI::newInstance` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)

## Related

- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
