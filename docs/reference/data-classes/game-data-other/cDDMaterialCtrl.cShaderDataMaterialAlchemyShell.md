# `cDDMaterialCtrl::cShaderDataMaterialAlchemyShell`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataMaterialAlchemyShell : cDDMaterialCtrl::cShaderDataMaterial : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 160 bytes (0xa0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mMaterialMode_AlchemyShell` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x30 | `mAlbedoColor` | `MtVector3` | 16 |  |
| 0x40 | `mAlbedoBlendColor` | `MtVector4` | 16 |  |
| 0x50 | `mSpecularColor` | `MtVector3` | 16 |  |
| 0x60 | `mReflectiveColor` | `MtVector3` | 16 |  |
| 0x70 | `mEmissionColor` | `MtVector3` | 16 |  |
| 0x80 | `mAlbedoBlendIntensity` | `f32` |  |  |
| 0x84 | `mAlbedoIntensity` | `f32` |  |  |
| 0x88 | `mSpecularIntensity` | `f32` |  |  |
| 0x8c | `mReflectiveIntensity` | `f32` |  |  |
| 0x90 | `mEmissionIntensity` | `f32` |  |  |
| 0x94 | `mPastFrame` | `f32` |  |  |
| 0x98 | `mLevel` | `u32` |  |  |

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- Base: [`cDDMaterialCtrl::cShaderDataMaterial`](cDDMaterialCtrl.cShaderDataMaterial.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
