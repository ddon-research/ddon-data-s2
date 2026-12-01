// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUICaplinkTopMenu.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContentAchievementGet.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkChat.h"
#include "uGUICaplinkFriendList.h"
#include "uGUICaplinkMenuBase.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkProfileEdit.h"
#include "uGUICaplinkTalk.h"
#include "uGUICaplinkTrophyList.h"
#include "uGUICaplinkTrophyReceive.h"
#include "uGUICaplinkTrophyTop.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cCaptrophyContentData::getDTI() const {
    return cCaptrophyContentData::DTI;
}

inline cCaptrophyContentData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaptrophyContentData::MyDTI cCaptrophyContentData::DTI("cCaptrophyContentData", &::cUIObject::DTI, 608ul, 0u, 0u);

MtObject* cCaptrophyContentData::MyDTI::newInstance() const {
    return new (16u) cCaptrophyContentData;
}

const MtDTI& cCaptrophyData::getDTI() const {
    return cCaptrophyData::DTI;
}

inline cCaptrophyData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaptrophyData::MyDTI cCaptrophyData::DTI("cCaptrophyData", &::cUIObject::DTI, 800ul, 0u, 0u);

MtObject* cCaptrophyData::MyDTI::newInstance() const {
    return new (16u) cCaptrophyData;
}

const MtDTI& cCaptrophyRelationData::getDTI() const {
    return cCaptrophyRelationData::DTI;
}

inline cCaptrophyRelationData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaptrophyRelationData::MyDTI cCaptrophyRelationData::DTI("cCaptrophyRelationData", &::cUIObject::DTI, 840ul, 0u, 0u);

MtObject* cCaptrophyRelationData::MyDTI::newInstance() const {
    return new (16u) cCaptrophyRelationData;
}

const MtDTI& cCaptrophyRewardData::getDTI() const {
    return cCaptrophyRewardData::DTI;
}

inline cCaptrophyRewardData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaptrophyRewardData::MyDTI cCaptrophyRewardData::DTI("cCaptrophyRewardData", &::cUIObject::DTI, 24ul, 0u, 0u);

MtObject* cCaptrophyRewardData::MyDTI::newInstance() const {
    return new (16u) cCaptrophyRewardData;
}

const MtDTI& uGUICaplinkTopMenu::getDTI() const {
    return uGUICaplinkTopMenu::DTI;
}

uGUICaplinkTopMenu::~uGUICaplinkTopMenu() {
    // Approximate from the ELF
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkTopMenu::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkTopMenu::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_MENU_GUI"), 129u, 1452048295l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINKERROR_RES_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINKERROR_RES_GMD", 1u);
        }
    }
    return false;
}

__attribute__((weak)) void uGUICaplinkTopMenu::setup() {
    DDON_STUB("uGUICaplinkTopMenu::setup")
    /* stub */
}

void uGUICaplinkTopMenu::kill() {
    // Approximate from the ELF
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUICaplinkProfile != nullptr) {
        mpGUICaplinkProfile->kill();
        mpGUICaplinkProfile = nullptr;
    }
    if (mpGUICaplinkFriendList != nullptr) {
        mpGUICaplinkFriendList->kill();
        mpGUICaplinkFriendList = nullptr;
    }
    if (mpGUICaplinkProfileEdit != nullptr) {
        mpGUICaplinkProfileEdit->kill();
        mpGUICaplinkProfileEdit = nullptr;
    }
    if (mpGUICaplinkTalk != nullptr) {
        mpGUICaplinkTalk->kill();
        mpGUICaplinkTalk = nullptr;
    }
    if (mpGUICaplinkChat != nullptr) {
        mpGUICaplinkChat->kill();
        mpGUICaplinkChat = nullptr;
    }
    if (mpGUICaplinkTrophyTop != nullptr) {
        mpGUICaplinkTrophyTop->kill();
        mpGUICaplinkTrophyTop = nullptr;
    }
    if (mpGUICaplinkTrophyList != nullptr) {
        mpGUICaplinkTrophyList->kill();
        mpGUICaplinkTrophyList = nullptr;
    }
    if (mpGUICaplinkTrophyReceive != nullptr) {
        mpGUICaplinkTrophyReceive->kill();
        mpGUICaplinkTrophyReceive = nullptr;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteCaplinkIcon();
    this->uGUIBase::kill();
}

void uGUICaplinkTopMenu::move() {
    this->uGUIBase::move();
}

