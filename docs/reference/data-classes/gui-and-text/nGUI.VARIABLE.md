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
| 0x0 | `id` | `u32` |  | The variable's id. |
| 0x4, bit 0 | `isLoopValue` | `u32 : 1` | 1 bits | Whether the value wraps from the maximum to the minimum. *(inferred: the name)* |
| 0x8 | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  | A union: an offset or id in the file, the pointer `setData` puts in its place; or the value as an integer or a float. |
| 0x8 | `nameOffset` | `u32` |  | The offset of the variable's name in the string pool. |
| 0x8 | `pName` | `MT_CTSTR` |  | The variable's name. |
| 0x10 | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  | A union: an offset or id in the file, the pointer `setData` puts in its place; or the value as an integer or a float. |
| 0x10 | `dtiId` | `u32` |  | The DTI id of the variable's class, `cGUIVarInt` or `cGUIVarFloat` (`setData` counts each). |
| 0x10 | `pDti` | `const MtDTI*` |  | The variable's class. |
| 0x18 | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  | A union: an offset or id in the file, the pointer `setData` puts in its place; or the value as an integer or a float. |
| 0x18 | `iInit` | `s32` |  | The initial value of an integer variable. *(inferred: the name)* |
| 0x18 | `fInit` | `f32` |  | The initial value of a float variable. *(inferred: the name)* |
| 0x1c | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  | A union: an offset or id in the file, the pointer `setData` puts in its place; or the value as an integer or a float. |
| 0x1c | `iMin` | `s32` |  | An integer variable's minimum. *(inferred: the name)* |
| 0x1c | `fMin` | `f32` |  | A float variable's minimum. *(inferred: the name)* |
| 0x20 | `(anonymous)` | `nGUI::VARIABLE::anonymous_type` |  | A union: an offset or id in the file, the pointer `setData` puts in its place; or the value as an integer or a float. |
| 0x20 | `iMax` | `s32` |  | An integer variable's maximum. *(inferred: the name)* |
| 0x20 | `fMax` | `f32` |  | A float variable's maximum. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::VARIABLE`; no value of `nGUI::VARIABLE` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Parties](../../../explanation/features/parties.md), [Entry board, quick party and raids](../../../explanation/features/entry-board.md), [Clans](../../../explanation/features/clans.md) and [Friends, mail, chat and the Caplink](../../../explanation/features/social.md).

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
