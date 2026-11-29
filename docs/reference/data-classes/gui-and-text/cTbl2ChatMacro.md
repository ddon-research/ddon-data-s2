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
| 0x8 | `mMacro` | `MtString` | 8 | The command's text as typed in chat. *(inferred: the name)* |
| 0x10 | `mCmdId` | `u32` |  | The command it runs (`sGUIExt::cChatMacro`). *(inferred: the name)* |
| 0x14 | `mHelpMsgId` | `u32` |  | Its help text, a message index; `sGUIExt::cChatMacro::cmdHELP` reads a message count there. *(inferred: the name and the inlined `getMessageNum`)* |

## Values

No `cTbl2ChatMacro` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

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

**See also:** how the game uses this class in [Friends, mail, chat and the Caplink](../../../explanation/features/social.md).
