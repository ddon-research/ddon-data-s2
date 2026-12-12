# `nGUI::ACTION`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::ACTION` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW_PROCESS::actionAdrs`, `rGUI::HEADER::pAction` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `type` | `u32` |  | The kind of action a flow process runs at its end. *(inferred: the name)* |
| 0x4 | `objectIndex` | `u32` |  | The object (or instance) the action acts on. *(inferred: the name)* |
| 0x8 | `(anonymous)` | `nGUI::ACTION::anonymous_type` |  | A union: the action's operand, or the offset of its property name that `setData` turns into a pointer. |
| 0x8 | `substitutionIndex` | `u32` |  | The index of a value to substitute. *(inferred: the name)* |
| 0x8 | `value` | `s32` |  | The action's value. *(inferred: the name)* |
| 0x10 | `(anonymous)` | `nGUI::ACTION::anonymous_type` |  | A union: the action's operand, or the offset of its property name that `setData` turns into a pointer. |
| 0x10 | `propNameOffset` | `u32` |  | The offset of the property name in the string pool. |
| 0x10 | `propName` | `MT_CTSTR` |  | The property the action sets, `pString + propNameOffset` (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::ACTION`; no value of `nGUI::ACTION` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out
- `uGUI::doAction` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowProcess` (`recompilation/src/XFramework/uGUI.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
