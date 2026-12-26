---
status: reconstructed
---

# rTexture

A texture in [MT](../../glossary.md#mt) Framework's own container: a 16-byte header of bit fields, spherical-harmonics factors for cube maps, a table of subresource offsets and the mip chains, with pixels block-compressed as in DDS. It is not a DDS file. With 81,927 files it is the most common class of the client.

## At a glance

| | |
| --- | --- |
| Extension | `.tex` |
| Version | `DATA_VERSION` 157, in a 16-bit field of the header with an sRGB flag: 0x2000 \| 157 with sRGB, 0xa000 \| 157 without (`getDataVersion`) |
| [DTI](../../glossary.md#dti) id | `0x241f5deb` |
| [Base chain](../../glossary.md#base-chain) | `rTexture : cResource : MtObject` |
| Category | [Texture and material](index.md) |
| Header | [`recompilation/src/XFramework/rTexture.h`](/recompilation/src/XFramework/rTexture.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit texture offsets, `pc32`) |
| Files | 81,927 loose files; 81,927 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 81,927 of 81,927 files, after translation |
| Save | derived 81,927 of 81,927 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rTexture::load` (0x11e1ee0, an [approximate body](../../glossary.md#approximate-body) that the [harness](../../glossary.md#harness) verifies) sizes its reader from `sResource::getRTextureDataReaderBufferSizeByte` and reads:

1. The `HEADER` in one block, its magic 0x584554 (`TEX\0`) and its version compared with `getDataVersion()`. The width, height and depth are stored shifted right by `prebias`.
2. For a cube map (`TT_CUBE`), the `SHFACTOR`: 0x6c bytes, nine RGB spherical-harmonics coefficients.
3. `level_count` × `array_count` subresource offsets, each a `uintptr`.
4. A mip bias from the scene's texture detail for this path, the resource's quality and `prebias`, clamped to 0 to 5; the load skips that many of the largest mip levels, then uploads the rest.

The game cannot write these files; the derived save is written by hand.

## Algorithms

| Algorithm | Kind | Where |
| --- | --- | --- |
| The `.tex` container: the 16-byte header (magic `TEX\0`; version 16 bits, attr 8, prebias 4, type 4; level count 6, width 13, height 13; array count 8, format 8, depth 13, auto resize, render target, use VTF), the SH factors for cube maps, the subresource offsets, the mip chains | MT's own | `rTexture::load` (`rTexture.cpp:78`) |
| The pixels: block compression BC1, BC2, BC3, BC5, BC7 as in DDS and DXGI. The format byte is `nDraw::FORMAT_TYPE` (55 values named after DXGI, such as `BC1_UNORM` 19, `BC3_UNORM_SRGB` 24, `BC7_UNORM` 48), plus MT's own `BCX_*` variants (grayscale 25, normal maps NM1 and NM2 30 and 31, NH 37, RGBNL 41, YCCA 42 and 43) | standard, with MT variants | `nDraw::Texture::getGPUFormatType` 0x1163760, which maps them to `sce::Gnm::DataFormat` |

A sample of 4,000 of the PC `.tex` files: magic `TEX\0` and version 0x209d in all 4,000, type 2 (2D) in 3,922 and 6 (cube) in 78, no DDS magic in any.

## Sample values

`nativePC/rom/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00_BM.tex` (2,776 bytes): one record. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `Header` | {ArrayCount: 1, Attr: 0, AutoResize: false, Depth: 1, …} |
| `MipLevelOffset` | [40, 2088, 2600, 2728, …] (6) |
| `TextureArray` | [1 entries] |

## Data model

A texture: a 16-byte header of bit fields (kind, size, format, mip levels), the spherical-harmonics coefficients of a cube map, and the image data by mip level and array layer. The load skips up to five of the largest mip levels for the scene's texture detail, so the size the game keeps can be smaller than the file's; 81,927 files.

<!-- data-model:generated begin -->
The classes `rTexture` holds its data in: 3 types with 17 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rTexture.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rTexture::HEADER` | The 16-byte header of a `.tex` file, bit fields of its kind, size, format and mip count. *(read: `load`)* |  | 14 |
| `rTexture::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rTexture`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mSHFactor` | `rTexture::SHFACTOR` | 108 | The spherical-harmonics coefficients of a cube map. *(read: `load`)* |
| 0xe0 | `mpTexture` | `nDraw::Texture*` |  | *Not in the file:* the texture on the GPU, made from the file's image data and stored by `setHandle`. |
| 0xe8 | `mOrgInvWidth` | `f32` |  | *Not in the file:* 1 / `mOrgWidth`, computed by `load`. |
| 0xec | `mOrgInvHeight` | `f32` |  | *Not in the file:* 1 / `mOrgHeight`, computed by `load`. |
| 0xf0 | `mOrgWidth` | `u32` |  | *Not in the file:* the original width, the header's `width` shifted left by `prebias`, computed by `load`. |
| 0xf4 | `mOrgHeight` | `u32` |  | *Not in the file:* the original height, the header's `height` shifted left by `prebias`, computed by `load`. |
| 0xf8 | `mOrgDepth` | `u32` |  | *Not in the file:* the original depth, the header's `depth` shifted left by `prebias`, computed by `load`. |
| 0xfc | `mDetailBias` | `u32` |  | *Not in the file:* the mip levels skipped, 0 to 5, computed by `load` from the detail setting and the header's `prebias`. |
| 0x100 | `mbStream` | `bool` |  | *Not in the file:* run-time state, the texture streams in. *(inferred: the name)* |
| 0x104 | `mStreamLv` | `u32` |  | *Not in the file:* run-time state, the streamed mip level. *(inferred: the name)* |

### Nested types

#### `rTexture::HEADER`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | 0x584554, `TEX\0`. *(read: `load`)* |
| 0x4, bit 0 | `version` | `u32 : 16` | 16 bits | The version, compared with `getDataVersion()`. *(read: `load`)* |
| 0x4, bit 16 | `attr` | `u32 : 8` | 8 bits | Attribute bits. *(inferred: the name)* |
| 0x4, bit 24 | `prebias` | `u32 : 4` | 4 bits | The mip levels the stored size is shifted by. *(read: `load`)* |
| 0x4, bit 28 | `type` | `u32 : 4` | 4 bits | The texture kind (2D, cube `TT_CUBE`, volume). *(read: `load`)* |
| 0x8, bit 0 | `level_count` | `u32 : 6` | 6 bits | The mip levels. *(read: `load`)* |
| 0x8, bit 6 | `width` | `u32 : 13` | 13 bits | The width, stored shifted right by `prebias`. *(read: `load`)* |
| 0x8, bit 19 | `height` | `u32 : 13` | 13 bits | The height, shifted the same. *(read: `load`)* |
| 0xc, bit 0 | `array_count` | `u32 : 8` | 8 bits | The array layers. *(read: `load`)* |
| 0xc, bit 8 | `format` | `u32 : 8` | 8 bits | The pixel format. *(inferred: the name)* |
| 0xc, bit 16 | `depth` | `u32 : 13` | 13 bits | The depth, shifted the same. *(read: `load`)* |
| 0xc, bit 29 | `auto_resize` | `u32 : 1` | 1 bits | The size follows the screen (render targets). *(read: `rRenderTargetTexture::load`)* |
| 0xc, bit 30 | `render_target` | `u32 : 1` | 1 bits | The texture is a render target. *(read: `rRenderTargetTexture::load`)* |
| 0xc, bit 31 | `use_vtf` | `u32 : 1` | 1 bits | The texture is read in the vertex shader. *(inferred: the name)* |

#### `rTexture::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTexture::SHFACTOR`

A struct of 108 bytes (0x6c); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `r` | `f32[9]` |  | Nine red coefficients. *(read: `load`)* |
| 0x24 | `g` | `f32[9]` |  | Nine green coefficients. *(read: `load`)* |
| 0x48 | `b` | `f32[9]` |  | Nine blue coefficients. *(read: `load`)* |

### Readers

- `cCaplinkProfIconLoader::request` (`recompilation/src/DD_ONLINE/prog/uGUICaplinkProfile.cpp`)
- `cCaplinkProfIconLoader::update` (`recompilation/src/DD_ONLINE/prog/uGUICaplinkProfile.cpp`)
- `cDDMaterialCtrl::cShaderDataStatusAilments::setTextureForMaterial` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWetOil::setTextureForMaterial` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cGUIFontFilterGradationOverlay::setTexture` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterTextureBlend::setTexture` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIObjTextureRef::setReferenceTexture` (`recompilation/src/DD_ONLINE/prog/cGUIObjTextureRef.cpp`)
- `cParticleGenerator::setBaseMap` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGeneratorFilter::updateParticleRadialBlurFilterLoop` (`recompilation/src/XFramework/cParticleGeneratorFilter.cpp`)
- `cSwingModel::setDepthBiasTexture` (`recompilation/src/XFramework/cSwing.cpp`)
- `cpCharacterEdit::setupEyebrow` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setupMakeup` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setupScar` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `nGUI::Draw::setTexture` (`recompilation/src/XFramework/nGUIDraw.cpp`)
- `rEffect2D::ResourceInfo::createTexture` (`recompilation/src/XFramework/rEffect2D.cpp`)
- `rEffect2D::setupResourceInfo` (`recompilation/src/XFramework/rEffect2D.cpp`)
- `rEffectList::ResourceInfo::createTexture` (`recompilation/src/XFramework/rEffectList.cpp`)
- `rEffectList::ResourceInfo::getTextureInvH` (`recompilation/src/XFramework/rEffectList.cpp`)
- `rEffectList::ResourceInfo::getTextureInvW` (`recompilation/src/XFramework/rEffectList.cpp`)
- `rGUI::replaceTexture` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUIFont::load` (`recompilation/src/XFramework/rGUIFont.cpp`)
- `rGrass::cSetting::load` (`recompilation/src/XFramework/rGrass.cpp`)
- `rGrass::cSetting::setAlbedoTexture` (`recompilation/src/XFramework/rGrass.cpp`)
- `rGrass::cSetting::setMaskTexture` (`recompilation/src/XFramework/rGrass.cpp`)
- and 73 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 81,927 records in 81,927 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 81,927 | 81,927 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/om/om#/obj/om/om#/model/*.tex` | 8,694 | 8,694 |
| `nativePC/rom/stage/pd#/pd#_ver#_#/scr/pd/pd#/model/*.tex` | 7,747 | 7,747 |
| `nativePC/rom/EM/EM#/effect/mod/cm/m_cm#_#/*.tex` | 5,893 | 5,893 |
| `nativePC/rom/EM/EM#/effect/tex/cm/*.tex` | 5,371 | 5,371 |
| `nativePC/rom/EM/EM#/obj/em/em#/model/*.tex` | 4,986 | 4,986 |
| `nativePC/rom/stage/st#/st#/scr/rm/rm#/model/*.tex` | 4,861 | 4,861 |
| `nativePC/rom/stage/pd#/pd#_#/scr/pd/pd#/model/*.tex` | 3,882 | 3,882 |
| `nativePC/rom/wp/wp#/obj/wp/wp#/wp#/model/*.tex` | 2,474 | 2,474 |
| `nativePC/rom/armor/ab#_#/obj/ab/ab#/model/*.tex` | 2,252 | 2,252 |
| `nativePC/rom/ui/#_common/Item/ii#/ui/#_common/Item/*.tex` | 1,794 | 1,794 |

And 709 patterns more.

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Header.ArrayCount` |  | 81,927 | 2 | `1` | `6` | `1` (80,021), `6` (1,906) |
| `Header.Attr` |  | 81,927 | 1 | `0` | `0` | `0` (81,927) |
| `Header.AutoResize` |  | 81,927 | 1 |  |  | `false` (81,927) |
| `Header.Depth` |  | 81,927 | 1 | `1` | `1` | `1` (81,927) |
| `Header.Format` |  | 81,927 | 12 | `10` | `43` | `24` (24,841), `20` (23,223), `31` (18,551) |
| `Header.FormatName` |  | 81,927 | 12 |  |  | `"FORMAT_BC3_UNORM_SRGB"` (24,841), `"FORMAT_BC1_UNORM_SRGB"` (23,223), `"FORMAT_BCX_NM2"` (18,551) |
| `Header.HasSphericalHarmonicsFactors` |  | 81,927 | 2 |  |  | `false` (80,021), `true` (1,906) |
| `Header.Height` |  | 81,927 | 12 | `4` | `2048` | `512` (22,469), `1024` (21,369), `256` (13,878) |
| `Header.LevelCount` |  | 81,927 | 11 | `1` | `11` | `10` (27,988), `9` (16,620), `8` (11,777) |
| `Header.MipLevelCount` |  | 81,927 | 15 | `1` | `42` | `10` (27,988), `9` (16,620), `8` (11,777) |
| `Header.PitchOrLinearSize` |  | 81,927 | 21 | `32` | `4194304` | `524288` (17,191), `1048576` (9,839), `131072` (8,581) |
| `Header.Prebias` |  | 81,927 | 3 | `0` | `2` | `0` (81,455), `2` (277), `1` (195) |
| `Header.RenderTarget` |  | 81,927 | 1 |  |  | `false` (81,927) |
| `Header.Type` |  | 81,927 | 2 | `2` | `6` | `2` (80,021), `6` (1,906) |
| `Header.TypeName` |  | 81,927 | 2 |  |  | `"TEXTURE_TYPE_2D"` (80,021), `"TEXTURE_TYPE_CUBE"` (1,906) |
| `Header.UseVtf` |  | 81,927 | 1 |  |  | `false` (81,927) |
| `Header.Width` |  | 81,927 | 11 | `8` | `2048` | `1024` (27,074), `512` (17,484), `256` (11,127) |
| `MipLevelOffset` |  | 81,927 | 51 |  |  | `[56, 524344, 655416, 688184, 696376, 698424, …]` (17,072), `[56, 1048632, 1310776, 1376312, 1392696, 1396792, …]` (9,313), `[52, 131124, 163892, 172084, 174132, 174644, …]` (7,651) |
| `TextureArray` |  | 81,927 | 15 |  |  | `[[{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":0},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":1},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":2},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":3},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":4},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":5},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":6},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":7},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":8},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":9}]]` (27,988), `[[{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":0},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":1},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":2},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":3},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":4},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":5},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":6},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":7},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":8}]]` (16,620), `[[{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":0},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":1},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":2},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":3},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":4},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":5},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":6},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":7}]]` (11,777) |
| `SphericalHarmonics.B` |  | 1,906 | 10 |  |  | `[1.6258342, -0.7952581, 0.025049955, -0.054146416, 0.08813257, 0.22084521, …]` (808), `[2.0825377, -0.38989365, 0.028622746, -0.095586546, 0.0739564, -0.042336926, …]` (629), `[0.28511885, -0.20286149, -0.07847211, -0.11415835, 0.03441713, 0.07675721, …]` (128) |
| `SphericalHarmonics.G` |  | 1,906 | 10 |  |  | `[1.6258342, -0.7952581, 0.025049955, -0.054146416, 0.08813257, 0.22084521, …]` (808), `[1.9299641, -0.38621694, 0.028692901, -0.09735962, 0.073922604, -0.044935457, …]` (629), `[0.28511885, -0.20286149, -0.07847211, -0.11415835, 0.03441713, 0.07675721, …]` (128) |
| `SphericalHarmonics.R` |  | 1,906 | 10 |  |  | `[1.6258342, -0.7952581, 0.025049955, -0.054146416, 0.08813257, 0.22084521, …]` (808), `[1.8688352, -0.38494405, 0.02846399, -0.098199174, 0.07374871, -0.046102762, …]` (629), `[0.28511885, -0.20286149, -0.07847211, -0.11415835, 0.03441713, 0.07675721, …]` (128) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `Texture` | 81,927 |
| `TextureHeader` | 81,927 |
| `TextureSphericalHarmonicsFactor` | 1,906 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00_BM.tex`.

<!-- data-model:statistics end -->

## References

rTexture has 13 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rMaterial](rMaterial.md) | member `rMaterial::TEXTURE_INFO::ptex` @0x8, created in `rMaterial::load` (`shared/rMaterial.cpp:145`); 170 paths and 170 DTI ids in 24 of 24 sampled files; 94,931 on the harness |
| loaded by | [rEffectList](../effect/rEffectList.md) | member `ResourceInfo::mpTexture[3]` @0x8, created in `createTexture`; 162 paths in 23 of 24 files |
| loaded by | [rEffect2D](../effect/rEffect2D.md) | member `mpBackTexture[3]` @0xb8, created in `setupResourceInfo`; 126 paths in 24 of 24 files |
| loaded by | [rGUI](../gui-and-text/rGUI.md) | member `TEXTURE::pTexture` @0x28, created in `rGUI::setData`; 90 paths and 11 DTI ids in 23 of 24 files |
| loaded by | [rGrass](../stage-and-map/rGrass.md) | member `cSetting::mpAlbedoMap` @0x4e8 and two more, created in `cSetting::load`; 63 paths in 24 of 24 files |
| loaded by | [rSky](../stage-and-map/rSky.md) | member `rSky::mpSunTexture` @0xd0, created in `rSky::load`; 48 paths in 24 of 24 files |
| loaded by | [rWeatherStageInfo](../stage-and-map/rWeatherStageInfo.md) | member `mpStarTex` @0x90; 24 paths in 24 of 24 files |
| loaded by | [rGUIFont](../gui-and-text/rGUIFont.md) | member `mpLayoutTexture` @0xb0, created in `rGUIFont::load` |
| named by | [rTexDetailEdit](rTexDetailEdit.md) | 18 paths in its one file |
| named by | [rCharacterEditTexturePalette](../game-data-tables/rCharacterEditTexturePalette.md) | 186 DTI ids in 7 of 7 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | almost every archive |

## Layout differences

The PC subresource offsets are `u32`; the PS4 load reads `uintptr`, 8 bytes. The host widens the table and moves each offset (its PC-to-PS4 translation). The PS4 uploads through Gnm (tile modes, `initAs2dArray`), the PC through D3D ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)). The client also holds 12 loose `.dds` files, which no class loads.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00_BM.tex` | 2,776 | `EM/EM010100/effect/mod/cm/m_cm01_00` |
| `nativePC/rom/stage/pd002/pd002_ver2_03/scr/pd/pd002/model/pd002_rock01_NM.tex` | 1,398,168 | `stage/pd002/pd002_ver2_03/scr/pd/pd002/model` |
| `MyRoom.arc:obj\om\om602013\model\om602013_NM` | 72,232 packed, 87,440 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00_BM.tex.json`](/client/02030004-v2/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00_BM.tex.json).
