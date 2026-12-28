# `nGUI::PROP_SETTER`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::PROP_SETTER` |
| Size | 32 bytes (0x20), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::INIT_PARAM::pFunc`, `nGUI::PARAM::pFunc` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `type` | `u32 : 16` | 16 bits | A bit-field: the property's type. *(inferred: the name)* |
| 0x0, bit 16 | `callNo` | `u32 : 16` | 16 bits | A bit-field: the call's number. *(inferred: the name)* |
| 0x8 | `name` | `MT_CTSTR` |  | The property's name, matched against `propName` (`sGUI::getPropSetter`). |
| 0x10 | `func` | `MT_MFUNC` |  | The member function that sets the property, compared in `loadEnd` with `cGUIInstAnimation::setResourceId` and `setAnimationId`. |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::PROP_SETTER`; no value of `nGUI::PROP_SETTER` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `sGUI::createClassInfo` (`recompilation/src/XFramework/sGUI.cpp`)
- `sGUI::getPropSetter` (`recompilation/src/XFramework/sGUI.cpp`)
- `sGUI::~sGUI` (`recompilation/src/XFramework/sGUI.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
