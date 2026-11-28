# `cDraw`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDraw : MtObject` |
| Size | 601648 bytes (0x92e30), a class |
| Header | `recompilation/src/XFramework/cDraw.h` |
| Reached from | [`rGrass`](../../resource-classes/stage-and-map/rGrass.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mObjectNum` | `u32` |  |  |
| 0x10 | `mpObjects` | `const nDraw::OBJECT* *` |  |  |
| 0x18 | `mObjectInfos` | `const nDraw::OBJECT_INFO*` |  |  |
| 0x20 | `mDefaultStates` | `const nDraw::SHADER_STATE*` |  |  |
| 0x28 | `mpBuffer` | `u8*` |  |  |
| 0x30 | `mpBufferEnd` | `u8*` |  |  |
| 0x38 | `mpVBuffer` | `u8*` |  |  |
| 0x40 | `mpVBufferTop` | `u8*` |  |  |
| 0x48 | `mpVBufferEnd` | `u8*` |  |  |
| 0x50 | `mpIBuffer` | `u16*` |  |  |
| 0x58 | `mpIBufferTop` | `u16*` |  |  |
| 0x60 | `mpIBufferEnd` | `u16*` |  |  |
| 0x68 | `mTags` | `cDraw::TAG*` |  |  |
| 0x70 | `mTagNum` | `u32` |  |  |
| 0x74 | `mMaxTag` | `u32` |  |  |
| 0x78 | `mTagSize` | `u32` |  |  |
| 0x80 | `mTempTags` | `cDraw::TAG*` |  |  |
| 0x88 | `mJobThreadIndex` | `u32` |  |  |
| 0x8c | `mES` | `u32` |  |  |
| 0x90 | `mDrawTagPt` | `u32` |  |  |
| 0x94 | `mMaterialTagPt` | `u32` |  |  |
| 0x98 | `mMaterialPass` | `u32` |  |  |
| 0x9c | `mStateCuePt` | `u32` |  |  |
| 0xa0 | `mCacheTag` | `u32` |  |  |
| 0xa4 | `mCachePt` | `u32` |  |  |
| 0xa8 | `mpMaterial` | `nDraw::Material*` |  |  |
| 0xb0 | `mGStateUP` | `cDraw::GEOM_STATE` | 72 |  |
| 0xf8 | `mVertexStartUP` | `u32` |  |  |
| 0x100 | `mpGStateUP` | `cDraw::GEOM_STATE*` |  |  |
| 0x108 | `mContext` | `cDraw::CONTEXT` | 66080 |  |
| 0x10328 | `mContextStack` | `cDraw::CONTEXT[5]` | 330400 |  |
| 0x60dc8 | `mBranchStack` | `cDraw::BRANCH_STATE[5]` | 80 |  |
| 0x60e18 | `mStackPt` | `u32` |  |  |
| 0x60e20 | `mpBranches` | `cDraw::CMD_BRANCH* [1024]` |  |  |
| 0x62e20 | `mBranchNum` | `u32` |  |  |
| 0x62e28 | `mStateCue` | `cDraw::STATE_CUE[8192]` | 196608 |  |
| 0x92e28 | `mTotalTagNum` | `u32` |  |  |

## Enums

### `cDraw::ENTRY_STATE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ES_CONSTANT_SET` | 2 |  |
| `ES_IMMEDIATE_SET` | 4 |  |
| `ES_DRAW` | 8 |  |
| `ES_DRAW_CANCEL` | 16 |  |
| `ES_MATERIAL` | 32 |  |
| `ES_MATERIAL_CANCEL` | 64 |  |
| `ES_MATERIAL_MULTIPASS` | 128 |  |
| `ES_COMMAND_CACHE` | 256 |  |
| `ES_STATE_DISABLE` | 30 |  |

## Where the code reads it

- `cBakeModel::callDrawPrimWrapper` (`shared/cBakeModel.cpp`)
- `cBakeModel::drawIndexedPolymorphic` (`shared/cBakeModel.cpp`)
- `cBakeModel::issueBakedModel` (`shared/cBakeModel.cpp`)
- `cBakeModel::issueBakingModel` (`shared/cBakeModel.cpp`)
- `cBakeModel::setTransparencySortPolymorphic` (`shared/cBakeModel.cpp`)
- `cBakeModelEx::callDrawPrimWrapper` (`shared/cBakeModel.cpp`)
- `cBakeModelEx::drawIndexedPolymorphic` (`shared/cBakeModel.cpp`)
- `cBakeModelEx::issueBakedSoftModel` (`shared/cBakeModel.cpp`)
- `cBakeModelEx::resetSoftBodyStream` (`shared/cBakeModel.cpp`)
- `cBakeModelEx::setTransparencySortPolymorphic` (`shared/cBakeModel.cpp`)
- `cInstancingCulling::begin` (`shared/cInstancing.cpp`)
- `cInstancingCulling::beginRecord` (`shared/cInstancing.cpp`)
- `cInstancingCulling::culling` (`shared/cInstancing.cpp`)
- `cInstancingCulling::drawBillboard` (`shared/cInstancing.cpp`)
- `cInstancingCulling::drawInstance` (`shared/cInstancing.cpp`)
- `cInstancingCulling::end` (`shared/cInstancing.cpp`)
- `cInstancingCulling::endRecord` (`shared/cInstancing.cpp`)
- `cInstancingDynamic::culling` (`shared/cInstancing.cpp`)
- `cInstancingDynamic::getInstancingSize` (`shared/cInstancing.cpp`)
- `cLightVolume::draw` (`shared/cLightVolume.cpp`)
- `cLightVolume::isCulling` (`shared/cLightVolume.cpp`)
- `cParticle2DGenerator::draw` (`shared/cParticle2D.cpp`)
- `cParticle2DGenerator::drawParticleLineLoop` (`shared/cParticle2D.cpp`)
- `cParticle2DGenerator::drawParticleModelLoop` (`shared/cParticle2D.cpp`)
- `cParticle2DGenerator::drawParticlePolylineLoop` (`shared/cParticle2D.cpp`)
- and 354 more

## Related

- Base: `MtObject`
- The resource: [`rGrass`](../../resource-classes/stage-and-map/rGrass.md)

<!-- data-model:generated end -->
