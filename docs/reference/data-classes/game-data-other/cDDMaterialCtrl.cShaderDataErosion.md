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
| 0x50 | `mLevel` | `s32` |  | The corruption level, an index into the three tables. *(inferred: the name)* |
| 0x54 | `mApplicateATbl` | `f32[3]` |  | The amount applied per level. *(inferred: the name)* |
| 0x60 | `mFactorNTbl` | `f32[3]` |  | The normal factor per level. *(inferred: the name)* |
| 0x6c | `mFactorSTbl` | `f32[3]` |  | The specular factor per level. *(inferred: the name)* |
| 0x78 | `USE_FRAME` | `f32` |  | The frames the change takes. *(inferred: the name)* |
| 0x7c | `mPassageFrame` | `f32` |  | The frames since the mode began. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataErosion` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataErosion::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderDataStatusAilments`](cDDMaterialCtrl.cShaderDataStatusAilments.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
