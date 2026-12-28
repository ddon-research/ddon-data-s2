// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cpPartnerPawn.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEquipData.h"
#include "cHumanAction.h"
#include "cItemParam.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpFsmItem.h"
#include "cpHeadCtrl.h"
#include "cpHmHeadCtrl.h"
#include "cpInput.h"
#include "cpMotionSe.h"
#include "cpTalk.h"
#include "cpTalkPartnerPawn.h"
#include "cpWaypoint.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rEmoteGroup.h"
#include "rMyRoomActParam.h"
#include "rOmParam.h"
#include "rPartnerPawnTalk.h"
#include "rPartnerReactParam.h"
#include "rWeaponResTable.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sEffectExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sMyRoom.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sReward.h"
#include "sTalkManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uOmModel.h"
#include "uPlayer.h"
#include "uStageMyRoom.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpPartnerPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpPartnerPawn::MyDTI cpPartnerPawn::DTI("cpPartnerPawn", &::cpComponent::DTI, 288ul, 0u, 0u);

MtObject* cpPartnerPawn::MyDTI::newInstance() const {
    return new (16u) cpPartnerPawn;
}

void* cpPartnerPawn::operator new(size_t sz, u32 align) {
    return cpPartnerPawn::getAllocator()->memAlloc(sz, align, cpPartnerPawn::DTI.getID());
}

cpPartnerPawn::cpPartnerPawn() : mprMyRoomActParam(nullptr), mprPartnerReactParam(nullptr), mprPartnerPawnTalk(nullptr), mprEmoteGroup(nullptr), mpWaypoint(nullptr), mpActionRequest(nullptr), mpActionManager(nullptr), mpWepResTable(nullptr), mTargetPos(MtVector3::Zero), mTargetDir(0.0f), mTargetWaypoint(static_cast<u32>(-1)), mRno0(0u), mRno1(0u), mChgAct(0u), mNpcMotNo(0u), mStartIdx(0u), mHokan(0u), mRno0Bak(0u), mRno1Bak(0u), mIsGreeting(false), mNowAct(0u), mActNum(0u), mReactNo(-1), mPlActNoBak(static_cast<u32>(-1)), mIsCheckOK(true), mIsCancelReq(false), mIsCancel(false), mIsFinishWaypoint(false), mIsActionCancel(false), mIsReceiveReward(false), mIsReceivePresent(false), mIsVoiceEva(false), mIsCostume(false), mIsChange(false), mIsCallVoice(false), mIsPlayEmotion(false), mIsStayAway(false), mTimer(0.0f), mFreeWillTimer(0.0f), mRewardType(0u), mRewardNo(0u), mIsAvailableEdit(false), mOldReqVoice(0u), mLinkActNo(-1) {
    mpWepResTable = sGame::getInstance()->getWepResTable();
    if (sMyRoom::getInstance()->getPawnWear() >= 0) {
        mIsCostume = true;
    }
}

cpPartnerPawn::~cpPartnerPawn() {
    if (mprMyRoomActParam != nullptr) {
        mprMyRoomActParam->release();
        mprMyRoomActParam = nullptr;
    }
    if (mprPartnerReactParam != nullptr) {
        mprPartnerReactParam->release();
        mprPartnerReactParam = nullptr;
    }
    if (mprPartnerPawnTalk != nullptr) {
        mprPartnerPawnTalk->release();
        mprPartnerPawnTalk = nullptr;
    }
    if (mprEmoteGroup != nullptr) {
        mprEmoteGroup->release();
        mprEmoteGroup = nullptr;
    }
    if (mpWepResTable == nullptr) {
        return;
    }
    mpWepResTable->release();
    mpWepResTable = nullptr;
}

void cpPartnerPawn::move() {
    u32 v0_1;
    if (sMyRoom::getInstance()->isPawnChanging()) {
        return;
    } else {
        uDDOModel* t0 = (sTalkManager::mpInstance)->sTalkManager::getTalkTarget();
        v0_1 = mRno0;
        if (mpOwner == t0) {
            if ((mRno0 & 0xFFFFFFFEu) != 4) {
                mRno0 = 4;
                mRno1 = 0;
                goto region_198771;
            }
        }
    }
    switch (v0_1) {
        case 0:
        {
            moveInit();
            goto region_1987f1;
        }
        case 1:
        {
            moveMove();
            goto region_1987f1;
        }
        case 2:
        {
            moveNpcMotion();
            goto region_1987f1;
        }
        case 3:
        {
            moveWarpIn();
            goto region_1987f1;
        }
        case 4:
        {
            break;
        }
        case 5:
        {
            moveReward();
            goto region_1987f1;
        }
        case 6:
        {
            moveReaction();
            goto region_1987f1;
        }
        case 7:
        {
            moveFreeWill();
            goto region_1987f1;
        }
        case 8:
        {
            moveWait();
            goto region_1987f1;
        }
        case 9:
        {
            moveWaitTutorial();
            goto region_1987f1;
        }
        default:
        {
            goto region_1987f1;
        }
    }
    region_198771:;
    moveTalk();
    region_1987f1:;
    checkOmTouch();
    MtObject* v3_3 = getOwner();
    if (v3_3 != nullptr) {
        const MtDTI& t1 = v3_3->getDTI();
        MT_CTSTR v3_1 = uNpc::DTI.mName;
        const MtDTI* v3_0 = &t1;
        uControl* v4_0;
        for (;;) {
            if (v3_1 != v3_0->mName) {
                if (v3_0->mpParent != nullptr) {
                    v3_0 = v3_0->mpParent;
                } else {
                    goto region_198853;
                }
            } else {
                v4_0 = static_cast<uDDOModel*>(v3_3)->getCtrl();
                if (v4_0 == nullptr) {
                    goto region_198853;
                } else {
                    if (mRno0 != 5) {
                        break;
                    } else {
                        if (mRno1 == 3) {
                            break;
                        } else {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v4_0) + 732) = 1;
                            goto region_198853;
                        }
                    }
                }
            }
        }
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v4_0) + 732) = 0;
    }
    region_198853:;
    if (!mIsCheckOK) {
        u32 t2 = sPlayerManager::getInstance()->getMyPlayer()->getActMgrPtr()->getActionNo();
        if (mPlActNoBak != t2) {
            mIsCheckOK = true;
        }
    }
    if (sNpcManager::getInstance()->isReqChangeEquipMyRoom()) {
        return;
    } else {
        s32 t3 = sMyRoom::getInstance()->getPawnWearNow();
        if (t3 != sMyRoom::getInstance()->getPawnWear()) {
            MtObject* v7_10 = getOwner();
            if (v7_10 != nullptr) {
                s32 v7_3 = sMyRoom::getInstance()->getPawnWearType();
                const MtDTI& t4 = v7_10->getDTI();
                MT_CTSTR v7_1 = uNpc::DTI.mName;
                for (const MtDTI* v7_0 = &t4;;) {
                    if (v7_1 != v7_0->mName) {
                        if (v7_0->mpParent != nullptr) {
                            v7_0 = v7_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        sMyRoom::getInstance()->setPawnWear(v7_3);
                        s32 t5 = sMyRoom::getInstance()->getPawnWear();
                        mIsCostume = static_cast<bool>((static_cast<unsigned int>(t5) >> 31) ^ 1u);
                        sNpcManager::getInstance()->reqChangeEquipMyRoom(static_cast<uNpc*>(v7_10), t5 + 1);
                        break;
                    }
                }
            }
        }
    }
    updateChangeEquip();
}

