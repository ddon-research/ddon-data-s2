# `sEffectExt::cStatusAilmentsTexture`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `sEffectExt::cStatusAilmentsTexture` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/sEffectExt.h` |
| Held by | `cDDMaterialCtrl::cShaderDataStatusAilments::mpTexture` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpAlbedoMap` | `rTexture*` |  | The colour texture of a status-ailment look. *(inferred: the name)* |
| 0x8 | `mpNormalMap` | `rTexture*` |  | Its normal map. *(inferred: the name)* |
| 0x10 | `mpSpecularMap` | `rTexture*` |  | Its specular map. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over no file of the resource classes that hold `sEffectExt::cStatusAilmentsTexture`, so no value of it is recorded. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataErosion::MyDTI::newInstance` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)

## Related

- The resource classes: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
