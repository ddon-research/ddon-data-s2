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

- `rReplaceWardGmdList::loadData` (`recompilation/src/DD_ONLINE/prog/rReplaceWardGmdList.cpp`)
- `sGUIExt::setSameWordMap` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rReplaceWardGmdList`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rReplaceWardGmdList`](../../resource-classes/gui-and-text/rReplaceWardGmdList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rReplaceWardGmdList`](../../resource-classes/gui-and-text/rReplaceWardGmdList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/00_param/same_letter_list.repgmdlist.json`](/client/02030004-v2/ui/gui_cmn/ui/00_param/same_letter_list.repgmdlist.json).