void cpPartnerPawn::moveInit() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    pNpc->setHeadCtrl(0);
    pNpc->mpHmHeadCtrl->setActive(false);
    pNpc->mpHeadCtrl->onFlag(cpHeadCtrl::FLAG_DISABLE_SEQUENCE);
    pNpc->mpHeadCtrl->setAngleSpeedRate(1.0f);
    pNpc->mpHeadCtrl->setPitchSpeedRate(1.0f);
    if (mprMyRoomActParam != nullptr) {
        mprMyRoomActParam->release();
        mprMyRoomActParam = nullptr;
    }
    mprMyRoomActParam = static_cast<rMyRoomActParam*>(sArchiveManager::getInstance()->createRes("MyRoom", "RES_ID_MYROOMACT", 1, false));
    if (mprMyRoomActParam != nullptr) {
        mActNum = mprMyRoomActParam->getDataNum();
    }
    if (mprPartnerReactParam != nullptr) {
        mprPartnerReactParam->release();
        mprPartnerReactParam = nullptr;
    }
    mprPartnerReactParam = static_cast<rPartnerReactParam*>(sArchiveManager::getInstance()->createRes("MyRoom", "RES_ID_PARTNERREACT", 1, false));
    if (mprPartnerPawnTalk != nullptr) {
        mprPartnerPawnTalk->release();
        mprPartnerPawnTalk = nullptr;
    }
    mprPartnerPawnTalk = static_cast<rPartnerPawnTalk*>(sArchiveManager::getInstance()->createRes("MyRoom", "RES_ID_PARTNERPAWNTALK", 1, false));
    if (mprEmoteGroup != nullptr) {
        mprEmoteGroup->release();
        mprEmoteGroup = nullptr;
    }
    mprEmoteGroup = static_cast<rEmoteGroup*>(sArchiveManager::getInstance()->createRes("MyRoom", "RES_ID_EMOTEGROUP", 1, false));
    mpWaypoint = static_cast<cpWaypoint*>(pNpc->getRootComponent()->find(cpWaypoint::DTI, true, true));
    mpActionRequest = static_cast<cpActionRequest*>(pNpc->getRootComponent()->find(cpActionRequest::DTI, true, true));
    mpActionManager = static_cast<cpActionManager*>(pNpc->getRootComponent()->find(cpActionManager::DTI, true, true));
    mNowAct = static_cast<u32>(-1);
    mIsAvailableEdit = sReward::getInstance()->isAvailableRewardEdit();
    mFreeWillTimer = sMain::getInstance()->getFps() * (MtRandom::instance.randomU32() % 20 + 20);
    selectAction();
}

void cpPartnerPawn::moveMove() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    if (mpActionManager == nullptr) {
        return;
    }
    switch (mRno1) {
        case R1_MOVE_INIT: {
            mRno0Bak = R0_MOVE;
            mRno1Bak = R1_MOVE_INIT;
            mIsFinishWaypoint = false;
            mTimer = sMain::getInstance()->getFps() * 0.5f;
            if (mChgAct == CHG_ACT_START || mChgAct == CHG_ACT_FINISH) {
                mTargetPos = MtVector3(1811.76074f, -71.2082901f, 909.925293f);
                mTargetDir = 0.0f;
                mTargetWaypoint = 19;
                mNpcMotNo = 3;
            } else {
                setMyRoomActParam(mNowAct, false);
            }
            if (mpWaypoint == nullptr) {
                return;
            }
            mpWaypoint->setIsCheckScr(false);
            mpWaypoint->setMoveType(1);
            mpWaypoint->setGoalPointNo(mTargetWaypoint, -1, -1);
            f32 angle = nDDOMath::getTargetRadianY(mpWaypoint->getNextPoint(), pNpc->getWorldPos());
            if (mpActionRequest == nullptr) {
                return;
            }
            mpActionRequest->requestArgAction(nHuman::ACT_NPC_TURN, 1, 0, 0, 0, angle, 0.0f, 0.0f, 0.0f);
            mRno1 = R1_MOVE_TURN_BEFORE_MOVE;
            break;
        }
        case R1_MOVE_TURN_BEFORE_MOVE:
            if (mpActionManager->isEndAction()) {
                mRno1 = R1_MOVE_WAYPOINT;
            }
            break;
        case R1_MOVE_WAYPOINT:
            mRno1Bak = R1_MOVE_WAYPOINT;
            if (mTimer < 0.0f) {
                if (checkReaction()) {
                    break;
                }
            } else {
                mTimer -= sMain::getInstance()->getDeltaTime();
            }
            if (mpWaypoint == nullptr) {
                return;
            }
            mpWaypoint->setActive(true);
            if (!mpWaypoint->isGoalGotoPointNo()) {
                break;
            }
            mIsFinishWaypoint = true;
            mRno1 = R1_MOVE_MOVE;
        case R1_MOVE_MOVE: {
            mRno1Bak = R1_MOVE_MOVE;
            if (checkReaction()) {
                break;
            }
            MtVector3 setPos = mTargetPos;
            f32 setDir = mTargetDir;
            pNpc->trace(mTargetPos, setPos, setDir);
            MtVector3 vec = mTargetPos - pNpc->getWorldPos();
            vec.y = 0.0f;
            cpInput* pInput = pNpc->getInputPtr();
            if (pInput == nullptr) {
                return;
            }
            if (vec.lengthSq() < 400.0f) {
                pNpc->mpHeadCtrl->setActive(false);
                pInput->mMoveInfo.type = 0;
                pInput->mMoveInfo.speed = 0.0f;
                if (mpActionRequest == nullptr) {
                    return;
                }
                mpActionRequest->requestArgAction(nHuman::ACT_NPC_TURN, 0, 0, 0, 0, mTargetDir * 0.0174532942f, mTargetPos.x, mTargetPos.y, mTargetPos.z);
                if (mpWaypoint == nullptr) {
                    return;
                }
                mpWaypoint->setActive(false);
                mRno1 = R1_MOVE_WAIT;
            } else {
                const f32 angle = nDDOMath::calcXZAngle(pNpc->getWorldPos(), setPos);
                const MtVector3 dir = nDDOMath::calcVelocityXZ(1.0f, angle);
                f32 diff = fabs(nDDOMath::getDifference(pNpc->getAngle().y, angle));
                f32 rad = 1.57079637f - diff * 0.5f;
                f32 result = diff * (1.0f - sinf(rad));
                if (result < diff * 0.1f) {
                    result = diff * 0.1f;
                }
                f32 nextDir = nDDOMath::lerpAngleConstant(pNpc->getAngle().y, angle, result * sMain::getInstance()->getDeltaTime());
                pInput->mMoveInfo.angle = nextDir;
                pInput->mMoveInfo.dir = dir;
                pInput->mMoveInfo.speed = 1.0f;
                pInput->mMoveInfo.type = 1;
            }
            break;
        }
        case R1_MOVE_WAIT:
            if (mpActionManager->isEndAction()) {
                setRno0(R0_NPC_MOTION);
            }
            break;
    }
    if (mRno1 == R1_MOVE_WAYPOINT) {
        if (mFreeWillTimer > 0.0f) {
            mFreeWillTimer -= sMain::getInstance()->getDeltaTime();
        }
    }
}

