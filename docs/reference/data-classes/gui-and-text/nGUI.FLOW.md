# `nGUI::FLOW`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::FLOW` |
| Size | 32 bytes (0x20), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW::nextAdrs`, `nGUI::FLOW_FUNCTION::nextAdrs`, `nGUI::FLOW_FUNCTION::startAdrs`, `nGUI::FLOW_PROCESS::nextAdrs`, `nGUI::INPUT_CONDITION::nextAdrs`, `nGUI::SWITCH_CONDITION::nextAdrs`, `rGUI::HEADER::pFlow`, `rGUI::HEADER::startFlowAdrs` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  | The flow node's id. |
| 0x4 | `type` | `u32` |  | The node's kind, an `nGUI::FLOW_TYPE`: start, process, input, switch, function or end; it picks which union member `setData` resolves. |
| 0x8 | `attr` | `u32` |  | The node's attributes. *(inferred: the name)* |
| 0x10 | `(anonymous)` | `nGUI::FLOW::anonymous_type` |  | A union: an offset or index in the file, the pointer `setData` puts in its place. |
| 0x10 | `nameOffset` | `u32` |  | The offset of the node's name in the string pool. |
| 0x10 | `pName` | `MT_CTSTR` |  | The node's name. |
| 0x18 | `(anonymous)` | `nGUI::FLOW::anonymous_type` |  | A union: an offset or index in the file, the pointer `setData` puts in its place. |
| 0x18 | `nextIndex` | `u32` |  | For a start node, the index of the next flow node, 0xffffffff for none. |
| 0x18 | `nextAdrs` | `nGUI::FLOW*` |  | The next flow node (`FLOW_TYPE_START`). |
| 0x18 | `processIndex` | `u32` |  | For a process node, the index of its `FLOW_PROCESS`. *(inferred: the name)* |
| 0x18 | `inputIndex` | `u32` |  | For an input node, the index of its `FLOW_INPUT`, 0xffffffff for none. |
| 0x18 | `inputAdrs` | `nGUI::FLOW_INPUT*` |  | Its `FLOW_INPUT` (`FLOW_TYPE_INPUT`). |
| 0x18 | `switchIndex` | `u32` |  | For a switch node, the index of its `FLOW_SWITCH`, 0xffffffff for none. |
| 0x18 | `switchAdrs` | `nGUI::FLOW_SWITCH*` |  | Its `FLOW_SWITCH` (`FLOW_TYPE_SWITCH`). |
| 0x18 | `functionIndex` | `u32` |  | For a function node, the index of its `FLOW_FUNCTION`, 0xffffffff for none. |
| 0x18 | `functionAdrs` | `nGUI::FLOW_FUNCTION*` |  | Its `FLOW_FUNCTION` (`FLOW_TYPE_FUNCTION`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::FLOW`; no value of `nGUI::FLOW` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstRoot::triggerEvent` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out
- `uGUI::evChangeFlow` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::getFlow` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::getPlayingFlow` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::getProcessEndCondition` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::isEndFlowAnimation` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowEnd` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowFunction` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowInput` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowProcess` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowStart` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::moveFlowSwitch` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUI::setPlayingFlow` (`recompilation/src/XFramework/uGUI.cpp`)
- `uGUIBase::evChangeFlow` (`recompilation/src/DD_ONLINE/prog/uGUIBase.cpp`)
- `uGUICharacterEdit::isFlowAnimEnd` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)
- `uGUIEngageInfo::updateWait` (`recompilation/src/DD_ONLINE/prog/uGUIEngageInfo.cpp`)
- `uGUIGachaAnnounce::evCtrlDecide` (`recompilation/src/DD_ONLINE/prog/uGUIGachaAnnounce.cpp`)
- `uGUIGachaAnnounce::evDecide` (`recompilation/src/DD_ONLINE/prog/uGUIGachaAnnounce.cpp`)
- `uGUIGachaAnnounce::moveAfter` (`recompilation/src/DD_ONLINE/prog/uGUIGachaAnnounce.cpp`)
- `uGUIGainInfo::isEndAnimation` (`recompilation/src/DD_ONLINE/prog/uGUIGainInfo.cpp`)
- `uGUIGainInfo::updateIn` (`recompilation/src/DD_ONLINE/prog/uGUIGainInfo.cpp`)
- `uGUIItemAppraise::setProcess` (`recompilation/src/DD_ONLINE/prog/uGUIItemAppraise.cpp`)
- `uGUIJobSelect::moveInput` (`recompilation/src/DD_ONLINE/prog/uGUIJobSelect.cpp`)
- and 6 more

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
