# `nGUI::TEXTURE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::TEXTURE` |
| Size | 64 bytes (0x40), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pTexture` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  | The texture's id, which a `PARAM_TYPE_TEXTURE` parameter names (`rGUI::getTextureFromId`). |
| 0x4 | `rtype` | `u32` |  | A bit-field: the texture's kind, an `nGUI::TEXTURE::RTYPE`: a texture file or a render target (`setData` creates an `rRenderTargetTexture` for the second). |
| 0x4 | `resize` | `u32` |  | A bit-field: whether the texture is resized. *(inferred: the name)* |
| 0x8 | `l` | `s32` |  | A bit-field: the left edge of the used rectangle. *(inferred: the name)* |
| 0x8 | `t` | `s32` |  | A bit-field: the top edge. *(inferred: the name)* |
| 0xc | `r` | `s32` |  | A bit-field: the right edge. *(inferred: the name)* |
| 0xc | `b` | `s32` |  | A bit-field: the bottom edge. *(inferred: the name)* |
| 0x10 | `clamp` | `f32[4]` |  | The clamp rectangle in texture coordinates. *(inferred: the name)* |
| 0x20 | `invSize` | `f32[2]` |  | 1 over the texture's width and height. *(inferred: the name)* |
| 0x28 | `pTexture` | `rTexture*` |  | The `rTexture` (or `rRenderTargetTexture`) `setData` creates from the path. |
| 0x30 | `(anonymous)` | `nGUI::TEXTURE::anonymous_type` |  | A union: an offset in the file, the pointer `setData` puts in its place. |
| 0x30 | `pathOffset` | `uintptr` |  | The offset of the texture's path in the string pool, 0xffffffff for none. |
| 0x30 | `path` | `MT_CTSTR` |  | The texture's path. |
| 0x38 | `(anonymous)` | `nGUI::TEXTURE::anonymous_type` |  | A union: an offset in the file, the pointer `setData` puts in its place. |
| 0x38 | `nameOffset` | `uintptr` |  | The offset of the texture's name in the string pool. |
| 0x38 | `pName` | `MT_CTSTR` |  | The texture's name. |

## Enums

### `nGUI::TEXTURE::RTYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RTYPE_TEXTURE` | 0 |  |
| `RTYPE_RENDERTARGET` | 1 |  |
| `RTYPE_NUM` | 2 |  |

## Values

No `nGUI::TEXTURE` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIObjTexture::setTextureId` (`shared/cGUIObject.cpp`)
- `nGUI::Draw::setTexture` (`rCharacterEditCameraParam/nGUIDraw.cpp`)
- `rGUI::clear` (`rGUI/rGUI.cpp`)
- `rGUI::getTextureFromId` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUIPawnReview::initMockUp` (`shared/uGUIPawnReview.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
