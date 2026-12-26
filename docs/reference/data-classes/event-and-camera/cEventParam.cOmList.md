# `cEventParam::cOmList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEventParam::cOmList : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEventParam.h` |
| Held by | `cEventParam::mOmList` |
| Reached from | [`rEventParam`](../../resource-classes/event-and-camera/rEventParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOmId` | `u32` |  | The object's id, the `mUnitID` its layout record gives it ([rLayout](../../resource-classes/stage-and-map/rLayout.md)); `sOmManager::startCutscene` collects the ids of the objects to load. *(the join to the layout is inferred from the names)* |
| 0xc | `mCtrlType` | `u16` |  | What the event does with the object, a `cEventParam::OM_CTRL_TYPE`: normal, hidden, not placed, updated, or loaded for the cut scene (`OM_CTRL_ARC_LOAD`, 4, the case `startCutscene` collects, up to 64 objects). |
| 0xe | `mLotType` | `u16` |  | The layout file type the object comes from, as `rLayout`'s `mLotType` (scenery, plan and so on). *(inferred: the name)* |
| 0x10 | `mGroupNo` | `s16` |  | The layout group the object belongs to. *(inferred: the name)* |
| 0x12 | `mSetId` | `s16` |  | The object's record id in that layout. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cEventParam::cOmList`; no value of `cEventParam::cOmList` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `aStage::stopMoveUnitOm` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `rEventParam::loadData` (`recompilation/src/DD_ONLINE/prog/rEventParam.cpp`)
- `sOmManager::startCutscene` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEventParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEventParam`](../../resource-classes/event-and-camera/rEventParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Events, cutscenes and the scenario](../../../explanation/features/events.md).

## Sample

A file of [`rEventParam`](../../resource-classes/event-and-camera/rEventParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/event/event_list.evp.json`](/client/02030004-v2/base/event/event_list.evp.json).
