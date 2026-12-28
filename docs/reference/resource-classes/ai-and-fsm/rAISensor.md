---
status: reconstructed
---

# rAISensor

A character's senses: a list of sensor volumes, each a sphere with a direction and effective angle, attached to a joint and filtered by category, group and status flags; one file per enemy and one for [pawns](../../glossary.md#pawn) *([inferred](../../glossary.md#inferred) from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sn2` |
| Version | 1 (`DATA_VERSION`): `u32` at 0x4 after the magic `SNR2` (`MAGIC_NUM` 0x32524e53); 1 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x79ef41fe` |
| [Base chain](../../glossary.md#base-chain) | `rAISensor : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAISensor.h`](/recompilation/src/DD_ONLINE/prog/rAISensor.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 373 loose; 373 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 373 of 373 files |
| Save | own 0; derived 373 of 373 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rAISensor::load` (0x641060) reads, through a 4,096-byte `MtDataReader`:

1. `mMagic` (0x70, `u32`), which must be `SNR2`;
2. `mVersion` (0x74, `u32`), which must be 1;
3. `mNodes` (0x78) with `nDDOIO::readMtArray`: a count, then each `cAISensorNodeRes` by its own `load` (inlined): `mSphere` (0x10, `MtSphere`), `mDir` (0x20, `MtVector3`), `mEffectiveAngle` (0x30), `mJntNo` (0x34), `mCategoryFlag` (0x38, `cBitSet<32>`), `mGroupFlag`, `mUserFlag`, `mStatusFlag` (0x3c to 0x44).

A wrong magic or version returns false. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em0101.sn2` (236 bytes): 4 records in the extractor's `AisensorNodeResList` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

## Data model

A character's senses: each sensor is a sphere and a cone on a joint that detects objects of given categories and groups. A file lists the sensors of one character. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rAISensor` holds its data in: 6 types with 28 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAISensor.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAISensorNodeRes`](../../data-classes/ai-and-fsm/cAISensorNodeRes.md) | One sensor: a sphere and cone on a joint, and what it detects. *(inferred)* | `cAIResource` | 8 |
| `rAISensor::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| [`uModel::Joint`](../../data-classes/ai-and-fsm/uModel.Joint.md) |  | `MtObject` | 19 |

### Fields of `rAISensor`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mMagic` | `u32` |  | The file's magic number. |
| 0x74 | `mVersion` | `u32` |  | The file's version. |
| 0x78 | `mNodes` | `MtTypedArray<cAISensorNodeRes>` | 32 | The sensors, one `cAISensorNodeRes` each. |

### Nested types

#### `rAISensor::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIResource` | 0 | 8 | [`cAIResource`](../../data-classes/ai-and-fsm/cAIResource.md) |
| `cAISensorNodeRes` | 8 | 80 | [`cAISensorNodeRes`](../../data-classes/ai-and-fsm/cAISensorNodeRes.md) |
| `nDDOUtility::cBitSet<32>` | 1 | 4 | [`nDDOUtility::cBitSet<32>`](../../data-classes/shared/nDDOUtility.cBitSet-32.md) |
| `uModel::Constraint` | 0 | 8 | [`uModel::Constraint`](../../data-classes/ai-and-fsm/uModel.Constraint.md) |
| `uModel::Joint` | 19 | 192 | [`uModel::Joint`](../../data-classes/ai-and-fsm/uModel.Joint.md) |

### Readers

