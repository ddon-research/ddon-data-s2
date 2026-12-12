# `nGUI::FLOW_INPUT`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::FLOW_INPUT` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW::inputAdrs`, `rGUI::HEADER::pFlowInput` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `conditionNum` | `u32` |  | The number of input conditions, from `conditionIndex` on. |
| 0x8 | `(anonymous)` | `nGUI::FLOW_INPUT::anonymous_type` |  | A union: the condition index in the file, the pointer `setData` puts in its place. |
| 0x8 | `conditionIndex` | `u32` |  | The index of the first `INPUT_CONDITION`. |
| 0x8 | `conditionAdrs` | `nGUI::INPUT_CONDITION*` |  | The first input condition (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::FLOW_INPUT`; no value of `nGUI::FLOW_INPUT` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
