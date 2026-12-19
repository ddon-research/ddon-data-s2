// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include "cMenuEntryBoard.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cCharacterData.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cEndContentsManager.h"
#include "cGUIContentsExecutor.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cUnit.h"
#include "nMenu.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../XFramework/rGUIMessage.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIBase.h"
#include "uGUIDialogTextBox.h"
#include "uGUIEntryBoard.h"
#include "uGUIEntryBoardInfo.h"
#include "uGUIEntryBoardPopRecruit.h"
#include "uGUIEntryBoardRecruit.h"
#include "uGUIMissionInfo.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cMenuContentsExecutor::getDTI() const {
    return cMenuContentsExecutor::DTI;
}

__attribute__((weak)) void cMenuContentsExecutor::initContentsExecutor(cMenuContentsExecutor::CONTENTS_TYPE contentsType, cMenuContentsExecutor::CONTENTS_OPEN_TYPE openType, u32 contentsScheduleId) {
    DDON_STUB("cMenuContentsExecutor::initContentsExecutor")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuContentsExecutor::moveContentsExecutor() {
    DDON_STUB("cMenuContentsExecutor::moveContentsExecutor")
    return {};
}

void cMenuContentsExecutor::exitMenu() {
    if (mpGUIContentsExecutor != nullptr) {
        delete mpGUIContentsExecutor;
        mpGUIContentsExecutor = nullptr;
    }
    this->cMenuBase::exitMenu();
}

__attribute__((weak)) bool cMenuContentsExecutor::settingScheduleQuestID() {
    DDON_STUB("cMenuContentsExecutor::settingScheduleQuestID")
    return {};
}

inline cMenuContentsExecutor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuContentsExecutor::MyDTI cMenuContentsExecutor::DTI("cMenuContentsExecutor", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuContentsExecutor::MyDTI::newInstance() const {
    return new (16u) cMenuContentsExecutor;
}

const MtDTI& cMenuCreateEntryBoardItem::getDTI() const {
    return cMenuCreateEntryBoardItem::DTI;
}

void cMenuCreateEntryBoardItem::exitMenu() {
    nNet::resetEntryBoardInfo(mBoardInfo);
    this->cMenuBase::exitMenu();
}

inline cMenuCreateEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCreateEntryBoardItem::MyDTI cMenuCreateEntryBoardItem::DTI("cMenuCreateEntryBoardItem", &::cMenuBase::DTI, 416ul, 0u, 0u);

MtObject* cMenuCreateEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuCreateEntryBoardItem;
}

const MtDTI& cMenuEditCommentEntryBoardItem::getDTI() const {
    return cMenuEditCommentEntryBoardItem::DTI;
}

void cMenuEditCommentEntryBoardItem::initEditCommentEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    mpDlTextBox = nullptr;
    setupDialogFlow(0u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuEditCommentEntryBoardItem::moveEditCommentEntryBoardItem() {
    DDON_STUB("cMenuEditCommentEntryBoardItem::moveEditCommentEntryBoardItem")
    return {};
}

void cMenuEditCommentEntryBoardItem::exitMenu() {
    if (mpDlTextBox != nullptr) {
        mpDlTextBox->kill();
        mpDlTextBox = nullptr;
    }
    if (mComment.value != nullptr) {
        if ("" != mComment.ptr()) {
            if (sceAtomicAdd32Relaxed(&mComment.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mComment.value));
            }
            mComment.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

void cMenuEditCommentEntryBoardItem::updatePtr() {
    this->cMenuBase::updatePtr();
    if (mpDlTextBox == nullptr) {
        return;
    }
    if (mpDlTextBox->isEnable()) {
        return;
    }
    mpDlTextBox = nullptr;
}

inline cMenuEditCommentEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditCommentEntryBoardItem::MyDTI cMenuEditCommentEntryBoardItem::DTI("cMenuEditCommentEntryBoardItem", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuEditCommentEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuEditCommentEntryBoardItem;
}

const MtDTI& cMenuEntryBoardInvite::getDTI() const {
    return cMenuEntryBoardInvite::DTI;
}

void cMenuEntryBoardInvite::initEntryBoardInvite(s32 type, u32 characterId, MtString& firstName, MtString& lastName) {
    // Approximate from the ELF
    initMenu();
    mType = type;
    mCharacterId = characterId;
    mFirstName = firstName;
    mLastName = lastName;
    mInviteIndex = 0;
    mMenuRno[0] = 0;
    setupDialogFlow(7u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuEntryBoardInvite::moveEntryBoardInvite() {
    DDON_STUB("cMenuEntryBoardInvite::moveEntryBoardInvite")
    return {};
}

void cMenuEntryBoardInvite::exitMenu() {
    if (mFirstName.value != nullptr) {
        if ("" != mFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mFirstName.value));
            }
            mFirstName.value = nullptr;
        }
    }
    if (mLastName.value != nullptr) {
        if ("" != mLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mLastName.value));
            }
            mLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

inline cMenuEntryBoardInvite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardInvite::MyDTI cMenuEntryBoardInvite::DTI("cMenuEntryBoardInvite", &::cMenuBase::DTI, 208ul, 0u, 0u);

MtObject* cMenuEntryBoardInvite::MyDTI::newInstance() const {
    return new (16u) cMenuEntryBoardInvite;
}

const MtDTI& cMenuEntryBoardItem::getDTI() const {
    return cMenuEntryBoardItem::DTI;
}

__attribute__((weak)) void cMenuEntryBoardItem::initEntryBoardItem(u64 boardId, s32 type, nNet::stEntryBoardItemInfo& info, bool solo) {
    DDON_STUB("cMenuEntryBoardItem::initEntryBoardItem")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuEntryBoardItem::moveEntryBoardItem() {
    DDON_STUB("cMenuEntryBoardItem::moveEntryBoardItem")
    return {};
}

void cMenuEntryBoardItem::exitMenu() {
    mpBoardInfo = nullptr;
    if (mPassword.value != nullptr) {
        if ("" != mPassword.ptr()) {
            if (sceAtomicAdd32Relaxed(&mPassword.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mPassword.value));
            }
            mPassword.value = nullptr;
        }
    }
    if (mComment.value != nullptr) {
        if ("" != mComment.ptr()) {
            if (sceAtomicAdd32Relaxed(&mComment.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mComment.value));
            }
            mComment.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

void cMenuEntryBoardItem::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    // Approximate from the ELF
    s32 t0 = mType;
    pParts->attr = static_cast<u32>(t0 == 1);
    switch (static_cast<unsigned int>(menuId)) {
        case 0:
        {
            if (t0 == 2) {
                if (!mpBoardInfo->isPassword) {
                    pParts->attr = 1;
                }
            }
            break;
        }
        case 3:
        {
            if (t0 == 2) {
                pParts->attr = 1;
            }
            break;
        }
        case 4:
        {
            if (t0 == 2) {
                pParts->attr = 1;
            }
            break;
        }
        case 5:
        {
            if (t0 == 2) {
                pParts->attr = 1;
            }
            break;
        }
        case 7:
        {
            if (t0 == 2) {
                pParts->attr = 1;
            }
            break;
        }
        case 10:
        {
            if (t0 == 1) {
                pParts->attr = 0;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

inline cMenuEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardItem::MyDTI cMenuEntryBoardItem::DTI("cMenuEntryBoardItem", &::cMenuBase::DTI, 272ul, 0u, 0u);

MtObject* cMenuEntryBoardItem::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cMenuEntryBoardItem;
}

const MtDTI& cMenuEntryBoardItemList::getDTI() const {
    return cMenuEntryBoardItemList::DTI;
}

void cMenuEntryBoardItemList::initEntryBoardItemList(u64 boardId, bool solo) {
    initMenu();
    mMenuRno[0] = 0;
    mBoardId = boardId;
    mIsSolo = solo;
    if (sQuestManagerExt::getInstance()->isSaveEntrySearchFilterSave()) {
        sQuestManagerExt::getInstance()->loadEntrySearchFilter(mSearchSetting);
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemListPacket();
        nNet::resetEntryBoardInfo(mBoardInfo);
        mpGUIMenu = registerGUI(uGUIEntryBoard::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
        cMenuSupportList* pList = setupSupportList(100u, 7u, 9u);
        if (pList != nullptr) {
            pList->addBelowMenu(7);
            pList->addBelowMenu(8);
            createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEntryBoardItemListPacket()->m_EntryItemList.mLength);
        }
        setListCursor(getIndexFromMenuId(7));
        mRecruitPos.x = MtVector3::Zero.x;
        mRecruitPos.y = MtVector3::Zero.y;
        mRecruitPos.z = MtVector3::Zero.z;
        mRecruitPos.pad_ = 0.0f;
        mSearchPos.x = MtVector3::Zero.x;
        mSearchPos.y = MtVector3::Zero.y;
    } else {
        mSearchSetting.setDefaultData();
        mSearchSetting.initSearchFilter(5);
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemListPacket();
        nNet::resetEntryBoardInfo(mBoardInfo);
        mpGUIMenu = registerGUI(uGUIEntryBoard::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
        cMenuSupportList* pList = setupSupportList(100u, 7u, 9u);
        if (pList != nullptr) {
            pList->addBelowMenu(7);
            pList->addBelowMenu(8);
            createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEntryBoardItemListPacket()->m_EntryItemList.mLength);
        }
        setListCursor(getIndexFromMenuId(7));
        mRecruitPos.x = MtVector3::Zero.x;
        mRecruitPos.y = MtVector3::Zero.y;
        mRecruitPos.z = MtVector3::Zero.z;
        mRecruitPos.pad_ = 0.0f;
        mSearchPos.x = MtVector3::Zero.x;
        mSearchPos.y = MtVector3::Zero.y;
    }
    mSearchPos.z = MtVector3::Zero.z;
    mSearchPos.pad_ = 0.0f;
    mbJumpMemberList = false;
    mbReturnList = false;
    mBeforeSearch = true;
    mbEnableCtrl = true;
}

__attribute__((weak)) nMenu::MENU_RET cMenuEntryBoardItemList::moveEntryBoardItemList() {
    DDON_STUB("cMenuEntryBoardItemList::moveEntryBoardItemList")
    return {};
}

void cMenuEntryBoardItemList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemListPacket();
    nNet::resetEntryBoardInfo(mBoardInfo);
    this->cMenuBase::exitMenu();
}

void cMenuEntryBoardItemList::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId == 8) {
        return;
    }
    if (menuId == 7) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
            pParts->attr = 1;
            pParts->param = 1;
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
            pParts->attr = 1;
            pParts->param = 2;
        } else {
            uGUIBase* t0 = mpGUIMenu;
            if (t0 != nullptr) {
                if (!static_cast<uGUIEntryBoard*>(t0)->isItemEnable(static_cast<u32>(getIndexFromMenuId(menuId)))) {
                    pParts->attr = 1;
                    pParts->param = 3;
                }
            }
        }
    }
}

inline cMenuEntryBoardItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardItemList::MyDTI cMenuEntryBoardItemList::DTI("cMenuEntryBoardItemList", &::cMenuBase::DTI, 768ul, 0u, 0u);

MtObject* cMenuEntryBoardItemList::MyDTI::newInstance() const {
    return new (16u) cMenuEntryBoardItemList;
}

const MtDTI& cMenuEntryBoardMember::getDTI() const {
    return cMenuEntryBoardMember::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuEntryBoardMember::moveEntryBoardMember() {
    DDON_STUB("cMenuEntryBoardMember::moveEntryBoardMember")
    return {};
}

void cMenuEntryBoardMember::exitMenu() {
    this->cMenuBase::exitMenu();
}

void cMenuEntryBoardMember::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId != 0) {
        return;
    }
    pParts->attr = 1;
}

inline cMenuEntryBoardMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardMember::MyDTI cMenuEntryBoardMember::DTI("cMenuEntryBoardMember", &::cMenuBase::DTI, 248ul, 0u, 0u);

MtObject* cMenuEntryBoardMember::MyDTI::newInstance() const {
    return new (16u) cMenuEntryBoardMember;
}

const MtDTI& cMenuEntryBoardRecruit::getDTI() const {
    return cMenuEntryBoardRecruit::DTI;
}

void cMenuEntryBoardRecruit::initEntryBoardRecruit(MtTypedArray<CDataEntryRecruitData>& RecruitList, u32 num, s32 start) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mNum = (num <= 10u) ? num : 10u;
    mpDstRecruitData = &RecruitList;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyEntryRecruitList(mRecruitData, RecruitList);
    setupSupportMenu(13u, false, true);
    if (mNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            addMenuList(static_cast<s32>(i0_3));
            if ((i0_3 + 1u) < mNum) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    addMenuList(11);
    addMenuList(12);
    uGUIBase* t0 = registerGUI(uGUIEntryBoardPopRecruit::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
    if ((mpGUIMenu = t0) != nullptr) {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4700) = 0;
        static_cast<uGUIEntryBoardPopRecruit*>(t0)->clearCtrl();
        if (mpGUIMenu == nullptr) {
            mpRefGUI->setGUIMove(false);
        } else {
            mpGUIMenu->setGUIMove(false);
        }
    } else {
        mpRefGUI->setGUIMove(false);
    }
    mStartIndex = start;
}

__attribute__((weak)) nMenu::MENU_RET cMenuEntryBoardRecruit::moveEntryBoardRecruit() {
    DDON_STUB("cMenuEntryBoardRecruit::moveEntryBoardRecruit")
    return {};
}

__attribute__((weak)) void cMenuEntryBoardRecruit::refreshEntryBoardRecruit(MtTypedArray<CDataEntryRecruitData>& RecruitList, s32 start) {
    DDON_STUB("cMenuEntryBoardRecruit::refreshEntryBoardRecruit")
    /* stub */
}

void cMenuEntryBoardRecruit::exitMenu() {
    // Approximate from the ELF
    if (mRecruitData.mLength != 0) {
        u32 v0_0 = mRecruitData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mRecruitData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mRecruitData.mpArray[i0_3];
                v1_0 = mRecruitData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRecruitData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecruitData.mpArray));
    }
    mRecruitData.mpArray = nullptr;
    mRecruitData.mBufsiz = 0;
    mRecruitData.mLength = 0;
    this->cMenuBase::exitMenu();
}

