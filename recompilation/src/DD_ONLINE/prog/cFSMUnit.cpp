// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cFSMUnit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "aStage.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cAIUserProcess.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEfcHandle.h"
#include "cFSMBase.h"
#include "cFSMOrderParam.h"
#include "cNetGameServer.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpEmMontageCtrl.h"
#include "cpEnemyThink.h"
#include "cpEquip.h"
#include "cpFsmCtrl.h"
#include "cpFsmItem.h"
#include "cpIKCtrl.h"
#include "cpInput.h"
#include "cpMotionSe.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpTransparencyCtrl.h"
#include "cpWaypoint.h"
#include "nCastUtility.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rDDOModelMontageEm.h"
#include "rEffectProvider.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sCollision.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uNpc.h"
#include "uPlayer.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cFSMUnit::MyDTI::newInstance() const {
    return new (16u) cFSMUnit;
}

void* cFSMUnit::operator new(size_t sz, u32 align) {
    return cFSMUnit::getAllocator()->memAlloc(sz, align, cFSMUnit::DTI.getID());
}

void cFSMUnit::callbackUpdate() {
    this->cFSMBase::callbackUpdate();
    mIsGotoPlayer = false;
    mIsSetDir = false;
    mIsPosHokan = true;
    if (getOwner() != nullptr) {
        MtObject* v0_3 = static_cast<cpComponent*>(getOwner())->getOwner();
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = uHuman::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (v0_3 != nullptr) {
                    if (!static_cast<uDDOModel*>(v0_3)->isDead()) {
                        if (!static_cast<uHuman*>(v0_3)->isInvolveOCDAction()) {
                            uHuman* pHuman = static_cast<uHuman*>(v0_3);
                            if ((pHuman->mObjStatus & 2ul) == 0) {
                                if (pHuman->mComponentMgr.mpRootComponent != nullptr) {
                                    cpComponent* t1 = pHuman->mComponentMgr.mpRootComponent->find(cpActionRequest::DTI, true, true);
                                    if (t1 != nullptr) {
                                        cpActionRequest* pActReq = static_cast<cpActionRequest*>(t1);
                                        pActReq->mRequestActionReq = 0;
                                    }
                                }
                            }
                        }
                    }
                }
                return;
            }
        }
    }
}

u32 cFSMUnit::stateUpdateSetWait(MtObject* pParam, MtObject* pCaller) {
    mStatus = 0;
    stateSetWait(pParam, pCaller);
    return 0;
}

