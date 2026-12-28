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
| 0x8 | `mObjectNum` | `u32` |  | How many draw objects are registered. |
| 0x10 | `mpObjects` | `const nDraw::OBJECT* *` |  | The draw objects. |
| 0x18 | `mObjectInfos` | `const nDraw::OBJECT_INFO*` |  | Their descriptions. |
| 0x20 | `mDefaultStates` | `const nDraw::SHADER_STATE*` |  | The default shader states. |
| 0x28 | `mpBuffer` | `u8*` |  | The command buffer. |
| 0x30 | `mpBufferEnd` | `u8*` |  | Its end. |
| 0x38 | `mpVBuffer` | `u8*` |  | The vertex buffer for immediate geometry. |
| 0x40 | `mpVBufferTop` | `u8*` |  | Its next free byte. |
| 0x48 | `mpVBufferEnd` | `u8*` |  | Its end. |
| 0x50 | `mpIBuffer` | `u16*` |  | The index buffer for immediate geometry. |
| 0x58 | `mpIBufferTop` | `u16*` |  | Its next free index. |
| 0x60 | `mpIBufferEnd` | `u16*` |  | Its end. |
| 0x68 | `mTags` | `cDraw::TAG*` |  | The sort tags of the frame's draws. |
| 0x70 | `mTagNum` | `u32` |  | How many tags are used. |
| 0x74 | `mMaxTag` | `u32` |  | How many fit. |
| 0x78 | `mTagSize` | `u32` |  | The size of a tag. |
| 0x80 | `mTempTags` | `cDraw::TAG*` |  | Work space for sorting the tags. |
| 0x88 | `mJobThreadIndex` | `u32` |  | The job thread that builds the commands. |
| 0x8c | `mES` | `u32` |  | The entry state, an `ENTRY_STATE` mask. |
| 0x90 | `mDrawTagPt` | `u32` |  | The current draw tag. |
| 0x94 | `mMaterialTagPt` | `u32` |  | The current material tag. |
| 0x98 | `mMaterialPass` | `u32` |  | The material pass being drawn. |
| 0x9c | `mStateCuePt` | `u32` |  | The next free state cue. |
| 0xa0 | `mCacheTag` | `u32` |  | The cached tag *(inferred: the name)*. |
| 0xa4 | `mCachePt` | `u32` |  | The cache position *(inferred: the name)*. |
| 0xa8 | `mpMaterial` | `nDraw::Material*` |  | The current material. |
| 0xb0 | `mGStateUP` | `cDraw::GEOM_STATE` | 72 | The geometry state for user-pointer draws *(inferred: `UP`)*. |
| 0xf8 | `mVertexStartUP` | `u32` |  | The first vertex of such a draw. |
| 0x100 | `mpGStateUP` | `cDraw::GEOM_STATE*` |  | The geometry state in use. |
| 0x108 | `mContext` | `cDraw::CONTEXT` | 66080 | The current draw context. |
| 0x10328 | `mContextStack` | `cDraw::CONTEXT[5]` | 330400 | Five saved contexts. |
| 0x60dc8 | `mBranchStack` | `cDraw::BRANCH_STATE[5]` | 80 | Five saved branch states. |
| 0x60e18 | `mStackPt` | `u32` |  | The depth of those stacks. |
| 0x60e20 | `mpBranches` | `cDraw::CMD_BRANCH* [1024]` |  | Up to 1,024 command branches. |
| 0x62e20 | `mBranchNum` | `u32` |  | How many are used. |
| 0x62e28 | `mStateCue` | `cDraw::STATE_CUE[8192]` | 196608 | Up to 8,192 queued state changes. |
| 0x92e28 | `mTotalTagNum` | `u32` |  | All tags of the frame. |

## Enums

### `cDraw::ENTRY_STATE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ES_CONSTANT_SET` | 2 | Shader constants are being set *(inferred: the name)*. |
| `ES_IMMEDIATE_SET` | 4 | Immediate geometry is being set *(inferred: the name)*. |
| `ES_DRAW` | 8 | A draw is open *(inferred: the name)*. |
| `ES_DRAW_CANCEL` | 16 | The draw is cancelled *(inferred: the name)*. |
| `ES_MATERIAL` | 32 | A material is set *(inferred: the name)*. |
| `ES_MATERIAL_CANCEL` | 64 | The material is cancelled *(inferred: the name)*. |
| `ES_MATERIAL_MULTIPASS` | 128 | The material draws in several passes *(inferred: the name)*. |
| `ES_COMMAND_CACHE` | 256 | Commands go to the cache *(inferred: the name)*. |
| `ES_STATE_DISABLE` | 30 | The mask of the states that turn drawing off (2, 4, 8, 16). |

## Values

The reconstruction's own `load` ran over 429 files of the resource classes that hold `cDraw`; no value of `cDraw` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cBakeModel::callDrawPrimWrapper` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModel::drawIndexedPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModel::issueBakedModel` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModel::issueBakingModel` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModel::setTransparencySortPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::callDrawPrimWrapper` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::drawIndexedPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::issueBakedSoftModel` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::resetSoftBodyStream` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::setTransparencySortPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cConeVolume::draw` (`recompilation/src/XFramework/cLightVolume.cpp`)
- `cGUIFontFilterGradationOverlay::beginDraw` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterGradationOverlay::executeDrawLine` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterTextureBlend::beginDraw` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterTextureBlend::executeDrawLine` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIInstMessage::executeDraw` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIObjFreePolygonDDO::draw` (`recompilation/src/DD_ONLINE/prog/cGUIObjFreePolygonDDO.cpp`)
- `cGUIObjMessage::executeDraw` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObjTextureSet::draw` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cInstancingCulling::begin` (`recompilation/src/XFramework/cInstancing.cpp`)
- `cInstancingCulling::beginRecord` (`recompilation/src/XFramework/cInstancing.cpp`)
- `cInstancingCulling::culling` (`recompilation/src/XFramework/cInstancing.cpp`)
- `cInstancingCulling::drawBillboard` (`recompilation/src/XFramework/cInstancing.cpp`)
- `cInstancingCulling::drawInstance` (`recompilation/src/XFramework/cInstancing.cpp`)
- `cInstancingCulling::end` (`recompilation/src/XFramework/cInstancing.cpp`)
- and 676 more

## Related

- Base: `MtObject`
- The resource class: [`rGrass`](../../resource-classes/stage-and-map/rGrass.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGrass`](../../resource-classes/stage-and-map/rGrass.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100_22/scr/fd/model/grass/ja011_00.grs.json`](/client/02030004-v2/stage/st0100/st0100_22/scr/fd/model/grass/ja011_00.grs.json).
