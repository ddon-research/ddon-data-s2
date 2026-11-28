# `cDDMaterialCtrl::cShaderDataSdlData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDDMaterialCtrl::cShaderDataSdlData : MtObject` |
| Size | 224 bytes (0xe0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.h` |
| Held by | `cDDMaterialCtrl::cShaderDataSdl::mSdlData` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTargetMaterialId` | `u32` |  |  |
| 0x10 | `mUVTransForm0Offset` | `MtVector2` | 8 |  |
| 0x18 | `mUVTransForm1Offset` | `MtVector2` | 8 |  |
| 0x20 | `mUVTransForm2Offset` | `MtVector2` | 8 |  |
| 0x28 | `mUVTransForm0Scale` | `MtVector2` | 8 |  |
| 0x30 | `mUVTransForm1Scale` | `MtVector2` | 8 |  |
| 0x38 | `mUVTransForm2Scale` | `MtVector2` | 8 |  |
| 0x40 | `mDetailNormalUVScale` | `f32` |  |  |
| 0x44 | `mDetailNormalPower` | `f32` |  |  |
| 0x48 | `mTransparency` | `f32` |  |  |
| 0x4c | `mShininess` | `f32` |  |  |
| 0x50 | `mVtxDispStart` | `f32` |  |  |
| 0x54 | `mVtxDispScale` | `f32` |  |  |
| 0x60 | `mAlbedoColor` | `MtVector3` | 16 |  |
| 0x70 | `mDiffuseColor` | `MtVector3` | 16 |  |
| 0x80 | `mSpecularColor` | `MtVector3` | 16 |  |
| 0x90 | `mEmissionColor` | `MtVector3` | 16 |  |
| 0xa0 | `mReflectiveColor` | `MtVector3` | 16 |  |
| 0xb0 | `mBAlphaClipThreshold` | `f32` |  |  |
| 0xb4 | `mBBlendAlphaBand` | `f32` |  |  |
| 0xb8 | `mBBlendAlphaThreshold` | `f32` |  |  |
| 0xbc | `mBAlbedoBlendRate` | `f32` |  |  |
| 0xc0 | `mBBlendMapColor` | `MtVector3` | 16 |  |
| 0xd0 | `mBEmissionFactor` | `f32` |  |  |
| 0xd4 | `mVtxDispStart2` | `f32` |  |  |
| 0xd8 | `mVtxDispScale2` | `f32` |  |  |

## Where the code reads it

- `cDDMaterialCtrl::cShaderDataSdl::getSdlData` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataSdl::setSdlData` (`shared/cDDMaterialCtrl.cpp`)
- `~MtTypedArray` (`shared/cDDMaterialCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
