# `cEfcHandle`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEfcHandle : MtObject` |
| Size | 136 bytes (0x88), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cEfcHandle.h` |
| Held by | `cEfcHandle::mpNext`, `cStageEpvCtrl::mStageEfcHandle` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpNext` | `cEfcHandle*` |  |  |
| 0x10 | `mRefCount` | `u32` |  |  |
| 0x14 | `UnitType` | `u32` |  |  |
| 0x18 | `UniqueID` | `u64` |  |  |
| 0x20 | `GroupID` | `u64[8]` |  |  |
| 0x60 | `mpOwner` | `cUnit*` |  |  |
| 0x68 | `mE2DType` | `u32` |  |  |
| 0x6c | `mIndex` | `s32` |  |  |
| 0x70 | `mElement` | `s32` |  |  |
| 0x74 | `mEventNo` | `u32` |  |  |
| 0x78 | `mpEventOwner` | `cUnit*` |  |  |
| 0x80 | `mArrowJointNo` | `s32` |  |  |

## Enums

### `cEfcHandle::EFC_UNIT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_UNIT_TYPE_EFFECT` | 0 |  |
| `EFC_UNIT_TYPE_EFFECT2D` | 1 |  |
| `EFC_UNIT_TYPE_SIMPLE` | 2 |  |
| `EFC_UNIT_TYPE_CAMERA` | 3 |  |
| `EFC_UNIT_TYPE_PRJTEX` | 4 |  |
| `EFC_UNIT_TYPE_INVALID` | 5 |  |
| `EFC_UNIT_TYPE_MAX` | 6 |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cEfcHandle`; no value of `cEfcHandle` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cFSMOrder::stateUpdateSetEffect` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cFSMUnit::stateUpdateSetEffect` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cOcdBase::callOcdEffectFinal` (`recompilation/src/DD_ONLINE/prog/cOcdBase.cpp`)
- `cPlActWpnBow::setEffect` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cWSCEpv::updateCmd` (`recompilation/src/DD_ONLINE/prog/rWeatherScript.cpp`)
- `cWeatherScript::updateScriptCore` (`recompilation/src/DD_ONLINE/prog/cWeatherScript.cpp`)
- `cpChantCommand::setBeginCommandEffectPos` (`recompilation/src/DD_ONLINE/prog/cpChantCommand.cpp`)
- `cpCorePointCtrl::getActiveCorePointPos` (`recompilation/src/DD_ONLINE/prog/cpCorePointCtrl.cpp`)
- `cpEffectStatusManager::getEfcHandle` (`recompilation/src/DD_ONLINE/prog/cpEffectStatusManager.cpp`)
- `cpEffectStatusManager::setSynchronizeEffect` (`recompilation/src/DD_ONLINE/prog/cpEffectStatusManager.cpp`)
- `cpHugeble::setHugebleDeathEff` (`recompilation/src/DD_ONLINE/prog/cpHugeble.cpp`)
- `cpJob03::updateEfcHandle` (`recompilation/src/DD_ONLINE/prog/cpJob03.cpp`)
- `cpJob09::requestAreaEffect` (`recompilation/src/DD_ONLINE/prog/cpJob09.cpp`)
- `sEffectExt::addCameraEffectUnit` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::addEffect2DUnit` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::addEffectUnit` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::addInvalidHandle` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::addOnceRequestEffectTypeSuperErosionCamData` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::cZoneEffectUnit::~cZoneEffectUnit` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::endEffect` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::epvSetPos` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::epvSetScale` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::epvSetTimer` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::epvSetTransparency` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::epvSetTransparencyAll` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- and 43 more

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
