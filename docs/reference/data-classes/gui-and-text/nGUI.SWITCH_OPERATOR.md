# `nGUI::SWITCH_OPERATOR`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::SWITCH_OPERATOR` |
| Size | 12 bytes (0xc), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::SWITCH_CONDITION::operatorAdrs`, `rGUI::HEADER::pSwitchOperator` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `value` | `s32` |  | The value compared with (`uGUI::checkSwitchCondition`). |
| 0x4 | `operatorType` | `u32` |  | The comparison: 0 equal, 1 not equal; for a variable also 2 at most, 3 less, 4 at least, 5 greater (`uGUI::checkSwitchCondition`). |
| 0x8 | `objectIndex` | `u32` |  | What is compared: a variable for a condition of type 1, a text instance for type 3. Type 2 compares the language and does not read it (`uGUI::checkSwitchCondition`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::SWITCH_OPERATOR`; no value of `nGUI::SWITCH_OPERATOR` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out
- `uGUI::checkSwitchCondition` (`recompilation/src/XFramework/uGUI.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
