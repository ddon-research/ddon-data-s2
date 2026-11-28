# `cDDMaterialCtrl::cShaderDataErosion`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataErosion : cDDMaterialCtrl::cShaderDataStatusAilments : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 128 bytes (0x80), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mShaderMode_ModeErosion` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x50 | `mLevel` | `s32` |  |  |
| 0x54 | `mApplicateATbl` | `f32[3]` |  |  |
| 0x60 | `mFactorNTbl` | `f32[3]` |  |  |
| 0x6c | `mFactorSTbl` | `f32[3]` |  |  |
| 0x78 | `USE_FRAME` | `f32` |  |  |
| 0x7c | `mPassageFrame` | `f32` |  |  |

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataErosion::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataStatusAilments`](cDDMaterialCtrl.cShaderDataStatusAilments.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
