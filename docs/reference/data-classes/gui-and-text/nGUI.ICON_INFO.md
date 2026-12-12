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

The reconstruction's own `load` ran over 3 files of the resource classes that hold `nGUI::ICON_INFO`; no value of `nGUI::ICON_INFO` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUIIconInfo::clear` (`recompilation/src/XFramework/rGUIIconInfo.cpp`)
- `rGUIIconInfo::createIconInfo` (`recompilation/src/XFramework/rGUIIconInfo.cpp`)
- `rGUIIconInfo::load` (`recompilation/src/XFramework/rGUIIconInfo.cpp`)
- `rGUIIconInfo::save` (`recompilation/src/XFramework/rGUIIconInfo.cpp`)
- `rGUIIconInfo::~rGUIIconInfo` (`recompilation/src/XFramework/rGUIIconInfo.cpp`)
- `sGUI::analyzeTagIcon` (`recompilation/src/XFramework/sGUI.cpp`)
- `sGUIExt::analyzeTagIcon` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)

## Related

- The resource class: [`rGUIIconInfo`](../../resource-classes/gui-and-text/rGUIIconInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUIIconInfo`](../../resource-classes/gui-and-text/rGUIIconInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/launcher/ui/l_gui_cmn/ui/00_font/ddobtn.gii.json`](/client/02030004-v2/launcher/ui/l_gui_cmn/ui/00_font/ddobtn.gii.json).
