---
status: reconstructed
---

# rRenderTargetTexture

A texture the game renders into at run time, such as the sky's cube map: the file holds only a texture header that gives the type, size, mip count and format, and whether the size follows the screen *([inferred](../../glossary.md#inferred) from the header's `render_target` and `auto_resize` bits and the file name `DDCube0_CM`)*. Most files are 16 bytes.

## At a glance

| | |
| --- | --- |
| Extension | `.rtex` |
| Version | 0x9e, 158 (the header's version field, after the magic 0x585452, `RTX\0`) |
| [DTI](../../glossary.md#dti) id | `0x7808ea10` |
| [Base chain](../../glossary.md#base-chain) | `rRenderTargetTexture : rTexture : cResource : MtObject` |
| Category | [Texture and material](index.md) |
| Header | [`recompilation/src/XFramework/rRenderTargetTexture.h`](/recompilation/src/XFramework/rRenderTargetTexture.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1,773 loose files; 1,773 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1,773 of 1,773 files |
| Save | 1,772 [round-trip](../../glossary.md#round-trip) through its own save; 1,773 of 1,773 through the derived save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rRenderTargetTexture::load` (0x11ddb60, an [approximate body](../../glossary.md#approximate-body) that the [harness](../../glossary.md#harness) verifies) reads the 16-byte [rTexture](rTexture.md) `HEADER` and checks the magic, version 0x9e and the `render_target` bit. Then:

- With `auto_resize`, the stored width and height are fractions of 4,096 of the screen size, and the load scales them to `sRender`'s screen.
- Otherwise it keeps the stored size and halves it, one mip level at a time, until it fits the screen.

It ends in `createRenderTarget` with the type, the size, the level count, the format and the resize flag. `rRenderTargetTexture::save` (0x11dde30, approximate, [harness-verified](../../glossary.md#harness-verified)) writes the header back.

## Sample values

`nativePC/rom/EM/EM010100/scr/sky/DDCube0_CM.rtex` (16 bytes): 1 record in the extractor's `Header` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `ArrayCount` | 6 |
| `Attr` | 0 |
| `AutoResize` | false |
| `Depth` | 0 |
| `Format` | 39 |
| `FormatName` | "FORMAT_B8G8R8A8_UNORM" |
| `HasSphericalHarmonicsFactors` | true |
| `Height` | 32 |

The first 8 of 17 members.

## Data model

A render target described by a texture header alone: its size, absolute or a fraction of the screen, and its format. It holds no data of its own beyond the header.

<!-- data-model:generated begin -->
The classes `rRenderTargetTexture` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rRenderTargetTexture.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rRenderTargetTexture::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rRenderTargetTexture`

No data members.

### Nested types

#### `rRenderTargetTexture::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `rEffect2D::setupResourceInfo` (`recompilation/src/XFramework/rEffect2D.cpp`)
- `sEnvMapManager::cManageEnvMapBase::setRenderTargetTexture` (`recompilation/src/DD_ONLINE/prog/sEnvMapManager.cpp`)
- `sOmManager::cClanEmblemTextureCtrl::setup` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- `sWeatherManager::releaseEnvMapTexture` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::setupEnvMapTexture` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rRenderTargetTexture`, which the export leaves out
- `uDPEnvMap::setCubeMap` (`recompilation/src/XFramework/uDPEnvMap.cpp`)
- `uDPEnvMap::setup` (`recompilation/src/XFramework/uDPEnvMap.cpp`)
- `uEnvMap::setCubeMap` (`recompilation/src/XFramework/uEnvMap.cpp`)
- `uEnvMap::setup` (`recompilation/src/XFramework/uEnvMap.cpp`)
- `uGUIArisenCard::initMockup` (`recompilation/src/DD_ONLINE/prog/uGUIArisenCard.cpp`)
- `uGUIPawnReview::initMockUp` (`recompilation/src/DD_ONLINE/prog/uGUIPawnReview.cpp`)
- `uGUIPopDetail01::initMockUp` (`recompilation/src/DD_ONLINE/prog/uGUIPopDetail01.cpp`)
- `uMirror::getRenderTargetTexture` (`recompilation/src/XFramework/uMirror.cpp`)
- `uMirror::setRenderTargetTexture` (`recompilation/src/XFramework/uMirror.cpp`)
- `uMovie::setRenderTarget` (`recompilation/src/XFramework/uMovie.cpp`)
- `uMovieExt::setup` (`recompilation/src/DD_ONLINE/prog/uMovieExt.cpp`)
- `uProjectionEffect::setRTTexture` (`recompilation/src/XFramework/uProjectionEffect.cpp`)
- `uReflectionMap::setReflectionMap` (`recompilation/src/XFramework/uReflectionMap.cpp`)
- `uScreenSpace::createDepth` (`recompilation/src/XFramework/uScreenSpace.cpp`)
- `uScreenSpace::setRenderTarget` (`recompilation/src/XFramework/uScreenSpace.cpp`)
- `uUIMockUp::setRenderTargetTexture` (`recompilation/src/DD_ONLINE/prog/uUIMockUp.cpp`)
- `uVtxDisplacementCtrl::setRTTexture` (`recompilation/src/XFramework/uVtxDisplacementCtrl.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 1,773 records in 1,773 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1,773 | 1,773 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/wp/wp#/scr/sky/*.rtex` | 451 | 451 |
| `nativePC/rom/EM/EM#/scr/sky/*.rtex` | 254 | 254 |
| `nativePC/rom/armor/ah#_#/scr/sky/*.rtex` | 172 | 172 |
| `nativePC/rom/armor/ab#_#/scr/sky/*.rtex` | 161 | 161 |
| `nativePC/rom/armor/al#_#/scr/sky/*.rtex` | 148 | 148 |
| `nativePC/rom/armor/aa#_#/scr/sky/*.rtex` | 144 | 144 |
| `nativePC/rom/stage/st#/st#/scr/sky/*.rtex` | 70 | 70 |
| `nativePC/rom/event/st#/st#ev#/scr/sky/*.rtex` | 49 | 49 |
| `nativePC/rom/armor/ac#_#/scr/sky/*.rtex` | 42 | 42 |
| `nativePC/rom/armor/wb#_#/scr/sky/*.rtex` | 37 | 37 |

And 47 patterns more.

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Header.ArrayCount` |  | 1,773 | 2 | `1` | `6` | `6` (1,740), `1` (33) |
| `Header.Attr` |  | 1,773 | 1 | `0` | `0` | `0` (1,773) |
| `Header.AutoResize` |  | 1,773 | 1 |  |  | `false` (1,773) |
| `Header.Depth` |  | 1,773 | 1 | `0` | `0` | `0` (1,773) |
| `Header.Format` |  | 1,773 | 2 | `39` | `40` | `39` (1,754), `40` (19) |
| `Header.FormatName` |  | 1,773 | 2 |  |  | `"FORMAT_B8G8R8A8_UNORM"` (1,754), `"FORMAT_B8G8R8A8_UNORM_SRGB"` (19) |
| `Header.HasSphericalHarmonicsFactors` |  | 1,773 | 2 |  |  | `true` (1,740), `false` (33) |
| `Header.Height` |  | 1,773 | 5 | `32` | `1024` | `32` (1,740), `720` (16), `512` (12) |
| `Header.LevelCount` |  | 1,773 | 1 | `1` | `1` | `1` (1,773) |
| `Header.MipLevelCount` |  | 1,773 | 2 | `1` | `6` | `6` (1,740), `1` (33) |
| `Header.PitchOrLinearSize` |  | 1,773 | 1 | `0` | `0` | `0` (1,773) |
| `Header.Prebias` |  | 1,773 | 1 | `0` | `0` | `0` (1,773) |
| `Header.RenderTarget` |  | 1,773 | 1 |  |  | `true` (1,773) |
| `Header.Type` |  | 1,773 | 2 | `2` | `6` | `6` (1,740), `2` (33) |
| `Header.TypeName` |  | 1,773 | 2 |  |  | `"TEXTURE_TYPE_CUBE"` (1,740), `"TEXTURE_TYPE_2D"` (33) |
| `Header.UseVtf` |  | 1,773 | 1 |  |  | `false` (1,773) |
| `Header.Width` |  | 1,773 | 6 | `32` | `2048` | `32` (1,740), `1280` (16), `256` (7) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `RenderTargetTexture` | 1,773 |
| `TextureHeader` | 1,773 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/scr/sky/DDCube0_CM.rtex`.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-rendertargettexture.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rMaterial](rMaterial.md) | 2 paths and 2 DTI ids in 2 of 24 sampled files; 2,449 on the harness |
| loaded by | [rEffect2D](../effect/rEffect2D.md) | member `rEffect2D::mpRTTexture[3]` @0x98, created in `setupResourceInfo` |
| loaded by | [rEffectList](../effect/rEffectList.md) | created in `ResourceInfo::createTexture` |
| loaded by | [rGUI](../gui-and-text/rGUI.md) | created in `rGUI::setData` |
| held by | [rArchive](../archive-and-container/rArchive.md) | `MyRoom.arc`, `character_edit.arc`, the `EM`, `armor`, `om` and [stage](../../glossary.md#stage) archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/scr/sky/DDCube0_CM.rtex` | 16 | `EM/EM010100/scr/sky` |
| `nativePC/rom/armor/ac260003_01/scr/sky/DDCube0_CM.rtex` | 16 | `armor/ac260003_01/scr/sky` |
| `MyRoom.arc:scr\sky\DDCube0_CM` | 24 packed, 16 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/scr/sky/DDCube0_CM.rtex.json`](/client/02030004-v2/EM/EM010100/scr/sky/DDCube0_CM.rtex.json).