void cMenuEntryBoardRecruit::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId != 0) {
        return;
    }
    pParts->attr = 1;
}

inline cMenuEntryBoardRecruit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardRecruit::MyDTI cMenuEntryBoardRecruit::DTI("cMenuEntryBoardRecruit", &::cMenuBase::DTI, 232ul, 0u, 0u);

MtObject* cMenuEntryBoardRecruit::MyDTI::newInstance() const {
    return new (16u) cMenuEntryBoardRecruit;
}

const MtDTI& cMenuExtendEntryBoardItem::getDTI() const {
    return cMenuExtendEntryBoardItem::DTI;
}

void cMenuExtendEntryBoardItem::initExtendEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuExtendEntryBoardItem::moveExtendEntryBoardItem() {
    moveMenu();
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] == 1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[402] != sNetworkExt::NET_STAT_SUCCESS) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[402] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 2;
                }
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_SUCCESS;
            }
        } else {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->extendEntryBoardItem();
            }
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_CONTINUE;
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    }
}

inline cMenuExtendEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuExtendEntryBoardItem::MyDTI cMenuExtendEntryBoardItem::DTI("cMenuExtendEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuExtendEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuExtendEntryBoardItem;
}

const MtDTI& cMenuGetEntryBoardItem::getDTI() const {
    return cMenuGetEntryBoardItem::DTI;
}

