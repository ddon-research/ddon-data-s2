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
| 0x8 | `mId` | `u32` |  |  |
| 0xc | `mType` | `u32` |  |  |

## Where the code reads it

- `rGUI::createFontFilter` (`rGUI/rGUI.cpp`)
- `rGUI::getFontFilterFromId` (`rGUI/rGUI.cpp`)
- `sGUI::getFontFilter` (`shared/sGUI.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
