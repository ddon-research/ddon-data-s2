# `cReplaceWardGmdList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cReplaceWardGmdList : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rReplaceWardGmdList.h` |
| Reached from | [`rReplaceWardGmdList`](../../resource-classes/gui-and-text/rReplaceWardGmdList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGmdResPath` | `cResPath<rGUIMessage>` | 8 | A `.gmd` message package, by path (`cResPath<rGUIMessage>`); 117 of them in `same_letter_list.repgmdlist`. The file name and `sGUIExt::setSameWordMap` suggest packages whose words are swapped for look-alike spellings. *(inferred)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cReplaceWardGmdList` records: 117 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

No field holds a printed value.

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cReplaceWardGmdList::MyDTI::newInstance` (`rReplaceWardGmdList/rReplaceWardGmdList.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rReplaceWardGmdList/rReplaceWardGmdList.cpp`)
- `getDataNum` (`rReplaceWardGmdList/rReplaceWardGmdList.cpp`)
- `load` (`rReplaceWardGmdList/rReplaceWardGmdList.cpp`)
- `loadCore` (`rReplaceWardGmdList/rReplaceWardGmdList.cpp`)
- `rReplaceWardGmdList::loadData` (`rReplaceWardGmdList/rReplaceWardGmdList.cpp`)
- `sGUIExt::setSameWordMap` (`shared/sGUIExt.cpp`)
- `save` (`derived/rReplaceWardGmdList.save.cpp`)
- `~rTbl2` (`rReplaceWardGmdList/rReplaceWardGmdList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rReplaceWardGmdList`](../../resource-classes/gui-and-text/rReplaceWardGmdList.md)

<!-- data-model:generated end -->
