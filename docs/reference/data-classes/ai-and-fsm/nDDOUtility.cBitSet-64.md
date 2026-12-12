# `nDDOUtility::cBitSet<64>`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nDDOUtility::cBitSet<64>` |
| Size | 8 bytes (0x8), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nDDOUtility.h` |
| Held by | `cAIPawnEmNode::mTargetPosFlag` |
| Reached from | [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mBit` | `u32[2]` |  | The bits, 32 to a word; this set holds 64. |

## Values

The reconstruction's own `load` ran over 357 files of the resource classes that hold `nDDOUtility::cBitSet<64>`; no value of `nDDOUtility::cBitSet<64>` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPrioThkCmd::isEnablePrioThkStatusFlag` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cQuestTask::notifyNoticeInfo` (`recompilation/src/DD_ONLINE/prog/cQuestTask.cpp`)
- `rAIPawnEmParam::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnEmParam.cpp`)

## Related

- The resource class: [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

A file of [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.pep.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.pep.json).
