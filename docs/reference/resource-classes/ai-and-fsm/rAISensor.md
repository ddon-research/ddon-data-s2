---
status: reconstructed
---

# rAISensor

A character's senses: a list of sensor volumes, each a sphere with a direction and effective angle, attached to a joint and filtered by category, group and status flags; one file per enemy and one for pawns *(inferred from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sn2` |
| Version | 1 (`DATA_VERSION`): `u32` at 0x4 after the magic `SNR2` (`MAGIC_NUM` 0x32524e53); 1 in 64 of 64 sampled files |
| DTI id | `0x79ef41fe` |
| Base chain | `rAISensor : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAISensor.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 373 loose; 373 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 373 of 373 |
| Save | own 0; derived 373 of 373 |
| Status | whole |

## Inner workings

`rAISensor::load` (0x641060) reads, through a 4,096-byte `MtDataReader`:

1. `mMagic` (0x70, `u32`), which must be `SNR2`;
2. `mVersion` (0x74, `u32`), which must be 1;
3. `mNodes` (0x78) with `nDDOIO::readMtArray`: a count, then each `cAISensorNodeRes` by its own `load` (inlined): `mSphere` (0x10, `MtSphere`), `mDir` (0x20, `MtVector3`), `mEffectiveAngle` (0x30), `mJntNo` (0x34), `mCategoryFlag` (0x38, `cBitSet<32>`), `mGroupFlag`, `mUserFlag`, `mStatusFlag` (0x3c to 0x44).

A wrong magic or version returns false. The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em0101.sn2` (236 bytes): 4 records in the extractor's `AisensorNodeResList` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 |
| --- | --- | --- | --- | --- |
| `CategoryFlag` | [2] | [2] | [2] | [2] |
| `Dir` | {X: 0, Y: 0, Z: 1} | {X: 0, Y: 0, Z: 1} | {X: -0, Y: 0, Z: -1} | {X: 0, Y: 0, Z: 1} |
| `EffectiveAngle` | 2.79253 | 4.39823 | 1.88495 | 6.28319 |
| `GroupFlag` | 5 | 1 | 1 | 2 |
| `JntNo` | -1 | -1 | -1 | -1 |
| `Sphere` | {Pos: {…}, R: 1600} | {Pos: {…}, R: 1300} | {Pos: {…}, R: 200} | {Pos: {…}, R: 3000} |
| `StatusFlag` | 1 | 1 | 1 | 0 |
| `StatusFlagType` | ["SENSOR_STATUSFLAG_CHECK_SBC_RAY"] | ["SENSOR_STATUSFLAG_CHECK_SBC_RAY"] | ["SENSOR_STATUSFLAG_CHECK_SBC_RAY"] | ["SENSOR_STATUSFLAG_NONE"] |

The first 8 of 9 members.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 373 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 37 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 37 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em0101.sn2` | 236 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM011013/pw/sensor.sn2` | 124 | `EM/EM011013/pw` |
| `pawn.arc:pw\sensor` | 56 packed, 124 unpacked | `.` |
