# `cShotReqInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShotReqInfo : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShotReqInfo.h` |
| Reached from | [`rShotReqInfo`](../../resource-classes/game-data-tables/rShotReqInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mShotGroup` | `u32` |  | The group of the shot in the enemy's shell list: 0 or 1. *(inferred: the field name)* |
| 0xc | `mShotIndex` | `u32` |  | The shot's index in the group. *(inferred: the field name)* |
| 0x10 | `mSetTarget` | `u32` |  | The target mode, 0 or 1. *(inferred: the field name)* |
| 0x14 | `mJointNo` | `u32` |  | The joint the shot is fired from; 255 (none) in 2,329 of 2,940. *(inferred: the field name and values)* |
| 0x18 | `mIsConst` | `bool` |  | Whether the offset is constant. *(inferred: the field name)* |
| 0x20 | `mOffsetPos` | `MtVector3` | 16 | The offset of the firing point. *(inferred: the field name)* |
| 0x30 | `mOffsetDir` | `MtVector3` | 16 | The direction offset, in degrees (15, 30, 90, 180). *(inferred: the field name and values)* |
| 0x40 | `mIsLockOnTarget` | `bool` |  | Whether the shot locks on; false in every record. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cShotReqInfo` records: 2940 records in 137 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mShotGroup` | 0x8 | 2940 | 2 | `0` | `1` | `0` (2634), `1` (306) |
| `mShotIndex` | 0xc | 2940 | 92 | `0` | `120` | `0` (1737), `1` (126), `6` (81) |
| `mSetTarget` | 0x10 | 2940 | 2 | `0` | `1` | `0` (2832), `1` (108) |
| `mJointNo` | 0x14 | 2940 | 28 | `0` | `255` | `255` (2329), `4` (225), `8` (82) |
| `mIsConst` | 0x18 | 2940 | 2 |  |  | `false` (2845), `true` (95) |
| `mIsLockOnTarget` | 0x40 | 2940 | 1 |  |  | `false` (2940) |

## Where the code reads it

- `allocData` (`rShotReqInfo/rShotReqInfo.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cShotReqInfo::MyDTI::newInstance` (`rShotReqInfo/rShotReqInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rShotReqInfo/rShotReqInfo.cpp`)
- `getDataNum` (`rShotReqInfo/rShotReqInfo.cpp`)
- `load` (`rShotReqInfo/rShotReqInfo.cpp`)
- `loadCore` (`rShotReqInfo/rShotReqInfo.cpp`)
- `rShotReqInfo::loadData` (`rShotReqInfo/rShotReqInfo.cpp`)
- `save` (`derived/rShotReqInfo.save.cpp`)
- `~rTbl2` (`rShotReqInfo/rShotReqInfo.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShotReqInfo`](../../resource-classes/game-data-tables/rShotReqInfo.md)

<!-- data-model:generated end -->