void cpPartnerPawn::moveNpcMotion() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    if (mpActionRequest == nullptr) {
        return;
    }
    switch (mRno1) {
    case 0:
        mRno0Bak = 2;
        stopWaypoint();
        mpActionRequest->requestArgAction(nHuman::ACT_SET_NPC_MOT_MY_ROOM, mNpcMotNo, mStartIdx, mHokan, 0, 0.0f, 0.0f, 0.0f, 0.0f);
        mRno1 = 1;
        break;
    case 1:
        if (checkMotionCancel()) {
            mIsCancel = true;
            setNextMotion();
        }
        if (isMotionFinish()) {
            cpFsmItem* pFsmItem = static_cast<cpFsmItem*>(pNpc->getRootComponent()->find(cpFsmItem::DTI, true, true));
            if (pFsmItem != nullptr) {
                pFsmItem->setItemMyRoom(0);
            }
            if (mIsCancel || mChgAct != 0) {
                selectAction();
            } else {
                setRno0(8);
            }
        }
        break;
    }
}

void cpPartnerPawn::moveWarpIn() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    switch (mRno1) {
    case 0:
        pNpc->resetPos(sWorldOffset::getInstance()->getRealPos(pNpc->getCtrl()->getSetPos()));
        pNpc->setAngle(-1.1519174575805664f);
        mpActionRequest->requestArgAction(386u, 18u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        mRno1 = 1;
        break;
    case 1: {
        rEffectProvider* p_epv = pNpc->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
        sEffectExt::EfcParam param;
        s32 jointno = -1;
        rEffectProvider::EffectParam* p_param = p_epv->getEffectInfo()->getEffectParam(0, 1);
        if (p_param != nullptr) {
            jointno = p_param->getJointNo();
        }
        param.setParent(pNpc, jointno);
        pNpc->mpEffectStatusManager->setSynchronizeEffect(
            256ul, sEffectExt::EFC_END_TYPE_FINISH, p_epv, 0, 1, param, pNpc);
        pNpc->requestOutline(11u);
        mRno1 = 2;
        break;
    }
    case 2: {
        MtObject* pMotionOwner = getOwner();
        if (pMotionOwner == nullptr) {
            break;
        }
        uNpc* pMotionNpc = static_cast<uNpc*>(pMotionOwner->cast(uNpc::DTI));
        if (pMotionNpc == nullptr) {
            break;
        }
        if (pMotionNpc->getActMgrPtr()->getActionNo() == 0u || pMotionNpc->getMotionNo(0u) == 2048u) {
            mRno0Bak = 8;
            mRno1Bak = 0;
            mRno0 = 8;
            mRno1 = 0;
        }
        break;
    }
    default:
        break;
    }
}

void cpPartnerPawn::moveTalk() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    if (mpActionManager == nullptr) {
        return;
    }
    switch (mRno1) {
        case R1_TALK_INIT:
            stopWaypoint();
            setNextMotion();
            mIsReceivePresent = false;
            mRno1 = R1_TALK_CANCEL_WAIT;
            setMotionSeVoice(false);
            break;
        case R1_TALK_CANCEL_WAIT:
            if (isMotionFinish()) {
                if (sTalkManager::getInstance()->isTalkExited() || sTalkManager::getInstance()->getTalkTarget() != getOwner()) {
                    mRno1 = R1_TALK_WAIT;
                } else {
                    f32 angle = nDDOMath::getTargetRadianY(sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), pNpc->getWorldPos());
                    if (mpActionRequest != nullptr) {
                        stopWaypoint();
                        mpActionRequest->requestArgAction(nHuman::ACT_NPC_TURN, 1, 0, 0, 0, angle, 0.0f, 0.0f, 0.0f);
                        mRno1 = R1_TALK_TURN;
                    }
                }
            }
            break;
        case R1_TALK_TURN:
            if (mpActionManager->isEndAction()) {
                if (mpActionRequest != nullptr) {
                    mIsGreeting = true;
                    if (sTalkManager::getInstance()->isTalkExited() || sTalkManager::getInstance()->getTalkTarget() != getOwner()) {
                        if (mIsReceivePresent) {
                            setMyRoomAction(4152);
                        }
                        mRno1 = R1_TALK_WAIT;
                    } else {
                        setMyRoomAction(1);
                        mRno1 = R1_TALK_MOTION;
                    }
                }
            }
            break;
        case R1_TALK_MOTION:
            if (mIsReceivePresent) {
                setMyRoomAction(4152);
                mRno1 = R1_TALK_WAIT;
            } else if (sTalkManager::getInstance()->isTalkExited() || sTalkManager::getInstance()->getTalkTarget() != getOwner()) {
                mRno1 = R1_TALK_WAIT;
            }
            break;
        case R1_TALK_WAIT:
            if (isMotionFinish()) {
                if (mpActionRequest != nullptr) {
                    mpActionRequest->requestAction(0);
                    selectAction();
                }
            }
            break;
    }
}

