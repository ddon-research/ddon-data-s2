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
| 0x0 | `x` | `f32` |  | The vertex's x position. *(inferred: the name)* |
| 0x4 | `y` | `f32` |  | The vertex's y position. *(inferred: the name)* |
| 0x8 | `z` | `f32` |  | The vertex's z position. *(inferred: the name)* |
| 0xc | `color` | `u32` |  | The vertex colour. *(inferred: the name)* |
| 0x10 | `u` | `f32` |  | The texture coordinate u. *(inferred: the name)* |
| 0x14 | `v` | `f32` |  | The texture coordinate v. *(inferred: the name)* |

## Values

No `nGUI::VERTEX` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
