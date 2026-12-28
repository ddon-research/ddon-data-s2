---
status: reconstructed
---

# rGrass

A [stage](../../glossary.md#stage)'s grass: a vertex buffer of grass blades split into clusters with bounding boxes, and the settings that give each kind its textures and wind response *(the framework's class; [inferred](../../glossary.md#inferred) from the members `mClusters`, `mWindDirection` and `cSetting::mpAlbedoMap`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.grs` |
| Version | `DATA_VERSION` 4048 (`u16` at 0x4, after a `u32` magic) |
| [DTI](../../glossary.md#dti) id | `0x2739b57c` |
| [Base chain](../../glossary.md#base-chain) | `rGrass : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/XFramework/rGrass.h`](/recompilation/src/XFramework/rGrass.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 429 loose files; 429 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 429 of 429 files |
| Save | own 429 of 429 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGrass::load` (0x11c7fe0, a [harness-verified body](../../glossary.md#harness-verified)) reads through an `MtDataReader` whose buffer is the smaller of the file and `sResource::getRGrassDataReaderBufferSizeByte()`:

1. `HEADER`: `u32` `magic`, `u16` `version`, `u16` `dummy`. The load continues only when magic and version equal the class's own.
2. `mUseComp` (`bool`), `mGrassType`, `mVertexCount`, `mVertexStride` (`u32`), `mMaxLength` (`f32`).
3. `mVertexCount × mVertexStride` bytes of vertices, copied into an `nDraw::VertexBuffer`.
4. A `u32` cluster count, then each `cCluster` by its own `load`: index and vertex counts, distance, dequantization scale and offset, wind directions (`mWindDirection[2][8]`). Each cluster is entered into a spatial tree (`mCluster`, built with 128) with its box grown by `mMaxLength`.
5. A `u32` count, then that many `cSetting` records, each by `cSetting::load`, which creates its textures by DTI id (`mpAlbedoMap` and others).

`rGrass::save` (0x11c7d60, a recorded body) writes the file back.

## Data model

Grass holds a stage's grass: up to eight grass kinds (textures, colours, size and how blades bend in the wind) and clusters of compressed blade vertices, sorted into a tree of boxes so the renderer can skip clusters out of sight. Blades are drawn as quads or as bending chains (`GRASSTYPE`). [rStageInfo](rStageInfo.md) sets how far grass is drawn.

<!-- data-model:generated begin -->
The classes `rGrass` holds its data in: 13 types with 88 fields; of the types, its own code names 8 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rGrass.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cDraw`](../../data-classes/stage-and-map/cDraw.md) | The renderer the grass draws through; not file data. | `MtObject` | 37 |
| `rGrass::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rGrass::cChainGrass` | A bend of the chain grass: power, angle and direction. | `MtObject` | 3 |
| `rGrass::cChainGrass::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rGrass::cCluster` | A patch of grass blades: its vertices, its distance band and the wind on it. | `MtObject` | 9 |
| `rGrass::cCluster::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rGrass::cSetting` | One grass kind's look: textures, colours, size and how it bends. | `MtObject` | 23 |
| `rGrass::cSetting::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rGrass`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mHeader` | `rGrass::HEADER` | 8 | The header: magic, version, padding. |
| 0x78 | `mCluster` | `cTree<rGrass::cCluster>` | 56 | A tree over the clusters' boxes, for culling *(inferred: the types)*. |
| 0xb0 | `mParams` | `MtArray` | 32 | The tree's node parameters. |
| 0xd0 | `mClusters` | `MtArray` | 32 | The clusters. |
| 0xf0 | `mpNativeClusters` | `rGrass::cCluster*` |  | The clusters as read from the file. |
| 0xf8 | `mUseComp` | `bool` |  | The vertices are compressed (dequantised by the cluster's scale and offset) *(inferred: the names)*. |
| 0xfc | `mVertexCount` | `u32` |  | `rGrass`: all vertices; a cluster: its own. |
| 0x100 | `mVertexStride` | `u32` |  | The bytes per vertex. |
| 0x104 | `mGrassType` | `u32` |  | A `GRASSTYPE`: quads or chains. |
| 0x108 | `mMaxLength` | `f32` |  | The longest blade *(inferred: the name)*. |
| 0x110 | `mpVertexBuffer` | `nDraw::VertexBuffer*` |  | The vertex buffer for drawing. |
| 0x120 | `mSettingList` | `rGrass::cSetting[8]` | 10496 | Up to eight grass kinds. |

### Nested types

#### `rGrass::HEADER`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The file's magic. |
| 0x4 | `version` | `u16` |  | The format version. |
| 0x6 | `dummy` | `u16` |  | Padding. |

#### `rGrass::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGrass::cChainGrass`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPower` | `f32` |  | How strongly it bends. |
| 0xc | `mTheta` | `f32` |  | The bend's angle. |
| 0x10 | `mDirection` | `MtVector3` | 16 | The bend's direction. |

#### `rGrass::cChainGrass::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGrass::cCluster`

A class of 336 bytes (0x150); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIndexCount` | `u32` |  | The cluster's indices. |
| 0xc | `mVertexCount` | `u32` |  | `rGrass`: all vertices; a cluster: its own. |
| 0x10 | `mDistance` | `f32` |  | The distance band it belongs to *(inferred: the name)*. |
| 0x20 | `mDequantizationCoordScale` | `MtVector4` | 16 | The scale that turns its compressed coordinates back into positions. |
| 0x30 | `mDequantizationCoordOffset` | `MtVector4` | 16 | The offset of that conversion. |
| 0x40 | `mWindDirection` | `MtVector4[2][8]` | 256 | The wind directions, two by eight *(inferred: per kind)*. |
| 0x140 | `mGlobalRing` | `u8` |  | The ring of the global grid it sits in *(inferred: the name)*. |
| 0x144 | `mVertexBase` | `s32` |  | Its first vertex in the buffer. |
| 0x148 | `mVertexStride` | `u32` |  | The bytes per vertex. |

#### `rGrass::cCluster::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGrass::cSetting`

A class of 1312 bytes (0x520); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRatio` | `f32` |  | How much of this kind is drawn *(inferred: the name)*. |
| 0xc | `mCurveBeginValue` | `f32` |  | The weight curve's start value. |
| 0x10 | `mCurveEndValue` | `f32` |  | Its end value. |
| 0x20 | `mChainGrassParams` | `rGrass::cChainGrass[2]` | 64 | Two bends of the chain grass. |
| 0x60 | `mGlobalWindParam` | `MtVector4` | 16 | The wind parameters. |
| 0x70 | `mColorOffset` | `MtVector4` | 16 | A colour offset. |
| 0x80 | `mColorScale` | `MtVector4` | 16 | A colour scale. |
| 0x90 | `mChain` | `rGrass::cSetting::CBGrassChain` | 1024 | The chain's shader constants: 16 points with normals, tangents and texture coordinates. |
| 0x490 | `mChainGrass` | `MtVector4*` |  | The chain's points. |
| 0x498 | `mChainGrassNormal` | `MtVector3*` |  | The chain's normals. |
| 0x4a0 | `mChainGrassTangent` | `MtVector3*` |  | The chain's tangents. |
| 0x4a8 | `mWeightCurve` | `MtHermiteCurve` | 64 | How the bend's weight runs along the blade. |
| 0x4e8 | `mpAlbedoMap` | `rTexture*` |  | The blade's colour texture. |
| 0x4f0 | `mpMaskMap` | `rTexture*` |  | Its mask texture. |
| 0x4f8 | `mpNormalMap` | `rTexture*` |  | Its normal map. |
| 0x500 | `mSpecularPower` | `f32` |  | Its specular power. |
| 0x504 | `mTranslucent` | `f32` |  | How much light passes through it. |
| 0x508 | `mScale` | `f32` |  | Its size. |
| 0x50c | `mAspect` | `f32` |  | Its width to height. |
| 0x510 | `mBegin` | `f32` |  | Where the blade starts *(inferred: the name)*. |
| 0x514 | `mWidth` | `f32` |  | Its width. |
| 0x518 | `mColorOne` | `MtColor` | 4 | The first colour. |
| 0x51c | `mColorTwo` | `MtColor` | 4 | The second colour. |

#### `rGrass::cSetting::CBGrassChain`

A struct of 1024 bytes (0x400); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `chain` | `MtVector4[16]` | 256 | The 16 chain points. |
| 0x100 | `normal` | `MtVector3[16]` | 256 | Their normals. |
| 0x200 | `tangent` | `MtVector3[16]` | 256 | Their tangents. |
| 0x300 | `uv` | `MtVector4[16]` | 256 | Their texture coordinates. |

#### `rGrass::cSetting::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cDraw` | 37 | 601648 | [`cDraw`](../../data-classes/stage-and-map/cDraw.md) |
| `cNodeParam<rGrass::cCluster>` | 3 | 64 | [`cNodeParam<rGrass::cCluster>`](../../data-classes/stage-and-map/cNodeParam-rGrass.cCluster.md) |
| `cTree<rGrass::cCluster>` | 3 | 56 | [`cTree<rGrass::cCluster>`](../../data-classes/stage-and-map/cTree-rGrass.cCluster.md) |
| `cTree<rGrass::cCluster>::cNode` | 3 | 32 | [`cTree<rGrass::cCluster>::cNode`](../../data-classes/stage-and-map/cTree-rGrass.cCluster.cNode.md) |

### Enums

#### `rGrass::GRASSTYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `GT_QUAD` | 0 | Blades drawn as quads. |
| `GT_CHAIN` | 1 | Blades drawn as bending chains. |
| `GT_MAX` | 2 | The count of kinds. |

### Other resources it names

- [`rTexture`](../texture-and-material/rTexture.md)

### Readers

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
- and 678 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 429 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-grass.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rTexture](../texture-and-material/rTexture.md) | `cSetting::load` creates it (0x11c87d0); member `cSetting::mpAlbedoMap`; 63 paths and 8 DTI ids in 24 of 24 sampled files |
| held by | [rStageInfo](rStageInfo.md) | inner resource (69 loaded on the [harness](../../glossary.md#harness)) |
| held by | [rScheduler](../event-and-camera/rScheduler.md) | inner resource (429 loaded on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100_22/scr/fd/model/grass/ja011_00.grs` | 43,850 | `stage/st0100/st0100_22/scr/fd/model/grass` |
| `nativePC/rom/stage/pd002/pd002_ver2_14/scr/pd/pd002/model/grass/pd002_01_00.grs` | 93,355 | `stage/pd002/pd002_ver2_14/scr/pd/pd002/model/grass` |
| `stage/edit/character_edit_000.arc:scr\lb\lb001\model\grass\lb001_00` | 4,040 packed, 14,171 unpacked | `nativePC/rom/stage/edit` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100_22/scr/fd/model/grass/ja011_00.grs.json`](/client/02030004-v2/stage/st0100/st0100_22/scr/fd/model/grass/ja011_00.grs.json).
