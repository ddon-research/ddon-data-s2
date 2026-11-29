# `nGUI::ICON_INFO`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::ICON_INFO` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUIIconInfo::mpIconInfo` |
| Reached from | [`rGUIIconInfo`](../../resource-classes/gui-and-text/rGUIIconInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `iconName` | `MT_CTSTR` |  | The icon's name, a string in the file's name buffer (`rGUIIconInfo::mpNameBuffer`). *(inferred: the name)* |
| 0x8 | `code` | `u32` |  | The character code that stands for the icon in a message. *(inferred: the name and `rGUIFont::CHAR::code`)* |

## Values

No `nGUI::ICON_INFO` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUIIconInfo::clear` (`rGUIIconInfo/rGUIIconInfo.cpp`)
- `rGUIIconInfo::createIconInfo` (`rGUIIconInfo/rGUIIconInfo.cpp`)
- `rGUIIconInfo::load` (`rGUIIconInfo/rGUIIconInfo.cpp`)
- `rGUIIconInfo::save` (`rGUIIconInfo/rGUIIconInfo.cpp`)
- `rGUIIconInfo::~rGUIIconInfo` (`rGUIIconInfo/rGUIIconInfo.cpp`)
- `sGUI::analyzeTagIcon` (`shared/sGUI.cpp`)
- `sGUIExt::analyzeTagIcon` (`shared/sGUIExt.cpp`)

## Related

- The resource: [`rGUIIconInfo`](../../resource-classes/gui-and-text/rGUIIconInfo.md)

<!-- data-model:generated end -->
