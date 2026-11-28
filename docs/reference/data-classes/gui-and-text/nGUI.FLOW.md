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
| 0x0 | `id` | `u32` |  |  |
| 0x4 | `type` | `u32` |  |  |
| 0x8 | `attr` | `u32` |  |  |
| 0x10 | `(anonymous)` | `nGUI::FLOW::anonymous_type` |  |  |
| 0x10 | `nameOffset` | `u32` |  |  |
| 0x10 | `pName` | `MT_CTSTR` |  |  |
| 0x18 | `(anonymous)` | `nGUI::FLOW::anonymous_type` |  |  |
| 0x18 | `nextIndex` | `u32` |  |  |
| 0x18 | `nextAdrs` | `nGUI::FLOW*` |  |  |
| 0x18 | `processIndex` | `u32` |  |  |
| 0x18 | `inputIndex` | `u32` |  |  |
| 0x18 | `inputAdrs` | `nGUI::FLOW_INPUT*` |  |  |
| 0x18 | `switchIndex` | `u32` |  |  |
| 0x18 | `switchAdrs` | `nGUI::FLOW_SWITCH*` |  |  |
| 0x18 | `functionIndex` | `u32` |  |  |
| 0x18 | `functionAdrs` | `nGUI::FLOW_FUNCTION*` |  |  |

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
