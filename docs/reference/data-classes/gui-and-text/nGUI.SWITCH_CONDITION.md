# `nGUI::SWITCH_CONDITION`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::SWITCH_CONDITION` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW_SWITCH::conditionAdrs`, `rGUI::HEADER::pSwitchCondition` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `type` | `u32` |  | The kind of comparison. *(inferred: the name)* |
| 0x4 | `operatorNum` | `u32` |  | The number of operators, from `operatorIndex` on. |
| 0x8 | `(anonymous)` | `nGUI::SWITCH_CONDITION::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x8 | `nextIndex` | `u32` |  | The flow node the switch goes to when the condition holds, 0xffffffff for none. |
| 0x8 | `nextAdrs` | `nGUI::FLOW*` |  | That flow node (`setData`). |
| 0x10 | `(anonymous)` | `nGUI::SWITCH_CONDITION::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x10 | `operatorIndex` | `u32` |  | The index of the first `SWITCH_OPERATOR`, 0xffffffff for none. |
| 0x10 | `operatorAdrs` | `nGUI::SWITCH_OPERATOR*` |  | The first operator (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::SWITCH_CONDITION`; no value of `nGUI::SWITCH_CONDITION` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out
- `uGUI::checkSwitchCondition` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowSwitch` (`recompilation/src/XFramework/uGUI.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