void cMenuGetEntryBoardItem::initGetEntryBoardItem(u64 boardId, u32 entryId, nNet::stEntryBoardItemInfo* pDstInfo, bool serverIn) {
        initMenu();
        mMenuRno[0] = 0;
        mBoardId = boardId;
        mServerIn = serverIn;
        if (boardId != 0) {
            mpBoardInfo = pDstInfo;
            mEntryId = entryId;
        } else {
            mpBoardInfo = nullptr;
            mEntryId = 0;
        }
}

__attribute__((weak)) nMenu::MENU_RET cMenuGetEntryBoardItem::moveGetEntryBoardItem() {
    DDON_STUB("cMenuGetEntryBoardItem::moveGetEntryBoardItem")
    return {};
}

void cMenuGetEntryBoardItem::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemInfoPacket();
    this->cMenuBase::exitMenu();
}

inline cMenuGetEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetEntryBoardItem::MyDTI cMenuGetEntryBoardItem::DTI("cMenuGetEntryBoardItem", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuGetEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuGetEntryBoardItem;
}

const MtDTI& cMenuInviteEntryBoardItem::getDTI() const {
    return cMenuInviteEntryBoardItem::DTI;
}

void cMenuInviteEntryBoardItem::initInviteEntryBoardItem(nNet::stEntryBoardItemInfo* pDstInfo) {
    // Approximate from the ELF
    initMenu();
    mpBoardInfo = pDstInfo;
    mIsJumpMemberList = false;
    mIsActiveOld = false;
    mBoardId = static_cast<sNetworkExt*>(sNetwork::getInstance())->mSaveEntryInvitedInfo.mEntryBoardId;
    mEntryId = static_cast<sNetworkExt*>(sNetwork::getInstance())->mSaveEntryInvitedInfo.mEntryId;
    uGUIBase* t0 = registerGUI(uGUIMissionInfo::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
    if ((mpGUIMenu = t0) != nullptr) {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 5245) = 1;
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 5260) = 1;
    }
    setGUIWindowActive(false);
    mMenuRno[0] = 0;
}