void cpPartnerPawn::moveReward() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    if (mpActionManager == nullptr) {
        return;
    }
    switch (mRno1) {
        case R1_REWARD_INIT:
            mIsReceiveReward = false;
            mRewardType = sReward::getInstance()->getNextRewardType();
            mRewardNo = sReward::getInstance()->getNextRewardNo();
            setMyRoomAction(0);
            mRno1 = R1_REWARD_MOTION;
            break;
        case R1_REWARD_MOTION:
            if (lookPlayer(false)) {
                mIsGreeting = true;
                reqRewardVoice();
                setMyRoomAction(4103);
                mRno1 = R1_REWARD_MOTION_WAIT;
            }
            break;
        case R1_REWARD_MOTION_WAIT:
            if (isMotionFinish()) {
                mRno1 = R1_REWARD_WAIT;
            }
            break;
        case R1_REWARD_WAIT:
            if (mIsReceiveReward) {
                mRno1 = R1_REWARD_REACTION;
            } else if (sTalkManager::getInstance()->getTalkTarget() == getOwner()) {
                f32 angle = nDDOMath::getTargetRadianY(sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), pNpc->getWorldPos());
                if (mpActionRequest != nullptr) {
                    stopWaypoint();
                    f32 diff = nDDOMath::getDifference(pNpc->getAngle().y, angle);
                    if (fabs(diff) < 0.785398245f) {
                        mIsGreeting = true;
                        mRno1 = R1_REWARD_TALK_WAIT;
                    } else {
                        mpActionRequest->requestArgAction(nHuman::ACT_NPC_TURN, 1, 0, 0, 0, angle, 0.0f, 0.0f, 0.0f);
                        mRno1 = R1_REWARD_TALK;
                    }
                }
            }
            break;
        case R1_REWARD_TALK:
            if (mpActionManager->isEndAction()) {
                if (mpActionRequest != nullptr) {
                    mIsGreeting = true;
                    setMyRoomAction(0);
                    mRno1 = R1_REWARD_TALK_WAIT;
                }
            }
            break;
        case R1_REWARD_TALK_WAIT:
            lookPlayer(false);
            if (mIsReceiveReward) {
                mRno1 = R1_REWARD_REACTION;
            } else if (sTalkManager::getInstance()->getTalkTarget() != getOwner()) {
                if (sReward::getInstance()->isAvailableReward()) {
                    mRno1 = R1_REWARD_WAIT;
                } else {
                    mpActionRequest->requestAction(0);
                    selectAction();
                }
            }
            break;
        case R1_REWARD_REACTION:
            mTimer = -1.0f;
            switch (mRewardType) {
                case 3:
                    mTimer = sMain::getInstance()->getFps() * 5.0f;
                    setMyRoomAction(sNpcManager::getInstance()->getIndexFromUIDEmoMyRoom(mRewardNo) | 4096);
                    break;
                case 2:
                    setMyRoomAction(4);
                    break;
                case 1:
                    setMyRoomAction(5);
                    break;
                case 4:
                    setMyRoomAction(7);
                    break;
            }
            mRno1 = R1_REWARD_REACTION_WAIT;
            break;
        case R1_REWARD_REACTION_WAIT:
            if (isMotionFinish()) {
                mpActionRequest->requestAction(0);
                selectAction();
            } else if (mTimer >= 0.0f) {
                mTimer -= sMain::getInstance()->getDeltaTime();
                if (mTimer < 0.0f) {
                    setNextMotion();
                }
            }
            break;
    }
}

void cpPartnerPawn::moveReaction() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    if (mpActionManager == nullptr) {
        return;
    }
    switch (mRno1) {
        case R1_REACTION_INIT:
            if (mpActionRequest != nullptr) {
                stopWaypoint();
                setMyRoomAction(19);
                mRno1 = R1_REACTION_WAIT;
            }
            break;
        case R1_REACTION_WAIT:
            lookPlayer(true);
            mTimer -= sMain::getInstance()->getDeltaTime();
            if (mTimer < 0.0f) {
                f32 angle = nDDOMath::getTargetRadianY(sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), pNpc->getWorldPos());
                if (!mIsActionCancel) {
                    mpActionRequest->requestArgAction(nHuman::ACT_NPC_TURN, 1, 0, 0, 0, angle, 0.0f, 0.0f, 0.0f);
                    mRno1 = R1_REACTION_TURN;
                } else {
                    setMyRoomAction(mReactNo);
                    if (!mIsGreeting) {
                        reqGreetingVoice();
                    }
                    mIsCancel = false;
                    mIsCancelReq = false;
                    mTimer = 0.0f;
                    mRno1 = R1_REACTION_MOTION;
                }
            }
            break;
        case R1_REACTION_TURN:
            if (mpActionManager->isEndAction()) {
                if (mpActionRequest != nullptr) {
                    setMyRoomAction(mReactNo);
                    if (!mIsGreeting) {
                        reqGreetingVoice();
                    }
                    mIsCancel = false;
                    mIsCancelReq = false;
                    mTimer = 0.0f;
                    mRno1 = R1_REACTION_MOTION;
                }
            }
            break;
        case R1_REACTION_MOTION:
            lookPlayer(true);
            if (!mIsCancelReq) {
                mTimer += sMain::getInstance()->getDeltaTime();
                if (mTimer > 300.0f) {
                    mIsCancelReq = true;
                } else {
                    u32 plActNo = sPlayerManager::getInstance()->getMyPlayer()->getActMgrPtr()->getActionNo();
                    if (plActNo != mPlActNoBak) {
                        mIsCancelReq = true;
                    }
                }
            }
            if (!mIsCancel) {
                if (mIsCancelReq) {
                    if (pNpc->isMotionCancelMyRoom()) {
                        mIsCancel = true;
                        setNextMotion();
                    }
                }
            }
            if (isMotionFinish()) {
                if (mpActionRequest != nullptr) {
                    if (!mIsGreeting) {
                        mIsGreeting = true;
                    }
                    if (mIsStayAway) {
                        setMyRoomAction(0);
                        mRno1 = R1_REACTION_WAIT_LEAVE;
                    } else {
                        mpActionRequest->requestAction(0);
                        selectAction();
                    }
                }
            }
            break;
        case R1_REACTION_WAIT_LEAVE:
            lookPlayer(true);
            if (!nDDOMath::isInSide(pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), 500.0f, -1.0f)) {
                if (mpActionRequest != nullptr) {
                    mpActionRequest->requestAction(0);
                    selectAction();
                }
            }
            break;
    }
}

