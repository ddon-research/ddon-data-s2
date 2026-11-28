# `cAIPawnActNoSwitch`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIPawnActNoSwitch : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.h` |
| Reached from | [`rAIPawnActNoSwitch`](../../resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEmActNo` | `u32` |  |  |
| 0xc | `mPwActNo` | `u32` |  |  |
| 0x10 | `mTypeFlag` | `cPwActSwTypeFlag` | 4 |  |

## Where the code reads it

- `allocData` (`shared/rAIPawnActNoSwitch.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAIPawnActNoSwitch::MyDTI::newInstance` (`shared/rAIPawnActNoSwitch.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAIPawnActNoSwitch.cpp`)
- `getDataNum` (`shared/rAIPawnActNoSwitch.cpp`)
- `load` (`shared/rAIPawnActNoSwitch.cpp`)
- `loadCore` (`shared/rAIPawnActNoSwitch.cpp`)
- `rAIPawnActNoSwitch::loadCore` (`shared/rAIPawnActNoSwitch.cpp`)
- `rAIPawnActNoSwitch::loadData` (`shared/rAIPawnActNoSwitch.cpp`)
- `rAIPawnActNoSwitch::searchAIPawnActNoSwitch` (`shared/rAIPawnActNoSwitch.cpp`)
- `table_rAIPawnActNoSwitch` (`derived/rAIPawnActNoSwitch.save.cpp`)
- `~rTbl2` (`shared/rAIPawnActNoSwitch.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rAIPawnActNoSwitch`](../../resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md)

<!-- data-model:generated end -->
