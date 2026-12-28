# `uModel::Joint`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `uModel::Joint : MtObject` |
| Size | 192 bytes (0xc0), a class |
| Header | `recompilation/src/XFramework/uModel.h` |
| Reached from | [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpConstraint` | `uModel::Constraint*` |  |  |
| 0x10 | `mLength` | `f32` |  |  |
| 0x14 | `mDepth` | `u32` |  |  |
| 0x20 | `mWmat` | `MtMatrix` | 64 |  |
| 0x60 | `mOffset` | `MtVector3` | 16 |  |
| 0x70 | `mQuat` | `MtQuaternion` | 16 |  |
| 0x80 | `mScale` | `MtVector3` | 16 |  |
| 0x90 | `mTrans` | `MtVector3` | 16 |  |
| 0xa0, bit 0 | `mAttr` | `u32 : 8` | 8 bits |  |
| 0xa0, bit 8 | `mParentIndex` | `u32 : 8` | 8 bits |  |
| 0xa0, bit 16 | `mType` | `u32 : 8` | 8 bits |  |
| 0xa0, bit 24 | `mNo` | `u32 : 8` | 8 bits |  |
| 0xa4, bit 0 | `mSymmetryIndex` | `u32 : 8` | 8 bits |  |
| 0xa4, bit 8 | `mChildNum` | `u32 : 8` | 8 bits |  |
| 0xa4, bit 16 | `mPreUpdate` | `u32 : 1` | 1 bits |  |
| 0xa4, bit 17 | `mCalcFlag` | `u32 : 1` | 1 bits |  |
| 0xa4, bit 18 | `mReserved` | `u32 : 14` | 14 bits |  |
| 0xa8 | `mpModel` | `uModel*` |  |  |
| 0xb0 | `mShaderAttributes` | `MtColor` | 4 |  |

## Enums

### `uModel::Joint::ATTRIBUTE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `A_DISABLE_MOTION` | 1 |  |
| `A_IK_CORRECT` | 2 |  |
| `A_IK_TRIGGER` | 4 |  |
| `A_INVERSE_ROTATE` | 8 |  |
| `A_SKIN` | 16 |  |
| `A_DISABLE_CALC_WMAT` | 32 |  |
| `A_DISABLE_INTERPOLATE` | 64 |  |

## Values

The reconstruction's own `load` ran over 373 files of the resource classes that hold `uModel::Joint`; no value of `uModel::Joint` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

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
- `cJob09AttackLLoopBase<cJob09AttackLClimbBase>::move` (`recompilation/src/DD_ONLINE/prog/cJob09Action.cpp`)
- and 202 more

## Related

- Base: `MtObject`
- The resource class: [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md)

<!-- data-model:generated end -->