void cpPartnerPawn::moveFreeWill() {
    static const u32 emoTbl[8][15] = {
        {64, 37, 63, 16, 13, 31, 34, 14, 46, 47, 40, 55, 19, 66, 67},
        {64, 37, 63, 16, 13, 31, 34, 14, 47, 48, 18, 20, 5, 6, 55},
        {64, 37, 16, 13, 31, 34, 14, 46, 47, 53, 54, 36, 50, 35, 68},
        {64, 37, 63, 16, 31, 34, 15, 46, 47, 51, 42, 38, 5, 6, 69},
        {37, 63, 16, 13, 31, 34, 14, 46, 47, 51, 65, 43, 44, 29, 67},
        {64, 37, 63, 16, 13, 31, 34, 14, 3, 49, 41, 55, 5, 27, 66},
        {37, 63, 16, 13, 31, 34, 14, 15, 46, 47, 35, 51, 53, 52, 68},
        {64, 37, 63, 16, 13, 31, 34, 14, 29, 39, 43, 44, 45, 48, 67}
    };
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    if (mpActionManager == nullptr) {
        return;
    }
    switch (mRno1) {
    case R1_FREE_WILL_INIT:
        if (mpActionRequest != nullptr) {
            stopWaypoint();
            pNpc->mpHeadCtrl->setActive(false);
            u32 personality = 1;
            cContextInstHm* pContext = static_cast<cContextInstHm*>(pNpc->getCtrl()->getContextInst());
            if (pContext != nullptr) {
                personality = cContextInterface::getPawnPersonality(pContext);
            }
            u32 reactNo = emoTbl[personality - 1][MtRandom::instance.randomU32() % 15];
            setMyRoomAction(reactNo | 0x1000);
            mRno1 = R1_FREE_WILL_MOTION;
            mTimer = sMain::getInstance()->getFps() * (MtRandom::instance.randomU32() % 10 + 10);
        }
        break;
    case R1_FREE_WILL_MOTION:
        if (isMotionFinish()) {
            if (mpActionRequest == nullptr) {
                return;
            }
            mpActionRequest->requestAction(0);
            selectAction();
        }
        mTimer -= sMain::getInstance()->getDeltaTime();
        if (mTimer < 0.0f) {
            setNextMotion();
        }
        if (checkMotionCancel()) {
            setNextMotion();
        }
        break;
    }
}

void cpPartnerPawn::moveWait() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    switch (mRno1) {
    case 0:
        mRno0Bak = 8;
        stopWaypoint();
        mTimer = sMain::getInstance()->getFps() * 0.5f;
        mRno1 = 1;
        break;
    case 1:
        lookPlayer(false);
        mTimer -= sMain::getInstance()->getDeltaTime();
        if (0.0f > mTimer) {
            setMyRoomAction(0);
            mTimer = sMain::getInstance()->getFps() + sMain::getInstance()->getFps() * static_cast<f32>(static_cast<s32>(MtRandom::instance.randomU32() % 10));
            mRno1 = 2;
        }
        break;
    case 2:
        if (!checkReaction()) {
            if (checkMotionCancel()) {
                mIsCancel = true;
                mTimer = 0.0f;
            }
            lookPlayer(false);
            mTimer -= sMain::getInstance()->getDeltaTime();
            if (0.0f > mTimer) {
                mpActionRequest->requestAction(0);
                selectAction();
            }
        }
        break;
    }
}

void cpPartnerPawn::moveWaitTutorial() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    switch (mRno1) {
    case 0:
        stopWaypoint();
        setMyRoomAction(0);
        mRno1 = 1;
        break;
    case 1:
        lookPlayer(false);
        if (isClearTutorialQuest()) {
            mpActionRequest->requestAction(0);
            selectAction();
        }
        break;
    }
}

