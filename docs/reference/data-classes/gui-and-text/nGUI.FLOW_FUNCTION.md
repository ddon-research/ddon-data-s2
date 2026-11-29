# `nGUI::FLOW_FUNCTION`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::FLOW_FUNCTION` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW::functionAdrs`, `rGUI::HEADER::pFlowFunction` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nGUI::FLOW_FUNCTION::anonymous_type` |  | A union: a flow index in the file, the flow pointer `setData` puts in its place. |
| 0x0 | `startIndex` | `u32` |  | The index of the flow node the function starts at, 0xffffffff for none. |
| 0x0 | `startAdrs` | `nGUI::FLOW*` |  | That flow node (`setData`). |
| 0x8 | `(anonymous)` | `nGUI::FLOW_FUNCTION::anonymous_type` |  | A union: a flow index in the file, the flow pointer `setData` puts in its place. |
| 0x8 | `nextIndex` | `u32` |  | The index of the flow node to go to after the function returns, 0xffffffff for none. |
| 0x8 | `nextAdrs` | `nGUI::FLOW*` |  | That flow node (`setData`). |

## Values

No `nGUI::FLOW_FUNCTION` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUI::moveFlowFunction` (`shared/uGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