void uGUICaplinkTopMenu::updatePtr() {
    // Approximate from the ELF
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUICaplinkProfile != nullptr) {
        if (!mpGUICaplinkProfile->isEnable()) {
            mpGUICaplinkProfile = nullptr;
        }
    }
    if (mpGUICaplinkFriendList != nullptr) {
        if (!mpGUICaplinkFriendList->isEnable()) {
            mpGUICaplinkFriendList = nullptr;
        }
    }
    if (mpGUICaplinkProfileEdit != nullptr) {
        if (!mpGUICaplinkProfileEdit->isEnable()) {
            mpGUICaplinkProfileEdit = nullptr;
        }
    }
    if (mpGUICaplinkTalk != nullptr) {
        if (!mpGUICaplinkTalk->isEnable()) {
            mpGUICaplinkTalk = nullptr;
        }
    }
    if (mpGUICaplinkChat != nullptr) {
        if (!mpGUICaplinkChat->isEnable()) {
            mpGUICaplinkChat = nullptr;
        }
    }
    if (mpGUICaplinkTrophyTop != nullptr) {
        if (!mpGUICaplinkTrophyTop->isEnable()) {
            mpGUICaplinkTrophyTop = nullptr;
        }
    }
    if (mpGUICaplinkTrophyList != nullptr) {
        if (!mpGUICaplinkTrophyList->isEnable()) {
            mpGUICaplinkTrophyList = nullptr;
        }
    }
    if (mpGUICaplinkTrophyReceive != nullptr) {
        if (!mpGUICaplinkTrophyReceive->isEnable()) {
            mpGUICaplinkTrophyReceive = nullptr;
        }
    }
}

void uGUICaplinkTopMenu::setChatInfo(s32 id_type, MT_CTSTR id) {
    // Approximate from the ELF
    mChatIdType = static_cast<s8>(static_cast<unsigned char>(id_type));
    if (id != nullptr) {
        if (id != (&mChatId.mStr[0])) {
            size_t t0 = strlen(id);
            mChatId.mLength = (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u;
            if (((static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u) != 0) {
                memcpy(static_cast<void*>(&mChatId.mStr[0]), static_cast<const void*>(id), static_cast<size_t>((static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u));
                mChatId.mStr[(static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u] = 0;
            } else {
                mChatId.mStr[0] = 0;
            }
        }
    } else {
        mChatId.mStr[0] = 0;
        mChatId.mLength = 0;
    }
}

cCaptrophyData* uGUICaplinkTopMenu::getCaptrophyData(s32 id) {
    // Approximate from the ELF
    if (mCaptrophyData.mLength != 0) {
        u32 i = 0;
        do {
            if (mCaptrophyData.getBuffer()[static_cast<int>(i)] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mCaptrophyData.getBuffer()[static_cast<int>(i)]) + 792)) == static_cast<unsigned int>(id)) {
                    return static_cast<cCaptrophyData*>(mCaptrophyData.getBuffer()[static_cast<int>(i)]);
                }
            }
            i += 1u;
        } while (i < mCaptrophyData.mLength);
    }
    return nullptr;
}

__attribute__((weak)) cCaptrophyContentData* uGUICaplinkTopMenu::getCaptrophyContentData(MT_CTSTR content_id) {
    DDON_STUB("uGUICaplinkTopMenu::getCaptrophyContentData")
    return nullptr;
}

__attribute__((weak)) cCaptrophyRelationData* uGUICaplinkTopMenu::getCaptrophyRelationData(MT_CTSTR content_id, s32 id) {
    DDON_STUB("uGUICaplinkTopMenu::getCaptrophyRelationData")
    return nullptr;
}

__attribute__((weak)) void uGUICaplinkTopMenu::setupCaptrophyInfo() {
    DDON_STUB("uGUICaplinkTopMenu::setupCaptrophyInfo")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTopMenu::setupCaptrophyListInfo() {
    DDON_STUB("uGUICaplinkTopMenu::setupCaptrophyListInfo")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTopMenu::setupCaptrophyRelationInfo() {
    DDON_STUB("uGUICaplinkTopMenu::setupCaptrophyRelationInfo")
    /* stub */
}

void uGUICaplinkTopMenu::getCaptrophyCompleteNum(u32& out_num, u32& out_total) {
    // Approximate from the ELF
    out_num = 0;
    out_total = 0;
    if (mCaptrophyData.mLength != 0) {
        u32 i = 0;
        do {
            if (mCaptrophyData.getBuffer()[static_cast<int>(i)] != nullptr) {
                out_total = (out_total) + 1u;
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mCaptrophyData.getBuffer()[static_cast<int>(i)]) + 797)) == 1) {
                    out_num = (out_num) + 1u;
                }
            }
            i += 1u;
        } while (i < mCaptrophyData.mLength);
    }
}

void uGUICaplinkTopMenu::getCaptrophyCompleteNum(const cCaptrophyContentData* pContent, u32& out_num, u32& out_total, u32& out_receive) {
    // Approximate from the ELF
    out_num = 0;
    out_total = 0;
    out_receive = 0;
    if (pContent == nullptr) {
        return;
    }
    if (pContent->mTrophy.mLength == 0) {
        return;
    }
    u32 i = 0;
    do {
        if (pContent->mTrophy.mpArray[i] != nullptr) {
            out_total = (out_total) + 1u;
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pContent->mTrophy.mpArray[i]) + 805)) == 1) {
                out_num = (out_num) + 1u;
            }
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pContent->mTrophy.mpArray[i]) + 806)) == 1) {
                out_receive = (out_receive) + 1u;
            }
        }
        i += 1u;
    } while (i < pContent->mTrophy.mLength);
}

__attribute__((weak)) void uGUICaplinkTopMenu::setFlowId(u32 flow_id, bool is_init) {
    DDON_STUB("uGUICaplinkTopMenu::setFlowId")
    /* stub */
}