__attribute__((weak)) void cpPartnerPawn::checkOmTouch() {
    DDON_STUB("cpPartnerPawn::checkOmTouch")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::updateChangeEquip() {
    DDON_STUB("cpPartnerPawn::updateChangeEquip")
    /* stub */
}

void cpPartnerPawn::selectAction() {
    if (sArea::getInstance()->getArea(2) == nullptr) {
        return;
    }
    uStageMyRoom* pStage = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageMyRoom();
    if (pStage == nullptr) {
        return;
    }
    mIsCancel = false;
    mIsCallVoice = false;
    bool isFirst = false;
    setMotionSeVoice(true);
    if (mRno0 == R0_INIT) {
        if (pStage->isWarpIn()) {
            setRno0(R0_WARP_IN);
            return;
        }
        isFirst = true;
    }
    if (!isClearTutorialQuest()) {
        setRno0(R0_WAIT_TUTORIAL);
        return;
    }
    if (sReward::getInstance()->isAvailableReward()) {
        setRno0(R0_REWARD);
        return;
    }
    if (mRno0 == R0_TALK || mRno0 == R0_REWARD || mRno0 == R0_REACTION || mRno0 == R0_FREE_WILL) {
        if (mRno0Bak == R0_MOVE) {
            if (mNowAct != static_cast<u32>(-1)) {
                if (!checkActionCancel(mNowAct, 0.0f)) {
                    setRno(R0_MOVE, mRno1Bak);
                    return;
                }
            }
        }
    }
    switch (mChgAct) {
        case CHG_ACT_START:
            mChgAct = CHG_ACT_MOTION;
            if (mprMyRoomActParam != nullptr) {
                cMyRoomActParam* pParam = mprMyRoomActParam->getData(mNowAct);
                if (pParam != nullptr) {
                    changeEquip(pParam->mChangeEquip);
                }
            }
            break;
        case CHG_ACT_MOTION:
            mChgAct = CHG_ACT_FINISH;
            break;
        case CHG_ACT_FINISH:
            mChgAct = CHG_ACT_NOTHING;
            changeEquip(-1);
        case CHG_ACT_NOTHING:
            selectActionSub(isFirst);
            break;
    }
    mIsPlayEmotion = false;
    u32 probability = 0;
    u32 lv = sReward::getInstance()->getTalkReleaseLv();
    switch (lv) {
        case 0:
            probability = 0;
            break;
        case 1:
            probability = 0;
            break;
        case 2:
            probability = 5;
            break;
        case 3:
            probability = 10;
            break;
        default:
            probability = 20;
            break;
    }
    if (MtRandom::instance.randomU32() % 100 < probability) {
        mIsPlayEmotion = true;
    }
    if (mRno0 == R0_INIT) {
        setRno0(R0_NPC_MOTION);
    } else {
        setRno0(R0_MOVE);
    }
}

__attribute__((weak)) bool cpPartnerPawn::checkReaction() {
    DDON_STUB("cpPartnerPawn::checkReaction")
    return {};
}

bool cpPartnerPawn::checkMotionCancel() {
    MtObject* pOwner = getOwner();
    if (pOwner != nullptr) {
        const MtDTI& t0 = pOwner->getDTI();
        MT_CTSTR v0_1 = uNpc::DTI.mName;
        const MtDTI* v0_0 = &t0;
        const MtDTI* v1_0;
        MT_CTSTR v1_1;
        u32 v1_3;
        for (;;) {
            if (v0_1 == v0_0->mName) {
                if (!checkActionCancel(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 196), 0.0f)) {
                    if (22500.0f > ((((static_cast<uCoord*>(pOwner)->getWorldPos().x - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x) * (static_cast<uCoord*>(pOwner)->getWorldPos().x - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x)) + ((static_cast<uCoord*>(pOwner)->getWorldPos().y - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y) * (static_cast<uCoord*>(pOwner)->getWorldPos().y - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y))) + ((static_cast<uCoord*>(pOwner)->getWorldPos().z - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z) * (static_cast<uCoord*>(pOwner)->getWorldPos().z - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z)))) {
                        if (getOwner() == nullptr) {
                            return true;
                        } else {
                            v1_3 = mNowAct;
                            const MtDTI& t1 = getOwner()->getDTI();
                            v1_1 = uNpc::DTI.mName;
                            v1_0 = &t1;
                            break;
                        }
                    } else {
                        if (90000.0f > ((((static_cast<uCoord*>(pOwner)->getWorldPos().x - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x) * (static_cast<uCoord*>(pOwner)->getWorldPos().x - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x)) + ((static_cast<uCoord*>(pOwner)->getWorldPos().y - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y) * (static_cast<uCoord*>(pOwner)->getWorldPos().y - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y))) + ((static_cast<uCoord*>(pOwner)->getWorldPos().z - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z) * (static_cast<uCoord*>(pOwner)->getWorldPos().z - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z)))) {
                            if ((sPlayerManager::getInstance()->getMyPlayer()->getActMgrPtr()->getActionNo() - 242u) <= 130u) {
                                return true;
                            }
                        }
                        return false;
                    }
                } else {
                    return true;
                }
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    return false;
                }
            }
        }
        unsigned short v2_3;
        for (;;) {
            if (v1_1 != v1_0->mName) {
                if (v1_0->mpParent == nullptr) {
                    return true;
                } else {
                    v1_0 = v1_0->mpParent;
                }
            } else {
                v2_3 = static_cast<unsigned short>(v1_3);
                break;
            }
        }
        if (mprMyRoomActParam != nullptr) {
            if (v2_3 < mprMyRoomActParam->getDataNum()) {
                cMyRoomActParam* t2 = mprMyRoomActParam->getData(v2_3);
                if (t2 != nullptr) {
                    if (!t2->isNotAvoid()) {
                        return true;
                    }
                } else {
                    return true;
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    }
    return false;
}

bool cpPartnerPawn::lookPlayer(bool isForce) {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return false;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return false;
    }
    if (isForce) {
        pNpc->mpHeadCtrl->setActive(true);
        pNpc->mpHeadCtrl->setTargetPos(MtVector3(sPlayerManager::getInstance()->getMyPlayer()->getWorldMatrix(4).m[3]));
        return true;
    }
    pNpc->mpHeadCtrl->setActive(false);
    if (nDDOMath::isInSide(pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), 800.0f, -1.0f)) {
        if (nDDOMath::isFront(pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), pNpc->getAngle().y, 1.30899704f) ||
            nDDOMath::isInSide(pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), 150.0f, -1.0f)) {
            pNpc->mpHeadCtrl->setActive(true);
            pNpc->mpHeadCtrl->setTargetPos(MtVector3(sPlayerManager::getInstance()->getMyPlayer()->getWorldMatrix(4).m[3]));
            return true;
        }
    }
    return false;
}

