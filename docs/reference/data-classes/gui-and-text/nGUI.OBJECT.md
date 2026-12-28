# `nGUI::OBJECT`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::OBJECT` |
| Size | 56 bytes (0x38), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pObject` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  | The object's id. |
| 0x4, bit 0 | `initParamNum` | `u32 : 8` | 8 bits | A bit-field: the number of initial parameters. |
| 0x4, bit 8 | `animateParamNum` | `u32 : 8` | 8 bits | A bit-field: the number of animated parameters. *(inferred: the name)* |
| 0x4, bit 16 | `padding` | `u32 : 16` | 16 bits | Unused bits. |
| 0x8 | `nextIndex` | `u32` |  | The index of the next sibling object; 0xFFFFFFFF for none (`cGUIInstAnimation::createAnimation`). |
| 0xc | `childIndex` | `u32` |  | The index of the first child object; 0xFFFFFFFF for none (`cGUIInstAnimation::createAnimation`). |
| 0x10 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  | A union: an offset, index or id in the file, the pointer `setData` puts in its place. |
| 0x10 | `nameOffset` | `u32` |  | The offset of the object's name in the string pool. |
| 0x10 | `pName` | `MT_CTSTR` |  | The object's name. |
| 0x18 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  | A union: an offset, index or id in the file, the pointer `setData` puts in its place. |
| 0x18 | `dtiId` | `u32` |  | The DTI id of the object's class: `cGUIObjText`, `cGUIObjMessage`, `cGUIObjTexture`, `cGUIObjPolygon`, `cGUIObjRoot` and the other `cGUIObj*` kinds `loadEnd` counts. |
| 0x18 | `pDti` | `const MtDTI*` |  | The object's class, null for none (counted as `cGUIObjNull`). |
| 0x20 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  | A union: an offset, index or id in the file, the pointer `setData` puts in its place. |
| 0x20 | `initParamIndex` | `u32` |  | The index of its first initial parameter. |
| 0x20 | `pInitParam` | `nGUI::INIT_PARAM*` |  | Its first initial parameter. |
| 0x28 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  | A union: an offset, index or id in the file, the pointer `setData` puts in its place. |
| 0x28 | `objSequenceIndex` | `u32` |  | The index of its first `OBJ_SEQUENCE`, one per sequence of the animation. |
| 0x28 | `pObjSequence` | `nGUI::OBJ_SEQUENCE*` |  | Its first object sequence. |
| 0x30 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  | A union: an offset, index or id in the file, the pointer `setData` puts in its place. |
| 0x30 | `extendDataOffset` | `u32` |  | The offset of its extra data in the extend-data pool, 0xffffffff for none; for a `cGUIObjChildAnimationRoot` the child animation's id. |
| 0x30 | `pExtendData` | `void*` |  | Its extra data, or null. |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::OBJECT`; no value of `nGUI::OBJECT` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstAnimation::createAnimation` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `cGUIObject::setObjectInfo` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `rGUI::loadEnd` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Parties](../../../explanation/features/parties.md), [Entry board, quick party and raids](../../../explanation/features/entry-board.md), [Clans](../../../explanation/features/clans.md) and [Friends, mail, chat and the Caplink](../../../explanation/features/social.md).

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
