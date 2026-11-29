# `cDDMaterialCtrl::cShaderDataDamage`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataDamage : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 56 bytes (0x38), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mBaseShaderData`, `cDDMaterialCtrl::mBaseShaderMode_DefaultDrawOff` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x24 | `mAlphaClipThreshold` | `f32` |  | The alpha below which pixels are cut. *(inferred: the name)* |
| 0x28 | `mBlendAlphaThreshold` | `f32` |  | The threshold of the alpha blend. *(inferred: the name)* |
| 0x2c | `mBlendAlphaBand` | `f32` |  | The width of the blend's band. *(inferred: the name)* |
| 0x30 | `mAlbedoBlendRate` | `f32` |  | How much the damage colour blends into the albedo. *(inferred: the name)* |
| 0x34 | `mEmissionFactor` | `f32` |  | The emission strength. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataDamage` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataDamage::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::getBaseShaderData` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setBaseShaderData` (`shared/cDDMaterialCtrl.cpp`)
- `cpDDMrlMgr::isEndDeadShader` (`shared/cpDDMrlMgr.cpp`)
- `~MtTypedArray` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderData`](cDDMaterialCtrl.cShaderData.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
