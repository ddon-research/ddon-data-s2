# `nGUI::VARIABLE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::VARIABLE` |
| Size | 40 bytes (0x28), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pVariable` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  |  |
| 0x4 | `isLoopValue` | `u32` |  |  |
| 0x8 | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  |  |
| 0x8 | `nameOffset` | `u32` |  |  |
| 0x8 | `pName` | `MT_CTSTR` |  |  |
| 0x10 | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  |  |
| 0x10 | `dtiId` | `u32` |  |  |
| 0x10 | `pDti` | `const MtDTI*` |  |  |
| 0x18 | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  |  |
| 0x18 | `iInit` | `s32` |  |  |
| 0x18 | `fInit` | `f32` |  |  |
| 0x1c | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  |  |
| 0x1c | `iMin` | `s32` |  |  |
| 0x1c | `fMin` | `f32` |  |  |
| 0x20 | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  |  |
| 0x20 | `iMax` | `s32` |  |  |
| 0x20 | `fMax` | `f32` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
