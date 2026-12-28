# `nGUI::FLOW_PROCESS`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::FLOW_PROCESS` |
| Size | 48 bytes (0x30), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pFlowProcess` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `isLoop` | `u32 : 8` | 8 bits | A bit-field: whether the process loops. *(inferred: the name)* |
| 0x0, bit 8 | `loopStart` | `u32 : 24` | 24 bits | A bit-field: the frame the loop restarts at. *(inferred: the name)* |
| 0x4 | `totalFrame` | `u32` |  | The process's length in frames. *(inferred: the name)* |
| 0x8 | `paramNum` | `u32` |  | The number of parameters, from `paramIndex` on. *(inferred: the name)* |
| 0xc | `paramIndex` | `u32` |  | The index of the first parameter. *(inferred: the name)* |
| 0x10 | `actionNum` | `u32` |  | The number of actions, from `actionIndex` on. |
| 0x14 | `endConditionType` | `u32` |  | What ends the process, an `nGUI::END_CONDITION_TYPE`. *(inferred: the name)* |
| 0x18 | `endConditionParam` | `u32` |  | The end condition's parameter. *(inferred: the name)* |
| 0x20 | `(anonymous)` | `nGUI::FLOW_PROCESS::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x20 | `nextIndex` | `u32` |  | The index of the flow node that follows, 0xffffffff for none. |
| 0x20 | `nextAdrs` | `nGUI::FLOW*` |  | The flow node that follows (`setData`). |
| 0x28 | `(anonymous)` | `nGUI::FLOW_PROCESS::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x28 | `actionIndex` | `u32` |  | The index of the first `ACTION`. |
| 0x28 | `actionAdrs` | `nGUI::ACTION*` |  | The first action, `&pAction[actionIndex]` (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::FLOW_PROCESS`; no value of `nGUI::FLOW_PROCESS` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out
- `uGUI::getProcessEndCondition` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::isEndFlowAnimation` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowProcess` (`recompilation/src/XFramework/uGUI.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
