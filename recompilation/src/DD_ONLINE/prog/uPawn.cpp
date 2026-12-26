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

const MtDTI& uPawn::getDTI() const {
    return uPawn::DTI;
}

uPawn::~uPawn() {
}

__attribute__((weak)) void uPawn::setup() {
    DDON_STUB("uPawn::setup")
    /* stub */
}

void uPawn::move() {
    if (getPawnThinkPtr() != nullptr) {
        getPawnThinkPtr()->setActive(isMaster());
    }
    this->uCharacter::move();
    mWarpBeforeOfsPos = getWorldPos();
}

void uPawn::kill() {
    this->uHuman::kill();
}

void uPawn::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uCharacter::applyWorldOffset(offset, absolute_offset);
    mWarpBeforeOfsPos.x = offset.x + mWarpBeforeOfsPos.x;
    mWarpBeforeOfsPos.y = offset.y + mWarpBeforeOfsPos.y;
    mWarpBeforeOfsPos.z = offset.z + mWarpBeforeOfsPos.z;
}

__attribute__((weak)) void uPawn::createComponent() {
    DDON_STUB("uPawn::createComponent")
    /* stub */
}

void uPawn::setupComponentPtr() {
    this->uHuman::setupComponentPtr();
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

inline uPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPawn::MyDTI uPawn::DTI("uPawn", &::uHuman::DTI, 14208ul, 0u, 0u);

MtObject* uPawn::MyDTI::newInstance() const {
    return new (16u) uPawn;
}

