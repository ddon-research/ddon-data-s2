# `nGUI::KEY`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::KEY` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::PARAM::keyFrame`, `rGUI::HEADER::pKey` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `frame` | `u32` |  |  |
| 0x0 | `mode` | `u32` |  |  |
| 0x8 | `(anonymous)` | `nGUI::KEY::anonymous_type` |  |  |
| 0x8 | `curveOffset` | `u32` |  |  |
| 0x8 | `pCurve` | `MtHermiteCurve*` |  |  |

## Enums

### `nGUI::KEY::MODE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MODE_CONSTANT` | 0 |  |
| `MODE_OFFSET` | 1 |  |
| `MODE_TRIGGER` | 2 |  |
| `MODE_LINEAR` | 3 |  |
| `MODE_OFFSET_F` | 4 |  |
| `MODE_HERMITE` | 5 |  |
| `MODE_EASEIN` | 6 |  |
| `MODE_EASEOUT` | 7 |  |
| `MODE_HERMITE2` | 8 |  |
| `MODE_NUM` | 9 |  |
| `MODE_SUMMARY` | 10 |  |
| `MODE_DEFAULT` | 11 |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
