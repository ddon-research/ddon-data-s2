# `nGUI::SWITCH_OPERATOR`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::SWITCH_OPERATOR` |
| Size | 12 bytes (0xc), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::SWITCH_CONDITION::operatorAdrs`, `rGUI::HEADER::pSwitchOperator` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `value` | `s32` |  |  |
| 0x4 | `operatorType` | `u32` |  |  |
| 0x8 | `objectIndex` | `u32` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
