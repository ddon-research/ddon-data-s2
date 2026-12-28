# `cPawnAIActInter`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPawnAIActInter : cAIResource : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPawnAI.h` |
| Held by | `cPawnAIAction::mpActInters` |
| Reached from | [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNameID` | `u32` |  | The id of the interruption command's name. *(inferred: the name)* |
| 0x10 | `mpCmdInter` | `nDDOUtility::cScopedPtr<cPawnActInterBase>` | 8 | The interruption command itself, a `cPawnActInterBase` kind owned by the scoped pointer. *(inferred)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cPawnAIActInter`; no value of `cPawnAIActInter` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPawnAIAction::getEnableActInterRate` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::getPawnAIActInter` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md)

<!-- data-model:generated end -->

## Sample

A file of [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/pwact_tbl.paa.json`](/client/02030004-v2/pawn/pw/pwact_tbl.paa.json).
