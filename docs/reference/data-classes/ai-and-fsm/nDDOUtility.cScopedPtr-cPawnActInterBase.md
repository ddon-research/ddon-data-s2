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

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rPawnAIAction`](../../resource-classes/ai-and-fsm/rPawnAIAction.md)

<!-- data-model:generated end -->