__attribute__((weak)) nMenu::MENU_RET cMenuInviteEntryBoardItem::moveInviteEntryBoardItem() {
    DDON_STUB("cMenuInviteEntryBoardItem::moveInviteEntryBoardItem")
    return {};
}

void cMenuInviteEntryBoardItem::exitMenu() {
    this->cMenuBase::exitMenu();
}

inline cMenuInviteEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuInviteEntryBoardItem::MyDTI cMenuInviteEntryBoardItem::DTI("cMenuInviteEntryBoardItem", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuInviteEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuInviteEntryBoardItem;
}

const MtDTI& cMenuJoinEntryBoardItem::getDTI() const {
    return cMenuJoinEntryBoardItem::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuJoinEntryBoardItem::moveJoinEntryBoardItem() {
    DDON_STUB("cMenuJoinEntryBoardItem::moveJoinEntryBoardItem")
    return {};
}

void cMenuJoinEntryBoardItem::exitMenu() {
    if (mPassword.value != nullptr) {
        if ("" != mPassword.ptr()) {
            if (sceAtomicAdd32Relaxed(&mPassword.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mPassword.value));
            }
            mPassword.value = nullptr;
        }
    }
    if (mpDlTextBox != nullptr) {
        mpDlTextBox->kill();
        mpDlTextBox = nullptr;
    }
    this->cMenuBase::exitMenu();
}

