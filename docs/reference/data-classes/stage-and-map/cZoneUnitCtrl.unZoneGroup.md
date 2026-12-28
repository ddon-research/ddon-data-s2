# `cZoneUnitCtrl::unZoneGroup`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cZoneUnitCtrl::unZoneGroup` |
| Size | 2 bytes (0x2), a union |
| Header | `recompilation/src/DD_ONLINE/prog/cZoneUnitCtrl.h` |
| Held by | `nDDOUtility::cArray<cZoneUnitCtrl::unZoneGroup, 8>::elems` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `cZoneUnitCtrl::unZoneGroup::anonymous_type` |  |  |
| 0x0 | `handle` | `s8` |  |  |
| 0x1 | `group` | `s8` |  |  |
| 0x0 | `all` | `s16` |  |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cZoneUnitCtrl::unZoneGroup`; no value of `cZoneUnitCtrl::unZoneGroup` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cZoneUnitCtrl::isOmContentsArrayCheck` (`recompilation/src/DD_ONLINE/prog/cZoneUnitCtrl.cpp`)

## Related

- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
