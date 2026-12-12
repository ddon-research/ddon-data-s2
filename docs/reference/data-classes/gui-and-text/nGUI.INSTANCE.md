# `nGUI::INSTANCE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::INSTANCE` |
| Size | 56 bytes (0x38), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pInstance` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  | The instance's id. |
| 0x4 | `attr` | `u32` |  | The instance's attributes. *(inferred: the name)* |
| 0x8 | `nextIndex` | `u32` |  | The index of the next sibling instance. *(inferred: the name)* |
| 0xc | `childIndex` | `u32` |  | The index of the first child instance. *(inferred: the name)* |
| 0x10 | `initParamNum` | `u32` |  | The number of initial parameters, from `initParamIndex` on. |
| 0x18 | `(anonymous)` | `nGUI::INSTANCE::anonymous_type` |  | A union: an offset, index or id in the file, the pointer `setData` puts in its place. |
| 0x18 | `nameOffset` | `u32` |  | The offset of the instance's name in the string pool. |
| 0x18 | `pName` | `MT_CTSTR` |  | The instance's name. |
| 0x20 | `(anonymous)` | `nGUI::INSTANCE::anonymous_type` |  | A union: an offset, index or id in the file, the pointer `setData` puts in its place. |
| 0x20 | `dtiId` | `u32` |  | The DTI id of the instance's class: `cGUIInstNull`, `cGUIInstScissorMask`, `cGUIInstAnimation`, `cGUIInstAnimVariable` or `cGUIInstAnimControl` (`setData` counts each). |
| 0x20 | `pDti` | `const MtDTI*` |  | The instance's class (`MtDTI::from(dtiId)`). |
| 0x28 | `(anonymous)` | `nGUI::INSTANCE::anonymous_type` |  | A union: an offset, index or id in the file, the pointer `setData` puts in its place. |
| 0x28 | `initParamIndex` | `u32` |  | The index of its first initial parameter. |
| 0x28 | `pInitParam` | `nGUI::INIT_PARAM*` |  | Its first initial parameter. |
| 0x30 | `(anonymous)` | `nGUI::INSTANCE::anonymous_type` |  | A union: an offset, index or id in the file, the pointer `setData` puts in its place. |
| 0x30 | `extendDataOffset` | `u32` |  | The offset of its extra data in the extend-data pool, 0xffffffff for none. |
| 0x30 | `pExtendData` | `void*` |  | Its extra data, or null. |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::INSTANCE`; no value of `nGUI::INSTANCE` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::getInstanceNeedObjectInfoPtr` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::loadEnd` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out
- `uGUI::getInstanceFromName` (`recompilation/src/XFramework/uGUI.cpp`)

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Parties](../../../explanation/features/parties.md), [Entry board, quick party and raids](../../../explanation/features/entry-board.md), [Clans](../../../explanation/features/clans.md) and [Friends, mail, chat and the Caplink](../../../explanation/features/social.md).

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
