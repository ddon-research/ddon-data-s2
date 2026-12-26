# `nDDOUtility::cBitSet<256>`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nDDOUtility::cBitSet<256>` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nDDOUtility.h` |
| Held by | `cPrioThkCode::mDisableOrder` |
| Reached from | [`rPriorityThink`](../../resource-classes/ai-and-fsm/rPriorityThink.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mBit` | `u32[8]` |  | The bits, 32 to a word; this set holds 256. |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `nDDOUtility::cBitSet<256>`; no value of `nDDOUtility::cBitSet<256>` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPawnActInterActBindAnchor::load` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPrioThkCmdIsOrder::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `isAIPawnOrder` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `rPriorityThink::loadData` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)

## Related

- The resource class: [`rPriorityThink`](../../resource-classes/ai-and-fsm/rPriorityThink.md)

<!-- data-model:generated end -->

## Sample

A file of [`rPriorityThink`](../../resource-classes/ai-and-fsm/rPriorityThink.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/priothk.ptk.json`](/client/02030004-v2/pawn/pw/priothk.ptk.json).
