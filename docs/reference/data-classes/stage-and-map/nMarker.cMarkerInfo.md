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

The reconstruction's own `load` ran over 46 files of the resource classes that hold `nMarker::cMarkerInfo`; no value of `nMarker::cMarkerInfo` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `nQuest::cQuestMarker::getMarkerInfo` (`recompilation/src/DD_ONLINE/prog/nQuest.cpp`)
- `nQuest::cQuestMarker::getMarkerInfoPtr` (`recompilation/src/DD_ONLINE/prog/nQuest.cpp`)
- `rStageConnect::getMarKerPos` (`recompilation/src/DD_ONLINE/prog/rStageConnect.cpp`)
- `rStageConnect::getMarKerPosSub` (`recompilation/src/DD_ONLINE/prog/rStageConnect.cpp`)
- `sGUIExt::cMap::getAdjoinInfoPos` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sMarker::cacheWarpAdjoinMarkerInfoStageList` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getFieldAreaAdjoinMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getFieldAreaAdjoinMarkerInfoFromCache` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getMarkerInfoFieldArea` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getMarkerInfoStage` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getMarkerInfoStageWarp` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getStageAdjoinMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getStageWarpAdjoinMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::updateMarkerInfoStageWarpCache` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `uGUIMap::getNearPlayerPosCalc` (`recompilation/src/DD_ONLINE/prog/uGUIMap.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0565/st0565/scr/st0565/etc/st0565.scc.json`](/client/02030004-v2/stage/st0565/st0565/scr/st0565/etc/st0565.scc.json).
