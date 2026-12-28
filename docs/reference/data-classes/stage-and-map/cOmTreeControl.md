# `cOmTreeControl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOmTreeControl : MtObject` |
| Size | 192 bytes (0xc0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cOmControl.h` |
| Held by | `aStage::mOmTreeCtrl` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mbEnableArc` | `bool` |  |  |
| 0x9 | `mbOmInsAdd` | `bool` |  |  |
| 0x10 | `mprSbc` | `res_ptr<rCollision>[2][2]` | 32 |  |
| 0x30 | `mhSbc` | `sCollision::SBC_HANDLE[2][2]` |  |  |
| 0x40 | `mbEnableSBC` | `bool` |  |  |
| 0x50 | `mPos` | `MtVector3` | 16 |  |
| 0x60 | `mQuat` | `MtQuaternion` | 16 |  |
| 0x70 | `mZoneUnitCtrl` | `cZoneUnitCtrl` | 32 |  |
| 0x90 | `mhZoneScr` | `u32` |  |  |
| 0x94 | `mhZoneEfc` | `u32` |  |  |
| 0x98 | `mOmID` | `s32` |  |  |
| 0xa0 | `mpOmParam` | `const cOmParam*` |  |  |
| 0xa8 | `mUniqueId` | `uintptr` |  |  |
| 0xb0 | `mbDirty` | `bool` |  |  |
| 0xb4 | `mDirtyCount` | `u32` |  |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cOmTreeControl`; no value of `cOmTreeControl` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `aStage::initPlantTree` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `sOmManager::applyWorldOffset` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- `sOmManager::createTreeInsCtrl` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- `sOmManager::moveParallel` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- `sOmManager::releaseTreeInsCtrl` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- `sOmManager::setOMPResource` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- `uStageJointMdl::initPlantTree` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)
- `uStageJointMdl::movePlantTree` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
