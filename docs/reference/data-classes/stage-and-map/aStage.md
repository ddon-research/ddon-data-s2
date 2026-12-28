# `aStage`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `aStage : cArea : MtObject` |
| Size | 976 bytes (0x3d0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/aStage.h` |
| Held by | `cFSMTaskCtrl::mpStage` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x30 | `mStageType` | `u32` |  |  |
| 0x38 | `mpGUICredit` | `uGUICredit*` |  |  |
| 0x40 | `mpGUIMapMini` | `uGUIMapMini*` |  |  |
| 0x48 | `mpGUIClock` | `uGUIClock*` |  |  |
| 0x50 | `mpGUIQuickParty` | `uGUIQuickParty*` |  |  |
| 0x58 | `mPawnJoinTimer` | `f32` |  |  |
| 0x5c | `mStatusDispRno` | `s32` |  |  |
| 0x60 | `mOptionRno` | `s32` |  |  |
| 0x64 | `mOptionMenuCursor` | `s32` |  |  |
| 0x68 | `mMsgLinkRno` | `s32` |  |  |
| 0x6c | `mMsgLinkSelectCursor` | `s32` |  |  |
| 0x70 | `mMsgLinkSettingCursor` | `s32` |  |  |
| 0x74 | `mMsgLinkEditValue` | `s32` |  |  |
| 0x78 | `mMsgLinkEditMin` | `s32` |  |  |
| 0x7c | `mMsgLinkEditMax` | `s32` |  |  |
| 0x80 | `mPlDeadFlow` | `cPlDeadFlow` | 48 |  |
| 0xb0 | `mTrueStageNo` | `s32` |  |  |
| 0xb8 | `mpStageInfo` | `rStageInfo*` |  |  |
| 0xc0 | `mpScrSchdl` | `uScheduler*` |  |  |
| 0xc8 | `mpFltrSchdl` | `uScheduler*` |  |  |
| 0xd0 | `mScrSbcHandle` | `sCollision::SBC_HANDLE[3]` |  |  |
| 0xdc | `mEffSbcHandle` | `sCollision::SBC_HANDLE[3]` |  |  |
| 0xe8 | `mLotArcTicket` | `TICKET` | 48 |  |
| 0xf0 | `mEvArcTicket` | `TICKET` | 48 |  |
| 0xf8 | `mTelopArcTicket` | `TICKET` | 48 |  |
| 0x100 | `mprOCC` | `rOccluderEx*` |  |  |
| 0x108 | `mprStartPos` | `rStartPos*` |  |  |
| 0x110 | `mpStageConnect` | `rStageConnect*` |  |  |
| 0x118 | `mJointAreaNoPl` | `s32` |  |  |
| 0x11c | `mStageMsgId` | `u32` |  |  |
| 0x120 | `mpStageMsgData` | `cTalkMsgData*` |  |  |
| 0x130 | `mOldLoadPos` | `MtVector3` | 16 |  |
| 0x140 | `mGuardData` | `aStage::GuardData` | 12 |  |
| 0x14c | `mJmpFadeType` | `u32` |  |  |
| 0x150 | `mpJmpDTI` | `const MtDTI*` |  |  |
| 0x158 | `mbInitFade` | `bool` |  |  |
| 0x159 | `mbOmInitFlag` | `bool` |  |  |
| 0x15a | `mbOmFadeInFlag` | `bool` |  |  |
| 0x15b | `mbOmFadeInFlagEnd` | `bool` |  |  |
| 0x15c | `mbInitSound` | `bool` |  |  |
| 0x15d | `mLoadNgFlag` | `bool` |  |  |
| 0x15e | `mIsBase` | `bool` |  |  |
| 0x15f | `mIsEntryBoardJoin` | `bool` |  |  |
| 0x160 | `mIsExecuteMenuJump` | `bool` |  |  |
| 0x168 | `mpReq` | `sItemManager::stRequest*` |  |  |
| 0x170 | `mLastBaseId` | `u32` |  |  |
| 0x174 | `mNowBaseId` | `u32` |  |  |
| 0x180 | `mStageEpvCtrl` | `cStageEpvCtrl` | 176 |  |
| 0x230 | `mEfcEpvZoneGene` | `u32` |  |  |
| 0x238 | `mpEffSchdl` | `uScheduler*` |  |  |
| 0x240 | `mpLanternSchdl` | `uScheduler*` |  |  |
| 0x248 | `mpLightSchdl` | `uScheduler*` |  |  |
| 0x250 | `mpSoundTrigger` | `uSoundTrigger*` |  |  |
| 0x258 | `mpSoundGenerator` | `uSoundGenerator*` |  |  |
| 0x260 | `mpSoundOcclusion` | `uSoundOcclusion*` |  |  |
| 0x268 | `mprSoundAttribute` | `rSoundAttributeSe*` |  |  |
| 0x270 | `mArcTicket` | `TICKET` | 48 |  |
| 0x278 | `mPauseRno` | `s32` |  |  |
| 0x27c | `mPauseMenuCursor` | `s32` |  |  |
| 0x280 | `mMemberListCursor` | `s32` |  |  |
| 0x284 | `mSaveNext` | `s32` |  |  |
| 0x288 | `mpFSMTaskCtrl` | `cFSMTaskCtrl*` |  |  |
| 0x290 | `mpWaypoint` | `rWaypoint*` |  |  |
| 0x298 | `mpEventStream` | `rSoundStreamRequest*` |  |  |
| 0x2a0 | `mEventBusy` | `bool` |  |  |
| 0x2a1 | `mbFsmEvent` | `bool` |  |  |
| 0x2a2 | `mbFsmEventPlay` | `bool` |  |  |
| 0x2a3 | `mbFsmCancel` | `bool` |  |  |
| 0x2a4 | `mReqEventId` | `s32` |  |  |
| 0x2a8 | `mExecEventId` | `s32` |  |  |
| 0x2ac | `mOldEventId` | `s32` |  |  |
| 0x2b0 | `mExecEventParam` | `nStage::stEventParam` | 10 |  |
| 0x2c0 | `mpFSMEventMsgData` | `cTalkMsgData*` |  |  |
| 0x2c8 | `mMoveOff` | `MtArray` | 32 |  |
| 0x2e8 | `mDrawOff` | `MtArray` | 32 |  |
| 0x308 | `mpLargeCamera` | `uLargeEnemyCamera*` |  |  |
| 0x310 | `mJumpToStageNo` | `s32` |  |  |
| 0x314 | `mJumpToPosNo` | `s32` |  |  |
| 0x318 | `mJumpSync` | `bool` |  |  |
| 0x320 | `mpStageJointCtrl` | `uStageJointCtrl*` |  |  |
| 0x328 | `mpStageFieldCtrl` | `uStageFieldCtrl*` |  |  |
| 0x330 | `mpStagePartsCtrl` | `uStagePartsCtrl*` |  |  |
| 0x338 | `mpStageRevivalPawn` | `uStageRevivalPawn*` |  |  |
| 0x340 | `mpStageCraftPawnCtrl` | `uStageCraftPawnCtrl*` |  |  |
| 0x348 | `mpStageMyRoom` | `uStageMyRoom*` |  |  |
| 0x350 | `mWarpStartPosNo` | `s32` |  |  |
| 0x354 | `mWarpType` | `s32` |  |  |
| 0x358 | `mWarpWaitTimer` | `f32` |  |  |
| 0x360 | `mWarpStartPos` | `MtVector3` | 16 |  |
| 0x370 | `mLocationTop` | `u32` |  |  |
| 0x374 | `mLocationFlag` | `nDDOUtility::cBitSet<128>` | 16 |  |
| 0x388 | `mpColorCorrectFilter` | `uColorCorrectFilter*` |  |  |
| 0x390 | `mRnoGetAnnounce` | `u32` |  |  |
| 0x394 | `mRnoGetGameTimeBaseInfo` | `u32` |  |  |
| 0x398 | `mLoadingTimer` | `f32` |  |  |
| 0x39c | `mStageFeature` | `u32[5]` |  |  |
| 0x3b0 | `mOmTreeCtrl` | `MtTypedArray<cOmTreeControl>` | 32 |  |

## Enums

### `aStage::MOVE_PROFILE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MOVE_PROFILE_000_MOVE_STAGEALL` | 0 |  |
| `MOVE_PROFILE_010_MOVE_SCENARIOMANAGER` | 1 |  |
| `MOVE_PROFILE_020_MOVE_SETMANAGER` | 2 |  |
| `MOVE_PROFILE_NUM` | 3 |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `aStage`; no value of `aStage` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCamImpAnim::initSub` (`recompilation/src/DD_ONLINE/prog/cCameraGameAnim.cpp`)
- `cCamImpNml::initSub` (`recompilation/src/DD_ONLINE/prog/cCameraGameNml.cpp`)
- `cCamImpTps::initSub` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cCycleQuestManagerBase::mainInit` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::moveWaitResult` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::routineDemo` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::routineResult` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cEndContentsManager::moveEndContentsEnd` (`recompilation/src/DD_ONLINE/prog/cEndContentsManager.cpp`)
- `cFSMBase::isMessageEnded` (`recompilation/src/DD_ONLINE/prog/cFSMBase.cpp`)
- `cFSMBase::stateCallMessage` (`recompilation/src/DD_ONLINE/prog/cFSMBase.cpp`)
- `cFSMBase::stateCallMessageFortDef_BattleStart` (`recompilation/src/DD_ONLINE/prog/cFSMBase.cpp`)
- `cFSMBase::stateCallMessageFortDef_Common` (`recompilation/src/DD_ONLINE/prog/cFSMBase.cpp`)
- `cFSMCamEv::stateCamera` (`recompilation/src/DD_ONLINE/prog/cFSMCamEv.cpp`)
- `cFSMCamEv::stateUpdateCamera` (`recompilation/src/DD_ONLINE/prog/cFSMCamEv.cpp`)
- `cFSMCamEv::stateUpdateStartQuake` (`recompilation/src/DD_ONLINE/prog/cFSMCamEv.cpp`)
- `cFSMEvent::isCancelFsmEvent` (`recompilation/src/DD_ONLINE/prog/cFSMEvent.cpp`)
- `cFSMEvent::isEventStarted` (`recompilation/src/DD_ONLINE/prog/cFSMEvent.cpp`)
- `cFSMEvent::stateSetCallStreamSe` (`recompilation/src/DD_ONLINE/prog/cFSMEvent.cpp`)
- `cFSMEvent::stateStartFsmEv` (`recompilation/src/DD_ONLINE/prog/cFSMEvent.cpp`)
- `cFSMEvent::stateUpdateFinishFsmEv` (`recompilation/src/DD_ONLINE/prog/cFSMEvent.cpp`)
- `cFSMEvent::stateUpdateStartFsmEv` (`recompilation/src/DD_ONLINE/prog/cFSMEvent.cpp`)
- `cFSMOrder::isEventEnded` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cFSMOrder::stateCallFsmEv` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cFSMOrder::stateCallSchdlEv` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cFSMOrder::stateCamera` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- and 235 more

## Related

- Base: [`cArea`](cArea.md)
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
