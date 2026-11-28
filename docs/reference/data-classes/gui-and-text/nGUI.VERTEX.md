# `nGUI::VERTEX`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::VERTEX` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pVertex` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `x` | `f32` |  |  |
| 0x4 | `y` | `f32` |  |  |
| 0x8 | `z` | `f32` |  |  |
| 0xc | `color` | `u32` |  |  |
| 0x10 | `u` | `f32` |  |  |
| 0x14 | `v` | `f32` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
