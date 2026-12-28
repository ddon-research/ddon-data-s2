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

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cTbl2ChatMacro`; no value of `cTbl2ChatMacro` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rTbl2ChatMacro::loadData` (`recompilation/src/DD_ONLINE/prog/rTbl2ChatMacro.cpp`)
- `sGUIExt::cChatMacro::analyzeCmdPart` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::loadResidentResource` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rTbl2ChatMacro`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rTbl2ChatMacro`](../../resource-classes/gui-and-text/rTbl2ChatMacro.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Friends, mail, chat and the Caplink](../../../explanation/features/social.md).

## Sample

A file of [`rTbl2ChatMacro`](../../resource-classes/gui-and-text/rTbl2ChatMacro.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/00_param/chat_macro.tcm.json`](/client/02030004-v2/ui/gui_cmn/ui/00_param/chat_macro.tcm.json).
