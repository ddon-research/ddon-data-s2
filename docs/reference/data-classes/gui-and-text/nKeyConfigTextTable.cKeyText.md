# `nKeyConfigTextTable::cKeyText`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nKeyConfigTextTable::cKeyText : cUIObject : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.h` |
| Reached from | [`rKeyConfigTextTable`](../../resource-classes/gui-and-text/rKeyConfigTextTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKeyCustom` | `u32` |  | The action that can be assigned a key, 28 for the first of the 79 rows. *(inferred: the name)* |
| 0xc | `mDetailMsgId` | `u32` |  | The action's description, a message index into the key config screen's `.gmd`. *(inferred: the name)* |
| 0x10 | `mSortNo` | `u32` |  | The row's place in the list (1000, 1001, …). *(inferred: the name and the values)* |
| 0x14 | `mGroupMsgId` | `u32` |  | The heading the row is listed under, a message index. *(inferred: the name)* |
| 0x18 | `mSerialNumber` | `u32` |  | *Not in the file:* `rKeyConfigTextTable::loadData` reads the four members before it only. The row's place in the sorted list, from 1, which `rKeyConfigTextTable::createSortedArray` sets and the key-configuration menu reads. |
| 0x1c | `mCustomSortNo` | `u32` |  | *Not in the file:* set at run time by `rKeyConfigTextTable::setCustomSortNo`. The row's place in the custom list. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `nKeyConfigTextTable::cKeyText` records: 79 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyCustom` | 0x8 | 79 | 79 | `1` | `129` | `1` (1), `10` (1), `105` (1) |
| `mDetailMsgId` | 0xc | 79 | 79 | `0` | `80` | `0` (1), `1` (1), `10` (1) |
| `mSortNo` | 0x10 | 79 | 79 | `1000` | `4403` | `1000` (1), `1001` (1), `1002` (1) |
| `mGroupMsgId` | 0x14 | 79 | 4 | `0` | `3` | `2` (29), `0` (18), `1` (16) |
| `mSerialNumber` | 0x18 | 79 | 1 | `0` | `0` | `0` (79) |
| `mCustomSortNo` | 0x1c | 79 | 1 | `0` | `0` | `0` (79) |

## Where the code reads it

- `CustomPredicate` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `GroupPredicate` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `nKeyConfigTextTable::CustomPredicate` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `nKeyConfigTextTable::GroupPredicate` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `nMenuKeyConfig::KeyListItems::getDetail` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getGroupId` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getKeyCustom` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getKeyCustomData` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getOption` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getOverlapSerialNumber` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getSerialNumber` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `rKeyConfigTextTable::createSortedArray` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `rKeyConfigTextTable::getSortedData` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `rKeyConfigTextTable::loadData` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `rKeyConfigTextTable::setCustomSortNo` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rKeyConfigTextTable`, which the export leaves out

## Related

- Base: [`cUIObject`](cUIObject.md)
- The resource class: [`rKeyConfigTextTable`](../../resource-classes/gui-and-text/rKeyConfigTextTable.md)

<!-- data-model:generated end -->

## Sample

A file of [`rKeyConfigTextTable`](../../resource-classes/gui-and-text/rKeyConfigTextTable.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIKeyConfig/ui/00_param/KeyConfigTextTable.kctt.json`](/client/02030004-v2/ui/uGUIKeyConfig/ui/00_param/KeyConfigTextTable.kctt.json).
