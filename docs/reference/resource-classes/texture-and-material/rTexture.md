---
status: reconstructed
---

# rTexture

A texture in MT Framework's own container: a 16-byte header of bit fields, spherical-harmonics factors for cube maps, a table of subresource offsets and the mip chains, with pixels block-compressed as in DDS. It is not a DDS file. With 81,927 files it is the most common class of the client.

## At a glance

| | |
| --- | --- |
| Extension | `.tex` |
| Version | `DATA_VERSION` 157, in a 16-bit field of the header with an sRGB flag: 0x2000 \| 157 with sRGB, 0xa000 \| 157 without (`getDataVersion`) |
| DTI id | `0x241f5deb` |
| Base chain | `rTexture : cResource : MtObject` |
| Category | [Texture and material](index.md) |
| Header | `recompilation/src/XFramework/rTexture.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit texture offsets, `pc32`) |
| Files | 81,927 loose files; 81,927 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 81,927 of 81,927 files, after translation |
| Save | 81,927 of 81,927 round-trip through a derived save |
| Status | whole |

## Inner workings

`rTexture::load` (0x11e1ee0, an approximate body that the harness verifies) sizes its reader from `sResource::getRTextureDataReaderBufferSizeByte` and reads:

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

`nativePC/rom/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00_BM.tex` (2,776 bytes): one record. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `Header` | {ArrayCount: 1, Attr: 0, AutoResize: false, Depth: 1, …} |
| `MipLevelOffset` | [40, 2088, 2600, 2728, …] (6) |
| `TextureArray` | [1 entries] |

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

The PC subresource offsets are `u32`; the PS4 load reads `uintptr`, 8 bytes. The host widens the table and moves each offset (`pc32`, `crates/reconstructor-harness/src/pc32/texture.rs`). The PS4 uploads through Gnm (tile modes, `initAs2dArray`), the PC through D3D ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)). The client also holds 12 loose `.dds` files, which no class loads.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00_BM.tex` | 2,776 | `EM/EM010100/effect/mod/cm/m_cm01_00` |
| `nativePC/rom/stage/pd002/pd002_ver2_03/scr/pd/pd002/model/pd002_rock01_NM.tex` | 1,398,168 | `stage/pd002/pd002_ver2_03/scr/pd/pd002/model` |
| `MyRoom.arc:obj\om\om602013\model\om602013_NM` | 72,232 packed, 87,440 unpacked | `nativePC/rom` |
