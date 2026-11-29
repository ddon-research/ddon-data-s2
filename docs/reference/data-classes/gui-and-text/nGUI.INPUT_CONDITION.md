# `nGUI::INPUT_CONDITION`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::INPUT_CONDITION` |
| Size | 8 bytes (0x8), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW_INPUT::conditionAdrs`, `rGUI::HEADER::pInputCondition` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nGUI::INPUT_CONDITION::anonymous_type` |  | A union: a flow index in the file, the pointer `setData` puts in its place. |
| 0x0 | `nextIndex` | `u32` |  | The index of the flow node the input leads to. |
| 0x0 | `nextAdrs` | `nGUI::FLOW*` |  | That flow node (`setData`). |

## Values

No `nGUI::INPUT_CONDITION` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
