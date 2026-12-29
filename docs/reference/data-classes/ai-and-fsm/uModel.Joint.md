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
| 0x8 | `mpConstraint` | `uModel::Constraint*` |  | The constraint on the joint, if any: it adjusts the world matrix after that is computed (`uModel::updateJointWorldMatrix`). |
| 0x10 | `mLength` | `f32` |  | The bone's length, from the model file's joint record. |
| 0x14 | `mDepth` | `u32` |  | How many joints stand above it in the skeleton; 0 for a root (`uModel::calcJointDepth`). The order in which the joints are computed follows it. `uModel::calcJointDependency` later counts it anew, so that a joint also comes after the joints its constraint reads *(inferred from the name: the function that counts, `calcJointDependDepth`, is a stub)*. |
| 0x20 | `mWmat` | `MtMatrix` | 64 | The joint's world matrix. |
| 0x60 | `mOffset` | `MtVector3` | 16 | Its position relative to its parent at rest, from the model file. |
| 0x70 | `mQuat` | `MtQuaternion` | 16 | Its present rotation relative to its parent; the motion layers set it (`uModel::updateMotionJointParam`). |
| 0x80 | `mScale` | `MtVector3` | 16 | Its present scale. `uModel::updateMotionJointParam` sets it to 1; its variant `updateMotionJointParamEx`, which may set another, is a stub. |
| 0x90 | `mTrans` | `MtVector3` | 16 | Its present position relative to its parent; the motion layers set it. |
| 0xa0, bit 0 | `mAttr` | `u32 : 8` | 8 bits | The flags of `ATTRIBUTE`, below. |
| 0xa0, bit 8 | `mParentIndex` | `u32 : 8` | 8 bits | The index of the parent joint; 255 for none. |
| 0xa0, bit 16 | `mType` | `u32 : 8` | 8 bits | The joint's type; 0 when the model is set. A motion can set another (`uModel::setupMotionParam`), which makes the joint the first of a chain of two to four joints that inverse kinematics moves *(inferred from the flag's name, `MJS_USE_BIK`)*. |
| 0xa0, bit 24 | `mNo` | `u32 : 8` | 8 bits | The joint's number, from the model file. |
| 0xa4, bit 0 | `mSymmetryIndex` | `u32 : 8` | 8 bits | The index of the joint on the other side of the body, from the model file *(inferred: the name)*. |
| 0xa4, bit 8 | `mChildNum` | `u32 : 8` | 8 bits | How many joints have it as their parent. |
| 0xa4, bit 16 | `mPreUpdate` | `u32 : 1` | 1 bits | Set for a joint with a constraint and for every joint above it (`uModel::calcJointDepth`); an update can be limited to these. |
| 0xa4, bit 17 | `mCalcFlag` | `u32 : 1` | 1 bits | A work flag of `uModel::calcJointDependency`, which clears it. |
| 0xa4, bit 18 | `mReserved` | `u32 : 14` | 14 bits | Not used *(inferred: the name)*. |
| 0xa8 | `mpModel` | `uModel*` |  | The model the joint belongs to. |
| 0xb0 | `mShaderAttributes` | `MtColor` | 4 | Attributes for the shaders, one colour per joint *(inferred: the name)*. |

## Enums

### `uModel::Joint::ATTRIBUTE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `A_DISABLE_MOTION` | 1 | The motion layers leave the joint as it is (`uModel::updateMotionJointParam`). |
| `A_IK_CORRECT` | 2 |  |
| `A_IK_TRIGGER` | 4 |  |
| `A_INVERSE_ROTATE` | 8 |  |
| `A_SKIN` | 16 |  |
| `A_DISABLE_CALC_WMAT` | 32 | The joint's world matrix is not computed (`uModel::updateJointWorldMatrix`). |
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
