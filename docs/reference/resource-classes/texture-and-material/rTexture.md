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
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 81,927 of 81,927 files, after translation |
| Save | 81,927 of 81,927 [round-trip](../../glossary.md#round-trip) through a derived save |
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
The classes `rTexture` holds its data in, from the DWARF layout records: 3 types with 17 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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
| 0xe0 | `mpTexture` | `nDraw::Texture*` |  | The texture on the GPU. *(read: `load`)* |
| 0xe8 | `mOrgInvWidth` | `f32` |  | 1 / the original width. *(inferred: the name)* |
| 0xec | `mOrgInvHeight` | `f32` |  | 1 / the original height. *(inferred: the name)* |
| 0xf0 | `mOrgWidth` | `u32` |  | The width before the mip bias. *(inferred: the name)* |
| 0xf4 | `mOrgHeight` | `u32` |  | The height before the mip bias. *(inferred: the name)* |
| 0xf8 | `mOrgDepth` | `u32` |  | The depth before the mip bias. *(inferred: the name)* |
| 0xfc | `mDetailBias` | `u32` |  | The mip levels skipped, 0 to 5. *(read: `load`)* |
| 0x100 | `mbStream` | `bool` |  | The texture streams in. *(inferred: the name)* |
| 0x104 | `mStreamLv` | `u32` |  | The streamed mip level. *(inferred: the name)* |

### Nested types

#### `rTexture::HEADER`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | 0x584554, `TEX\0`. *(read: `load`)* |
| 0x4 | `version` | `u32` |  | The version, compared with `getDataVersion()`. *(read: `load`)* |
| 0x4 | `attr` | `u32` |  | Attribute bits. *(inferred: the name)* |
| 0x4 | `prebias` | `u32` |  | The mip levels the stored size is shifted by. *(read: `load`)* |
| 0x4 | `type` | `u32` |  | The texture kind (2D, cube `TT_CUBE`, volume). *(read: `load`)* |
| 0x8 | `level_count` | `u32` |  | The mip levels. *(read: `load`)* |
| 0x8 | `width` | `u32` |  | The width, stored shifted right by `prebias`. *(read: `load`)* |
| 0x8 | `height` | `u32` |  | The height, shifted the same. *(read: `load`)* |
| 0xc | `array_count` | `u32` |  | The array layers. *(read: `load`)* |
| 0xc | `format` | `u32` |  | The pixel format. *(inferred: the name)* |
| 0xc | `depth` | `u32` |  | The depth, shifted the same. *(read: `load`)* |
| 0xc | `auto_resize` | `u32` |  | The size follows the screen (render targets). *(read: `rRenderTargetTexture::load`)* |
| 0xc | `render_target` | `u32` |  | The texture is a render target. *(read: `rRenderTargetTexture::load`)* |
| 0xc | `use_vtf` | `u32` |  | The texture is read in the vertex shader. *(inferred: the name)* |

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

- `cCaplinkProfIconLoader::clear` (`shared/uGUICaplinkProfile.cpp`)
- `cCaplinkProfIconLoader::request` (`shared/uGUICaplinkProfile.cpp`)
- `cCaplinkProfIconLoader::update` (`shared/uGUICaplinkProfile.cpp`)
- `cDDMaterialCtrl::cShaderDataStatusAilments::setTextureForMaterial` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataWetOil::setTextureForMaterial` (`shared/cDDMaterialCtrl.cpp`)
- `cGUIObjTextureRef::setReferenceTexture` (`rCharacterEditCameraParam/cGUIObjTextureRef.cpp`)
- `cSwingModel::setDepthBiasTexture` (`shared/cSwing.cpp`)
- `rEffect2D::ResourceInfo::createTexture` (`shared/rEffect2D.cpp`)
- `rEffect2D::setupResourceInfo` (`shared/rEffect2D.cpp`)
- `rEffectList::ResourceInfo::createTexture` (`shared/rEffectList.cpp`)
- `rEffectList::ResourceInfo::getTextureInvH` (`shared/rEffectList.cpp`)
- `rEffectList::ResourceInfo::getTextureInvW` (`shared/rEffectList.cpp`)
- `rGUI::replaceTexture` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `rGUIFont::load` (`shared/rGUIFont.cpp`)
- `rGrass::cSetting::load` (`rGrass/rGrass.cpp`)
- `rGrass::cSetting::setAlbedoTexture` (`rGrass/rGrass.cpp`)
- `rGrass::cSetting::setMaskTexture` (`rGrass/rGrass.cpp`)
- `rGrass::cSetting::setNormalTexture` (`rGrass/rGrass.cpp`)
- `rMaterial::load` (`shared/rMaterial.cpp`)
- `rMaterial::loadEnd` (`shared/rMaterial.cpp`)
- `rRenderTargetTexture::load` (`shared/rRenderTargetTexture.cpp`)
- `rRenderTargetTexture::save` (`shared/rRenderTargetTexture.cpp`)
- `rSky::load` (`shared/rSky.cpp`)
- `rTextureJpeg::MyDTI::newInstance` (`shared/rTextureJpeg.cpp`)
- and 32 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (the reconstruction's own `load`, run over the client's files, stored no record of these files): 81927 records in 81927 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 81927 | 81927 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/om/om#/obj/om/om#/model/*.tex` | 8694 | 8694 |
| `nativePC/rom/stage/pd#/pd#_ver#_#/scr/pd/pd#/model/*.tex` | 7747 | 7747 |
| `nativePC/rom/EM/EM#/effect/mod/cm/m_cm#_#/*.tex` | 5893 | 5893 |
| `nativePC/rom/EM/EM#/effect/tex/cm/*.tex` | 5371 | 5371 |
| `nativePC/rom/EM/EM#/obj/em/em#/model/*.tex` | 4986 | 4986 |
| `nativePC/rom/stage/st#/st#/scr/rm/rm#/model/*.tex` | 4861 | 4861 |
| `nativePC/rom/stage/pd#/pd#_#/scr/pd/pd#/model/*.tex` | 3882 | 3882 |
| `nativePC/rom/wp/wp#/obj/wp/wp#/wp#/model/*.tex` | 2474 | 2474 |
| `nativePC/rom/armor/ab#_#/obj/ab/ab#/model/*.tex` | 2252 | 2252 |
| `nativePC/rom/ui/#_common/Item/ii#/ui/#_common/Item/*.tex` | 1794 | 1794 |

And 709 patterns more.

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Header.ArrayCount` |  | 81927 | 2 | `1` | `6` | `1` (80021), `6` (1906) |
| `Header.Attr` |  | 81927 | 1 | `0` | `0` | `0` (81927) |
| `Header.AutoResize` |  | 81927 | 1 |  |  | `false` (81927) |
| `Header.Depth` |  | 81927 | 1 | `1` | `1` | `1` (81927) |
| `Header.Format` |  | 81927 | 12 | `10` | `43` | `24` (24841), `20` (23223), `31` (18551) |
| `Header.FormatName` |  | 81927 | 12 |  |  | `"FORMAT_BC3_UNORM_SRGB"` (24841), `"FORMAT_BC1_UNORM_SRGB"` (23223), `"FORMAT_BCX_NM2"` (18551) |
| `Header.HasSphericalHarmonicsFactors` |  | 81927 | 2 |  |  | `false` (80021), `true` (1906) |
| `Header.Height` |  | 81927 | 12 | `4` | `2048` | `512` (22469), `1024` (21369), `256` (13878) |
| `Header.LevelCount` |  | 81927 | 11 | `1` | `11` | `10` (27988), `9` (16620), `8` (11777) |
| `Header.MipLevelCount` |  | 81927 | 15 | `1` | `42` | `10` (27988), `9` (16620), `8` (11777) |
| `Header.PitchOrLinearSize` |  | 81927 | 21 | `32` | `4194304` | `524288` (17191), `1048576` (9839), `131072` (8581) |
| `Header.Prebias` |  | 81927 | 3 | `0` | `2` | `0` (81455), `2` (277), `1` (195) |
| `Header.RenderTarget` |  | 81927 | 1 |  |  | `false` (81927) |
| `Header.Type` |  | 81927 | 2 | `2` | `6` | `2` (80021), `6` (1906) |
| `Header.TypeName` |  | 81927 | 2 |  |  | `"TEXTURE_TYPE_2D"` (80021), `"TEXTURE_TYPE_CUBE"` (1906) |
| `Header.UseVtf` |  | 81927 | 1 |  |  | `false` (81927) |
| `Header.Width` |  | 81927 | 11 | `8` | `2048` | `1024` (27074), `512` (17484), `256` (11127) |
| `MipLevelOffset` |  | 81927 | 51 |  |  | `[56, 524344, 655416, 688184, 696376, 698424, …]` (17072), `[56, 1048632, 1310776, 1376312, 1392696, 1396792, …]` (9313), `[52, 131124, 163892, 172084, 174132, 174644, …]` (7651) |
| `TextureArray` |  | 81927 | 15 |  |  | `[[{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":0},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":1},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":2},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":3},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":4},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":5},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":6},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":7},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":8},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":9}]]` (27988), `[[{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":0},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":1},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":2},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":3},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":4},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":5},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":6},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":7},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":8}]]` (16620), `[[{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":0},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":1},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":2},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":3},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":4},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":5},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":6},{"@class":"org.sehkah.ddon.tools.extractor.common.logic.resource.entity.texture.DrawTexture","MipLevel":7}]]` (11777) |
| `SphericalHarmonics.B` |  | 1906 | 10 |  |  | `[1.6258342, -0.7952581, 0.025049955, -0.054146416, 0.08813257, 0.22084521, …]` (808), `[2.0825377, -0.38989365, 0.028622746, -0.095586546, 0.0739564, -0.042336926, …]` (629), `[0.28511885, -0.20286149, -0.07847211, -0.11415835, 0.03441713, 0.07675721, …]` (128) |
| `SphericalHarmonics.G` |  | 1906 | 10 |  |  | `[1.6258342, -0.7952581, 0.025049955, -0.054146416, 0.08813257, 0.22084521, …]` (808), `[1.9299641, -0.38621694, 0.028692901, -0.09735962, 0.073922604, -0.044935457, …]` (629), `[0.28511885, -0.20286149, -0.07847211, -0.11415835, 0.03441713, 0.07675721, …]` (128) |
| `SphericalHarmonics.R` |  | 1906 | 10 |  |  | `[1.6258342, -0.7952581, 0.025049955, -0.054146416, 0.08813257, 0.22084521, …]` (808), `[1.8688352, -0.38494405, 0.02846399, -0.098199174, 0.07374871, -0.046102762, …]` (629), `[0.28511885, -0.20286149, -0.07847211, -0.11415835, 0.03441713, 0.07675721, …]` (128) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `Texture` | 81927 |
| `TextureHeader` | 81927 |
| `TextureSphericalHarmonicsFactor` | 1906 |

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
