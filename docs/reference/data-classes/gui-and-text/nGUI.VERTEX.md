# `nGUI::VERTEX`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::VERTEX` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pVertex` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `x` | `f32` |  | The vertex's x position. *(inferred: the name)* |
| 0x4 | `y` | `f32` |  | The vertex's y position. *(inferred: the name)* |
| 0x8 | `z` | `f32` |  | The vertex's z position. *(inferred: the name)* |
| 0xc | `color` | `u32` |  | The vertex colour. *(inferred: the name)* |
| 0x10 | `u` | `f32` |  | The texture coordinate u. *(inferred: the name)* |
| 0x14 | `v` | `f32` |  | The texture coordinate v. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::VERTEX`; no value of `nGUI::VERTEX` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIFontFilterGradationOverlay::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterShadow::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterTextureBlend::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIInstMessage::allocBuffer` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIInstMessage::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIObjFreePolygonDDO::draw` (`recompilation/src/DD_ONLINE/prog/cGUIObjFreePolygonDDO.cpp`)
- `cGUIObjMessage::allocBuffer` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObjMessage::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `nGUI::Draw::beginAlphaMask` (`recompilation/src/XFramework/nGUIDraw.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
