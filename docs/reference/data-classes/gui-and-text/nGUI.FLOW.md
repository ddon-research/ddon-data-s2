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

No `nGUI::FLOW` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstRoot::triggerEvent` (`shared/cGUIInstance.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUI::evChangeFlow` (`shared/uGUI.cpp`)
- `uGUI::getFlow` (`shared/uGUI.cpp`)
- `uGUI::getPlayingFlow` (`shared/uGUI.cpp`)
- `uGUI::getProcessEndCondition` (`shared/uGUI.cpp`)
- `uGUI::moveFlowEnd` (`shared/uGUI.cpp`)
- `uGUI::moveFlowFunction` (`shared/uGUI.cpp`)
- `uGUI::moveFlowInput` (`shared/uGUI.cpp`)
- `uGUI::moveFlowProcess` (`shared/uGUI.cpp`)
- `uGUI::moveFlowStart` (`shared/uGUI.cpp`)
- `uGUI::moveFlowSwitch` (`shared/uGUI.cpp`)
- `uGUI::setPlayingFlow` (`shared/uGUI.cpp`)
- `uGUIBase::evChangeFlow` (`shared/uGUIBase.cpp`)
- `uGUICharacterEdit::isFlowAnimEnd` (`rCharacterEditCameraParam/uGUICharacterEdit.cpp`)
- `uGUIEngageInfo::updateWait` (`shared/uGUIEngageInfo.cpp`)
- `uGUIGainInfo::isEndAnimation` (`shared/uGUIGainInfo.cpp`)
- `uGUIGainInfo::updateIn` (`shared/uGUIGainInfo.cpp`)
- `uGUIJobSelect::moveInput` (`shared/uGUIJobSelect.cpp`)
- `uGUISkillLvUp::evChangeFlow` (`shared/uGUISkillLvUp.cpp`)
- `uGUISkillLvUp::updateMove` (`shared/uGUISkillLvUp.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
