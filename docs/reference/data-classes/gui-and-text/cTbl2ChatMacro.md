# `cTbl2ChatMacro`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cTbl2ChatMacro : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rTbl2ChatMacro.h` |
| Reached from | [`rTbl2ChatMacro`](../../resource-classes/gui-and-text/rTbl2ChatMacro.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMacro` | `MtString` | 8 |  |
| 0x10 | `mCmdId` | `u32` |  |  |
| 0x14 | `mHelpMsgId` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cTbl2ChatMacro::MyDTI::newInstance` (`shared/rTbl2ChatMacro.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rTbl2ChatMacro.cpp`)
- `getDataNum` (`shared/rTbl2ChatMacro.cpp`)
- `load` (`shared/rTbl2ChatMacro.cpp`)
- `loadCore` (`shared/rTbl2ChatMacro.cpp`)
- `rTbl2ChatMacro::loadData` (`shared/rTbl2ChatMacro.cpp`)
- `save` (`derived/rTbl2ChatMacro.save.cpp`)
- `~MtTypedArray` (`shared/sGUIExt.cpp`)
- `~rTbl2` (`shared/rTbl2ChatMacro.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rTbl2ChatMacro`](../../resource-classes/gui-and-text/rTbl2ChatMacro.md)

<!-- data-model:generated end -->
