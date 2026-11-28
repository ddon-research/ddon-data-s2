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
| 0x0 | `mpAlbedoMap` | `rTexture*` |  |  |
| 0x8 | `mpNormalMap` | `rTexture*` |  |  |
| 0x10 | `mpSpecularMap` | `rTexture*` |  |  |

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataErosion::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)

## Related

- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
