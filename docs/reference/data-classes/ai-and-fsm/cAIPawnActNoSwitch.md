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
| 0x8 | `mEmActNo` | `u32` |  | An enemy action number, the action a pawn sees an enemy start. *(inferred: the name; ddon-extractor's `AIPawnActNoSwitch`)* |
| 0xc | `mPwActNo` | `u32` |  | The pawn action number that the enemy action switches to. *(inferred: the name)* |
| 0x10 | `mTypeFlag` | `cPwActSwTypeFlag` | 4 | Flags of the switch's type (`cPwActSwTypeFlag`, a bit set); the extractor's `AIPawnActionSwitchType` names them. *(inferred)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAIPawnActNoSwitch` records: 182 records in 11 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEmActNo` | 0x8 | 182 | 42 | `0` | `4209` | `4096` (10), `4097` (10), `4098` (10) |
| `mPwActNo` | 0xc | 182 | 146 | `18618877` | `4294102298` | `1950224573` (10), `2385587678` (10), `821632837` (5) |

## Where the code reads it

- `cpPawnThink::reqActInterIDEmActNo` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `rAIPawnActNoSwitch::loadCore` (`recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.cpp`)
- `rAIPawnActNoSwitch::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.cpp`)
- `rAIPawnActNoSwitch::searchAIPawnActNoSwitch` (`recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.cpp`)
- `rTbl2<cAIPawnActNoSwitch>::allocData` (`recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAIPawnActNoSwitch`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rAIPawnActNoSwitch`](../../resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIPawnActNoSwitch`](../../resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/pw_act_sw_00.pas.json`](/client/02030004-v2/pawn/pw/pw_act_sw_00.pas.json).
