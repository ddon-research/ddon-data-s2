# `cCamExParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCamExParam : MtObject` |
| Size | 480 bytes (0x1e0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/uCameraGame.h` |
| Reached from | [`rCameraParamList`](../../resource-classes/event-and-camera/rCameraParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `nCameraGame::CAMERA_TYPE` |  |  |
| 0x10 | `mComment` | `MtString` | 8 |  |
| 0x18 | `mRelVer` | `u16` |  |  |
| 0x1c | `mPriority` | `s32` |  |  |
| 0x20 | `mConditionFlag` | `u32` |  |  |
| 0x24 | `mConditionPlDist` | `f32` |  |  |
| 0x28 | `mConditionCamDist` | `f32` |  |  |
| 0x2c | `mQuakeNo` | `s32` |  |  |
| 0x30 | `mIsWaitCameraEnd` | `bool` |  |  |
| 0x34 | `mEnableFrame` | `f32` |  |  |
| 0x38 | `mCantReqFrame` | `f32` |  |  |
| 0x3c | `mRequestGroup` | `s32` |  |  |
| 0x40 | `mCantReqGroupBit` | `u32` |  |  |
| 0x44 | `mCangReqFrameGroup` | `f32` |  |  |
| 0x48 | `mCameraTarget` | `nCameraGame::TARGET_TYPE` |  |  |
| 0x4c | `mGroup` | `u32` |  |  |
| 0x50 | `mId` | `u32` |  |  |
| 0x54 | `mTargetJoint` | `s32` |  |  |
| 0x58 | `mDistance` | `f32` |  |  |
| 0x5c | `mHeight` | `f32` |  |  |
| 0x60 | `mOffsetX` | `f32` |  |  |
| 0x64 | `mOffsetZ` | `f32` |  |  |
| 0x68 | `mFov` | `f32` |  |  |
| 0x6c | `mRoll` | `f32` |  |  |
| 0x70 | `mCtrlOption` | `u32` |  |  |
| 0x74 | `mAngLimitXMin` | `f32` |  |  |
| 0x78 | `mAngLimitXMax` | `f32` |  |  |
| 0x7c | `mCtrlCurve` | `MtHermiteCurve` | 64 |  |
| 0xbc | `mInterCamRate` | `f32` |  |  |
| 0xc0 | `mMargin` | `MtVector3` | 16 |  |
| 0xd0 | `mMarginAdjPow` | `f32` |  |  |
| 0xd4 | `mStartInterType` | `cCamInterPreset::INTER_TYPE` |  |  |
| 0xd8 | `mStartFrameType` | `cCamInterPreset::FRAME_TYPE` |  |  |
| 0xdc | `mStartInterFrame` | `f32` |  |  |
| 0xe0 | `mStartInterCurve` | `MtHermiteCurve` | 64 |  |
| 0x120 | `mEndInterType` | `cCamInterPreset::INTER_TYPE` |  |  |
| 0x124 | `mEndFrameType` | `cCamInterPreset::FRAME_TYPE` |  |  |
| 0x128 | `mEndInterCurve` | `MtHermiteCurve` | 64 |  |
| 0x168 | `mEndInterFrame` | `f32` |  |  |
| 0x16c | `mDofFilterFlag` | `u32` |  |  |
| 0x170 | `mDOFFilterNearBlurLimit` | `f32` |  |  |
| 0x174 | `mDOFFilterFarBlurLimit` | `f32` |  |  |
| 0x178 | `mDOFFilterNear` | `f32` |  |  |
| 0x17c | `mDOFFilterFar` | `f32` |  |  |
| 0x180 | `mDOFFilterFocal` | `f32` |  |  |
| 0x190 | `mDOFFilterGradateColor` | `MtVector3` | 16 |  |
| 0x1a0 | `mprCameraParamList` | `rCameraParamList*` |  |  |
| 0x1a8 | `mCameraParamListIndex` | `u32` |  |  |
| 0x1ac | `mScrAdjustType` | `cCamExParam::SCR_ADJST_TYPE` |  |  |
| 0x1b0 | `mScrAdjustFlag` | `u32` |  |  |
| 0x1b4 | `mScrAdjustHeight` | `f32` |  |  |
| 0x1b8 | `mIsKeepAngle` | `bool` |  |  |
| 0x1bc | `mKeepAngleType` | `cCamExParam::KEEP_ANGLE_TYPE` |  |  |
| 0x1c0 | `mKeepTargetPos` | `MtVector3` | 16 |  |
| 0x1d0 | `mSysFlag` | `u32` |  |  |

## Enums

### `cCamExParam::KEEP_ANGLE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `KEEP_ANGLE_NOW_CAM` | 0 |  |
| `KEEP_ANGLE_PL2LOOK` | 1 |  |
| `KEEP_ANGLE_PL2POS` | 2 |  |
| `KEEP_ANGLE_RESET` | 3 |  |
| `KEEP_ANGLE_RESET_X` | 4 |  |

### `cCamExParam::SCR_ADJST_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SCR_ADJUST_NORMAL` | 0 |  |
| `SCR_ADJUST_T2C` | 1 |  |
| `SCR_ADJUST_CAUGHT` | 2 |  |

### `cCamInterPreset::FRAME_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FRAME_NORMAL` | 0 |  |
| `FRAME_CAMERA_DIST_SPEED` | 1 |  |
| `FRAME_TARGET_DIST_SPEED` | 2 |  |

### `cCamInterPreset::INTER_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `INTER_TYPE_PL_LINER` | 0 |  |
| `INTER_TYPE_PL_ROTATE` | 1 |  |
| `INTER_TYPE_WORLD_LINER` | 2 |  |
| `INTER_TYPE_WORLD_ROTATE` | 3 |  |

### `nCameraGame::CAMERA_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_NML` | 0 |  |
| `TYPE_TPS` | 1 |  |
| `TYPE_TALK` | 2 |  |
| `TYPE_FPS` | 3 |  |
| `TYPE_LOCK` | 4 |  |
| `TYPE_QFPS` | 5 |  |
| `TYPE_MAGIC` | 6 |  |
| `TYPE_ANIM` | 7 |  |
| `TYPE_SDR` | 8 |  |
| `TYPE_MOT` | 9 |  |
| `TYPE_MOT_T` | 10 |  |
| `TYPE_ANIM_T` | 11 |  |
| `TYPE_TARGET` | 12 |  |
| `TYPE_EM_CLIMB` | 13 |  |
| `TYPE_TEMPLATE` | 14 |  |
| `TYPE_PHOTO` | 15 |  |
| `TYPE_NML2` | 16 |  |
| `TYPE_TPS2` | 17 |  |
| `TYPE_ANIM2` | 18 |  |

### `nCameraGame::TARGET_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TARGET_TYPE_PLAYER` | 0 |  |
| `TARGET_TYPE_REQ_OWNER` | 1 |  |
| `TARGET_TYPE_WORLD` | 2 |  |
| `TARGET_TYPE_SHL` | 3 |  |
| `TARGET_TYPE_TALK` | 4 |  |
| `TARGET_TYPE_SET_EM` | 5 |  |
| `TARGET_TYPE_SET_NPC` | 6 |  |
| `TARGET_TYPE_SET_OM` | 7 |  |
| `TARGET_TYPE_PL_EX` | 8 |  |
| `TARGET_TYPE_TEMP_A` | 9 |  |
| `TARGET_TYPE_TEMP_B` | 10 |  |

## Where the code reads it

- `aStage::getCameraParamEvt` (`shared/aStage.cpp`)
- `aStage::getCameraParamFld` (`shared/aStage.cpp`)
- `aStage::requestCameraEvt` (`shared/aStage.cpp`)
- `cCamExParamAnim2::copy` (`rCameraParamList/cCameraGameAnim.cpp`)
- `cCamExParamAnim2::createCamImpInstance` (`rCameraParamList/cCameraGameAnim.cpp`)
- `cCamExParamAnim::copy` (`rCameraParamList/cCameraGameAnim.cpp`)
- `cCamExParamAnim::createCamImpInstance` (`rCameraParamList/cCameraGameAnim.cpp`)
- `cCamExParamLock::copy` (`rCameraParamList/cCameraGameLock.cpp`)
- `cCamExParamMot::copy` (`rCameraParamList/cCameraGameMot.cpp`)
- `cCamExParamMot::createCamImpInstance` (`rCameraParamList/cCameraGameMot.cpp`)
- `cCamExParamNml2::copy` (`rCameraParamList/cCameraGameNml.cpp`)
- `cCamExParamNml::copy` (`rCameraParamList/cCameraGameNml.cpp`)
- `cCamExParamPhoto::copy` (`rCameraParamList/cCameraGamePhoto.cpp`)
- `cCamExParamSdr::copy` (`shared/uCameraGame.cpp`)
- `cCamExParamTarget::copy` (`shared/uCameraGame.cpp`)
- `cCamExParamTemplate::copy` (`rCameraParamList/cCameraGameTemplate.cpp`)
- `cCamExParamTps2::copy` (`rCameraParamList/cCameraGameTps.cpp`)
- `cCamExParamTps::copy` (`rCameraParamList/cCameraGameTps.cpp`)
- `cCamImpBase::getCameraTarget` (`shared/uCameraGame.cpp`)
- `cCamImpBase::setEndInterporate` (`shared/uCameraGame.cpp`)
- `rCameraParamList::getParam` (`shared/rCameraParamList.cpp`)
- `rCameraParamList::load` (`shared/rCameraParamList.cpp`)
- `sCameraExt::getCameraParamCmnAct` (`shared/sCameraExt.cpp`)
- `sCameraExt::getCameraParamTemplate` (`shared/sCameraExt.cpp`)
- `sCameraExt::requestExGameCamera` (`shared/sCameraExt.cpp`)
- and 9 more

## Related

- Base: `MtObject`
- The resource: [`rCameraParamList`](../../resource-classes/event-and-camera/rCameraParamList.md)

<!-- data-model:generated end -->