void cMenuJoinEntryBoardItem::updatePtr() {
    this->cMenuBase::updatePtr();
    if (mpDlTextBox == nullptr) {
        return;
    }
    if (mpDlTextBox->isEnable()) {
        return;
    }
    mpDlTextBox = nullptr;
}

inline cMenuJoinEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuJoinEntryBoardItem::MyDTI cMenuJoinEntryBoardItem::DTI("cMenuJoinEntryBoardItem", &::cMenuBase::DTI, 208ul, 0u, 0u);

MtObject* cMenuJoinEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuJoinEntryBoardItem;
}

const MtDTI& cMenuLeaveEntryBoardItem::getDTI() const {
    return cMenuLeaveEntryBoardItem::DTI;
}

void cMenuLeaveEntryBoardItem::initLeaveEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(3u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuLeaveEntryBoardItem::moveLeaveEntryBoardItem() {
    DDON_STUB("cMenuLeaveEntryBoardItem::moveLeaveEntryBoardItem")
    return {};
}

void cMenuLeaveEntryBoardItem::exitMenu() {
    if (mBoardTitle.value != nullptr) {
        if ("" != mBoardTitle.ptr()) {
            if (sceAtomicAdd32Relaxed(&mBoardTitle.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mBoardTitle.value));
            }
            mBoardTitle.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

inline cMenuLeaveEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuLeaveEntryBoardItem::MyDTI cMenuLeaveEntryBoardItem::DTI("cMenuLeaveEntryBoardItem", &::cMenuBase::DTI, 184ul, 0u, 0u);

MtObject* cMenuLeaveEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuLeaveEntryBoardItem;
}

const MtDTI& cMenuReadyEntryBoardItem::getDTI() const {
    return cMenuReadyEntryBoardItem::DTI;
}

void cMenuReadyEntryBoardItem::initReadyEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuReadyEntryBoardItem::moveReadyEntryBoardItem() {
    moveMenu();
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] != 1) {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->readyEntryBoardItem();
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[400] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 2;
                } else {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[400] == sNetworkExt::NET_STAT_SUCCESS) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryBoardReady = true;
                        return nMenu::MENU_RET_SUCCESS;
                    }
                }
            }
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[400] == sNetworkExt::NET_STAT_ERROR) {
                mMenuRno[0] = 2;
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[400] == sNetworkExt::NET_STAT_SUCCESS) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryBoardReady = true;
                    return nMenu::MENU_RET_SUCCESS;
                }
            }
        }
        return nMenu::MENU_RET_CONTINUE;
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_CONTINUE;
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    }
}

