# `cZoneUnitCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cZoneUnitCtrl : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cZoneUnitCtrl.h` |
| Held by | `cOmTreeControl::mZoneUnitCtrl` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLocalGroupID` | `cZoneUnitCtrl::cOmContentsArray` | 16 |  |
| 0x18 | `mLocalGroupNum` | `s8` |  |  |
| 0x19 | `mZoneUnitCtrlType` | `u8` |  |  |
| 0x1a | `mCkZoneType` | `u8` |  |  |
| 0x1b | `mCheckZoneRet` | `bool` |  |  |
| 0x1c | `mNoCheckHandle` | `bool` |  |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cZoneUnitCtrl`; no value of `cZoneUnitCtrl` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `sZoneUnitCtrl::getZoneUnitCtrl` (`recompilation/src/DD_ONLINE/prog/sZoneUnitCtrl.cpp`)
- `sZoneUnitCtrl::move` (`recompilation/src/DD_ONLINE/prog/sZoneUnitCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
