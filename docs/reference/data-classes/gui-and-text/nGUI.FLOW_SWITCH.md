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

No `nGUI::FLOW_SWITCH` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
