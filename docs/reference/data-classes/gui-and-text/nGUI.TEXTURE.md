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
| 0x0 | `id` | `u32` |  |  |
| 0x4 | `rtype` | `u32` |  |  |
| 0x4 | `resize` | `u32` |  |  |
| 0x8 | `l` | `s32` |  |  |
| 0x8 | `t` | `s32` |  |  |
| 0xc | `r` | `s32` |  |  |
| 0xc | `b` | `s32` |  |  |
| 0x10 | `clamp` | `f32[4]` |  |  |
| 0x20 | `invSize` | `f32[2]` |  |  |
| 0x28 | `pTexture` | `rTexture*` |  |  |
| 0x30 | `(anonymous)` | `nGUI::TEXTURE::anonymous_type` |  |  |
| 0x30 | `pathOffset` | `uintptr` |  |  |
| 0x30 | `path` | `MT_CTSTR` |  |  |
| 0x38 | `(anonymous)` | `nGUI::TEXTURE::anonymous_type` |  |  |
| 0x38 | `nameOffset` | `uintptr` |  |  |
| 0x38 | `pName` | `MT_CTSTR` |  |  |

## Enums

### `nGUI::TEXTURE::RTYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RTYPE_TEXTURE` | 0 |  |
| `RTYPE_RENDERTARGET` | 1 |  |
| `RTYPE_NUM` | 2 |  |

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
