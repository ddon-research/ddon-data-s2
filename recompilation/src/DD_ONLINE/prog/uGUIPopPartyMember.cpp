// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopPartyMember.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Party.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPopPartyMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopPartyMember::MyDTI uGUIPopPartyMember::DTI("uGUIPopPartyMember", &::uGUIsMenuBase::DTI, 4368ul, 0u, 0u);

MtObject* uGUIPopPartyMember::MyDTI::newInstance() const {
    return new (16u) uGUIPopPartyMember;
}

uGUIPopPartyMember::~uGUIPopPartyMember() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIPopPartyMember::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_INFO_PARTY_GUI"), 129u, 1419223161l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_POPPARTYMEMBER_RES_GMD", 0u);
}

void uGUIPopPartyMember::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_HIGH), true);
    setPlay(true);
    getCastInstance(mData.mpINST_Null_all, 3);
    cGUIUtility::setVisible(mData.mpINST_Null_all, false);
    setObjectMessageFromId(6, 4, getGMDMsg(0, 0), 0, false);
    setObjectMessageFromId(84, 2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 30), 0, false);
    setObjectMessageFromId(84, 3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 31), 0, false);
    const f32 offset_y = getVariableInitParamS32FromId(3);
    for (u32 i = 0; i < 8; i++) {
        cGUIInstNull* const inst_null_list = (i == 0) ? nullptr : mPartyMembers[0].mpINST_Null_list;
        partyMemberSetup(mPartyMembers[i], inst_null_list, offset_y * i);
    }
    cGUIInstAnimation* inst;
    getCastInstance(inst, 152);
    if (inst != nullptr) {
        mButton.setup(this, inst, getGMDMsg(1, 0), -1.0f);
        mButton.setFocus(true);
        mButton.setPosPointerReqAuto(true);
    }
    uGUIBase::cVerticalList* const ctrl = createControl<uGUIBase::cVerticalList>(1, nullptr, 1);
    if (ctrl != nullptr) {
        ctrl->setMessageEvent<uGUIPopPartyMember>(&uGUIPopPartyMember::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        ctrl->setMessageEvent<uGUIPopPartyMember>(&uGUIPopPartyMember::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        ctrl->setMessageEvent<uGUIPopPartyMember>(&uGUIPopPartyMember::evCtrlDecide, nGUIExt::MOUSE_LCLICK, nullptr);
        ctrl->setTrgLoop(true);
        ctrl->setFocus(true);
        mpCtrlV = ctrl;
        mButton.addMouseTouchList(ctrl, 0, -1, true);
    }
    mIsSetup = true;
    if (!sMenu::getInstance()->getMenuPartyManager()->isMove()) {
        setNextFunc(&uGUIPopPartyMember::updateInit);
    }
}

void uGUIPopPartyMember::partyMemberSetup(uGUIPopPartyMember::PartyMember& partyMember, cGUIInstNull* pINST_Null_list, f32 offsetY) {
    cGUIInstNull* inst_null_list;
    if (pINST_Null_list != nullptr) {
        inst_null_list = static_cast<cGUIInstNull*>(ManageDuplicate(pINST_Null_list, pINST_Null_list->getParent()));
        cGUIUtility::setExecuteTree(inst_null_list, true);
    } else {
        inst_null_list = static_cast<cGUIInstNull*>(getInstance(36u, false));
    }
    
    partyMember.mpINST_Null_list = inst_null_list;
    if (inst_null_list == nullptr) {
        return;
    }
    
    inst_null_list->setPositionY(offsetY);
    cGUIInstAnimation* inst_msg_list = static_cast<cGUIInstAnimation*>(
        inst_null_list->getDuplicateId() != static_cast<u32>(-1)
            ? inst_null_list->getDuplicateInstanceFromId(14u)
            : inst_null_list->getInstanceFromId(14u));
    if (inst_msg_list != nullptr) {
        partyMember.mpOBJ_msg_list_m_name = static_cast<cGUIObjMessage*>(getObjectFromId(inst_msg_list, 2u));
        partyMember.mpOBJ_msg_list_m_num = static_cast<cGUIObjMessage*>(getObjectFromId(inst_msg_list, 5u));
    }
    
    cGUIInstAnimation* inst_fix_icon_online = static_cast<cGUIInstAnimation*>(
        inst_null_list->getDuplicateId() != static_cast<u32>(-1)
            ? inst_null_list->getDuplicateInstanceFromId(123u)
            : inst_null_list->getInstanceFromId(123u));
    if (inst_fix_icon_online != nullptr) {
        partyMember.mIconOnlineStatus.setup(this, inst_fix_icon_online);
    }
    
    cGUIInstAnimation* inst_fix_job = static_cast<cGUIInstAnimation*>(
        inst_null_list->getDuplicateId() != static_cast<u32>(-1)
            ? inst_null_list->getDuplicateInstanceFromId(122u)
            : inst_null_list->getInstanceFromId(122u));
    if (inst_fix_job != nullptr) {
        partyMember.mIconJob.setup(this, inst_fix_job);
    }
}

u32 uGUIPopPartyMember::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIPopPartyMember::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUIPopPartyMember::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopPartyMember::move() {
    this->uGUIsMenuBase::move();
}

s32 uGUIPopPartyMember::getSMenuCursorY() {
    if (mpCtrlV != nullptr) {
        return mpCtrlV->getCurrentPos();
    } else {
        return 0;
    }
}

bool uGUIPopPartyMember::show() {
    if (mIsSetup) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopPartyMember::updateInit);
        return true;
    } else {
        return false;
    }
}

