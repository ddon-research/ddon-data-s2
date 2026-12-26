# `nGUI::FLOW_SWITCH`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::FLOW_SWITCH` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW::switchAdrs`, `rGUI::HEADER::pFlowSwitch` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `conditionNum` | `u32` |  | The number of switch conditions, from `conditionIndex` on. |
| 0x8 | `(anonymous)` | `nGUI::FLOW_SWITCH::anonymous_type` |  | A union: the condition index in the file, the pointer `setData` puts in its place. |
| 0x8 | `conditionIndex` | `u32` |  | The index of the first `SWITCH_CONDITION`. |
| 0x8 | `conditionAdrs` | `nGUI::SWITCH_CONDITION*` |  | The first switch condition (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::FLOW_SWITCH`; no value of `nGUI::FLOW_SWITCH` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out
- `uGUI::moveFlowSwitch` (`recompilation/src/XFramework/uGUI.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
