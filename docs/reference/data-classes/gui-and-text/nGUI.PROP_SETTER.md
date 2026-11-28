# `nGUI::PROP_SETTER`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::PROP_SETTER` |
| Size | 32 bytes (0x20), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::INIT_PARAM::pFunc`, `nGUI::PARAM::pFunc` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `type` | `u32` |  |  |
| 0x0 | `callNo` | `u32` |  |  |
| 0x8 | `name` | `MT_CTSTR` |  |  |
| 0x10 | `func` | `MT_MFUNC` |  |  |

## Where the code reads it

- `sGUI::createClassInfo` (`shared/sGUI.cpp`)
- `sGUI::getPropSetter` (`shared/sGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
