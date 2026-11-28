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
| Header | `recompilation/src/XFramework/rRenderTargetTexture.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1,773 loose files; 1,773 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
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
The classes `rRenderTargetTexture` holds its data in, from the DWARF layout records: 1 type with 0 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `rEffect2D::setupResourceInfo` (`shared/rEffect2D.cpp`)
- `sEnvMapManager::cManageEnvMapBase::setRenderTargetTexture` (`rLayout/sEnvMapManager.cpp`)
- `sOmManager::cClanEmblemTextureCtrl::setup` (`shared/sOmManager.cpp`)
- `sWeatherManager::releaseEnvMapTexture` (`rLayout/sWeatherManager.cpp`)
- `save` (`derived/rRenderTargetTexture.save.cpp`)
- `uGUIPawnReview::initMockUp` (`shared/uGUIPawnReview.cpp`)
- `uMovie::setRenderTarget` (`shared/uMovie.cpp`)
- `uScreenSpace::createDepth` (`shared/uScreenSpace.cpp`)
- `uScreenSpace::setRenderTarget` (`shared/uScreenSpace.cpp`)
- `uUIMockUp::setRenderTargetTexture` (`shared/uUIMockUp.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
