# `nGUI::OBJ_SEQUENCE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::OBJ_SEQUENCE` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::OBJECT::pObjSequence`, `rGUI::HEADER::pObjSequence` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `attr` | `u32` |  | A bit-field: attributes. *(inferred: the name)* |
| 0x0 | `initParamNum` | `u32` |  | A bit-field: the number of initial parameters for this object in this sequence. |
| 0x0 | `paramNum` | `u32` |  | A bit-field: the number of animated parameters. |
| 0x4 | `loopStart` | `u32` |  | A bit-field: the frame the loop restarts at. *(inferred: the name)* |
| 0x4 | `frameCount` | `u32` |  | A bit-field: the sequence's length in frames for this object. *(inferred: the name)* |
| 0x8 | `(anonymous)` | `nGUI::OBJ_SEQUENCE::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x8 | `initParamIndex` | `u32` |  | The index of the first initial parameter. |
| 0x8 | `pInitParam` | `nGUI::INIT_PARAM*` |  | The first initial parameter (`setData`). |
| 0x10 | `(anonymous)` | `nGUI::OBJ_SEQUENCE::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x10 | `paramIndex` | `u32` |  | The index of the first animated parameter. |
| 0x10 | `pParam` | `nGUI::PARAM*` |  | The first animated parameter (`setData`). |

## Values

No `nGUI::OBJ_SEQUENCE` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
