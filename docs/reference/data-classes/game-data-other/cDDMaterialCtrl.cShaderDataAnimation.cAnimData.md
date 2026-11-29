# `cDDMaterialCtrl::cShaderDataAnimation::cAnimData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataAnimation::cAnimData : MtObject` |
| Size | 280 bytes (0x118), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::cShaderDataAnimation::mAnimData` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAnimName` | `char[256]` |  | The name of the material animation. *(inferred: the name)* |
| 0x108 | `mCostFrame` | `f32` |  | The frames it takes. *(inferred: the name)* |
| 0x10c | `mStartFrame` | `f32` |  | The frame it starts at. *(inferred: the name)* |
| 0x110 | `mMaterialId` | `u32` |  | The material it animates. *(inferred: the name)* |

## Values

No `cDDMaterialCtrl::cShaderDataAnimation::cAnimData` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataAnimation::cAnimData::MyDTI::newInstance` (`shared/cDDMaterialCtrl.cpp`)
- `~MtTypedArray` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
