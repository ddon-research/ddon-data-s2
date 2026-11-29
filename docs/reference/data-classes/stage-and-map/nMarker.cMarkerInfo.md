# `nMarker::cMarkerInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nMarker::cMarkerInfo : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nMarker.h` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPosList` | `nMarker::cMarkerInfo::Vector3Array` | 32 | The marker positions *(inferred: the name)*. |
| 0x28 | `mCtrlFlagList` | `nMarker::cMarkerInfo::CtrlFlagArray` | 32 | One control flag per position *(inferred: the name)*. |
| 0x48 | `mStageNo` | `s16` |  | The stage the markers are in, a stage-list number. |
| 0x4a | `mIsAdjoin` | `bool` |  | The markers lead to an adjoining stage *(inferred: the name)*. |

## Values

No `nMarker::cMarkerInfo` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `nMarker::cMarkerInfo::MyDTI::newInstance` (`shared/nMarker.cpp`)
- `nQuest::cQuestMarker::getMarkerInfo` (`shared/nQuest.cpp`)
- `nQuest::cQuestMarker::getMarkerInfoPtr` (`shared/nQuest.cpp`)
- `rStageConnect::getMarKerPos` (`rStageConnect/rStageConnect.cpp`)
- `rStageConnect::getMarKerPosSub` (`rStageConnect/rStageConnect.cpp`)
- `sMarker::getFieldAreaAdjoinMarkerInfo` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getFieldAreaAdjoinMarkerInfoFromCache` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getMarkerInfoFieldArea` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getMarkerInfoStage` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getMarkerInfoStageWarp` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getStageAdjoinMarkerInfo` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getStageWarpAdjoinMarkerInfo` (`rCharacterEditCameraParam/sMarker.cpp`)
- `uGUIMap::getNearPlayerPosCalc` (`rCharacterEditCameraParam/uGUIMap.cpp`)
- `~MtTypedArray` (`rCharacterEditCameraParam/sMarker.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