u32 cFSMUnit::stateSetWait(MtObject* pParam, MtObject* pCaller) {
    if (getOwner() == nullptr) {
        return 0;
    }
    MtObject* v0_3 = static_cast<cpComponent*>(getOwner())->getOwner();
    const MtDTI& t0 = v0_3->getDTI();
    MT_CTSTR v0_1 = uNpc::DTI.mName;
    const MtDTI* v0_0 = &t0;
    const MtDTI* v2_0;
    for (;;) {
        if (v0_1 != v0_0->mName) {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                return 0;
            }
        } else {
            if (v0_3 == nullptr) {
                return 0;
            } else {
                if (static_cast<uDDOModel*>(v0_3)->isDead()) {
                    return 0;
                } else {
                    if (getOwner() != nullptr) {
                        MtObject* v2_10 = static_cast<cpComponent*>(getOwner())->getOwner();
                        const MtDTI& t1 = v2_10->getDTI();
                        MT_CTSTR v2_1 = uDDOModel::DTI.mName;
                        v2_0 = &t1;
                        for (;;) {
                            if (v2_1 != v2_0->mName) {
                                if (v2_0->mpParent != nullptr) {
                                    v2_0 = v2_0->mpParent;
                                } else {
                                    goto loop_1ef9da_end;
                                }
                            } else {
                                if (v2_10 != nullptr) {
                                    cParamSetWait* pParamSetWait = static_cast<cParamSetWait*>(v2_10);
                                    if (static_cast<cUnit*>(v2_10)->isEnable()) {
                                        cpInput* t2 = static_cast<uDDOModel*>(v2_10)->getInputPtr();
                                        if (t2 != nullptr) {
                                            t2->mMoveInfo.type = 0;
                                            t2->mMoveInfo.speed = 0.0f;
                                            mCanMove = false;
                                        }
                                    }
                                }
                                goto loop_1ef9da_end;
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
    loop_1ef9da_end:;
    if (pParam == nullptr) {
        return 0;
    }
    cParamSetWait* pParamSetWait = static_cast<cParamSetWait*>(pParam);
    bool t3 = pParamSetWait->mIsSetDir;
    mIsSetDir = t3;
    mDir.x = pParamSetWait->mDir.x;
    mDir.y = pParamSetWait->mDir.y;
    mDir.z = pParamSetWait->mDir.z;
    mDir.pad_ = 0.0f;
    if (!t3) {
        return 0;
    }
    if (getOwner() == nullptr) {
        return 0;
    }
    MtObject* v4_3 = static_cast<cpComponent*>(getOwner())->getOwner();
    const MtDTI& t4 = v4_3->getDTI();
    MT_CTSTR v4_1 = uNpc::DTI.mName;
    for (const MtDTI* v4_0 = &t4;;) {
        if (v4_1 != v4_0->mName) {
            if (v4_0->mpParent != nullptr) {
                v4_0 = v4_0->mpParent;
            } else {
                break;
            }
        } else {
            if (v4_3 != nullptr) {
                static_cast<uDDOModel*>(v4_3)->setFinalDir(pParamSetWait->mDir, pParamSetWait->mSpeed);
            }
            return 0;
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetGoto(MtObject* pParam, MtObject* pCaller) {
    cParamSetGoto* pParamSetGoto = static_cast<cParamSetGoto*>(pParam->cast(cParamSetGoto::DTI));
    if (pParamSetGoto == nullptr) {
        return 0;
    }
    uNpc* pNpc = getOwnerUnit<uNpc>();
    if (pNpc == nullptr || !pNpc->isEnable() || pNpc->isDead()) {
        return 0;
    }
    setStatus(STATE_RUN);
    setStopBorder(pParamSetGoto->mStopBorder);
    mWaitTimer = 0.0f;
    mIsForceWarp = false;
    mOldPosPast = pNpc->getPos();
    stateSetGoto(pParam, pCaller);
    return 0;
}

u32 cFSMUnit::stateSetGoto(MtObject* pParam, MtObject* pCaller) {
    uNpc* pNpc = getOwnerUnit<uNpc>();
    if (pNpc == nullptr || !pNpc->isEnable() || pNpc->isDead()) {
        return 0;
    }
    cParamSetGoto* pParamSetGoto = static_cast<cParamSetGoto*>(pParam);
    if (pParamSetGoto == nullptr) {
        return 0;
    }
    mIsSetDir = pParamSetGoto->mIsSetDir;
    mDir = pParamSetGoto->mDir;
    mTargetPos = sWorldOffset::getInstance()->getOffsetPos(pParamSetGoto->mTargetPos);
    MtVector3 setPos(mTargetPos);
    f32 setDir = mDir.y;
    if (pParamSetGoto->mIsPathFinding) {
        pNpc->trace(mTargetPos, setPos, setDir);
    }
    mWaitTimer += sMain::getInstance()->getDeltaTime();
    if (mWaitTimer > sMain::getInstance()->getFps() * 2.0f) {
        mIsForceWarp = false;
        if ((pNpc->mPos - mOldPosPast).length() < 20.0f) {
            mIsForceWarp = true;
            pNpc->startChangeTrp(0.0f, 30.0f);
        }
        mOldPosPast = pNpc->mPos;
        mWaitTimer = 0.0f;
    }
    bool forceWarp = false;
    if (mIsForceWarp && !pNpc->isActiveTrp()) {
        forceWarp = true;
        mIsForceWarp = false;
    }
    if (isStop(mTargetPos) || forceWarp || !setMoveInput(setPos, pParamSetGoto->mRunType)) {
        setWaitInput();
        MtVector3 newPos;
        if (forceWarp) {
            newPos = setPos;
        } else {
            newPos = mTargetPos;
        }
        MtVector3 checkVec(newPos);
        checkVec.y += 50.0f;
        const MtRayY ray(checkVec, -1.0f);
        sCollision::TriangleInfo info;
        sCollision::Param param(0x7FFFFFFFu, 0x3FFFFFFFu, nullptr, 0u, 10u, nullptr, true, 1u, 0u, true);
        param.setCollisionTarget(1u, 0x20070101u, 1u, true);
        if (sCollision::getInstance()->findIntersection(ray, info, param)) {
            newPos.y = info.hit_pos.y;
        }
        if (!forceWarp) {
            mTargetPos = newPos;
        }
        pNpc->resetPos(newPos);
        if (pParamSetGoto->mIsSetDir) {
            pNpc->setFinalDir(pParamSetGoto->mDir, pParamSetGoto->mSpeed);
        }
        if (forceWarp) {
            pNpc->startChangeTrp(0.0f, 1.0f, 30.0f);
            mNoMoveTimer = sMain::getInstance()->getFps() * 5.0f;
        }
    }
    return 0;
}

bool cFSMUnit::isStop(const MtVector3& targetPos) {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr || !pModel->isEnable()) {
        return true;
    }
    MtVector3 targetDistance = targetPos - pModel->getWorldPos();
    targetDistance.y = 0.0f;
    f32 lengthSq = targetDistance.lengthSq();
    if (lengthSq < nDDOMath::Sq(getStopBorder())) {
        mNoMoveTimer = sMain::getInstance()->getFps() * 5.0f;
        return true;
    }
    const u32 NO_MOVE_DIST = 50;
    MtVector3 diff = pModel->getWorldPos() - mNoMovePos;
    if (diff.lengthSq() > static_cast<f32>(NO_MOVE_DIST * NO_MOVE_DIST)) {
        mNoMoveTimer = sMain::getInstance()->getFps() * 5.0f;
        mNoMovePos = pModel->getWorldPos();
    }
    if (mNoMoveTimer <= 0.0f) {
        return true;
    }
    mNoMoveTimer -= sMain::getInstance()->getDeltaTime();
    return false;
}

bool cFSMUnit::setMoveInput(const MtVector3& targetPos, u8 moveType) {
    if (!sArea::getInstance()->getArea(2)->isInit()) {
        return false;
    }
    uHuman* pHuman = getOwnerUnit<uHuman>();
    if (pHuman == nullptr || !pHuman->isEnable()) {
        return false;
    }
    if (mIsGotoPlayer && !mCanMove) {
        MtVector3 targetDistance = mTargetPos - pHuman->getWorldPos();
        targetDistance.y = 0.0f;
        f32 lengthSq = targetDistance.lengthSq();
        if (lengthSq < nDDOMath::Sq(getStopBorder() + 100.0f)) {
            return false;
        }
        mCanMove = true;
    }
    cpInput* pInputCp = pHuman->getInputPtr();
    if (pInputCp == nullptr) {
        return false;
    }
    const f32 angle = nDDOMath::calcXZAngle(pHuman->getWorldPos(), targetPos);
    const MtVector3 dir = nDDOMath::calcVelocityXZ(1.0f, angle);
    f32 diff = fabsf(nDDOMath::getDifference(pHuman->getAngle().y, angle));
    f32 rad = diff * -0.5f + 1.57079637f;
    f32 result = diff * (1.0f - sinf(rad));
    result = result < diff * 0.1f ? diff * 0.1f : result;
    f32 nextDir = nDDOMath::lerpAngleConstant(pHuman->getAngle().y, angle, result * sMain::getInstance()->getDeltaTime());
    pInputCp->mMoveInfo.angle = nextDir;
    pInputCp->mMoveInfo.dir = dir;
    pInputCp->mMoveInfo.speed = 1.0f;
    switch (moveType) {
    case 0:
        pInputCp->mMoveInfo.type = cpInput::MV_WALK;
        break;
    case 1:
        pInputCp->mMoveInfo.type = cpInput::MV_RUN;
        break;
    case 2:
        pInputCp->mMoveInfo.type = cpInput::MV_RUN;
        pInputCp->mBtnInfo.on.dash = true;
        break;
    }
    return true;
}

u32 cFSMUnit::stateExitSetGoto(MtObject* pParam, MtObject* pCaller) {
    if (getOwner() != nullptr) {
        MtObject* v0_3 = static_cast<cpComponent*>(getOwner())->getOwner();
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = uNpc::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (v0_3 != nullptr) {
                    uNpc* pNpc = static_cast<uNpc*>(v0_3);
                    if (static_cast<cUnit*>(v0_3)->isEnable()) {
                        if (mIsForceWarp) {
                            static_cast<uHuman*>(v0_3)->startChangeTrp(0.0f, 1.0f, 30.0f);
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetGotoTarget(MtObject* pParam, MtObject* pCaller) {
    uNpc* pNpc = getOwnerUnit<uNpc>();
    if (pNpc == nullptr || !pNpc->isEnable() || pNpc->isDead()) {
        return 0;
    }
    cParamSetGotoTarget* pParamSetGotoTarget = static_cast<cParamSetGotoTarget*>(pParam);
    if (pParamSetGotoTarget == nullptr) {
        return 0;
    }
    setStatus(1);
    if (pParamSetGotoTarget->mIsSetBorder) {
        setStopBorder(pParamSetGotoTarget->mStopBorder);
    } else {
        setStopBorder(100.0f);
    }
    cpFsmCtrl* pFsmCtrl = pNpc->getFsmCtrl();
    if (pFsmCtrl != nullptr) {
        pFsmCtrl->setEnableNoFall(pParamSetGotoTarget->mEnableNoFall);
    }
    mTargetUID = 0;
    stateSetGotoTarget(pParam, pCaller);
    return 0;
}

u32 cFSMUnit::stateSetGotoTarget(MtObject* pParam, MtObject* pCaller) {
        cParamSetGotoTarget* pParamSetGotoTarget = static_cast<cParamSetGotoTarget*>(pParam);
        if (pParamSetGotoTarget == nullptr) {
            return 0;
        }
        switch (pParamSetGotoTarget->mTargetType) {
        case TARGET_TYPE_PLAYER: {
            mIsGotoPlayer = true;
            uHuman* pPlayer = sPlayerManager::getInstance()->getPlayerParty(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLeaderMemberIndex());
            if (pPlayer != nullptr) {
                mTargetPos = pPlayer->getWorldPos();
            } else {
                setWaitInput();
                return 0;
            }
            break;
        }
        case TARGET_TYPE_NPC: {
            uNpc* pNpc = sNpcManager::getInstance()->getNpcUnit(pParamSetGotoTarget->mTargetId);
            if (pNpc != nullptr) {
                mTargetPos = pNpc->getWorldPos();
            } else {
                setWaitInput();
                return 0;
            }
            break;
        }
        }
        uNpc* pNpc = getOwnerUnit<uNpc>();
        if (pNpc == nullptr || !pNpc->isEnable() || pNpc->isDead()) {
            return 0;
        }
        if (mTargetUID != 0u) {
            if (!sOmManager::getInstance()->isOpenEndDoorHalf(mTargetUID)) {
                return 0;
            }
            mTargetUID = 0u;
        }
        if (pParamSetGotoTarget->mIsUseWarp && pParamSetGotoTarget->mTargetType == TARGET_TYPE_PLAYER) {
            followNpcWarp(pParamSetGotoTarget->mWarpDist, pNpc);
        }
        MtVector3 setPos(mTargetPos);
        f32 setDir = mDir.y;
        if (pParamSetGotoTarget->mIsPathFinding) {
            pNpc->trace(mTargetPos, setPos, setDir);
        }
        if (isStop(mTargetPos) || !setMoveInput(setPos, pParamSetGotoTarget->mRunType)) {
            setWaitInput();
        }
        openDoor();
        return 0;
}

void cFSMUnit::followNpcWarp(f32 distance, uNpc* pNpc) {
    if (getDistanceToLeader() > distance) {
        uHuman* pPlayer = sPlayerManager::getInstance()->getPlayerParty(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLeaderMemberIndex());
        if (pPlayer) {
            MtVector3 warpPos(pPlayer->getSafePos());
            if (warpPos != MtVector3::Zero) {
                if (mWarpTargetPos == MtVector3::Zero) {
                    mWarpTargetPos = warpPos;
                }
                MtSphere sphere(mWarpTargetPos, 200.0f);
                if (!sCamera::getInstance()->isDispSphere(sCamera::VIEWPORT_0, sphere)) {
                    pNpc->getActionRequestPtr()->requestAction(nHuman::ACT_FOOTWORK_WARP);
                    pNpc->startChangeTrp(0.0f, 1.0f, 30.0f);
                    mNoMoveTimer = sMain::getInstance()->getFps() * 5.0f;
                    pNpc->resetPos(mWarpTargetPos);
                    mWarpTargetPos = MtVector3::Zero;
                    cpScrCollision* pScrCollision = pNpc->getScrCollisionPtr();
                    if (pScrCollision) {
                        pScrCollision->setEnableFall(true);
                    }
                }
            }
        }
    } else {
        mWarpTargetPos = MtVector3::Zero;
    }
}

void cFSMUnit::openDoor() {
    uNpc* pNpc = getOwnerUnit<uNpc>();
    if (pNpc != nullptr) {
        uDDOModel* pTouchSelectTarget = pNpc->getTouchSelectTarget();
        if (pTouchSelectTarget != nullptr) {
            u32 uid = pTouchSelectTarget->getUnitParam();
            if (sOmManager::getInstance()->isCanOpenDoor(uid)) {
                if (nDDOMath::isFront(pNpc->getWorldPos(), pTouchSelectTarget->getWorldPos(), pNpc->getAngle().y, 1.5707965f)) {
                    if (sOmManager::getInstance()->isCloseDoor(uid)) {
                        cpInput* pInputCp = pNpc->getInputPtr();
                        pInputCp->mBtnInfo.trg.touch = 1;
                        mTargetUID = uid;
                    }
                }
            }
        }
    }
}

u32 cFSMUnit::stateUpdateSetMotion(MtObject* pParam, MtObject* pCaller) {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return 0;
    }
    if (pModel->isHuman()) {
        implStateUpdateSetMotionHuman(static_cast<uHuman*>(pModel->cast(uHuman::DTI)), static_cast<cFSMUnit::cParamSetMotion*>(pParam->cast(cFSMUnit::cParamSetMotion::DTI)));
    } else if (pModel->isEnemy()) {
        implStateUpdateSetMotionEnemy(static_cast<uEnemy*>(pModel->cast(uEnemy::DTI)), static_cast<cFSMUnit::cParamSetMotion*>(pParam->cast(cFSMUnit::cParamSetMotion::DTI)));
    }
    return 0;
}

void cFSMUnit::implStateUpdateSetMotionHuman(uHuman* pHuman, cFSMUnit::cParamSetMotion* pParam) {
    if (pHuman == nullptr || pParam == nullptr) {
        return;
    }
    cpFsmCtrl* pFsmCtrl = getComponent<cpFsmCtrl>(pHuman);
    cpActionRequest* pActReqCp = getComponent<cpActionRequest>(pHuman);
    if (pFsmCtrl == nullptr || pActReqCp == nullptr) {
        return;
    }
    pFsmCtrl->notifySetMotion();
    if (pParam->mIsUseFingerMotion) {
        pFsmCtrl->setFingerMotionNo(pParam->mFingerMotionNo);
        pFsmCtrl->setFingerHokan(pParam->mFingerHokan);
        pFsmCtrl->setFingerSpeed(pParam->mFingerSpeed);
    }
    u32 attr = (pParam->mIsNullAngleFix ? uModel::Motion::A_NULL_ANGLE_FIX : 0) |
               (pParam->mIsNullTransFix ? uModel::Motion::A_NULL_TRANS_FIX : 0) |
               (pParam->mIsNullTransOff ? uModel::Motion::A_NULL_TRANS_OFF : 0);
    u32 fsmAttr = (!pParam->mIsLoop ? cParamSetMotion::A_LOOP_OFF : 0) |
                  (pParam->mIsSetEndFrame ? cParamSetMotion::A_SET_END_FRAME : 0);
    if (pHuman->mpEquip != nullptr && pHuman->mpEquip->getNpcItem() != nullptr) {
        pHuman->mpEquip->getNpcItem()->setVisible(pParam->mIsDispItem);
    }
    cpMotionSe* pMotSe = getComponent<cpMotionSe>(pHuman);
    if (pMotSe != nullptr) {
        for (u32 i = 0; i < cParamSetMotion::MOTION_SE_NUM; ++i) {
            pMotSe->setMotionSeCallFlag(i, true);
        }
        pMotSe->setMotionSeCallFlag(cParamSetMotion::MOTION_SE_PL_VOICE, pParam->mIsCallVoice);
        if (pParam->mMotionSeOffBank != cParamSetMotion::MOTION_SE_NONE) {
            pMotSe->setMotionSeCallFlag(pParam->mMotionSeOffBank, false);
        }
    }
    pActReqCp->requestArgAction(nHuman::ACT_SET_MOTION, pParam->getMotionNo(), attr, fsmAttr, 0, pParam->mHokan, pParam->mStartFrame, pParam->mMotSpeed, pParam->mEndFrame);
}

__attribute__((weak)) void cFSMUnit::implStateUpdateSetMotionEnemy(uEnemy* pEnemy, cFSMUnit::cParamSetMotion* pParam) {
    DDON_STUB("cFSMUnit::implStateUpdateSetMotionEnemy")
    /* stub */
}

u32 cFSMUnit::stateSetMotion(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        cParamSetMotion* pParamSetMot = static_cast<cParamSetMotion*>(pParam);
        mIsSetDir = pParamSetMot->mIsSetDir;
        mDir = pParamSetMot->mDir;
        if (mIsSetDir) {
            uDDOModel* pModel = getOwnerUnit<uDDOModel>();
            if (pModel != nullptr) {
                pModel->setFinalDir(pParamSetMot->mDir, pParamSetMot->mSpeed);
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetMotionGoto(MtObject* pParam, MtObject* pCaller) {
    cParamSetMotionGoto* pParamSetMotGoto = static_cast<cParamSetMotionGoto*>(pParam);
    if (pParamSetMotGoto == nullptr) {
        return 0;
    }
    mTargetPos = sWorldOffset::getInstance()->getOffsetPos(pParamSetMotGoto->mTargetPos);
    mIsPosHokan = pParamSetMotGoto->mIsPosHokan;
    setStopBorder(pParamSetMotGoto->mStopBorder);
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return 0;
    }
    pModel->setFinalAimPosByFrame(pModel->getWorldPos(), mTargetPos, 0.0f);
    if (pParamSetMotGoto->mIsSetVelocity) {
        uDDOModel* pModel = getOwnerUnit<uDDOModel>();
        if (pModel == nullptr) {
            return 0;
        }
        cpFsmCtrl* pFsmCtrlCp = getComponent<cpFsmCtrl>(pModel);
        if (pFsmCtrlCp != nullptr) {
            MtVector3 dir = sWorldOffset::getInstance()->getOffsetPos(pParamSetMotGoto->mTargetPos) - pModel->getWorldPos();
            dir = dir.normalize();
            pFsmCtrlCp->setVelocity(dir * pParamSetMotGoto->mVelocityScalar, dir * pParamSetMotGoto->mAccelerationScalar);
            pFsmCtrlCp->setIsHover(pParamSetMotGoto->mIsHover);
        }
    }
    mOldPos = pModel->getWorldPos();
    stateUpdateSetMotion(pParam, nullptr);
    return 0;
}

u32 cFSMUnit::stateSetMotionGoto(MtObject* pParam, MtObject* pCaller) {
    cParamSetMotionGoto* pParamSetMotGoto = static_cast<cParamSetMotionGoto*>(pParam);
    if (pParamSetMotGoto == nullptr) {
        return 0;
    }
    mTargetPos = sWorldOffset::getInstance()->getOffsetPos(pParamSetMotGoto->mTargetPos);
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return 0;
    }
    MtVector3 mvDis = mOldPos - pModel->getWorldPos();
    MtVector3 tgDis = mOldPos - mTargetPos;
    if (mvDis.lengthSq() >= tgDis.lengthSq()) {
        pModel->resetPos(mTargetPos);
    } else {
        MtVector3 dir = mTargetPos - pModel->getWorldPos();
        dir.y = 0.0f;
        if (dir.lengthSq() > 0.0f) {
            pModel->setFinalAimPos(pModel->getWorldPos(), mTargetPos, -1.0f);
        }
        if (isStop(mTargetPos)) {
            setWaitInput();
            if (pModel->isEnable() && mIsPosHokan) {
                pModel->resetPos(mTargetPos);
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetAction(MtObject* pParam, MtObject* pCaller) {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return 0;
    }
    if (pModel->isHuman()) {
        implStateUpdateSetActionHuman(static_cast<uHuman*>(pModel->cast(uHuman::DTI)), static_cast<cParamSetAction*>(pParam->cast(cParamSetAction::DTI)));
    } else if (pModel->isEnemy()) {
        implStateUpdateSetActionEnemy(static_cast<uEnemy*>(pModel->cast(uEnemy::DTI)), static_cast<cParamSetAction*>(pParam->cast(cParamSetAction::DTI)));
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetEffect(MtObject* pParam, MtObject* pCaller) {
    cParamSetEffect* pParamSetEffect = static_cast<cParamSetEffect*>(pParam->cast(cParamSetEffect::DTI));
    if (pParamSetEffect == nullptr) {
        return 0;
    }
    if (pParamSetEffect->mAct == cParamSetEffect::ACT_PLAY) {
        uDDOModel* pModel = getOwnerUnit<uDDOModel>();
        if (pModel == nullptr) {
            return 0;
        }
        cpEffectProvider* pEpvCp = getComponent<cpEffectProvider>(pModel);
        if (pEpvCp == nullptr) {
            return 0;
        }
        rEffectProvider* pEpv = nullptr;
        switch (pParamSetEffect->mType) {
        case cpEffectProvider::EPV_TYPE_COMMON:
            pEpv = pEpvCp->getResource(cpEffectProvider::EPV_TYPE_COMMON);
            break;
        case cpEffectProvider::EPV_TYPE_CATEGORY_COMMON:
        case cpEffectProvider::EPV_TYPE_EVENT:
            pEpv = sEventManager::getInstance()->getEfcPvdEx(sEventManager::getInstance()->getEfcPvdIndex(pParamSetEffect->mType));
            break;
        case cpEffectProvider::EPV_TYPE_ORIGINAL:
            pEpv = sEventManager::getInstance()->getEfcOm(pParamSetEffect->mOmId);
            break;
        }
        if (pEpv == nullptr) {
            return 0;
        }
        s32 joint = -1;
        if (pParamSetEffect->mHaveItem) {
            cpFsmItem* pComp = static_cast<cpFsmItem*>(pModel->getRootComponent()->find(cpFsmItem::DTI, true, true));
            if (pComp == nullptr) {
                return 0;
            }
            pModel = pComp->getFsmItem();
            if (pModel == nullptr) {
                return 0;
            }
            joint = 0;
        }
        sEffectExt::EfcParam efcParam;
        efcParam.setParent(pModel, joint);
        cEfcHandle* pHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, pParamSetEffect->mIndex, pParamSetEffect->mElement, efcParam, pModel);
        sEventManager::getInstance()->setEfcHandle(pParamSetEffect->mEfcId, pHandle, pModel);
    } else if (pParamSetEffect->mEfcId != 0) {
        s32 index;
        while ((index = sEventManager::getInstance()->getEfcHandleIndex(pParamSetEffect->mEfcId)) >= 0) {
            cEfcHandle* pHandle = sEventManager::getInstance()->getEfcHandle(index);
            if (pParamSetEffect->mAct == cParamSetEffect::ACT_FINISH) {
                if (pHandle != nullptr) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(pHandle, sEffectExt::EFC_END_TYPE_FINISH);
                }
            } else {
                if (pHandle != nullptr) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(pHandle, sEffectExt::EFC_END_TYPE_KILL);
                }
            }
            sEventManager::getInstance()->resetEfcHandle(index);
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetNeck(MtObject* pParam, MtObject* pCaller) {
    cParamSetNeck* pParamSetNeck = static_cast<cParamSetNeck*>(pParam->cast(cParamSetNeck::DTI));
    if (pParamSetNeck == nullptr) {
        return 0;
    }
    uNpc* pNpc = getOwnerUnit<uNpc>();
    if (pNpc == nullptr) {
        return 0;
    }
    pNpc->setHeadCtrlSpeedRate(pParamSetNeck->mSpeedRate);
    if (mpEvHeadTarget != nullptr) {
        delete mpEvHeadTarget;
        mpEvHeadTarget = nullptr;
    }
    mpEvHeadTarget = new (16u) uEvHeadTarget;
    mpEvHeadTarget->mType = pParamSetNeck->mTargetType;
    mpEvHeadTarget->mGroup = pParamSetNeck->mTargetGroup;
    mpEvHeadTarget->mId = pParamSetNeck->mTargetSetId;
    mpEvHeadTarget->mTargetPos = pParamSetNeck->mTargetPos;
    mpEvHeadTarget->mTargetJointId = pParamSetNeck->mTargetJointId;
    u32 ml = sUnit::getInstance()->getNextMoveLineId(pNpc->getMoveLine());
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(ml), mpEvHeadTarget, static_cast<u64>(0));
    mpEvHeadTarget->updateParam();
    return 0;
}

void cFSMUnit::uEvHeadTarget::updateParam() {
    uDDOModel* pModel;
    switch (mType) {
    case cParamSetNeck::TARGET_POSITION:
        mTargetOfsPos = sWorldOffset::getInstance()->getOffsetPos(mTargetPos);
        return;
    case cParamSetNeck::TARGET_PLAYER:
        pModel = sControlManager::getInstance()->getUnitFSMDemo(sControlManager::UNIT_TYPE_PLAYER, 0, 0);
        break;
    case cParamSetNeck::TARGET_NPC:
        pModel = sControlManager::getInstance()->getUnitFSMDemo(sControlManager::UNIT_TYPE_NPC, mGroup, mId);
        break;
    case cParamSetNeck::TARGET_ENEMY:
        pModel = sControlManager::getInstance()->getUnitFSMDemo(sControlManager::UNIT_TYPE_ENEMY, mGroup, mId);
        break;
    default:
        return;
    }
    if (pModel == nullptr) {
        return;
    }
    if (mTargetJointId == -1) {
        mTargetPos = pModel->mWmat.m[3];
    } else {
        uModel::Joint* pJoint = pModel->getJointFromNo(mTargetJointId);
        if (pJoint == nullptr) {
            return;
        }
        MtVector3 jointPos(pJoint->mWmat.m[3]);
        if (!(jointPos == MtVector3(pModel->mWmat.m[3]))) {
            mTargetPos = jointPos;
        }
    }
}

u32 cFSMUnit::stateSetNeck(MtObject* pParam, MtObject* pCaller) {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return 0;
    }
    if (pModel->isNpc()) {
        implStateSetNeckNpc(static_cast<uNpc*>(pModel->cast(uHuman::DTI)), static_cast<cFSMUnit::cParamSetNeck*>(pParam->cast(cFSMUnit::cParamSetNeck::DTI)));
    } else if (pModel->isEnemy()) {
        implStateSetNeckEnemy(static_cast<uEnemy*>(pModel->cast(uEnemy::DTI)), static_cast<cFSMUnit::cParamSetNeck*>(pParam->cast(cFSMUnit::cParamSetNeck::DTI)));
    }
    return 0;
}

void cFSMUnit::implStateSetNeckNpc(uNpc* pNpc, cFSMUnit::cParamSetNeck* pParam) {
    if (pNpc == nullptr || pParam == nullptr) {
        return;
    }
    if (!pParam->mIsSetNeck) {
        pNpc->setHeadCtrlEnable(false, false);
        return;
    }
    if (pParam->mTargetType == 0) {
        pNpc->setHeadCtrlParam(pParam->mDisableSequence, pParam->mTargetType, sWorldOffset::getInstance()->getOffsetPos(pParam->mTargetPos), pParam->mTargetGroup, pParam->mTargetSetId, pParam->mTargetJointId);
        return;
    }
    if (mpEvHeadTarget == nullptr) {
        return;
    }
    pNpc->setHeadCtrlParam(pParam->mDisableSequence, mpEvHeadTarget->getTargetPos());
}

u32 cFSMUnit::stateExitSetNeck(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMUnit::cParamSetNeck::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    if (getOwner() != nullptr) {
        MtObject* v3_9 = static_cast<cpComponent*>(getOwner())->getOwner();
        const MtDTI& t1 = v3_9->getDTI();
        MT_CTSTR v3_1 = uNpc::DTI.mName;
        for (const MtDTI* v3_0 = &t1;;) {
            if (v3_1 != v3_0->mName) {
                if (v3_0->mpParent != nullptr) {
                    v3_0 = v3_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (v3_9 != nullptr) {
                    cParamSetNeck* pParamSetNeck = static_cast<cParamSetNeck*>(pParam);
                    if (pParamSetNeck->mIsAutoOffCtrl) {
                        static_cast<uNpc*>(v3_9)->setHeadCtrlEnable(pParamSetNeck->mIsSetNeck, false);
                    }
                }
                break;
            }
        }
        if (getOwner() != nullptr) {
            MtObject* v5_3 = static_cast<cpComponent*>(getOwner())->getOwner();
            const MtDTI& t2 = v5_3->getDTI();
            MT_CTSTR v5_1 = uEnemy::DTI.mName;
            for (const MtDTI* v5_0 = &t2;;) {
                if (v5_1 != v5_0->mName) {
                    if (v5_0->mpParent != nullptr) {
                        v5_0 = v5_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v5_3 != nullptr) {
                        if (static_cast<uEnemy*>(v5_3)->findcpEnemyThink() != nullptr) {
                            static_cast<uEnemy*>(v5_3)->findcpEnemyThink()->mIsFmsTarget = false;
                        }
                    }
                    break;
                }
            }
        }
    }
    sUnit::getInstance()->remove(static_cast<cUnit*>(mpEvHeadTarget));
    if (mpEvHeadTarget != nullptr) {
        delete mpEvHeadTarget;
        mpEvHeadTarget = nullptr;
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetEyeBall(MtObject* pParam, MtObject* pCaller) {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return 0;
    }
    cParamSetEyeBall* pParamSetEyeBall = static_cast<cParamSetEyeBall*>(pParam->cast(cParamSetEyeBall::DTI));
    if (pParamSetEyeBall == nullptr || !pModel->isHuman()) {
        return 0;
    }
    cpFsmCtrl* pFsmCtrlCp = getComponent<cpFsmCtrl>(pModel);
    if (pFsmCtrlCp != nullptr) {
        pFsmCtrlCp->createConstraint(94, 87, 1150);
        pFsmCtrlCp->notifySetEyeBall();
        mStartEyeBallFrame = sMain::getInstance()->getFrameTimer();
        mRnoEye = 0;
    } else {
        mRnoEye = 2;
    }
    return 0;
}

u32 cFSMUnit::stateSetEyeBall(MtObject* pParam, MtObject* pCaller) {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return 0;
    }
    cParamSetEyeBall* pParamSetEyeBall = static_cast<cParamSetEyeBall*>(pParam->cast(cParamSetEyeBall::DTI));
    if (pParamSetEyeBall == nullptr) {
        return 0;
    }
    if (!pModel->isHuman()) {
        return 0;
    }
    cpFsmCtrl* pFsmCtrlCp = getComponent<cpFsmCtrl>(pModel);
    if (pFsmCtrlCp == nullptr) {
        return 0;
    }
    u32 nowFrame = sMain::getInstance()->getFrameTimer() - mStartEyeBallFrame;
    switch (mRnoEye) {
    case 0:
        if (pFsmCtrlCp->isEndEyeBallMove()) {
            mRnoEye = 1;
        } else if (nowFrame >= pParamSetEyeBall->mDelayFrame) {
            pFsmCtrlCp->setEyeBallRotTarget(pParamSetEyeBall->mTargetAngle);
            mRnoEye = 1;
        } else {
            pFsmCtrlCp->setEyeBallRotTarget(pFsmCtrlCp->mEyeBallRotStart);
            pFsmCtrlCp->updateEyeBallRot();
        }
        break;
    case 1:
        if (pFsmCtrlCp->isEndEyeBallMove()) {
            mRnoEye = 2;
        } else {
            pFsmCtrlCp->updateEyeBallRot(nowFrame - pParamSetEyeBall->mDelayFrame, pParamSetEyeBall->mHokanFrame);
        }
        break;
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetEmDie(MtObject* pParam, MtObject* pCaller) {
    mRno = 0;
    stateSetEmDie(pParam, pCaller);
    return 0;
}

u32 cFSMUnit::stateSetEmDie(MtObject* pParam, MtObject* pCaller) {
    cParamSetEmDie* pParamSetEmDie = static_cast<cParamSetEmDie*>(pParam->cast(cParamSetEmDie::DTI));
    if (pParamSetEmDie == nullptr) {
        return 0;
    }
    uEnemy* pEnemy = getOwnerUnit<uEnemy>();
    if (pEnemy == nullptr) {
        return 0;
    }
    cpDDMrlMgr* pMrlMgrCp = pEnemy->mpDDMrlMgr;
    if (pMrlMgrCp == nullptr) {
        return 0;
    }
    switch (mRno) {
    case EM_DIE_INIT:
    {
        mCallEffectTimer = 20.0f;
        pMrlMgrCp->requestDeadShader();
        pEnemy->setDrawMode(pEnemy->getDrawMode() & ~(nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST));
        cpTransparencyCtrl* pTransparency = pEnemy->mpTransparencyCtrl;
        if (pTransparency != nullptr) {
            pTransparency->setActive(false);
        }
        mRno = EM_DIE_WAIT_EFFECT;
        break;
    }
    case EM_DIE_WAIT_EFFECT:
        mCallEffectTimer -= pEnemy->getDeltaTime();
        if (mCallEffectTimer <= 0.0f) {
            static_cast<sEffectExt*>(sEffect::getInstance())->setDeadEffect(pEnemy, nullptr);
            mRno = EM_DIE_WAIT_END;
        }
        break;
    case EM_DIE_WAIT_END:
        if (pMrlMgrCp->isEndDeadShader()) {
            switch (pParamSetEmDie->mAct) {
            case cParamSetEmDie::ACT_UNIT_HIDE:
                pEnemy->offDDOModelFlag(1);
                break;
            case cParamSetEmDie::ACT_UNIT_KILL:
                sContextManager::getInstance()->removeContext(pEnemy->getContextInst());
                sControlManager::getInstance()->releaseUnit(pEnemy->getCtrl());
                break;
            }
            mRno = EM_DIE_END;
        }
        break;
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetWaypoint(MtObject* pParam, MtObject* pCaller) {
    uNpc* pNpc = getOwnerUnit<uNpc>();
    if (pNpc == nullptr || !pNpc->isEnable() || pNpc->isDead()) {
        return 0;
    }
    mWaitTimer = 0.0f;
    mIsForceWarp = false;
    mOldPosPast = pNpc->getPos();
    stateSetWaypoint(pParam, pCaller);
    return 0;
}

u32 cFSMUnit::stateSetWaypoint(MtObject* pParam, MtObject* pCaller) {
        uNpc* pNpc = getOwnerUnit<uNpc>();
        if (pNpc == nullptr) {
            return 0;
        }
        if (sQuestManagerExt::getInstance()->isCycleContentsPlayNowResult()) {
            if (cpScrCollision* pScrCollision = pNpc->getScrCollisionPtr()) {
                pScrCollision->setEnableFall(true);
                setWaitInput();
                return 0;
            }
        }
        cParamSetWaypoint* pParamSetWaypoint = static_cast<cParamSetWaypoint*>(pParam->cast(cParamSetWaypoint::DTI));
        if (pParamSetWaypoint == nullptr) {
            return 0;
        }
        pNpc->changeThinkToDefault();
        cpWaypoint* pWaypointCp = getComponent<cpWaypoint>(pNpc);
        if (pWaypointCp == nullptr) {
            return 0;
        }
        if (!pNpc->isMaster()) {
            pWaypointCp->setGoalPointNo(-1, -1, -1);
        }
        switch (pParamSetWaypoint->mType) {
        case cParamSetWaypoint::TYPE_DIRECT:
            pWaypointCp->setGoalPointNo(pParamSetWaypoint->mGotoPointNo, -1, -1);
            break;
        case cParamSetWaypoint::TYPE_QUEST: {
            s32 waypoint0;
            s32 waypoint1;
            s32 waypoint2;
            sQuestManagerExt::getInstance()->getWaypointGoto(pNpc->getNpcId(), waypoint0, waypoint1, waypoint2);
            pWaypointCp->setGoalPointNo(waypoint0, waypoint1, waypoint2);
            break;
        }
        }
        bool checkWarp = false;
        if (!pWaypointCp->mIsGoal) {
            switch (pNpc->getActMgrPtr()->getActionNo()) {
            case 3:
            case 4:
                checkWarp = true;
                break;
            }
        }
        if (checkWarp) {
            mWaitTimer += sMain::getInstance()->getDeltaTime();
            if (mWaitTimer > sMain::getInstance()->getFps() * 5.0f) {
                mIsForceWarp = false;
                if ((pNpc->mPos - mOldPosPast).length() < 20.0f) {
                    mIsForceWarp = true;
                    pNpc->startChangeTrp(0.0f, 30.0f);
                }
                mOldPosPast = pNpc->mPos;
                mWaitTimer = 0.0f;
            }
        } else {
            mOldPosPast = pNpc->mPos;
            mWaitTimer = 0.0f;
        }
        bool forceWarp = false;
        if (mIsForceWarp) {
            if (!pNpc->isActiveTrp()) {
                mIsForceWarp = false;
                forceWarp = true;
            }
        }
        if (forceWarp) {
            pNpc->resetPos(pWaypointCp->getTargetPos());
            pNpc->startChangeTrp(0.0f, 1.0f, 30.0f);
            mNoMoveTimer = sMain::getInstance()->getFps() * 5.0f;
        }
        return 0;
}

u32 cFSMUnit::stateExitSetWaypoint(MtObject* pParam, MtObject* pCaller) {
    if (getOwner() != nullptr) {
        MtObject* v0_3 = static_cast<cpComponent*>(getOwner())->getOwner();
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = uNpc::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (v0_3 != nullptr) {
                    uNpc* pNpc = static_cast<uNpc*>(v0_3);
                    if (static_cast<cUnit*>(v0_3)->isEnable()) {
                        if (mIsForceWarp) {
                            static_cast<uHuman*>(v0_3)->startChangeTrp(0.0f, 1.0f, 30.0f);
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateChangeThink(MtObject* pParam, MtObject* pCaller) {
    uNpc* pNpc = getOwnerUnit<uNpc>();
    if (pNpc == nullptr || pNpc->isDead()) {
        return 0;
    }
    cFSMUnit::cParamSetChangeThink* pParamSetChangeThink = static_cast<cFSMUnit::cParamSetChangeThink*>(pParam->cast(cFSMUnit::cParamSetChangeThink::DTI));
    if (pParamSetChangeThink != nullptr) {
        if (!pNpc->isInvolveOCDAction()) {
            uModel::Motion* pMot = pNpc->getMotion(MOT_BASE);
            u32 seq = pMot->mSequence[1];
            if (seq & 1) {
                if (pNpc->getActMgrPtr() != nullptr) {
                    pNpc->getActMgrPtr()->endActionNoSend();
                }
            }
        }
        switch (pParamSetChangeThink->mThink) {
        case cFSMUnit::cParamSetChangeThink::THINK_NONE:
            pNpc->changeThinkToDefault();
            break;
        case cFSMUnit::cParamSetChangeThink::THINK_PLAYER:
            pNpc->changeThinkToPlayer();
            break;
        case cFSMUnit::cParamSetChangeThink::THINK_ENEMY:
            pNpc->changeThinkToEnemy();
            break;
        }
        pNpc->setInvincible(pParamSetChangeThink->mIsInvincible);
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetAdjScr(MtObject* pParam, MtObject* pCaller) {
    cParamSetAdjustScrHit* pParamAdjSet = static_cast<cParamSetAdjustScrHit*>(pParam->cast(cParamSetAdjustScrHit::DTI));
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel != nullptr) {
        uControl* pCtrl = pModel->getCtrl();
        if (pCtrl != nullptr) {
            if (pCtrl->isNpc()) {
                uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl);
                pCtrlNpc->onAdjScrOff();
                if (!pParamAdjSet->mIsStop) {
                    pCtrlNpc->offAdjScrOff();
                }
            }
        }
        cpComponent* pComp = pModel->getScrCollisionPtr();
        if (pComp != nullptr) {
            if (pParamAdjSet->mIsStop) {
                pComp->setActive(false);
            } else {
                pComp->setActive(true);
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetAttendNpc(MtObject* pParam, MtObject* pCaller) {
    cParamSetAttendNpc* pParamAttend = static_cast<cParamSetAttendNpc*>(pParam->cast(cParamSetAttendNpc::DTI));
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return 0;
    }
    if (pModel->isNpc()) {
        uControlNpc* pCtrl = static_cast<uControlNpc*>(pModel->getCtrl());
        pCtrl->setAttend(pParamAttend->mIsAttend);
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetDisableTouchAction(MtObject* pParam, MtObject* pCaller) {
    cParamSetDisableTouchAction* pParamDisableTouch = static_cast<cParamSetDisableTouchAction*>(pParam->cast(cParamSetDisableTouchAction::DTI));
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return 0;
    }
    if (pModel->isNpc()) {
        uControlNpc* pCtrl = static_cast<uControlNpc*>(pModel->getCtrl());
        pCtrl->setDisableTouchAction(pParamDisableTouch->mIsDisableTouch);
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetOpenDoor(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamSetOpenDoor::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        cFSMOrderParamSetOpenDoor* pParamSetOpenDoor = static_cast<cFSMOrderParamSetOpenDoor*>(pParam);
        if (pParamSetOpenDoor->mIsQuestSet) {
            u32 t1 = nLayout::createUniqueIDQuestSet(pParamSetOpenDoor->mQuestId, static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageNo(), pParamSetOpenDoor->mGroupNo, pParamSetOpenDoor->mSetNo);
            sOmManager::getInstance()->setOpenDoor(t1);
        } else {
            u32 t2 = nLayout::createUniqueID(nLayout::U_OM, pParamSetOpenDoor->mGroupNo, pParamSetOpenDoor->mSetNo, static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageNo());
            sOmManager::getInstance()->setOpenDoor(t2);
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetDispWeapon(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        if (getOwner() != nullptr) {
            MtObject* v0_3 = static_cast<cpComponent*>(getOwner())->getOwner();
            const MtDTI& t0 = v0_3->getDTI();
            MT_CTSTR v0_1 = uNpc::DTI.mName;
            const MtDTI* v0_0 = &t0;
            const MtDTI* v2_0;
            for (;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v0_3 != nullptr) {
                        uNpc* pNpc = static_cast<uNpc*>(v0_3);
                        uControl* pCtrl = static_cast<uDDOModel*>(v0_3)->getCtrl();
                        if (pCtrl != nullptr) {
                            const MtDTI& t2 = pCtrl->getDTI();
                            MT_CTSTR v2_1 = uControlNpc::DTI.mName;
                            v2_0 = &t2;
                            for (;;) {
                                if (v2_1 != v2_0->mName) {
                                    if (v2_0->mpParent != nullptr) {
                                        v2_0 = v2_0->mpParent;
                                    } else {
                                        break;
                                    }
                                } else {
                                    cParamSetDispWeapon* pParamSetDispWep = static_cast<cParamSetDispWeapon*>(pParam);
                                    uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl);
                                    pCtrlNpc->mIsDispWepMain = pParamSetDispWep->mIsDispWepMain;
                                    pCtrlNpc->mIsDispWepSub = pParamSetDispWep->mIsDispWepSub;
                                    goto loop_1f3993_end;
                                }
                            }
                        }
                    }
                    break;
                }
            }
            loop_1f3993_end:;
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetShadowCast(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        if (getOwner() != nullptr) {
            MtObject* v0_9 = static_cast<cpComponent*>(getOwner())->getOwner();
            const MtDTI& t0 = v0_9->getDTI();
            MT_CTSTR v0_1 = uDDOModel::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v0_9 != nullptr) {
                        uDDOModel* pModel = static_cast<uDDOModel*>(v0_9);
                        cParamSetShadowCast* pParamSetShadowCast = static_cast<cParamSetShadowCast*>(pParam);
                        if (pParamSetShadowCast->mIsShadowCast) {
                            pModel->mDrawMode = pModel->mDrawMode | 520u;
                        } else {
                            pModel->mDrawMode = pModel->mDrawMode & 0xFFFFFDF7u;
                        }
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetHaveThing(MtObject* pParam, MtObject* pCaller) {
    cParamSetHaveThing* pParamSetHaveThing = static_cast<cParamSetHaveThing*>(pParam);
    if (pParamSetHaveThing != nullptr) {
        uDDOModel* pModel = getOwnerUnit<uDDOModel>();
        if (pModel != nullptr) {
            cpFsmItem* pItem = static_cast<cpFsmItem*>(pModel->getRootComponent()->find(cpFsmItem::DTI, true, true));
            if (pItem != nullptr) {
                pItem->setFsmItem(static_cast<u16>(pParamSetHaveThing->mHaveThing));
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetCallSeUnit(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        mStartFrame = sMain::getInstance()->getFrameTimer();
        mRnoSE = 0;
    }
    return 0;
}

u32 cFSMUnit::stateSetCallSeUnit(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        if (mRnoSE == 0) {
            cParamSetCallSe* pParamSetCallSe = static_cast<cParamSetCallSe*>(pParam);
            if ((sMain::getInstance()->getFrameTimer() - mStartFrame) < pParamSetCallSe->mDelayFrame) {
            } else {
                if (getOwner() != nullptr) {
                    MtObject* v0_9 = static_cast<cpComponent*>(getOwner())->getOwner();
                    const MtDTI& t0 = v0_9->getDTI();
                    MT_CTSTR v0_1 = uDDOModel::DTI.mName;
                    for (const MtDTI* v0_0 = &t0;;) {
                        if (v0_1 != v0_0->mName) {
                            if (v0_0->mpParent != nullptr) {
                                v0_0 = v0_0->mpParent;
                            } else {
                                break;
                            }
                        } else {
                            if (v0_9 != nullptr) {
                                sEventManager::getInstance()->callEventSe(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 8), static_cast<uCoord*>(v0_9), static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 12)));
                            }
                            break;
                        }
                    }
                }
                mRnoSE = mRnoSE + 1u;
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetHakuryuStoneLevel(MtObject* pParam, MtObject* pCaller) {
    cParamSetHakuryuStoneLevel* pParamStoneLevel = static_cast<cParamSetHakuryuStoneLevel*>(pParam);
    if (pParamStoneLevel != nullptr) {
        uDDOModel* pModel = getOwnerUnit<uDDOModel>();
        if (pModel != nullptr) {
            cpComponent* pComp = pModel->getRootComponent();
            cpDDMrlMgr* pMrl = static_cast<cpDDMrlMgr*>(pComp->find(cpDDMrlMgr::DTI, true, true));
            if (pMrl != nullptr) {
                pMrl->requestHakuryuStonePhase(pParamStoneLevel->mStoneLevel);
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetParts(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        uDDOModel* pModel = getOwnerUnit<uDDOModel>();
        if (pModel != nullptr) {
            cParamSetParts* pParamSetParts = static_cast<cParamSetParts*>(pParam);
            const u32 no = pParamSetParts->mParts;
            const u32 disp = pParamSetParts->mType == cParamSetParts::PARTS_ON;
            pModel->mPartsDisp[no >> 5] = (pModel->mPartsDisp[no >> 5] & ~(1u << (no & 31))) | (disp << (no & 31));
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetVibUnit(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        cParamSetVibUnit* pParamSetVibUnit = static_cast<cParamSetVibUnit*>(pParam);
        sEventManager::getInstance()->reqEventVib(pParamSetVibUnit->mVib);
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetEmMontage(MtObject* pParam, MtObject* pCaller) {
    cParamSetEmMontage* pParamSetEmMontage = static_cast<cParamSetEmMontage*>(pParam);
    if (pParamSetEmMontage == nullptr) {
        return 0;
    }
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel != nullptr && pModel->isEnemy()) {
        rDDOModelMontageEm::PARTS_DISP flag = rDDOModelMontageEm::PARTS_SET;
        switch (pParamSetEmMontage->mType) {
        case cParamSetEmMontage::MONTAGE_OFF:
            flag = rDDOModelMontageEm::PARTS_OFF;
            break;
        case cParamSetEmMontage::MONTAGE_ON:
            flag = rDDOModelMontageEm::PARTS_ON;
            break;
        case cParamSetEmMontage::MONTAGE_SET:
            flag = rDDOModelMontageEm::PARTS_SET;
            break;
        }
        cpEmMontageCtrl* pMonCtrl = static_cast<uEnemy*>(pModel)->mpMontageCtrl;
        if (pMonCtrl != nullptr && pMonCtrl->getEmMontage() != nullptr) {
            pMonCtrl->setDisableMotSeq(pParamSetEmMontage->mDisableMotSeq);
            pMonCtrl->getEmMontage()->applyMontage(pModel, pParamSetEmMontage->mMontage, flag, false);
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetHeadCtrl(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        if (getOwner() != nullptr) {
            MtObject* v0_9 = static_cast<cpComponent*>(getOwner())->getOwner();
            const MtDTI& t0 = v0_9->getDTI();
            MT_CTSTR v0_1 = uDDOModel::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v0_9 != nullptr) {
                        if (static_cast<uDDOModel*>(v0_9)->isNpc()) {
                            cParamSetHeadCtrl* pParamSetHeadCtrl = static_cast<cParamSetHeadCtrl*>(pParam);
                            static_cast<uNpc*>(v0_9)->setHeadCtrl(pParamSetHeadCtrl->mHeadCtrl);
                        }
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetEyeClose(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        if (getOwner() != nullptr) {
            MtObject* v0_9 = static_cast<cpComponent*>(getOwner())->getOwner();
            const MtDTI& t0 = v0_9->getDTI();
            MT_CTSTR v0_1 = uDDOModel::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v0_9 != nullptr) {
                        if (static_cast<uDDOModel*>(v0_9)->getCtrlNpc() != nullptr) {
                            uControlNpc* t1 = static_cast<uDDOModel*>(v0_9)->getCtrlNpc();
                            cParamSetEyeClose* pParamSetEyeClose = static_cast<cParamSetEyeClose*>(pParam);
                            t1->mIsEyeClose = pParamSetEyeClose->mEyeClose;
                        }
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetDispMiniMap(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        if (getOwner() != nullptr) {
            MtObject* v0_9 = static_cast<cpComponent*>(getOwner())->getOwner();
            const MtDTI& t0 = v0_9->getDTI();
            MT_CTSTR v0_1 = uDDOModel::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v0_9 != nullptr) {
                        if (static_cast<uDDOModel*>(v0_9)->getCtrlNpc() != nullptr) {
                            uControlNpc* t1 = static_cast<uDDOModel*>(v0_9)->getCtrlNpc();
                            cParamSetDispMiniMap* pParamSetDispMiniMap = static_cast<cParamSetDispMiniMap*>(pParam);
                            t1->mIsDispMiniMap = pParamSetDispMiniMap->mIsDispMiniMap;
                        }
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}

u32 cFSMUnit::stateUpdateSetIK(MtObject* pParam, MtObject* pCaller) {
    if (pParam != nullptr) {
        if (getOwner() != nullptr) {
            MtObject* v0_9 = static_cast<cpComponent*>(getOwner())->getOwner();
            const MtDTI& t0 = v0_9->getDTI();
            MT_CTSTR v0_1 = uDDOModel::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v0_9 != nullptr) {
                        if (static_cast<uDDOModel*>(v0_9)->isNpc()) {
                            uNpc* pNpc = static_cast<uNpc*>(v0_9);
                            cParamSetIK* pParamSetIK = static_cast<cParamSetIK*>(pParam);
                            pNpc->mpIKCtrl->setActive(pParamSetIK->mActive);
                        }
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}

bool cFSMUnit::isStop() {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel != nullptr && pModel->isEnable()) {
        const bool isStop = this->isStop(mTargetPos);
        const bool samePos = (pModel->getWorldPos() - mTargetPos).lengthSq() <= 1.1920929e-07f || !mIsPosHokan;
        if (mIsSetDir) {
            const bool isFront = nDDOMath::isFront(pModel->getWorldPos(), pModel->getWorldPos() + mDir * 3.0f, pModel->getWorldMatrix(-1), 0.17453295f);
            return isStop && samePos && isFront;
        }
        return isStop && samePos;
    }
    return true;
}

bool cFSMUnit::isEndSetMotion() const {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr || !pModel->isEnable()) {
        return true;
    }
    cpFsmCtrl* pFsmCtrl = getComponent<cpFsmCtrl>(pModel);
    if (pFsmCtrl == nullptr) {
        return false;
    }
    return pFsmCtrl->isEndSetMotion();
}

bool cFSMUnit::isLand() const {
    if (getOwner() != nullptr) {
        MtObject* v0_3 = static_cast<cpComponent*>(getOwner())->getOwner();
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = uDDOModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                if (v0_3 != nullptr) {
                    uDDOModel* pModel = static_cast<uDDOModel*>(v0_3);
                    if (mOldPos.y == pModel->mPos.y) {
                        return true;
                    }
                }
                break;
            } else {
                if (v0_0->mpParent == nullptr) {
                    break;
                } else {
                    v0_0 = v0_0->mpParent;
                }
            }
        }
    }
    return false;
}

bool cFSMUnit::isGoalWaypoint() const {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr) {
        return false;
    }
    cpWaypoint* pWaypointCp = getComponent<cpWaypoint>(pModel);
    if (pWaypointCp == nullptr) {
        return false;
    }
    return pWaypointCp->isGoalGotoPointNo();
}

u32 cFSMUnit::getHp() const {
    HP_DATATYPE v2_8;
    if (getOwner() == nullptr) {
        v2_8 = 0;
    } else {
        MtObject* v0_3 = static_cast<cpComponent*>(getOwner())->getOwner();
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = uCharacter::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (v0_3 == nullptr) {
                    v2_8 = 0;
                } else {
                    v2_8 = static_cast<uDDOModel*>(v0_3)->getHp(0u);
                }
                return static_cast<unsigned int>(v2_8);
            }
        }
        v2_8 = 0;
    }
    return static_cast<unsigned int>(v2_8);
}

f32 cFSMUnit::getHpPercent() const {
    uCharacter* pChar = getOwnerUnit<uCharacter>();
    if (pChar == nullptr) {
        return 0.0f;
    }
    const f32 maxHp = static_cast<f32>(pChar->getHpMax(0));
    if (maxHp == 0.0f) {
        return 0.0f;
    }
    return static_cast<f32>(pChar->getHp(0)) / maxHp;
}

f32 cFSMUnit::getDistanceToPlayer() const {
    if (getOwner() != nullptr) {
        MtObject* v0_3 = static_cast<cpComponent*>(getOwner())->getOwner();
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = uCharacter::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                if (v0_3 != nullptr) {
                    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
                        uCharacter* pChar = static_cast<uCharacter*>(v0_3);
                        return __builtin_sqrtf((((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x - static_cast<uCoord*>(v0_3)->getWorldPos().x) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x - static_cast<uCoord*>(v0_3)->getWorldPos().x)) + ((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y - static_cast<uCoord*>(v0_3)->getWorldPos().y) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y - static_cast<uCoord*>(v0_3)->getWorldPos().y))) + ((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z - static_cast<uCoord*>(v0_3)->getWorldPos().z) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z - static_cast<uCoord*>(v0_3)->getWorldPos().z)));
                    }
                }
                break;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return 0.0f;
}

f32 cFSMUnit::getDistanceToLeader() const {
    uCharacter* pChar = getOwnerUnit<uCharacter>();
    uHuman* pHuman = sPlayerManager::getInstance()->getPlayerParty(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLeaderMemberIndex());
    if (pChar != nullptr && pHuman != nullptr) {
        return (pHuman->getWorldPos() - pChar->getWorldPos()).length();
    }
    return 0.0f;
}

bool cFSMUnit::isUpdateWaypoint() const {
    return sQuestManagerExt::getInstance()->isUpdateWaypoint();
}

bool cFSMUnit::isChangeMaster() const {
    return mIsChangeMaster;
}

bool cFSMUnit::isExistEnemyUnit() const {
    return sEnemyManager::getInstance()->mRefArray.mLength != 0;
}

bool cFSMUnit::isTouchActionFromPlayer() const {
    if (getOwner() != nullptr) {
        MtObject* v0_3 = static_cast<cpComponent*>(getOwner())->getOwner();
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = uCharacter::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                uPlayer* t1 = sPlayerManager::getInstance()->getMyPlayer();
                if (t1 != nullptr) {
                    if (v0_3 != nullptr) {
                        if (t1->isTouchNow()) {
                            if (v0_3 == t1->mpTouchSelectTarget) {
                                return true;
                            }
                        }
                    }
                }
                break;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

f32 cFSMUnit::getDistanceToInitPos() const {
    f32 dist = 1000000.0f;
    uCharacter* pChar = getOwnerUnit<uCharacter>();
    if (pChar != nullptr) {
        uControlNpc* pCtrlNpc = pChar->getCtrlNpc();
        if (pCtrlNpc != nullptr) {
            dist = (pCtrlNpc->getSetPos() - pChar->getPos()).length();
        }
    }
    return dist;
}

f32 cFSMUnit::getDistanceToEnemy() const {
    f32 distanceMin = 1000000.0f;
    uCharacter* pChar = getOwnerUnit<uCharacter>();
    if (pChar != nullptr) {
        u32 num = sEnemyManager::getInstance()->getUnitNum();
        for (u32 i = 0; i < num; i++) {
            uCharacter* pEm = sEnemyManager::getInstance()->getUnit<uCharacter>(i);
            if (pEm != nullptr && pEm->isEnable()) {
                f32 distance = (pChar->getWorldPos() - pEm->getWorldPos()).length();
                if (distance < distanceMin) {
                    distanceMin = distance;
                }
            }
        }
    }
    return distanceMin;
}

bool cFSMUnit::isBattleStartMogock() {
    u32 mogockId = nEnemy::emBaseInfoTbl[nEnemy::EM_MOGOCK].id;
    if (!sSoundManager::getInstance()->isExistBattleStateEnemyId(mogockId)) {
        return false;
    }
    uCharacter* pModel = getOwnerUnit<uCharacter>();
    uCharacter* pTarget = nullptr;
    for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
        uCharacter* pTemp = static_cast<uCharacter*>(sEnemyManager::getInstance()->getUnitDirect(i).mpUnit);
        if (pTemp->getEnemyID() == mogockId) {
            pTarget = pTemp;
            break;
        }
    }
    if (pTarget != nullptr) {
        if (nDDOMath::getLengthXZ(pTarget->getPos(), pModel->getPos()) < 2000.0f) {
            return true;
        }
    }
    return false;
}

bool cFSMUnit::isDiedMogock() {
    for (u32 i = 0u; i < static_cast<sControlManager*>(sControlManager::getInstance())->getUnitNum(); ++i) {
        uControl* pCtrl = static_cast<sControlManager*>(sControlManager::getInstance())->getUnitDirect(i);
        if (pCtrl != nullptr && pCtrl->getUnitId() == 0x142u && cContextInterface::isDead(pCtrl->getContextInst(), nullptr, 0u)) {
            return true;
        }
    }
    return false;
}

u32 cFSMUnit::stateUpdateSetGotoInitPos(MtObject* pParam, MtObject* pCaller) {
    uNpc* pNpc = getOwnerUnit<uNpc>();
    if (pNpc == nullptr || !pNpc->isEnable() || pNpc->isDead()) {
        return 0;
    }
    cParamSetGoto* pParamSetGoto = static_cast<cParamSetGoto*>(pParam);
    if (pParamSetGoto == nullptr) {
        return 0;
    }
    setStatus(1);
    setStopBorder(pParamSetGoto->mStopBorder);
    mWaitTimer = 0.0f;
    mIsForceWarp = false;
    mOldPosPast = pNpc->getPos();
    stateSetGotoInitPos(pParam, pCaller);
    return 0;
}

u32 cFSMUnit::stateSetGotoInitPos(MtObject* pParam, MtObject* pCaller) {
        uNpc* pNpc = getOwnerUnit<uNpc>();
        if (pNpc == nullptr || !pNpc->isEnable() || pNpc->isDead()) {
            return 0;
        }
        uControlNpc* pCtrlNpc = pNpc->getCtrlNpc();
        if (pCtrlNpc == nullptr) {
            return 0;
        }
        cParamSetGoto* pParamSetGoto = static_cast<cParamSetGoto*>(pParam);
        if (pParamSetGoto == nullptr) {
            return 0;
        }
        mIsSetDir = pParamSetGoto->mIsSetDir;
        mDir = pParamSetGoto->mDir;
        mTargetPos = pCtrlNpc->getSetPos();
        MtVector3 setPos(mTargetPos);
        f32 setDir = mDir.y;
        if (pParamSetGoto->mIsPathFinding) {
            pNpc->trace(mTargetPos, setPos, setDir);
        }
        mWaitTimer += sMain::getInstance()->getDeltaTime();
        if (mWaitTimer > sMain::getInstance()->getFps() * 2.0f) {
            mIsForceWarp = false;
            if ((pNpc->mPos - mOldPosPast).length() < 20.0f) {
                mIsForceWarp = true;
                pNpc->startChangeTrp(0.0f, 30.0f);
            }
            mOldPosPast = pNpc->mPos;
            mWaitTimer = 0.0f;
        }
        bool forceWarp = false;
        if (mIsForceWarp && !pNpc->isActiveTrp()) {
            forceWarp = true;
            mIsForceWarp = false;
        }
        if (isStop(mTargetPos) || forceWarp || !setMoveInput(setPos, pParamSetGoto->mRunType)) {
            setWaitInput();
            MtVector3 newPos;
            if (forceWarp) {
                newPos = setPos;
            } else {
                newPos = mTargetPos;
            }
            MtVector3 checkVec(newPos);
            checkVec.y += 50.0f;
            const MtRayY ray(checkVec, -1.0f);
            sCollision::TriangleInfo info;
            sCollision::Param param(0x7FFFFFFFu, 0x3FFFFFFFu, nullptr, 0u, 10u, nullptr, true, 1u, 0u, true);
            param.setCollisionTarget(1u, 0x20070101u, 1u, true);
            if (sCollision::getInstance()->findIntersection(ray, info, param)) {
                newPos.y = info.hit_pos.y;
            }
            if (!forceWarp) {
                mTargetPos = newPos;
            }
            pNpc->resetPos(newPos);
            if (pParamSetGoto->mIsSetDir) {
                pNpc->setFinalDir(pParamSetGoto->mDir, pParamSetGoto->mSpeed);
            }
            if (forceWarp) {
                pNpc->startChangeTrp(0.0f, 1.0f, 30.0f);
                mNoMoveTimer = sMain::getInstance()->getFps() * 5.0f;
            }
        }
        return 0;
}

u32 cFSMUnit::stateUpdateSetEnemyHP(MtObject* pParam, MtObject* pCaller) {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr || pParam == nullptr) {
        return 0;
    }
    cParamSetEnemyHP* pParamSetEnemyHP = static_cast<cParamSetEnemyHP*>(pParam);
    cContextInstance* pInst = pModel->getContextInst();
    if (pInst != nullptr) {
        f32 hp = cContextInterface::getHpMax(pInst, nullptr, 0);
        if (pParamSetEnemyHP->mHPParcentage == 0.0f) {
            hp *= 0.01f;
        } else {
            hp *= pParamSetEnemyHP->mHPParcentage;
        }
        cContextInterface::setHp(pInst, nullptr, static_cast<HP_DATATYPE>(hp), 0);
    }
    return 0;
}

void cFSMUnit::move() {
    cFSMBase::move();
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel != nullptr) {
        mOldPos = pModel->getWorldPos();
    }
    mIsChangeMaster = false;
}

void cFSMUnit::createPropertyFSM(MtPropertyList& s) {
    cFSMBase::createPropertyFSM(s);
    
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsStopUnit", reinterpret_cast<MT_MFUNC>(static_cast<bool (cFSMUnit::*)()>(&cFSMUnit::isStop)), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsEndSetMotion", reinterpret_cast<MT_MFUNC>(&cFSMUnit::isEndSetMotion), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsLand", reinterpret_cast<MT_MFUNC>(&cFSMUnit::isLand), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsGoalWaypoint", reinterpret_cast<MT_MFUNC>(&cFSMUnit::isGoalWaypoint), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "UnitHp", reinterpret_cast<MT_MFUNC>(&cFSMUnit::getHp), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "UnitHpPercent", reinterpret_cast<MT_MFUNC>(&cFSMUnit::getHpPercent), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "DistToPlayer", reinterpret_cast<MT_MFUNC>(&cFSMUnit::getDistanceToPlayer), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsUpdateWaypoint", reinterpret_cast<MT_MFUNC>(&cFSMUnit::isUpdateWaypoint), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "DistToEnemy", reinterpret_cast<MT_MFUNC>(&cFSMUnit::getDistanceToEnemy), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsBattleStartMogock", reinterpret_cast<MT_MFUNC>(&cFSMUnit::isBattleStartMogock), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsDiedMogock", reinterpret_cast<MT_MFUNC>(&cFSMUnit::isDiedMogock), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsChangeMaster", reinterpret_cast<MT_MFUNC>(&cFSMUnit::isChangeMaster), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsExistEnemyUnit", reinterpret_cast<MT_MFUNC>(&cFSMUnit::isExistEnemyUnit), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsTouchActionFromPL", reinterpret_cast<MT_MFUNC>(&cFSMUnit::isTouchActionFromPlayer), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "DistToInitPos", reinterpret_cast<MT_MFUNC>(&cFSMUnit::getDistanceToInitPos), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
}

MtObject* cFSMUnit::cParamSetWait::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetWait;
}

void cFSMUnit::cParamSetWait::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetDir", &mIsSetDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDir", &mDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetWait::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetGoto::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetGoto;
}

void cFSMUnit::cParamSetGoto::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRunType", &mRunType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStopBorder", &mStopBorder, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetDir", &mIsSetDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsPathFinding", &mIsPathFinding, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDir", &mDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetGoto::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetGotoTarget::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetGotoTarget;
}

void cFSMUnit::cParamSetGotoTarget::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetType", &mTargetType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetId", &mTargetId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetBorder", &mIsSetBorder, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsPathFinding", &mIsPathFinding, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStopBorder", &mStopBorder, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRunType", &mRunType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUseWarp", &mIsUseWarp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWarpDist", &mWarpDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableNoFall", &mEnableNoFall, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetGotoTarget::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetMotion::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetMotion;
}

void cFSMUnit::cParamSetMotion::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mBankNo", &mBankNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMotNo", &mMotNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHokan", &mHokan, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartFrame", &mStartFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetEndFrame", &mIsSetEndFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndFrame", &mEndFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMotSpeed", &mMotSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsLoop", &mIsLoop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsNullTransFix", &mIsNullTransFix, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsNullTransOff", &mIsNullTransOff, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsNullAngleFix", &mIsNullAngleFix, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetDir", &mIsSetDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsDispItem", &mIsDispItem, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDir", &mDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsCallVoice", &mIsCallVoice, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUseFingerMotion", &mIsUseFingerMotion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFingerHokan", &mFingerHokan, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFingerSpeed", &mFingerSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFingerMotionNo", &mFingerMotionNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsDisableFall", &mIsDisableFall, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMotionSeOffBank", &mMotionSeOffBank, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetMotion::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetMotionGoto::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetMotionGoto;
}

void cFSMUnit::cParamSetMotionGoto::createProperty(MtPropertyList& s) {
    this->cFSMUnit::cParamSetMotion::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStopBorder", &mStopBorder, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetVelocity", &mIsSetVelocity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVelocityScalar", &mVelocityScalar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAccelerationScalar", &mAccelerationScalar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsHover", &mIsHover, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsPosHokan", &mIsPosHokan, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetMotionGoto::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetAction::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetAction;
}

void cFSMUnit::cParamSetAction::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mActionType", &mActionType, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetAction::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetEffect::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetEffect;
}

void cFSMUnit::cParamSetEffect::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEfcId", &mEfcId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHaveItem", &mHaveItem, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAct", &mAct, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOmId", &mOmId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mElement", &mElement, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetEffect::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetNeck::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetNeck;
}

void cFSMUnit::cParamSetNeck::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsSetNeck", &mIsSetNeck, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetType", &mTargetType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetGroup", &mTargetGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetSetId", &mTargetSetId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetJointId", &mTargetJointId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableSequence", &mDisableSequence, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsAutoOffCtrl", &mIsAutoOffCtrl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeedRate", &mSpeedRate, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetNeck::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetEyeBall::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetEyeBall;
}

void cFSMUnit::cParamSetEyeBall::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTargetAngle", &mTargetAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHokanFrame", &mHokanFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDelayFrame", &mDelayFrame, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetEyeBall::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetEmDie::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetEmDie;
}

void cFSMUnit::cParamSetEmDie::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAct", &mAct, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetEmDie::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetWaypoint::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetWaypoint;
}

cFSMUnit::cParamSetWaypoint::~cParamSetWaypoint() {
}

void cFSMUnit::cParamSetWaypoint::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGotoPointNo", &mGotoPointNo, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetWaypoint::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetChangeThink::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetChangeThink;
}

cFSMUnit::cParamSetChangeThink::~cParamSetChangeThink() {
}

void cFSMUnit::cParamSetChangeThink::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mThink", &mThink, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsInvincible", &mIsInvincible, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetChangeThink::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetAdjustScrHit::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetAdjustScrHit;
}

cFSMUnit::cParamSetAdjustScrHit::~cParamSetAdjustScrHit() {
}

void cFSMUnit::cParamSetAdjustScrHit::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsStop", &mIsStop, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetAdjustScrHit::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetAttendNpc::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetAttendNpc;
}

cFSMUnit::cParamSetAttendNpc::~cParamSetAttendNpc() {
}

void cFSMUnit::cParamSetAttendNpc::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsAttend", &mIsAttend, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetAttendNpc::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetDisableTouchAction::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetDisableTouchAction;
}

cFSMUnit::cParamSetDisableTouchAction::~cParamSetDisableTouchAction() {
}

void cFSMUnit::cParamSetDisableTouchAction::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsDisableTouch", &mIsDisableTouch, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetDisableTouchAction::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetDispWeapon::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetDispWeapon;
}

void cFSMUnit::cParamSetDispWeapon::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsDispWepMain", &mIsDispWepMain, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsDispWepSub", &mIsDispWepSub, 0u, 0u);
}

MtObject* cFSMUnit::cParamSetShadowCast::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetShadowCast;
}

void cFSMUnit::cParamSetShadowCast::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsShadowCast", &mIsShadowCast, 0u, 0u);
}

MtObject* cFSMUnit::cParamSetHaveThing::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetHaveThing;
}

cFSMUnit::cParamSetHaveThing::~cParamSetHaveThing() {
}

void cFSMUnit::cParamSetHaveThing::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHaveThing", &mHaveThing, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetHaveThing::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetCallSe::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetCallSe;
}

void cFSMUnit::cParamSetCallSe::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mSeId", &mSeId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNo", &mJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDelayFrame", &mDelayFrame, 0u, 0u);
}

MtObject* cFSMUnit::cParamSetHakuryuStoneLevel::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetHakuryuStoneLevel;
}

void cFSMUnit::cParamSetHakuryuStoneLevel::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStoneLevel", &mStoneLevel, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetHakuryuStoneLevel::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetParts::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetParts;
}

void cFSMUnit::cParamSetParts::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParts", &mParts, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetParts::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetVibUnit::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetVibUnit;
}

void cFSMUnit::cParamSetVibUnit::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mVib", &mVib, 0u, 0u);
}

MtObject* cFSMUnit::cParamSetEmMontage::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetEmMontage;
}

void cFSMUnit::cParamSetEmMontage::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMontage", &mMontage, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableMotSeq", &mDisableMotSeq, 0u, 0u);
}

MtUI* cFSMUnit::cParamSetEmMontage::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

MtObject* cFSMUnit::cParamSetHeadCtrl::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetHeadCtrl;
}

void cFSMUnit::cParamSetHeadCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHeadCtrl", &mHeadCtrl, 0u, 0u);
}

MtObject* cFSMUnit::cParamSetEyeClose::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetEyeClose;
}

void cFSMUnit::cParamSetEyeClose::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEyeClose", &mEyeClose, 0u, 0u);
}

MtObject* cFSMUnit::cParamSetDispMiniMap::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetDispMiniMap;
}

void cFSMUnit::cParamSetDispMiniMap::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsDispMiniMap", &mIsDispMiniMap, 0u, 0u);
}

MtObject* cFSMUnit::cParamSetIK::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetIK;
}

void cFSMUnit::cParamSetIK::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mActive", &mActive, 0u, 0u);
}

MtObject* cFSMUnit::uEvHeadTarget::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::uEvHeadTarget;
}

void cFSMUnit::uEvHeadTarget::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetOfsPos", &mTargetOfsPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetJointId", &mTargetJointId, 0u, 0u);
}

void cFSMUnit::uEvHeadTarget::setup() {
}

void cFSMUnit::uEvHeadTarget::move() {
    updateParam();
}

void cFSMUnit::uEvHeadTarget::kill() {
}

MtObject* cFSMUnit::cParamSetEnemyHP::MyDTI::newInstance() const {
    return new (16u) cFSMUnit::cParamSetEnemyHP;
}

void cFSMUnit::cParamSetEnemyHP::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHPParcentage", &mHPParcentage, 0u, 0u);
}

const MtDTI& cFSMUnit::cParamSetMotion::getDTI() const {
    return cFSMUnit::cParamSetMotion::DTI;
}

const MtDTI& cFSMUnit::getDTI() const {
    return cFSMUnit::DTI;
}

const MtDTI& cFSMUnit::uEvHeadTarget::getDTI() const {
    return cFSMUnit::uEvHeadTarget::DTI;
}

const MtDTI& cFSMUnit::cParamSetWait::getDTI() const {
    return cFSMUnit::cParamSetWait::DTI;
}

const MtDTI& cFSMUnit::cParamSetGoto::getDTI() const {
    return cFSMUnit::cParamSetGoto::DTI;
}

const MtDTI& cFSMUnit::cParamSetGotoTarget::getDTI() const {
    return cFSMUnit::cParamSetGotoTarget::DTI;
}

const MtDTI& cFSMUnit::cParamSetMotionGoto::getDTI() const {
    return cFSMUnit::cParamSetMotionGoto::DTI;
}

const MtDTI& cFSMUnit::cParamSetAction::getDTI() const {
    return cFSMUnit::cParamSetAction::DTI;
}

const MtDTI& cFSMUnit::cParamSetEffect::getDTI() const {
    return cFSMUnit::cParamSetEffect::DTI;
}

const MtDTI& cFSMUnit::cParamSetNeck::getDTI() const {
    return cFSMUnit::cParamSetNeck::DTI;
}

const MtDTI& cFSMUnit::cParamSetEyeBall::getDTI() const {
    return cFSMUnit::cParamSetEyeBall::DTI;
}

const MtDTI& cFSMUnit::cParamSetEmDie::getDTI() const {
    return cFSMUnit::cParamSetEmDie::DTI;
}

const MtDTI& cFSMUnit::cParamSetWaypoint::getDTI() const {
    return cFSMUnit::cParamSetWaypoint::DTI;
}

const MtDTI& cFSMUnit::cParamSetChangeThink::getDTI() const {
    return cFSMUnit::cParamSetChangeThink::DTI;
}

const MtDTI& cFSMUnit::cParamSetAdjustScrHit::getDTI() const {
    return cFSMUnit::cParamSetAdjustScrHit::DTI;
}

const MtDTI& cFSMUnit::cParamSetAttendNpc::getDTI() const {
    return cFSMUnit::cParamSetAttendNpc::DTI;
}

const MtDTI& cFSMUnit::cParamSetDisableTouchAction::getDTI() const {
    return cFSMUnit::cParamSetDisableTouchAction::DTI;
}

const MtDTI& cFSMUnit::cParamSetDispWeapon::getDTI() const {
    return cFSMUnit::cParamSetDispWeapon::DTI;
}

const MtDTI& cFSMUnit::cParamSetShadowCast::getDTI() const {
    return cFSMUnit::cParamSetShadowCast::DTI;
}

const MtDTI& cFSMUnit::cParamSetHaveThing::getDTI() const {
    return cFSMUnit::cParamSetHaveThing::DTI;
}

const MtDTI& cFSMUnit::cParamSetCallSe::getDTI() const {
    return cFSMUnit::cParamSetCallSe::DTI;
}

const MtDTI& cFSMUnit::cParamSetHakuryuStoneLevel::getDTI() const {
    return cFSMUnit::cParamSetHakuryuStoneLevel::DTI;
}

const MtDTI& cFSMUnit::cParamSetParts::getDTI() const {
    return cFSMUnit::cParamSetParts::DTI;
}

const MtDTI& cFSMUnit::cParamSetVibUnit::getDTI() const {
    return cFSMUnit::cParamSetVibUnit::DTI;
}

const MtDTI& cFSMUnit::cParamSetEmMontage::getDTI() const {
    return cFSMUnit::cParamSetEmMontage::DTI;
}

const MtDTI& cFSMUnit::cParamSetHeadCtrl::getDTI() const {
    return cFSMUnit::cParamSetHeadCtrl::DTI;
}

const MtDTI& cFSMUnit::cParamSetEyeClose::getDTI() const {
    return cFSMUnit::cParamSetEyeClose::DTI;
}

const MtDTI& cFSMUnit::cParamSetDispMiniMap::getDTI() const {
    return cFSMUnit::cParamSetDispMiniMap::DTI;
}

const MtDTI& cFSMUnit::cParamSetIK::getDTI() const {
    return cFSMUnit::cParamSetIK::DTI;
}

const MtDTI& cFSMUnit::cParamSetEnemyHP::getDTI() const {
    return cFSMUnit::cParamSetEnemyHP::DTI;
}

inline cFSMUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::MyDTI cFSMUnit::DTI("cFSMUnit", &::cFSMBase::DTI, 336ul, 0u, 0u);

inline cFSMUnit::cParamSetWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetWait::MyDTI cFSMUnit::cParamSetWait::DTI("cFSMUnit::cParamSetWait", &::cAICopiableParameter::DTI, 48ul, 0u, 0u);

inline cFSMUnit::cParamSetGoto::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetGoto::MyDTI cFSMUnit::cParamSetGoto::DTI("cFSMUnit::cParamSetGoto", &::cAICopiableParameter::DTI, 80ul, 0u, 0u);

inline cFSMUnit::cParamSetGotoTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetGotoTarget::MyDTI cFSMUnit::cParamSetGotoTarget::DTI("cFSMUnit::cParamSetGotoTarget", &::cAICopiableParameter::DTI, 40ul, 0u, 0u);

inline cFSMUnit::cParamSetMotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetMotion::MyDTI cFSMUnit::cParamSetMotion::DTI("cFSMUnit::cParamSetMotion", &::cAICopiableParameter::DTI, 96ul, 0u, 0u);

inline cFSMUnit::cParamSetMotionGoto::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetMotionGoto::MyDTI cFSMUnit::cParamSetMotionGoto::DTI("cFSMUnit::cParamSetMotionGoto", &::cFSMUnit::cParamSetMotion::DTI, 176ul, 0u, 0u);

inline cFSMUnit::cParamSetAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetAction::MyDTI cFSMUnit::cParamSetAction::DTI("cFSMUnit::cParamSetAction", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetEffect::MyDTI cFSMUnit::cParamSetEffect::DTI("cFSMUnit::cParamSetEffect", &::cAICopiableParameter::DTI, 32ul, 0u, 0u);

inline cFSMUnit::cParamSetNeck::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetNeck::MyDTI cFSMUnit::cParamSetNeck::DTI("cFSMUnit::cParamSetNeck", &::cAICopiableParameter::DTI, 64ul, 0u, 0u);

inline cFSMUnit::cParamSetEyeBall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetEyeBall::MyDTI cFSMUnit::cParamSetEyeBall::DTI("cFSMUnit::cParamSetEyeBall", &::cAICopiableParameter::DTI, 48ul, 0u, 0u);

inline cFSMUnit::cParamSetEmDie::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetEmDie::MyDTI cFSMUnit::cParamSetEmDie::DTI("cFSMUnit::cParamSetEmDie", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetWaypoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetWaypoint::MyDTI cFSMUnit::cParamSetWaypoint::DTI("cFSMUnit::cParamSetWaypoint", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetChangeThink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetChangeThink::MyDTI cFSMUnit::cParamSetChangeThink::DTI("cFSMUnit::cParamSetChangeThink", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetAdjustScrHit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetAdjustScrHit::MyDTI cFSMUnit::cParamSetAdjustScrHit::DTI("cFSMUnit::cParamSetAdjustScrHit", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetAttendNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetAttendNpc::MyDTI cFSMUnit::cParamSetAttendNpc::DTI("cFSMUnit::cParamSetAttendNpc", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetDisableTouchAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetDisableTouchAction::MyDTI cFSMUnit::cParamSetDisableTouchAction::DTI("cFSMUnit::cParamSetDisableTouchAction", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetDispWeapon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetDispWeapon::MyDTI cFSMUnit::cParamSetDispWeapon::DTI("cFSMUnit::cParamSetDispWeapon", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetShadowCast::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetShadowCast::MyDTI cFSMUnit::cParamSetShadowCast::DTI("cFSMUnit::cParamSetShadowCast", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetHaveThing::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetHaveThing::MyDTI cFSMUnit::cParamSetHaveThing::DTI("cFSMUnit::cParamSetHaveThing", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetCallSe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetCallSe::MyDTI cFSMUnit::cParamSetCallSe::DTI("cFSMUnit::cParamSetCallSe", &::cAICopiableParameter::DTI, 24ul, 0u, 0u);

inline cFSMUnit::cParamSetHakuryuStoneLevel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetHakuryuStoneLevel::MyDTI cFSMUnit::cParamSetHakuryuStoneLevel::DTI("cFSMUnit::cParamSetHakuryuStoneLevel", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetParts::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetParts::MyDTI cFSMUnit::cParamSetParts::DTI("cFSMUnit::cParamSetParts", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetVibUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetVibUnit::MyDTI cFSMUnit::cParamSetVibUnit::DTI("cFSMUnit::cParamSetVibUnit", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetEmMontage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetEmMontage::MyDTI cFSMUnit::cParamSetEmMontage::DTI("cFSMUnit::cParamSetEmMontage", &::cAICopiableParameter::DTI, 24ul, 0u, 0u);

inline cFSMUnit::cParamSetHeadCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetHeadCtrl::MyDTI cFSMUnit::cParamSetHeadCtrl::DTI("cFSMUnit::cParamSetHeadCtrl", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetEyeClose::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetEyeClose::MyDTI cFSMUnit::cParamSetEyeClose::DTI("cFSMUnit::cParamSetEyeClose", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetDispMiniMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetDispMiniMap::MyDTI cFSMUnit::cParamSetDispMiniMap::DTI("cFSMUnit::cParamSetDispMiniMap", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::cParamSetIK::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetIK::MyDTI cFSMUnit::cParamSetIK::DTI("cFSMUnit::cParamSetIK", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

inline cFSMUnit::uEvHeadTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::uEvHeadTarget::MyDTI cFSMUnit::uEvHeadTarget::DTI("cFSMUnit::uEvHeadTarget", &::uCoord::DTI, 336ul, 0u, 0u);

inline cFSMUnit::cParamSetEnemyHP::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMUnit::cParamSetEnemyHP::MyDTI cFSMUnit::cParamSetEnemyHP::DTI("cFSMUnit::cParamSetEnemyHP", &::cAICopiableParameter::DTI, 16ul, 0u, 0u);