void uGUICaplinkTopMenu::moveInput() {
    if (mFlowId != 2) {
        return;
    }
    mMain.mClose.execute();
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpListCtrl == nullptr) {
        return;
    }
    mpListCtrl->execute();
}

void uGUICaplinkTopMenu::moveEvent() {
    if (getInputEvent() != 68) {
        if (getInputEvent() == 67) {
            if (mFlowId == 2) {
                setFlowId(12u, true);
            }
        } else {
            if (getInputEvent() == 66) {
                if (mFlowId == 2) {
                    adjustListCursor();
                }
                eventDecide();
            }
        }
    } else {
        if (mFlowId == 2) {
            adjustListCursor();
        }
    }
}

__attribute__((weak)) void uGUICaplinkTopMenu::updateMove() {
    DDON_STUB("uGUICaplinkTopMenu::updateMove")
    /* stub */
}

void uGUICaplinkTopMenu::updateExit() {
    end();
}

__attribute__((weak)) void uGUICaplinkTopMenu::setupList() {
    DDON_STUB("uGUICaplinkTopMenu::setupList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTopMenu::adjustListCursor() {
    DDON_STUB("uGUICaplinkTopMenu::adjustListCursor")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTopMenu::createProf(MT_CTSTR unique_id, u32 mode) {
    if (unique_id == nullptr) {
        return;
    }
    
    if (mpGUICaplinkProfile != nullptr) {
        mpGUICaplinkProfile->kill();
        mpGUICaplinkProfile = nullptr;
    }
    
    mpGUICaplinkProfile = new (16u) uGUICaplinkProfile(mode);
    if (mpGUICaplinkProfile == nullptr) {
        return;
    }
    
    mpGUICaplinkProfile->setUniqueId(this, unique_id);
    sUnit* t1 = sUnit::getInstance();
    t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(getMoveLine())),
                  mpGUICaplinkProfile, getUnitGroup());
    
    uGUIBase* t2 = mpGUICaplinkProfile;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t2) + 0x69c) =
        getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(static_cast<const uGUIBase*>(this)) + 0x6a0);
}

__attribute__((weak)) void uGUICaplinkTopMenu::setupFriend() {
    DDON_STUB("uGUICaplinkTopMenu::setupFriend")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTopMenu::setupTalk() {
    DDON_STUB("uGUICaplinkTopMenu::setupTalk")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTopMenu::setupChat() {
    DDON_STUB("uGUICaplinkTopMenu::setupChat")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTopMenu::setupSearch() {
    if (mpGUICaplinkFriendList != nullptr) {
        mpGUICaplinkFriendList->kill();
        mpGUICaplinkFriendList = nullptr;
    }
    
    uGUICaplinkFriendList* t1 = new (16u) uGUICaplinkFriendList;
    mpGUICaplinkFriendList = t1;
    constexpr u32 t4 = 0x940;
    // workaround
    *reinterpret_cast<uGUICaplinkTopMenu**>(reinterpret_cast<u8*>(t1) + t4) = this;
    t1->beginSearch();
    
    sUnit* t2 = sUnit::getInstance();
    t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(getMoveLine())),
                  mpGUICaplinkFriendList, getUnitGroup());
    
    uGUICaplinkFriendList* t3 = mpGUICaplinkFriendList;
    constexpr u32 t5 = 0x69c;
    constexpr u32 t6 = 0x6a0;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t3) + t5) =
        getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + t6);
    mChatIdType = 0;
    if (mChatId.mStr != static_cast<MT_CTSTR>("")) {
        mChatId.mLength = 0;
        mChatId.mStr[0] = 0;
    }
}

__attribute__((weak)) void uGUICaplinkTopMenu::updateTrophy() {
    DDON_STUB("uGUICaplinkTopMenu::updateTrophy")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTopMenu::eventDecide() {
    if (mFlowId != 2) {
        return;
    }
    if (mpListCtrl != nullptr) {
        switch (mpListCtrl->mCurrentPos) {
            case 0:
            {
                setFlowId(9u, true);
                break;
            }
            case 1:
            {
                setFlowId(3u, true);
                break;
            }
            case 2:
            {
                setFlowId(4u, true);
                break;
            }
            case 3:
            {
                setFlowId(6u, true);
                break;
            }
            case 4:
            {
                setFlowId(7u, true);
                break;
            }
            case 5:
            {
                setFlowId(8u, true);
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        setFlowId(9u, true);
    }
}

u32 uGUICaplinkTopMenu::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUICaplinkTopMenu::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkTopMenu::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkTopMenu::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUICaplinkTopMenu::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (msg->pSender != nullptr) {
            if (msg->pSender == mpListCtrl) {
                msg->changeSE = 4;
                setInputEvent(66u);
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) MtObject* uGUICaplinkTopMenu::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkTopMenu::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<cCaptrophyContentData>::~MtTypedArray();

template MtTypedArray<cCaptrophyData>::~MtTypedArray();

template MtTypedArray<cCaptrophyRelationData>::~MtTypedArray();

template MtTypedArray<cCaptrophyRewardData>::~MtTypedArray();

