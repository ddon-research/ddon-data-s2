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
| 0x0, bit 0 | `frame` | `u32 : 24` | 24 bits | A bit-field: the key's frame (`cGUIObject::setCurrentFrame`). |
| 0x0, bit 24 | `mode` | `u32 : 8` | 8 bits | A bit-field: how the value moves to the next key, an `nGUI::KEY::MODE` (constant, offset, trigger, linear, Hermite). |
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

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::KEY`; no value of `nGUI::KEY` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIObject::setCurrentFrame` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