void cpPartnerPawn::reqRewardVoice() {
    if (mIsCallVoice) {
        return;
    }
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    cpTalkPartnerPawn* pTalkCp = static_cast<cpTalkPartnerPawn*>(pNpc->getRootComponent()->find(cpTalkPartnerPawn::DTI, true, true));
    if (pTalkCp == nullptr) {
        return;
    }
    if (!sReward::getInstance()->isAvailableReward()) {
        return;
    }
    u32 rewardType = sReward::getInstance()->getNextRewardType();
    u32 voiceNo = 0;
    switch (rewardType) {
    case 1:
        voiceNo = MES_COM_GREETING_REWARD_EDIT;
        break;
    case 2:
    case 3:
        voiceNo = MES_COM_GREETING_REWARD_COMMUNITY;
        break;
    case 4:
        voiceNo = MES_COM_GREETING_REWARD_ABILITY;
        break;
    }
    cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
    MsgData.setDispGrpNo(voiceNo);
    sChat::getInstance()->addMessage(MsgData.getMessage(), sChat::CHAT_FILTER_GROUP_PAWN, pTalkCp->getName(), true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
    pTalkCp->requestPawnTalkVoice(voiceNo);
    mIsCallVoice = true;
}

bool cpPartnerPawn::checkActionCancel(u16 act, f32 addDis) {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return false;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return false;
    }
    if (mprMyRoomActParam == nullptr) {
        return false;
    }
    if (mChgAct != 0 && mChgAct != 2) {
        return false;
    }
    u32 dataNum = mprMyRoomActParam->getDataNum();
    if (act >= dataNum) {
        return false;
    }
    cMyRoomActParam* pParam = mprMyRoomActParam->getData(act);
    if (pParam == nullptr) {
        return false;
    }
    if (!pParam->mIsNotAvoid) {
        if (nDDOMath::isInSide(pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), addDis + 300.0f, -1.0f)) {
            if (nDDOMath::isInSide(pParam->mPos, sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), 150.0f, -1.0f)) {
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cpPartnerPawn::isSelectAction(u16 act, bool isFirst) {
    DDON_STUB("cpPartnerPawn::isSelectAction")
    return {};
}

void cpPartnerPawn::selectActionSub(bool isFirst) {
    if (mprMyRoomActParam == nullptr) {
        return;
    }
    s16 linkActNo = getPlLinkActNo();
    u32 act = linkActNo >= 0 ? linkActNo : 0;
    cMyRoomActParam* pParam = mprMyRoomActParam->getData(mNowAct);
    if (linkActNo < 0 || act == mNowAct || !isSelectAction(act, isFirst) || checkActionCancel(act, 0.0f)) {
        do {
            act = MtRandom::instance.randomU32() % mActNum;
            cMyRoomActParam* pParamAct = mprMyRoomActParam->getData(act);
            if (act != mNowAct && (pParam == nullptr || pParam->mChangeEquip < 0 || pParamAct == nullptr || pParamAct->mChangeEquip < 0) && isSelectAction(act, isFirst) && !checkActionCancel(act, 0.0f)) {
                break;
            }
        } while (true);
    }
    mNowAct = act;
    pParam = mprMyRoomActParam->getData(act);
    if (pParam != nullptr) {
        if (pParam->mChangeEquip >= 0) {
            mChgAct = 1;
        } else {
            mChgAct = 0;
        }
    }
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    pNpc->mpHeadCtrl->setActive(false);
    if (isFirst) {
        if (mprMyRoomActParam != nullptr) {
            u32 selectedAct = mNowAct;
            u32 dataNum = mprMyRoomActParam->getDataNum();
            if (selectedAct < dataNum) {
                cMyRoomActParam* pParam = mprMyRoomActParam->getData(selectedAct);
                if (pParam != nullptr) {
                    mTargetPos = pParam->mPos;
                    mTargetWaypoint = pParam->mWaypoint;
                    mTargetDir = pParam->mAngleY;
                    mNpcMotNo = pParam->mNpcMotNo;
                    mStartIdx = pParam->mStartIdx;
                    mHokan = 1;
                }
            }
        }
        pNpc->resetPos(mTargetPos);
        pNpc->setAngle(mTargetDir * 0.0174532942f);
    } else if (mOldReqVoice == VOICE_MY_ROOM_ACT) {
        mOldReqVoice = 0;
    }
}

s16 cpPartnerPawn::getPlLinkActNo() {
    if (!mprMyRoomActParam) {
        return -1;
    }
    s16 act = -1;
    if (mLinkActNo >= 0) {
        u32 dataNum = mprMyRoomActParam->getDataNum();
        if (mLinkActNo >= dataNum) {
            return act;
        }
        cMyRoomActParam* pParam = mprMyRoomActParam->getData(mLinkActNo);
        if (pParam) {
            if (!nDDOMath::isInSide(pParam->mPos, sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), 150.0f, -1.0f)) {
                mLinkActNo = -1;
            }
        }
    }
    if (mLinkActNo < 0) {
        u32 lv = sReward::getInstance()->getTalkReleaseLv();
        u32 dataNum = mprMyRoomActParam->getDataNum();
        for (u32 i = 0; i < dataNum; i++) {
            cMyRoomActParam* pParam = mprMyRoomActParam->getData(i);
            if (pParam && pParam->mLinkActLv <= lv && pParam->mLinkActNo >= 0) {
                if (nDDOMath::isInSide(pParam->mPos, sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), 150.0f, -1.0f)) {
                    mLinkActNo = i;
                    act = pParam->mLinkActNo;
                    break;
                }
            }
        }
    }
    return act;
}

void cpPartnerPawn::checkRequestVoice() {
    if (mIsCallVoice) {
        return;
    }
    
    u32 voiceNo = 0;
    
    if (mOldReqVoice != VOICE_MY_ROOM_ACT) {
        s16 mes = getMyRoomActMessage(mNowAct);
        if (mes >= 0) {
            mOldReqVoice = VOICE_MY_ROOM_ACT;
            voiceNo = mes;
        }
    }
    
    if (voiceNo == 0 && mOldReqVoice != VOICE_WAREHOUSE) {
        uDDOModel* pTarget = sPlayerManager::getInstance()->getMyPlayer()->getTouchSelectTarget();
        if (pTarget != nullptr && pTarget->mIsOmModel) {
            uOmModel* puom = static_cast<uOmModel*>(pTarget);
            const cOmParam* pparam = puom->getOmParam();
            if (pparam != nullptr && (pparam->mUseComponent & 0x20) != 0) {
                mOldReqVoice = VOICE_WAREHOUSE;
                voiceNo = MES_COM_WAREHOUSE + (MtRandom::getInstance().randomU32() & 1);
            }
        }
    }
    
    if (voiceNo == 0 && mOldReqVoice != VOICE_BED) {
        s32 plActNo = sPlayerManager::getInstance()->getMyPlayer()->getActMgrPtr()->getActionNo();
        if (plActNo == nHuman::ACT_GO_TO_BED) {
            mOldReqVoice = VOICE_BED;
            voiceNo = MES_COM_BED + (MtRandom::getInstance().randomU32() & 1);
        }
    }
    
    if (voiceNo == 0 && mOldReqVoice != VOICE_CHAIR) {
        s32 plActNo = sPlayerManager::getInstance()->getMyPlayer()->getActMgrPtr()->getActionNo();
        if (plActNo >= nHuman::ACT_SIT_CHAIR_BEGIN && plActNo <= nHuman::ACT_SIT_CHAIR_END) {
            mOldReqVoice = VOICE_CHAIR;
            voiceNo = MES_COM_CHAIR + (MtRandom::getInstance().randomU32() & 1);
        }
    }
    
    if (voiceNo == 0 && mOldReqVoice != VOICE_CHANGE_EQUIP) {
        if (mIsChange) {
            mOldReqVoice = VOICE_CHANGE_EQUIP;
            mIsChange = false;
            voiceNo = MES_COM_CHANGE_EQUIP + (MtRandom::getInstance().randomU32() & 1);
        }
    }
    
    if (voiceNo == 0 && mOldReqVoice != VOICE_LAYOUT_FUNITURE) {
        uStageMyRoom* pStage = nullptr;
        if (sArea::getInstance()->getArea(sAreaExt::LV_STAGE) != nullptr) {
            pStage = static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->getStageMyRoom();
        }
        if (pStage != nullptr && pStage->isLayoutFurniture()) {
            mOldReqVoice = VOICE_LAYOUT_FUNITURE;
            pStage->setLayoutFurniture(false);
            voiceNo = MES_COM_LAYOUT_FUNITURE + (MtRandom::getInstance().randomU32() & 1);
        }
    }
    
    if (voiceNo != 0) {
        mIsCallVoice = true;
        reqPawnVoice(voiceNo, false);
    }
}

