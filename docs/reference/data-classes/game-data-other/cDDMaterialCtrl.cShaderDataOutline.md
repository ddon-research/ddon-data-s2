# `cDDMaterialCtrl::cShaderDataOutline`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataOutline : cDDMaterialCtrl::cShaderData : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::mOutlineData`, `cDDMaterialCtrl::mOutlineMode_None` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x24 | `mBlendType` | `u32` |  |  |
| 0x30 | `mOColor` | `MtVector4` | 16 |  |
| 0x40 | `mIColor` | `MtVector4` | 16 |  |
| 0x50 | `mColorType` | `u32` |  |  |
| 0x54 | `mBalanceOffset` | `f32` |  |  |
| 0x58 | `mBalanceScale` | `f32` |  |  |
| 0x5c | `mBalance` | `f32` |  |  |

## Where the code reads it

- `cDDMaterialCtrl::getOutlineData` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::setOutlineData` (`shared/cDDMaterialCtrl.cpp`)
- `~MtTypedArray` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: [`cDDMaterialCtrl::cShaderData`](cDDMaterialCtrl.cShaderData.md)
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
