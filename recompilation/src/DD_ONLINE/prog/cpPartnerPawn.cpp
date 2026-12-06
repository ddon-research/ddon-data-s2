// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "cpInput.h"
#include "cpMotionSe.h"
#include "cpTalk.h"
#include "cpTalkPartnerPawn.h"
#include "cpWaypoint.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "nQuest.h"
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
#include "uControlNpc.h"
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

const MtDTI& cpPartnerPawn::getDTI() const {
    return cpPartnerPawn::DTI;
}

void* cpPartnerPawn::operator new(size_t sz, u32 align) {
    return cpPartnerPawn::getAllocator()->memAlloc(sz, align, cpPartnerPawn::DTI.getID());
}

cpPartnerPawn::cpPartnerPawn() {
    DDON_STUB("cpPartnerPawn::cpPartnerPawn")
    /* stub */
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

__attribute__((weak)) void cpPartnerPawn::move() {
    DDON_STUB("cpPartnerPawn::move")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::reqTalkVoice() {
    DDON_STUB("cpPartnerPawn::reqTalkVoice")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::reqPawnVoice(u32 mes, bool isForce) {
    DDON_STUB("cpPartnerPawn::reqPawnVoice")
    /* stub */
}

__attribute__((weak)) u16 cpPartnerPawn::getGreetingMessage() {
    DDON_STUB("cpPartnerPawn::getGreetingMessage")
    return {};
}

__attribute__((weak)) u16 cpPartnerPawn::getTalkMessage() {
    DDON_STUB("cpPartnerPawn::getTalkMessage")
    return {};
}

__attribute__((weak)) void cpPartnerPawn::moveInit() {
    DDON_STUB("cpPartnerPawn::moveInit")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::moveMove() {
    DDON_STUB("cpPartnerPawn::moveMove")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::moveNpcMotion() {
    DDON_STUB("cpPartnerPawn::moveNpcMotion")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::moveWarpIn() {
    DDON_STUB("cpPartnerPawn::moveWarpIn")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::moveTalk() {
    DDON_STUB("cpPartnerPawn::moveTalk")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::moveReward() {
    DDON_STUB("cpPartnerPawn::moveReward")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::moveReaction() {
    DDON_STUB("cpPartnerPawn::moveReaction")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::moveFreeWill() {
    DDON_STUB("cpPartnerPawn::moveFreeWill")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::moveWait() {
    DDON_STUB("cpPartnerPawn::moveWait")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::moveWaitTutorial() {
    DDON_STUB("cpPartnerPawn::moveWaitTutorial")
    /* stub */
}

__attribute__((weak)) bool cpPartnerPawn::lookPlayer(bool isForce) {
    DDON_STUB("cpPartnerPawn::lookPlayer")
    return {};
}

__attribute__((weak)) void cpPartnerPawn::selectAction() {
    DDON_STUB("cpPartnerPawn::selectAction")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::selectActionSub(bool isFirst) {
    DDON_STUB("cpPartnerPawn::selectActionSub")
    /* stub */
}

__attribute__((weak)) bool cpPartnerPawn::checkActionCancel(u16 act, f32 addDis) {
    DDON_STUB("cpPartnerPawn::checkActionCancel")
    return {};
}

__attribute__((weak)) bool cpPartnerPawn::isSelectAction(u16 act, bool isFirst) {
    DDON_STUB("cpPartnerPawn::isSelectAction")
    return {};
}

__attribute__((weak)) bool cpPartnerPawn::checkReactionPl() {
    DDON_STUB("cpPartnerPawn::checkReactionPl")
    return {};
}

__attribute__((weak)) bool cpPartnerPawn::checkReactionEmo() {
    DDON_STUB("cpPartnerPawn::checkReactionEmo")
    return {};
}

__attribute__((weak)) bool cpPartnerPawn::checkReaction() {
    DDON_STUB("cpPartnerPawn::checkReaction")
    return {};
}

__attribute__((weak)) bool cpPartnerPawn::checkReactionStayAway() {
    DDON_STUB("cpPartnerPawn::checkReactionStayAway")
    return {};
}

__attribute__((weak)) s16 cpPartnerPawn::getPlLinkActNo() {
    DDON_STUB("cpPartnerPawn::getPlLinkActNo")
    return {};
}

__attribute__((weak)) void cpPartnerPawn::reqRewardVoice() {
    DDON_STUB("cpPartnerPawn::reqRewardVoice")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::checkRequestVoice() {
    DDON_STUB("cpPartnerPawn::checkRequestVoice")
    /* stub */
}

__attribute__((weak)) bool cpPartnerPawn::checkMotionCancel() {
    DDON_STUB("cpPartnerPawn::checkMotionCancel")
    return {};
}

__attribute__((weak)) void cpPartnerPawn::updateChangeEquip() {
    DDON_STUB("cpPartnerPawn::updateChangeEquip")
    /* stub */
}

__attribute__((weak)) void cpPartnerPawn::checkOmTouch() {
    DDON_STUB("cpPartnerPawn::checkOmTouch")
    /* stub */
}

inline cpPartnerPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpPartnerPawn::MyDTI cpPartnerPawn::DTI("cpPartnerPawn", &::cpComponent::DTI, 288ul, 0u, 0u);

__attribute__((weak)) MtObject* cpPartnerPawn::MyDTI::newInstance() const {
    DDON_STUB("cpPartnerPawn::MyDTI::newInstance")
    return nullptr;
}

