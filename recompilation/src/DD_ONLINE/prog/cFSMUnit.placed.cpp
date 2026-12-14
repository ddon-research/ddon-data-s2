// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cFSMUnit.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../XFramework/cAIUserProcess.h"
#include "cFSMBase.h"
#include "cFSMCore.h"
#include "cFSMOrderParam.h"
#include "../../XFramework/uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cFSMUnit::cFSMUnit() {
    // Approximate from the ELF
    mRnoEye = 0;
    mCallEffectTimer = 0.0f;
    mRnoSE = 0;
    mStartEyeBallFrame = 0;
    mStatus = 0;
    mStartFrame = 0;
    mNoMovePos.x = MtVector3::Zero.x;
    mNoMovePos.y = MtVector3::Zero.y;
    mNoMovePos.z = MtVector3::Zero.z;
    mNoMovePos.pad_ = 0.0f;
    mWarpTargetPos.x = MtVector3::Zero.x;
    mWarpTargetPos.y = MtVector3::Zero.y;
    mWarpTargetPos.z = MtVector3::Zero.z;
    mWarpTargetPos.pad_ = 0.0f;
    mpEvHeadTarget = nullptr;
    mIsChangeMaster = false;
    mCanMove = false;
    mIsGotoPlayer = false;
    mTargetUID = 0;
    mIsSetPathFinding = false;
    mIsSetDir = false;
    mIsPosHokan = false;
    mIsForceWarp = false;
    mWaitTimer = 0.0f;
    mNoMoveTimer = 0.0f;
    mStopBorder = 50.0f;
    mTargetPos = MtVector3::Zero;
    addFSMAction("SetWait", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetWait::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetWait), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetWait));
    addFSMAction("SetGoto", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetGoto::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetGoto), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetGoto), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateExitSetGoto));
    addFSMAction("SetGotoTarget", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetGotoTarget::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetGotoTarget), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetGotoTarget));
    addFSMAction("SetMotion", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetMotion::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetMotion), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetMotion));
    addFSMAction("SetMotionGoto", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetMotionGoto::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetMotionGoto), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetMotionGoto));
    addFSMAction("SetAction", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetAction::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetAction), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetEffect", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetEffect::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetEffect), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetNeck", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetNeck::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetNeck), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetNeck), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateExitSetNeck));
    addFSMAction("SetEyeBall", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetEyeBall::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetEyeBall), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetEyeBall));
    addFSMAction("SetEmDie", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetEmDie::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetEmDie), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetEmDie));
    addFSMAction("SetWaypoint(Quest)", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetWaypoint::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetWaypoint), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetWaypoint), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateExitSetWaypoint));
    addFSMAction("SetChangeThink", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetChangeThink::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateChangeThink), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetAdjScr", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetAdjustScrHit::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetAdjScr), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetAttend", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetAttendNpc::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetAttendNpc), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetDisableTouchAction", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetDisableTouchAction::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetDisableTouchAction), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetOpenDoor", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMOrderParamSetOpenDoor::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetOpenDoor), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetDispWeapon", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetDispWeapon::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetDispWeapon), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetShadowCast", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetShadowCast::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetShadowCast), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetHaveThing", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetHaveThing::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetHaveThing), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetCallSeUnit", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetCallSe::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetCallSeUnit), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetCallSeUnit));
    addFSMAction("SetHakuryuStoneLevel", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetHakuryuStoneLevel::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetHakuryuStoneLevel), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetParts", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetParts::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetParts), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetVibUnit", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetVibUnit::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetVibUnit), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetEmMontage", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetEmMontage::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetEmMontage), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetHeadCtrl", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetHeadCtrl::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetHeadCtrl), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetEyeClose", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetEyeClose::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetEyeClose), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetDispMiniMap", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetDispMiniMap::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetDispMiniMap), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetIK", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetIK::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetIK), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetGotoInitPos", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetGoto::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetGotoInitPos), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateSetGotoInitPos));
    addFSMAction("SetEnemyHP", static_cast<const MtDTI*>(&cFSMUnit::DTI), static_cast<const MtDTI*>(&cFSMUnit::cParamSetEnemyHP::DTI), static_cast<PROCESS_FUNC>(&::cFSMUnit::stateUpdateSetEnemyHP), static_cast<cFSMCore::PROCESS_FUNC>(0));
}

