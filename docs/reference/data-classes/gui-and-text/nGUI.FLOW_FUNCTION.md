# `nGUI::FLOW_FUNCTION`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::FLOW_FUNCTION` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW::functionAdrs`, `rGUI::HEADER::pFlowFunction` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nGUI::FLOW_FUNCTION::anonymous_type` |  | A union: a flow index in the file, the flow pointer `setData` puts in its place. |
| 0x0 | `startIndex` | `u32` |  | The index of the flow node the function starts at, 0xffffffff for none. |
| 0x0 | `startAdrs` | `nGUI::FLOW*` |  | That flow node (`setData`). |
| 0x8 | `(anonymous)` | `nGUI::FLOW_FUNCTION::anonymous_type` |  | A union: a flow index in the file, the flow pointer `setData` puts in its place. |
| 0x8 | `nextIndex` | `u32` |  | The index of the flow node to go to after the function returns, 0xffffffff for none. |
| 0x8 | `nextAdrs` | `nGUI::FLOW*` |  | That flow node (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::FLOW_FUNCTION`; no value of `nGUI::FLOW_FUNCTION` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out
- `uGUI::moveFlowEnd` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowFunction` (`recompilation/src/XFramework/uGUI.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
