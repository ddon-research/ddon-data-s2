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
| 0x18 | `mSerialNumber` | `u32` |  | The row's serial number. *(inferred: the name)* |
| 0x1c | `mCustomSortNo` | `u32` |  | The row's place in the custom list. *(inferred: the name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)
- `getDataNum` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)
- `load` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)
- `loadCore` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)
- `nKeyConfigTextTable::cKeyText::MyDTI::newInstance` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)
- `nMenuKeyConfig::KeyListItems::getDetail` (`shared/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getGroupId` (`shared/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getKeyCustom` (`shared/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getKeyCustomData` (`shared/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getSerialNumber` (`shared/nMenuKeyConfig.cpp`)
- `rKeyConfigTextTable::getSortedData` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)
- `rKeyConfigTextTable::loadData` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)
- `rKeyConfigTextTable::setCustomSortNo` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)
- `save` (`derived/rKeyConfigTextTable.save.cpp`)
- `~MtTypedArray` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)
- `~rTbl2` (`rKeyConfigTextTable/rKeyConfigTextTable.cpp`)

## Related

- Base: [`cUIObject`](cUIObject.md)
- The resource: [`rKeyConfigTextTable`](../../resource-classes/gui-and-text/rKeyConfigTextTable.md)

<!-- data-model:generated end -->
