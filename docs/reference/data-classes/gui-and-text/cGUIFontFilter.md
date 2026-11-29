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
| 0xc | `mType` | `u32` |  | The kind of filter. *(inferred: the name)* |

## Values

No `cGUIFontFilter` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::createFontFilter` (`rGUI/rGUI.cpp`)
- `rGUI::getFontFilterFromId` (`rGUI/rGUI.cpp`)
- `sGUI::getFontFilter` (`shared/sGUI.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
