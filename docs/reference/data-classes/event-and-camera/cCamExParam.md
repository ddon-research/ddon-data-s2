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
| 0x8 | `mType` | `nCameraGame::CAMERA_TYPE` |  | The camera kind, a `nCameraGame::CAMERA_TYPE` (normal, third person, talk, first person, lock-on, animated, motion, target, template, photo and others); it decides which `cCamExParam` subclass and camera implementation are used. |
| 0x10 | `mComment` | `MtString` | 8 | A comment from the tool. *(inferred: the name)* |
| 0x18 | `mRelVer` | `u16` |  | The release version the setting belongs to. *(inferred: the name, as `EffectElement`'s release version)* |
| 0x1c | `mPriority` | `s32` |  | The setting's priority against other camera requests. *(inferred: the name)* |
| 0x20 | `mConditionFlag` | `u32` |  | Bits saying which of the conditions below must hold for the camera to start. *(inferred: the name)* |
| 0x24 | `mConditionPlDist` | `f32` |  | A condition: the player's distance. *(inferred: the name)* |
| 0x28 | `mConditionCamDist` | `f32` |  | A condition: the camera's distance. *(inferred: the name)* |
| 0x2c | `mQuakeNo` | `s32` |  | The camera shake to play, an entry of `cam_quake.cql` ([rCameraQuakeList](../../resource-classes/event-and-camera/rCameraQuakeList.md)), or -1 for none. *(inferred: the name)* |
| 0x30 | `mIsWaitCameraEnd` | `bool` |  | Whether the request waits for the current camera to end. *(inferred: the name)* |
| 0x34 | `mEnableFrame` | `f32` |  | The number of frames the camera stays active. *(inferred: the name)* |
| 0x38 | `mCantReqFrame` | `f32` |  | The frames during which no new request is taken. *(inferred: the name)* |
| 0x3c | `mRequestGroup` | `s32` |  | The request group the setting belongs to. *(inferred: the name)* |
| 0x40 | `mCantReqGroupBit` | `u32` |  | Bits of the groups that cannot request while this camera runs. *(inferred: the name)* |
| 0x44 | `mCangReqFrameGroup` | `f32` |  | The frames the group block lasts (the spelling `Cang` is the game's). *(inferred: the name)* |
| 0x48 | `mCameraTarget` | `nCameraGame::TARGET_TYPE` |  | What the camera follows, a `nCameraGame::TARGET_TYPE`: the player, the requester, a world point, a placed enemy, NPC or object and others; read by `cCamImpBase::getCameraTarget`. |
| 0x4c | `mGroup` | `u32` |  | The group number of a placed target (with `mId`). *(inferred: the name and the `TARGET_TYPE_SET_*` targets)* |
| 0x50 | `mId` | `u32` |  | The id of a placed target in its group. *(inferred: the name)* |
| 0x54 | `mTargetJoint` | `s32` |  | The target's joint the camera aims at, or -1 for its origin. *(inferred: the name)* |
| 0x58 | `mDistance` | `f32` |  | The camera's distance from the target, in world units. *(inferred: the name)* |
| 0x5c | `mHeight` | `f32` |  | The camera's height above the target. *(inferred: the name)* |
| 0x60 | `mOffsetX` | `f32` |  | A sideways offset of the look-at point. *(inferred: the name)* |
| 0x64 | `mOffsetZ` | `f32` |  | A forward offset of the look-at point. *(inferred: the name)* |
| 0x68 | `mFov` | `f32` |  | The field of view, in degrees. *(inferred: the name)* |
| 0x6c | `mRoll` | `f32` |  | The camera's roll. *(inferred: the name)* |
| 0x70 | `mCtrlOption` | `u32` |  | Bits of what the player may still control. *(inferred: the name)* |
| 0x74 | `mAngLimitXMin` | `f32` |  | The lowest pitch the player may turn the camera to. *(inferred: the name)* |
| 0x78 | `mAngLimitXMax` | `f32` |  | The highest pitch. *(inferred: the name)* |
| 0x7c | `mCtrlCurve` | `MtHermiteCurve` | 64 | The response curve of the player's control. *(inferred: the name)* |
| 0xbc | `mInterCamRate` | `f32` |  | The blend rate between this camera and the one before. *(inferred: the name)* |
| 0xc0 | `mMargin` | `MtVector3` | 16 | A margin around the target, per axis. *(inferred: the name)* |
| 0xd0 | `mMarginAdjPow` | `f32` |  | How strongly the margin is corrected. *(inferred: the name)* |
| 0xd4 | `mStartInterType` | `cCamInterPreset::INTER_TYPE` |  | How the camera blends in, a `cCamInterPreset::INTER_TYPE` (linear or rotating, around the player or in the world). |
| 0xd8 | `mStartFrameType` | `cCamInterPreset::FRAME_TYPE` |  | How the blend-in time is measured, a `cCamInterPreset::FRAME_TYPE` (frames, or a speed over the camera's or target's distance). |
| 0xdc | `mStartInterFrame` | `f32` |  | The blend-in time. *(inferred: the name)* |
| 0xe0 | `mStartInterCurve` | `MtHermiteCurve` | 64 | The blend-in's easing curve. *(inferred: the name)* |
| 0x120 | `mEndInterType` | `cCamInterPreset::INTER_TYPE` |  | How the camera blends out, a `cCamInterPreset::INTER_TYPE`; read by `cCamImpBase::setEndInterporate`. |
| 0x124 | `mEndFrameType` | `cCamInterPreset::FRAME_TYPE` |  | How the blend-out time is measured, a `cCamInterPreset::FRAME_TYPE`. |
| 0x128 | `mEndInterCurve` | `MtHermiteCurve` | 64 | The blend-out's easing curve. *(inferred: the name)* |
| 0x168 | `mEndInterFrame` | `f32` |  | The blend-out time. *(inferred: the name)* |
| 0x16c | `mDofFilterFlag` | `u32` |  | Whether and how the depth-of-field filter is used. *(inferred: the name)* |
| 0x170 | `mDOFFilterNearBlurLimit` | `f32` |  | The depth of field's strongest blur in front of the focus. *(inferred: the name)* |
| 0x174 | `mDOFFilterFarBlurLimit` | `f32` |  | The strongest blur behind the focus. *(inferred: the name)* |
| 0x178 | `mDOFFilterNear` | `f32` |  | The near distance of the depth of field. *(inferred: the name)* |
| 0x17c | `mDOFFilterFar` | `f32` |  | The far distance. *(inferred: the name)* |
| 0x180 | `mDOFFilterFocal` | `f32` |  | The focal distance. *(inferred: the name)* |
| 0x190 | `mDOFFilterGradateColor` | `MtVector3` | 16 | A colour the blur shades towards. *(inferred: the name)* |
| 0x1a0 | `mprCameraParamList` | `rCameraParamList*` |  | The list the setting belongs to, set by `rCameraParamList::load`. |
| 0x1a8 | `mCameraParamListIndex` | `u32` |  | The setting's index in that list, set by `rCameraParamList::load`. |
| 0x1ac | `mScrAdjustType` | `cCamExParam::SCR_ADJST_TYPE` |  | How the screen adjustment works, a `cCamExParam::SCR_ADJST_TYPE` (normal, `T2C`, caught). *(inferred: the names)* |
| 0x1b0 | `mScrAdjustFlag` | `u32` |  | Bits of the screen adjustment. *(inferred: the name)* |
| 0x1b4 | `mScrAdjustHeight` | `f32` |  | The height of the screen adjustment. *(inferred: the name)* |
| 0x1b8 | `mIsKeepAngle` | `bool` |  | Whether the camera keeps an angle when it ends. *(inferred: the name)* |
| 0x1bc | `mKeepAngleType` | `cCamExParam::KEEP_ANGLE_TYPE` |  | Which angle it keeps, a `cCamExParam::KEEP_ANGLE_TYPE` (the current camera's, the player towards the look point or a position, or a reset). |
| 0x1c0 | `mKeepTargetPos` | `MtVector3` | 16 | The position the kept angle looks at. *(inferred: the name)* |
| 0x1d0 | `mSysFlag` | `u32` |  | System flags of the setting, not from the file. *(inferred: the name)* |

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

## Values

The reconstruction's own `load` ran over 326 files of the resource classes that hold `cCamExParam`; no value of `cCamExParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `aStage::getCameraParamEvt` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::getCameraParamFld` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::requestCameraEvt` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cCamExParamAnim2::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameAnim.cpp`)
- `cCamExParamAnim2::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameAnim.cpp`)
- `cCamExParamAnim::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameAnim.cpp`)
- `cCamExParamAnim::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameAnim.cpp`)
- `cCamExParamLock::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameLock.cpp`)
- `cCamExParamMot::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameMot.cpp`)
- `cCamExParamMot::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameMot.cpp`)
- `cCamExParamNml2::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameNml.cpp`)
- `cCamExParamNml::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameNml.cpp`)
- `cCamExParamPhoto::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGamePhoto.cpp`)
- `cCamExParamPhoto::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGamePhoto.cpp`)
- `cCamExParamSdr::copy` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamExParamSdr::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamExParamTarget::copy` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamExParamTemplate::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameTemplate.cpp`)
- `cCamExParamTemplate::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameTemplate.cpp`)
- `cCamExParamTps2::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cCamExParamTps2::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cCamExParamTps::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cCamExParamTps::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cCamImpBase::getCameraTarget` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamImpBase::setEndInterporate` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- and 14 more

## Related

- Base: `MtObject`
- The resource class: [`rCameraParamList`](../../resource-classes/event-and-camera/rCameraParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCameraParamList`](../../resource-classes/event-and-camera/rCameraParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010205/camera/cam/em/em010205.cpl.json`](/client/02030004-v2/EM/EM010205/camera/cam/em/em010205.cpl.json).