- `cAIFSM::Core::ClearTransitionFromAllOnceParam::MyDTI::newInstance` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAreaHit::getTargetPos` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `cBakeModelEx::getJointFromIndex` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::issueBakedSoftModel` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cCnsBoneScaleCtrl::setScaleCtrl` (`recompilation/src/DD_ONLINE/prog/uCnsBoneScale.cpp`)
- `cEnemyThinkName::cEnemyThink::checkWallBetweenTarget` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cFSMUnit::uEvHeadTarget::updateParam` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cHitGeom::updateRangeCheckMat` (`recompilation/src/DD_ONLINE/prog/cHitGeom.cpp`)
- `cHumanActWallClimbBase::checkClimbWallError` (`recompilation/src/DD_ONLINE/prog/cHumanActionClimb.cpp`)
- `cJob01AttackL_Charge_Begin::init` (`recompilation/src/DD_ONLINE/prog/cJob01Action.cpp`)
- `cJob02Custom04PullUp::move` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob02Custom04WireThrow::move` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob02Custom05DropAttack::move` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob02Custom10::move` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob02Custom14::move` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob02Custom14_Air::move` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob02WireTemplate<ParentClass>::setWireJointPos` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob02WireThrow::move` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob02WireThrowAir::move` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob03Custom13Atk::shlShot` (`recompilation/src/DD_ONLINE/prog/cJob03Action.cpp`)
- `cJob03Custom14AttackBase<cJob03ClimbBase>::shlShot` (`recompilation/src/DD_ONLINE/prog/cJob03Action.cpp`)
- `cJob06ClimbEnemyAttack::init` (`recompilation/src/DD_ONLINE/prog/cJob06Action.cpp`)
- `cJob09AttackLFinishBase<cHumanActBase>::move` (`recompilation/src/DD_ONLINE/prog/cJob09Action.cpp`)
- `cJob09AttackLFinishBase<cJob09AttackLClimbBase>::move` (`recompilation/src/DD_ONLINE/prog/cJob09Action.cpp`)
- `cJob09AttackLLoopBase<cHumanActBase>::move` (`recompilation/src/DD_ONLINE/prog/cJob09Action.cpp`)
- and 212 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 1,113 records in 373 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 373 | 1,113 | 2 | 3 | 4 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.sn2` | 302 | 970 |
| `nativePC/rom/EM/EM#/pw/*.sn2` | 56 | 112 |
| `nativePC/rom/EM/EM#/obj/em/emEnvCommon/params/*.sn2` | 13 | 26 |
| `nativePC/rom/pawn/pw/*.sn2` | 2 | 5 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `CategoryFlag` |  | 1,113 | 2 |  |  | `[2]` (996), `[4294967295]` (117) |
| `Dir.X` |  | 1,113 | 2 | `0.0` | `0.0` | `0.0` (916), `-0.0` (197) |
| `Dir.Y` |  | 1,113 | 1 | `0.0` | `0.0` | `0.0` (1,113) |
| `Dir.Z` |  | 1,113 | 2 | `-1.0` | `1.0` | `1.0` (866), `-1.0` (247) |
| `EffectiveAngle` |  | 1,113 | 45 | `0.62831855` | `6.2831855` | `6.2831855` (499), `4.398227` (75), `1.8849523` (55) |
| `GroupFlag` |  | 1,113 | 5 | `1` | `6` | `1` (483), `2` (313), `5` (255) |
| `JntNo` |  | 1,113 | 1 | `-1` | `-1` | `-1` (1,113) |
| `Sphere.Pos.X` |  | 1,113 | 1 | `0.0` | `0.0` | `0.0` (1,113) |
| `Sphere.Pos.Y` |  | 1,113 | 3 | `0.0` | `50.0` | `40.0` (575), `0.0` (424), `50.0` (114) |
| `Sphere.Pos.Z` |  | 1,113 | 1 | `0.0` | `0.0` | `0.0` (1,113) |
| `Sphere.R` |  | 1,113 | 26 | `200.0` | `100000.0` | `3000.0` (288), `1600.0` (106), `5000.0` (80) |
| `StatusFlag` |  | 1,113 | 2 | `0` | `1` | `1` (724), `0` (389) |
| `StatusFlagType` |  | 1,113 | 2 |  |  | `["SENSOR_STATUSFLAG_CHECK_SBC_RAY"]` (724), `["SENSOR_STATUSFLAG_NONE"]` (389) |
| `UserFlag` |  | 1,113 | 2 | `0` | `4294967295` | `0` (1,058), `4294967295` (55) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AISensorNodeRes` | 1,113 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em0101.sn2`.

<!-- data-model:statistics end -->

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

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em0101.sn2.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em0101.sn2.json).