bool cpPartnerPawn::checkReactionStayAway() {
    if (mprMyRoomActParam == nullptr) {
        return false;
    }
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return false;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return false;
    }
    cMyRoomActParam* pParam = mprMyRoomActParam->getData(mNowAct);
    if (pParam == nullptr) {
        return false;
    }
    MtVector3 checkPos;
    if (mChgAct != 1 && mChgAct != 3) {
        return false;
    }
    checkPos = MtVector3(1811.76074f, -71.2082901f, 909.925293f);
    f32 disStayReact;
    f32 disReact;
    if (static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
        disStayReact = 700.0f;
        disReact = 500.0f;
    } else {
        disStayReact = 500.0f;
        disReact = 300.0f;
    }
    if (!nDDOMath::isInSide(checkPos, sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), disStayReact, -1.0f)) {
        return false;
    }
    if (!nDDOMath::isInSide(pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), disReact, -1.0f)) {
        return false;
    }
    mIsStayAway = true;
    mReactNo = 0x103C;
    return true;
}

bool cpPartnerPawn::checkReactionPl() {
    if (mprPartnerReactParam == nullptr) {
        return false;
    }
    if (mprEmoteGroup == nullptr) {
        return false;
    }
    if (!mIsCheckOK) {
        return false;
    }
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return false;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return false;
    }
    u32 plActNo = sPlayerManager::getInstance()->getMyPlayer()->getActMgrPtr()->getActionNo();
    cPartnerReactParam* pReactParam = nullptr;
    for (u32 i = 0; i < mprPartnerReactParam->getDataNum(); i++) {
        cPartnerReactParam* pParam = mprPartnerReactParam->getData(i);
        if (pParam != nullptr && pParam->getActNo() == plActNo) {
            pReactParam = pParam;
            break;
        }
    }
    if (pReactParam == nullptr) {
        return false;
    }
    if (!nDDOMath::isInSide(pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), 300.0f, -1.0f)) {
        return false;
    }
    if (!nDDOMath::isFront(sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getAngle().y, 1.30899704f)) {
        return false;
    }
    u32 lv = sReward::getInstance()->getTalkReleaseLv();
    s32 motNo = 0;
    switch (lv) {
    case 0:
    case 1:
        motNo = pReactParam->mNpcMotNo;
        break;
    case 2:
        motNo = pReactParam->mNpcMotNo2;
        break;
    case 3:
        motNo = pReactParam->mNpcMotNo3;
        break;
    default:
        motNo = pReactParam->mNpcMotNo4;
        break;
    }
    if (motNo < 0) {
        return false;
    }
    rEmoteGroup::InfoBinary* pInfo = mprEmoteGroup->getInfo(motNo);
    if (pInfo == nullptr) {
        return false;
    }
    u32 num = pInfo->getMotListNum();
    if (num == 0) {
        return false;
    }
    u32 index = MtRandom::instance.randomU32() % num;
    s32 emo = pInfo->getEmotionNo(index);
    if (emo < 0) {
        return false;
    }
    mReactNo = emo | 0x1000;
    mPlActNoBak = plActNo;
    mIsCheckOK = false;
    return true;
}

bool cpPartnerPawn::checkReactionEmo() {
    static const u32 emoTbl[5] = {4, 9, 22, 29, 56};
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return false;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return false;
    }
    if (!nDDOMath::isInSide(pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), 300.0f, -1.0f)) {
        return false;
    }
    if (!nDDOMath::isFront(pNpc->getWorldPos(), sPlayerManager::getInstance()->getMyPlayer()->getWorldPos(), pNpc->getAngle().y, 1.30899704f)) {
        return false;
    }
    mReactNo = emoTbl[MtRandom::instance.randomU32() % 5] | 0x1000;
    return true;
}

void cpPartnerPawn::reqPawnVoice(u32 mes, bool isForce) {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return;
    }
    cpTalkPartnerPawn* pTalkCp = static_cast<cpTalkPartnerPawn*>(pNpc->getRootComponent()->find(cpTalkPartnerPawn::DTI, true, true));
    if (pTalkCp == nullptr) {
        return;
    }
    if (!isForce) {
        if (pTalkCp->isPlayVoice()) {
            return;
        }
    }
    cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
    MsgData.setDispGrpNo(mes);
    sChat::getInstance()->addMessage(MsgData.getMessage(), sChat::CHAT_FILTER_GROUP_PAWN, pTalkCp->getName(), true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
    pTalkCp->requestPawnTalkVoice(mes);
}

void cpPartnerPawn::reqTalkVoice() {
    u32 voiceNo = 0;
    if (!this->mIsVoiceEva) {
        uStageMyRoom* pStage = nullptr;
        if (sArea::getInstance()->getArea(2) != nullptr) {
            pStage = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageMyRoom();
        }
        if (pStage == nullptr) {
            return;
        }
    
        u8 eva = pStage->getPawnEva();
        if (eva != 0xff) {
            this->mIsVoiceEva = true;
            switch (eva) {
            case 0:
                voiceNo = 74;
                break;
            case 1:
                voiceNo = 73;
                break;
            case 2:
                voiceNo = 72;
                break;
            default:
                break;
            }
        }
    }
    
    if (voiceNo == 0) {
        voiceNo = MtRandom::getInstance().randomU32() % 5 + 67;
    }
    this->reqPawnVoice(voiceNo, false);
}

u16 cpPartnerPawn::getGreetingMessage() {
    if (mprPartnerPawnTalk == nullptr) {
        return 0;
    }
    u32 talkLv = sReward::getInstance()->getTalkReleaseLv();
    u32 index = talkLv == 0 ? talkLv : talkLv - 1;
    if (index < mprPartnerPawnTalk->mArrayNum) {
        u16 mesNo = mprPartnerPawnTalk->getInfo(index)->getGreetingMessage();
        return mesNo;
    }
    return 0;
}

u16 cpPartnerPawn::getTalkMessage() {
    if (mprPartnerPawnTalk == nullptr) {
        return 0;
    }
    u32 t0 = sReward::getInstance()->getTalkReleaseLv();
    u32 t1 = t0 == 0 ? t0 : t0 - 1u;
    if (t1 < mprPartnerPawnTalk->mArrayNum) {
        return mprPartnerPawnTalk->getInfo(t1)->getTalkMessage();
    }
    return 0;
}

const MtDTI& cpPartnerPawn::getDTI() const {
    return cpPartnerPawn::DTI;
}

