// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uPawn.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cAIPathTrace.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cpAISensor.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "cpKeyCommand.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpPathFinding.h"
#include "cpPawnThink.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpTalk.h"
#include "cpTalkPawn.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uCharacter.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPawn::MyDTI uPawn::DTI("uPawn", &::uHuman::DTI, 14208ul, 0u, 0u);

MtObject* uPawn::MyDTI::newInstance() const {
    return new (16u) uPawn;
}

uPawn::~uPawn() {
}

void uPawn::setup() {
    uHuman::setup();
    cpPathFinding* p_comp = getPathFindingPtr();
    if (p_comp != nullptr) {
        p_comp->setLinkEvaluationFunc(&uCharacter::linkCallBackNavigationMesh, this);
        p_comp->mCheckRouteInfoID.set(1);
        p_comp->mCheckRouteInfoID.set(2);
        p_comp->mCheckRouteInfoID.set(3);
        p_comp->mCheckRouteInfoID.set(4);
        p_comp->mCheckRouteInfoID.set(5);
        p_comp->mCheckRouteInfoID.set(6);
        p_comp->setOnAimGrand(true);
        p_comp->setAutoBackCheck(true);
    }
    if (getScrCollisionPtr() != nullptr) {
        getScrCollisionPtr()->setFilter(0x20070202);
    }
    if (isMaster()) {
        mpKeyCommand->setActive(true);
        getInputPtr()->setActive(true);
    }
    if (!isMaster()) {
        if (getInputPtr() != nullptr) {
            getInputPtr()->setActive(false);
        }
    }
    if (getLockOnTargetMgrPtr() != nullptr) {
        getLockOnTargetMgrPtr()->setActive(true);
    }
    if (getObjCollisionPtr() != nullptr) {
        getObjCollisionPtr()->setHitGroup(0);
        getObjCollisionPtr()->setPushGroup(4);
    }
    uControl* p_ctrl = getCtrl();
    cContextInstHm* p_context = nullptr;
    if (p_ctrl != nullptr) {
        p_context = static_cast<cContextInstHm*>(p_ctrl->getContextInst());
        if (p_context != nullptr) {
            cpMotionSe* p_mot_se = mpMotionSe;
            if (p_mot_se != nullptr) {
                u32 sex = cContextInterface::getSex(p_context);
                u32 vo = cContextInterface::getVoice(p_context);
                u32 per = cContextInterface::getPawnPersonality(p_context);
                p_mot_se->setMotionSeVoicePawn(sex, vo, per);
            }
        }
    }
    mWarpBeforeOfsPos = getWorldPos();
    getScrCollisionPtr()->onLandCastConvex(17.0f);
    if (p_context != nullptr) {
        cpComponent* pRootCp = getRootComponent();
        if (pRootCp != nullptr) {
            cpTalkPawn* pTalkCp = static_cast<cpTalkPawn*>(pRootCp->find(cpTalkPawn::DTI, true, true));
            if (pTalkCp != nullptr) {
                pTalkCp->setName(cContextInterface::getFirstName(p_context));
                pTalkCp->setPersonality(cContextInterface::getPawnPersonality(p_context));
                pTalkCp->setSex(cContextInterface::getSex(p_context));
                pTalkCp->loadMsgData();
                pTalkCp->loadSoundData();
            }
        }
    }
    setupActPreInit();
}

void uPawn::move() {
    if (getPawnThinkPtr() != nullptr) {
        getPawnThinkPtr()->setActive(isMaster());
    }
    this->uCharacter::move();
    mWarpBeforeOfsPos = getWorldPos();
}

void uPawn::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uCharacter::applyWorldOffset(offset, absolute_offset);
    mWarpBeforeOfsPos.x = offset.x + mWarpBeforeOfsPos.x;
    mWarpBeforeOfsPos.y = offset.y + mWarpBeforeOfsPos.y;
    mWarpBeforeOfsPos.z = offset.z + mWarpBeforeOfsPos.z;
}

void uPawn::createComponent() {
    cpAISensor* p_comp_sensor = new (16u) cpAISensor;
    if (p_comp_sensor != nullptr) {
        p_comp_sensor->setParent(getRootComponent());
        p_comp_sensor->setOwner(this);
    }
    cpPawnThink* p_comp_think = new (16u) cpPawnThink;
    if (p_comp_think != nullptr) {
        p_comp_think->setParent(getRootComponent());
        p_comp_think->setOwner(this);
        p_comp_think->setModePawn();
    }
    cpPathFinding* p_comp_trace = new (16u) cpPathFinding;
    if (p_comp_trace != nullptr) {
        p_comp_trace->setParent(getRootComponent());
        p_comp_trace->setOwner(this);
    }
    uHuman::createComponent();
    cpInput* p_input = static_cast<cpInput*>(getRootComponent()->find(cpInput::DTI, true, true));
    if (p_input != nullptr) {
        p_input->mUsePad = false;
    }
    setGpCategory(1);
    cpTalkPawn* p_talk = new (16u) cpTalkPawn;
    if (p_talk != nullptr) {
        p_talk->setParent(getRootComponent());
        p_talk->setOwner(this);
    }
}

void uPawn::setupComponentPtr() {
    this->uHuman::setupComponentPtr();
}

void uPawn::kill() {
    this->uHuman::kill();
}

void uPawn::callbackOcdRescue(u32 ocdType) {
    this->uCharacter::callbackOcdRescue(ocdType);
    if (!isMaster()) {
        return;
    }
    if (getPawnThinkPtr() == nullptr) {
        return;
    }
    getPawnThinkPtr()->reqPawnTalkSituationReqRescue();
}

void uPawn::callbackRespawn(bool setupFlag) {
    this->uCharacter::callbackRespawn(setupFlag);
    if (!isMaster()) {
        return;
    }
    if (getPawnThinkPtr() == nullptr) {
        return;
    }
    getPawnThinkPtr()->reqPawnTalkSituationReqRescue();
}

void uPawn::requestTalkVoice() {
    cpComponent* pRootCp = mComponentMgr.getRootComponent();
    if (pRootCp == nullptr) {
        return;
    }
    cpTalkPawn* pTalkCp = static_cast<cpTalkPawn*>(pRootCp->find(cpTalkPawn::DTI, true, true));
    if (pTalkCp == nullptr) {
        return;
    }
    pTalkCp->requestPawnTalkVoice();
}

const MtDTI& uPawn::getDTI() const {
    return uPawn::DTI;
}

