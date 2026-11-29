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
| 0x0 | `value` | `s32` |  | The value compared with. *(inferred: the name)* |
| 0x4 | `operatorType` | `u32` |  | The comparison operator. *(inferred: the name)* |
| 0x8 | `objectIndex` | `u32` |  | The variable or object compared. *(inferred: the name)* |

## Values

No `nGUI::SWITCH_OPERATOR` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
