# `cResPathEx`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cResPathEx : cResPathBase` |
| Size | 8 bytes (0x8), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cResPath.h` |
| Held by | `rEditStageParam::Info::mpEpv`, `rEditStageParam::Info::mpRoomWep`, `rEditStageParam::Info::mpSkyWep`, `rStageCustomParts::Info::mEfcColorZone`, `rStageCustomParts::Info::mEfcCtrlZone`, `rStageCustomParts::Info::mIndoorZoneEfc`, `rStageCustomParts::Info::mIndoorZoneScr`, `rStageCustomParts::Info::mLightAndFogZone`, `rStageCustomParts::Info::mSoundAreaInfo`, `rStageCustomParts::Info::mZoneStatus`, `rStageCustomParts::Info::mZoneUnitCtrl`, `rStageJoint::Info::mEfcColorZone`, `rStageJoint::Info::mEfcCtrlZone`, `rStageJoint::Info::mIndoorZoneEfc`, `rStageJoint::Info::mIndoorZoneScr`, `rStageJoint::Info::mLightAndFogZone`, `rStageJoint::Info::mZoneStatus`, `rStageJoint::Info::mZoneUnitCtrl` |
| Reached from | [`rEditStageParam`](../../resource-classes/stage-and-map/rEditStageParam.md), [`rStageCustom`](../../resource-classes/stage-and-map/rStageCustom.md), [`rStageCustomParts`](../../resource-classes/stage-and-map/rStageCustomParts.md), [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md), [`rStageJoint`](../../resource-classes/stage-and-map/rStageJoint.md) |

## Fields

No data members.

## Values

The reconstruction's own `load` ran over 327 files of the resource classes that hold `cResPathEx`; no value of `cResPathEx` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rStageJoint::Info::hasInfo` (`recompilation/src/DD_ONLINE/prog/rStageJoint.cpp`)

## Related

- Base: [`cResPathBase`](cResPathBase.md)
- The resource classes: [`rEditStageParam`](../../resource-classes/stage-and-map/rEditStageParam.md), [`rStageCustom`](../../resource-classes/stage-and-map/rStageCustom.md), [`rStageCustomParts`](../../resource-classes/stage-and-map/rStageCustomParts.md), [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md), [`rStageJoint`](../../resource-classes/stage-and-map/rStageJoint.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEditStageParam`](../../resource-classes/stage-and-map/rEditStageParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/scr/ce/edit_stage.esp.json`](/client/02030004-v2/character_edit_select/scr/ce/edit_stage.esp.json).
