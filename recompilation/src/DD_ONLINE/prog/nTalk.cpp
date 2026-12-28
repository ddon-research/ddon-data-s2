// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "nTalk.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cTalkState.h"
#include "cTalkStateAcceptReward.h"
#include "cTalkStateAchievement.h"
#include "cTalkStateAppraise.h"
#include "cTalkStateAreaMaster.h"
#include "cTalkStateBase.h"
#include "cTalkStateBazaar.h"
#include "cTalkStateBeautyParlor.h"
#include "cTalkStateBoxGacha.h"
#include "cTalkStateClanBaseManage.h"
#include "cTalkStateClanBaseRelease.h"
#include "cTalkStateClanMake.h"
#include "cTalkStateCraft.h"
#include "cTalkStateCreateMyPawn.h"
#include "cTalkStateCycle.h"
#include "cTalkStateCycleSelect.h"
#include "cTalkStateEndQuest.h"
#include "cTalkStateGacha.h"
#include "cTalkStateGrandMission.h"
#include "cTalkStateGreeting.h"
#include "cTalkStateHistory.h"
#include "cTalkStateInn.h"
#include "cTalkStateJobMaster.h"
#include "cTalkStateNewspaper.h"
#include "cTalkStateOrbPlPowerUp.h"
#include "cTalkStateOrbPlPowerUp2.h"
#include "cTalkStatePPShop.h"
#include "cTalkStatePartnerPawn.h"
#include "cTalkStatePartyMake.h"
#include "cTalkStatePawn.h"
#include "cTalkStatePawnExpeditionReward.h"
#include "cTalkStatePawnExpeditionSally.h"
#include "cTalkStatePawnQuest.h"
#include "cTalkStatePawnRevive.h"
#include "cTalkStateQuest.h"
#include "cTalkStateQuestSelect.h"
#include "cTalkStateRecoverWeak.h"
#include "cTalkStateRevivalRecover.h"
#include "cTalkStateShop.h"
#include "cTalkStateSkillShop.h"
#include "cTalkStateSpecial.h"
#include "cTalkStateStampBonus.h"
#include "cTalkStateStartFlow.h"
#include "cTalkStateTraningRoom.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nTalk::cSelectData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nTalk::cSelectData::MyDTI nTalk::cSelectData::DTI("nTalk::cSelectData", &::MtObject::DTI, 24ul, 0u, 0u);

inline nTalk::cSelectMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nTalk::cSelectMember::MyDTI nTalk::cSelectMember::DTI("nTalk::cSelectMember", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* nTalk::cSelectData::MyDTI::newInstance() const {
    return new (16u) ::nTalk::cSelectData;
}

void* nTalk::cSelectData::operator new(size_t sz, u32 align) {
    return ::nTalk::cSelectData::getAllocator()->memAlloc(sz, align, ::nTalk::cSelectData::DTI.getID());
}

nTalk::cSelectData::SELECT_TYPE nTalk::cSelectData::getType() const {
    return static_cast<nTalk::cSelectData::SELECT_TYPE>(mType);
}

u32 nTalk::cSelectData::getParam0() const {
    return mParam0;
}

nTalk::cSelectData::cSelectData(nTalk::cSelectData::SELECT_TYPE type, u32 param0, u32 param1) {
    mType = static_cast<u32>(type);
    mParam0 = param0;
    mParam1 = param1;
}

void nTalk::cSelectData::createProperty(MtPropertyList& s) {
}

MtObject* nTalk::cSelectMember::MyDTI::newInstance() const {
    return new (16u) ::nTalk::cSelectMember;
}

void* nTalk::cSelectMember::operator new(size_t sz, u32 align) {
    return ::nTalk::cSelectMember::getAllocator()->memAlloc(sz, align, ::nTalk::cSelectMember::DTI.getID());
}

u32 nTalk::cSelectMember::getSlot() const {
    return mSlot;
}

u32 nTalk::cSelectMember::getPawnId() const {
    return mPawnId;
}

CHAR_NAME nTalk::cSelectMember::getName() const {
    return mName;
}

nTalk::cSelectMember::cSelectMember(u32 slot, u32 pawnId, CHAR_NAME name) : mSlot(slot), mPawnId(pawnId), mName(name) {
}

void nTalk::cSelectMember::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) cTalkState* nTalk::getNextState(cTalkState* pCurrentState) {
    DDON_STUB("nTalk::getNextState")
    return nullptr;
}

__attribute__((weak)) nTalk::TALK_STATE nTalk::funcId2TalkState(u32 funcId) {
    DDON_STUB("nTalk::funcId2TalkState")
    return {};
}

__attribute__((weak)) u32 nTalk::talkState2FuncId(nTalk::TALK_STATE talkState) {
    DDON_STUB("nTalk::talkState2FuncId")
    return {};
}

const MtDTI& nTalk::cSelectData::getDTI() const {
    return nTalk::cSelectData::DTI;
}

const MtDTI& nTalk::cSelectMember::getDTI() const {
    return nTalk::cSelectMember::DTI;
}

