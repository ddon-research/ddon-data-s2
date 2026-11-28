---
status: reconstructed
---

# rBowActParamList

The bow actions' parameters for one job, as a serialized list: per action its camera, shot, charge, stamina and lock-on settings, which movements it allows, its motions and its effects; one file per bow job (`job03_bow_param`, `job08_bow_param`) *(the grouping is inferred from the property names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.bap` |
| Version | XFS 15, minor version 20 (`DATA_VERSION = 20`); `u16` at 0x6 is 20 in 2 of 2 files |
| DTI id | `0x5b334013` |
| Base chain | `rBowActParamList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rBowActParamList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 2 of 2 |
| Save | own 2 of 2 |
| Status | whole |

## Inner workings

`rBowActParamList::load` (0x648a00) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 20, this, MODE_STATE)`, which fills `mParamList` (0x70, `MtArray`) with the parameter objects the file holds; `rBowActParamList::save` (0x648a90) is its mirror, `serializeBinary(out, 20, this, MODE_STATE, &DTI)`.

The parameter objects are `nHumanBow::cBowActParam`. Its `createProperty` registers 130 properties through four helpers: `createPropertyCmn` (camera numbers and shots, `shootType`, critical distances, charge frames and levels, arrow counts, stamina ids, lock-on type and count, accuracy while walking, running, jumping and falling, the magic charge rates), `createPropertyAct` (flags for what the action allows: `isWalk`, `isRun`, `isMovingShot`, `isAirShot` and more), `createPropertyMotion` (`motBgn_Up` through `motChange_Low`) and `createPropertyEffect` (`epvIndex`, `epvNoCharge` and the other effect numbers). `shootCtrlList` (0xe0, an `MtArray`) holds the shot-control objects; the sample's class table names `nHumanBow::cShootCtrlParam`'s properties for them (`waitFrame`, `chargeLv`, `shlGroup`, `shlNo`, the shot angles and their random spread, `recoilPowX` and more). The first sample's class table names the same properties.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 2 loaded by the harness |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/pl/pl000000/param/bowparam/job03_bow_param.bap` | 42,151 | `game_common/obj/pl/pl000000/param/bowparam` |
| `nativePC/rom/game_common/obj/pl/pl000000/param/bowparam/job08_bow_param.bap` | 48,223 | `game_common/obj/pl/pl000000/param/bowparam` |
| `game_common.arc:obj\pl\pl000000\param\bowparam\job03_bow_param` | 4,136 packed, 42,151 unpacked | `.` |
