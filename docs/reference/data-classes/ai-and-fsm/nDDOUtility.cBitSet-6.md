# `nDDOUtility::cBitSet<6>`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nDDOUtility::cBitSet<6>` |
| Size | 4 bytes (0x4), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nDDOUtility.h` |
| Held by | `cAIPawnActNoSwitch::mTypeFlag`, `cAIPawnEmNode::mAIPawnEmParamFlag` |
| Reached from | [`rAIPawnActNoSwitch`](../../resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md), [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mBit` | `u32[1]` |  | The bits, 32 to a word; this set holds 6. |

## Values

The reconstruction's own `load` ran over 368 files of the resource classes that hold `nDDOUtility::cBitSet<6>`; no value of `nDDOUtility::cBitSet<6>` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rAIPawnActNoSwitch::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.cpp`)
- `rAIPawnEmParam::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnEmParam.cpp`)

## Related

- The resource classes: [`rAIPawnActNoSwitch`](../../resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md), [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIPawnActNoSwitch`](../../resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/pw_act_sw_00.pas.json`](/client/02030004-v2/pawn/pw/pw_act_sw_00.pas.json).
