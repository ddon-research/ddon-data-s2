# `nDDOUtility::cScopedPtr<cPawnActInterBase>`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nDDOUtility::cScopedPtr<cPawnActInterBase>` |
| Size | 8 bytes (0x8), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nDDOUtility.h` |
| Held by | `cPawnAIActInter::mpCmdInter` |
| Reached from | [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpInst` | `cPawnActInterBase*` |  | The owned object; the scoped pointer deletes it with itself. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `nDDOUtility::cScopedPtr<cPawnActInterBase>`; no value of `nDDOUtility::cScopedPtr<cPawnActInterBase>` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md)

<!-- data-model:generated end -->

## Sample

A file of [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/pwact_tbl.paa.json`](/client/02030004-v2/pawn/pw/pwact_tbl.paa.json).
