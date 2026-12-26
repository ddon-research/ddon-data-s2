# `cGUIFontFilter`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGUIFontFilter : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/XFramework/cGUIFontFilter.h` |
| Held by | `rGUI::mpFontFilter` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The filter's id, which a parameter of type `PARAM_TYPE_FONT_FILTER` names (`rGUI::getFontFilterFromId`). |
| 0xc, bit 0 | `mType` | `u32 : 4` | 4 bits | The kind of filter. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `cGUIFontFilter`; no value of `cGUIFontFilter` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstMessage::checkFontFilter` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIObjMessage::checkFontFilter` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `rGUI::createFontFilter` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::getFontFilterFromId` (`recompilation/src/XFramework/rGUI.cpp`)
- `sGUI::getFontFilter` (`recompilation/src/XFramework/sGUI.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