inline cMenuReadyEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuReadyEntryBoardItem::MyDTI cMenuReadyEntryBoardItem::DTI("cMenuReadyEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuReadyEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuReadyEntryBoardItem;
}

const MtDTI& cMenuRecreateEntryBoardItem::getDTI() const {
    return cMenuRecreateEntryBoardItem::DTI;
}

void cMenuRecreateEntryBoardItem::initRecreateEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuRecreateEntryBoardItem::moveRecreateEntryBoardItem() {
    // Approximate from the ELF
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 194u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->recreateEntryBoardItem();
                        getDialogFlow()->setComWait(395);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 57u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_ERROR:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t1 = getDialogFlow();
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 194u);
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->recreateEntryBoardItem();
                    getDialogFlow()->setComWait(395);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                cMenuDialogFlow* t4 = getDialogFlow();
                t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 57u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_EXIT:
            {
                return nMenu::MENU_RET_EXIT;
            }
            case cMenuDialogFlow::RET_DLG_ERROR:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            case cMenuDialogFlow::RET_DLG_NULL:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            default:
            {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    }
}

inline cMenuRecreateEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuRecreateEntryBoardItem::MyDTI cMenuRecreateEntryBoardItem::DTI("cMenuRecreateEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuRecreateEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuRecreateEntryBoardItem;
}

const MtDTI& cMenuReleasePassEntryBoardItem::getDTI() const {
    return cMenuReleasePassEntryBoardItem::DTI;
}

void cMenuReleasePassEntryBoardItem::initReleasePassEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuReleasePassEntryBoardItem::moveReleasePassEntryBoardItem() {
    // Approximate from the ELF
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 402u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->releaseEntryBoardItemPassword();
                        getDialogFlow()->setComWait(404);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 403u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_ERROR:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t1 = getDialogFlow();
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 402u);
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->releaseEntryBoardItemPassword();
                    getDialogFlow()->setComWait(404);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                cMenuDialogFlow* t4 = getDialogFlow();
                t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 403u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_EXIT:
            {
                return nMenu::MENU_RET_EXIT;
            }
            case cMenuDialogFlow::RET_DLG_ERROR:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            case cMenuDialogFlow::RET_DLG_NULL:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            default:
            {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    }
}

void cMenuReleasePassEntryBoardItem::exitMenu() {
    this->cMenuBase::exitMenu();
}

inline cMenuReleasePassEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuReleasePassEntryBoardItem::MyDTI cMenuReleasePassEntryBoardItem::DTI("cMenuReleasePassEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuReleasePassEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuReleasePassEntryBoardItem;
}

const MtDTI& cMenuStartEntryBoardItem::getDTI() const {
    return cMenuStartEntryBoardItem::DTI;
}

void cMenuStartEntryBoardItem::initStartEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuStartEntryBoardItem::moveStartEntryBoardItem() {
    // Approximate from the ELF
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 63u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startEntryBoardItem();
                        getDialogFlow()->setComWait(401);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    return nMenu::MENU_RET_SUCCESS;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t1 = getDialogFlow();
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 63u);
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startEntryBoardItem();
                    getDialogFlow()->setComWait(401);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                return nMenu::MENU_RET_SUCCESS;
            }
            case cMenuDialogFlow::RET_DLG_EXIT:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            case cMenuDialogFlow::RET_DLG_NULL:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            default:
            {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    }
}

inline cMenuStartEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuStartEntryBoardItem::MyDTI cMenuStartEntryBoardItem::DTI("cMenuStartEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuStartEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuStartEntryBoardItem;
}

template MtTypedArray<CDataEntryRecruitData>::~MtTypedArray();

template MtTypedArray<CDataEntryRecruitJob>::~MtTypedArray();

