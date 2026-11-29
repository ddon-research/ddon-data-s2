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
| 0x0 | `frame` | `u32` |  | A bit-field: the key's frame. *(inferred: the name)* |
| 0x0 | `mode` | `u32` |  | A bit-field: how the value moves to the next key, an `nGUI::KEY::MODE` (constant, offset, trigger, linear, Hermite). |
| 0x8 | `(anonymous)` | `nGUI::KEY::anonymous_type` |  | A union: the curve's offset in the file, the pointer `setData` puts in its place. |
| 0x8 | `curveOffset` | `u32` |  | For a Hermite key, the offset of its curve in the extend-data pool. |
| 0x8 | `pCurve` | `MtHermiteCurve*` |  | The key's Hermite curve (`setData`, `MODE_HERMITE2`). |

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

## Values

No `nGUI::KEY` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
