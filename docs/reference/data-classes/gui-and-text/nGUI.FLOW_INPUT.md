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

No `nGUI::FLOW_INPUT` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