void uGUIPopPartyMember::moveInput() {
    if (mpCtrlV == nullptr) {
        return;
    }
    mpCtrlV->execute();
}

void uGUIPopPartyMember::moveEvent() {
}

void uGUIPopPartyMember::updateInit() {
    if (sMenu::getInstance()->mPartyManager.isMove()) {
        cMenuPartyListMemberInfo *const party_list_member_info = &sMenu::getInstance()->mPartyListMemberInfo;
        MtTypedArray<CDataPartyMember> *const party_members = party_list_member_info->mpMemberInfo;
        if (party_members != nullptr) {
            u32 valid_member_index = 0;
            const u32 member_num = party_members->size();
            for (u32 i = 0; i < member_num; i++) {
                if (i <= 7) {
                    CDataPartyMember *const data_party_member = (*party_members)[i];
                    if (data_party_member != nullptr && data_party_member->m_ucJoinState == nParty::JOIN_STATE_ON) {
                        partyMemberSetParam(mPartyMembers[valid_member_index], *data_party_member);
                        valid_member_index++;
                    }
                }
            }
            for (u32 i = valid_member_index; i < 8; i++) {
                cGUIUtility::setVisible(mPartyMembers[i].mpINST_Null_list, false);
            }
        }
    }
    cGUIUtility::setVisible(mData.mpINST_Null_all, true);
    setNextFunc(&uGUIPopPartyMember::updateWait);
}

void uGUIPopPartyMember::partyMemberSetParam(uGUIPopPartyMember::PartyMember& partyMember, const CDataPartyMember& dataPartyMember) {
    MtStringEx<64> str_char_name;
    cGUIUtility::makeCharName(str_char_name, dataPartyMember.m_CharacterListElement.m_BaseInfo.m_CharacterName);
    const CDataCharacterListElement& character_list_element = dataPartyMember.m_CharacterListElement;
    const CJobBaseInfo job_base_info = character_list_element.m_CurrentJobInfo;
    partyMemberSetParam(partyMember, str_char_name, character_list_element.m_ucOnlineStatus, job_base_info.m_ucJob, job_base_info.m_ucLv, dataPartyMember.m_bIsPawn);
}

void uGUIPopPartyMember::updateWait() {
    mButton.update();
    updatePointerPos();
}

void uGUIPopPartyMember::partyMemberSetParam(uGUIPopPartyMember::PartyMember& partyMember, MT_CTSTR name, u32 onlineStatus, u32 jobId, u32 jobLv, bool isPawn) {
    if (isPawn) {
        partyMember.mIconOnlineStatus.setCurrentFrame(uGUIBase::cReferenceUIIconOnlineStatus::FIXF_PAWN_NORMAL);
    } else {
        partyMember.mIconOnlineStatus.setOnlineStatus(onlineStatus);
    }
    partyMember.mIconJob.set(jobId);
    if (partyMember.mpOBJ_msg_list_m_name != nullptr && name != nullptr) {
        partyMember.mpOBJ_msg_list_m_name->setMessage(name);
    }
    if (partyMember.mpOBJ_msg_list_m_num != nullptr) {
        MtStringEx<16> str_num;
        str_num.format("%u", jobLv);
        partyMember.mpOBJ_msg_list_m_num->setMessage(str_num, str_num.length());
    }
}

const MtDTI& uGUIPopPartyMember::getDTI() const {
    return uGUIPopPartyMember::DTI;
}

inline uGUIPopPartyMember::PartyMember::PartyMember() {
    // unproven
}

