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
| 0x4, bit 0 | `rtype` | `u32 : 2` | 2 bits | A bit-field: the texture's kind, an `nGUI::TEXTURE::RTYPE`: a texture file or a render target (`setData` creates an `rRenderTargetTexture` for the second). |
| 0x4, bit 2 | `resize` | `u32 : 1` | 1 bits | A bit-field: whether the texture is resized. *(inferred: the name)* |
| 0x8, bit 0 | `l` | `s32 : 16` | 16 bits | A bit-field: the left edge of the used rectangle. *(inferred: the name)* |
| 0x8, bit 16 | `t` | `s32 : 16` | 16 bits | A bit-field: the top edge. *(inferred: the name)* |
| 0xc, bit 0 | `r` | `s32 : 16` | 16 bits | A bit-field: the right edge. *(inferred: the name)* |
| 0xc, bit 16 | `b` | `s32 : 16` | 16 bits | A bit-field: the bottom edge. *(inferred: the name)* |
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

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::TEXTURE`; no value of `nGUI::TEXTURE` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIObjTexture::setTextureId` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `nGUI::Draw::setTexture` (`recompilation/src/XFramework/nGUIDraw.cpp`)
- `rGUI::clear` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::getTextureFromId` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::replaceTexture` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out
- `uGUIArisenCard::initMockup` (`recompilation/src/DD_ONLINE/prog/uGUIArisenCard.cpp`)
- `uGUIBase::cTexArcLoader::resizeTex` (`recompilation/src/DD_ONLINE/prog/uGUIBase.cpp`)
- `uGUIPawnReview::initMockUp` (`recompilation/src/DD_ONLINE/prog/uGUIPawnReview.cpp`)
- `uGUIPopDetail01::initMockUp` (`recompilation/src/DD_ONLINE/prog/uGUIPopDetail01.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
