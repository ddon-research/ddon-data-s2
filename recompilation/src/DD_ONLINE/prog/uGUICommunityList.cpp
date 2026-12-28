// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUICommunityList.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMenu.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUICommunityList::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList(0u, 15u, 0u, false);
}

void* uGUICommunityList::operator new(size_t sz, u32 align) {
    return uGUICommunityList::getAllocator()->memAlloc(sz, align, uGUICommunityList::DTI.getID());
}

MtObject* uGUICommunityList::cScrollDispList::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cScrollDispList;
}

MtObject* uGUICommunityList::cScrollItemList::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cScrollItemList;
}

MtObject* uGUICommunityList::cTabDataInData::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cTabDataInData;
}

MtObject* uGUICommunityList::cTabData::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cTabData;
}

MtObject* uGUICommunityList::cTabDataFriendList::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cTabDataFriendList;
}

MtObject* uGUICommunityList::cTabDataActiveList::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cTabDataActiveList;
}

MtObject* uGUICommunityList::cTabDataNearPlayerList::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cTabDataNearPlayerList;
}

MtObject* uGUICommunityList::cTabDataBlackList::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cTabDataBlackList;
}

void uGUICommunityList::cTabDataFriendList::init() {
    mpOwner->initScrollList(static_cast<cTabData*>(this));
}

void uGUICommunityList::cTabData::init() {
}

nMenu::MENU_RET uGUICommunityList::cTabDataFriendList::move() {
    mScrollList.uGUIBase::cScrollList::update(getOwner()->getDeltaTime());
    if (mScrollList.mInfoArray.mLength == 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getOwner()->getBasePointerPriority());
    }
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuActiveList));
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuRecentList));
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuBlackList));
    return (sMenu::mpInstance)->mMenuFriendList.cMenuFriendList::moveFriendList();
}

nMenu::MENU_RET uGUICommunityList::cTabData::move() {
    mScrollList.uGUIBase::cScrollList::update(getOwner()->getDeltaTime());
    if (mScrollList.mInfoArray.mLength == 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getOwner()->getBasePointerPriority());
    }
    return nMenu::MENU_RET_CONTINUE;
}

void uGUICommunityList::cTabDataFriendList::setInDataParam(uGUICommunityList::cTabDataInData* pInData, s32 listType, u32 listIndex) {
    if (pInData == nullptr) {
        return;
    }
    pInData->clearData();
    CFriendInfo* pFriendInfo = nullptr;
    CCharacterListElement* pCharListElem = nullptr;
    switch (listType) {
        case cMenuFriendList::LIST_TYPE_APPLYING:
            pCharListElem = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getApplyingFriendListRef()[listIndex];
            pInData->mDispPattern = uGUICommunityList::cTabDataInData::APPLY;
            break;
        case cMenuFriendList::LIST_TYPE_APPROVING:
            pCharListElem = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getApprovingFriendListRef()[listIndex];
            pInData->mDispPattern = uGUICommunityList::cTabDataInData::CONFIRM;
            break;
        default:
            pFriendInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFriendListRef()[listIndex];
            if (pFriendInfo != nullptr) {
                pCharListElem = &pFriendInfo->m_CharacterListElement;
                pInData->mDispPattern = uGUICommunityList::cTabDataInData::DEFAULT;
            }
            break;
    }
    if (pCharListElem == nullptr) {
        return;
    }
    pInData->mIsDisable = getOwner()->isExclude(pCharListElem->m_BaseInfo.m_unCharacterID);
    {
        MtString charName;
        cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, pCharListElem->m_BaseInfo.m_CharacterName.m_wstrFirstName.ptr(),
            pCharListElem->m_BaseInfo.m_CharacterName.m_wstrLastName.ptr(), nullptr);
        snprintf(pInData->mpName, uGUICommunityList::cTabDataInData::STR_MAX_LENGTH, "%s", charName.ptr());
    }
    pInData->mJob = pCharListElem->m_CurrentJobInfo.m_ucJob;
    pInData->mLv = pCharListElem->m_CurrentJobInfo.m_ucLv;
    pInData->mServer = static_cast<u8>(pCharListElem->m_usServerID);
    pInData->mLobby = 0;
    setComment(pInData->mpComment, pCharListElem->m_wstrMatchingPlofile.ptr());
    snprintf(pInData->mpUnion, uGUICommunityList::cTabDataInData::STR_MAX_LENGTH, "%s", pCharListElem->m_BaseInfo.m_wstrClanName.ptr());
    if (pFriendInfo != nullptr) {
        pInData->mIsFavorite = pFriendInfo->m_bFavorite;
    } else {
        pInData->mIsFavorite = false;
    }
    pInData->mOnlineStatus = pCharListElem->m_ucOnlineStatus;
}

void uGUICommunityList::cTabDataFriendList::setNoListMessage() {
    u32 t0 = mScrollList.mInfoArray.mLength;
    cGUIInstance* t1 = getOwner()->getInstance(295u, false);
    if (t0 != 0) {
        if (t1 != nullptr) {
            t1->setVisible(false);
        }
    } else {
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 16u), 0u, false);
        } else {
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 16u), 0u, false);
        }
    }
}

void uGUICommunityList::cTabDataActiveList::init() {
    mpOwner->initScrollList(static_cast<cTabData*>(this));
}

void uGUICommunityList::cTabDataActiveList::setInDataParam(uGUICommunityList::cTabDataInData* pInData, s32 listType, u32 listIndex) {
    if (pInData == nullptr) {
        return;
    }
    pInData->clearData();
    const CClanMemberInfo* pInfoClan = nullptr;
    const CFriendInfo* pFriendInfo = nullptr;
    const CCharacterListElement* pCharListElem = nullptr;
    switch (listType) {
        case cMenuActiveList::LIST_TYPE_CLAN:
            pInfoClan = static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanMemberListRef()[listIndex];
            if (pInfoClan != nullptr) {
                pCharListElem = &pInfoClan->m_CharacterListElement;
                pInData->mAddInfo = uGUICommunityList::cTabDataInData::INFO_CLAN;
                pFriendInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFriendInfoCharId(pCharListElem->m_BaseInfo.m_unCharacterID);
            }
            break;
        case cMenuActiveList::LIST_TYPE_FRIEND:
            pFriendInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFriendListRef()[listIndex];
            if (pFriendInfo != nullptr) {
                pCharListElem = &pFriendInfo->m_CharacterListElement;
                pInData->mAddInfo = uGUICommunityList::cTabDataInData::INFO_FRIEND;
            }
            break;
    }
    if (pCharListElem == nullptr) {
        return;
    }
    pInData->mIsDisable = getOwner()->isExclude(pCharListElem->m_BaseInfo.m_unCharacterID);
    {
        MtString charName;
        cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, pCharListElem->m_BaseInfo.m_CharacterName.m_wstrFirstName.ptr(),
            pCharListElem->m_BaseInfo.m_CharacterName.m_wstrLastName.ptr(), nullptr);
        snprintf(pInData->mpName, uGUICommunityList::cTabDataInData::STR_MAX_LENGTH, "%s", charName.ptr());
    }
    pInData->mJob = pCharListElem->m_CurrentJobInfo.m_ucJob;
    pInData->mLv = pCharListElem->m_CurrentJobInfo.m_ucLv;
    pInData->mServer = static_cast<u8>(pCharListElem->m_usServerID);
    pInData->mLobby = 0;
    setComment(pInData->mpComment, pCharListElem->m_wstrMatchingPlofile.ptr());
    snprintf(pInData->mpUnion, uGUICommunityList::cTabDataInData::STR_MAX_LENGTH, "%s", pCharListElem->m_BaseInfo.m_wstrClanName.ptr());
    if (pFriendInfo != nullptr) {
        pInData->mIsFavorite = pFriendInfo->m_bFavorite;
    } else {
        pInData->mIsFavorite = false;
    }
    pInData->mOnlineStatus = pCharListElem->m_ucOnlineStatus;
}

nMenu::MENU_RET uGUICommunityList::cTabDataActiveList::move() {
    mScrollList.uGUIBase::cScrollList::update(getOwner()->getDeltaTime());
    if (mScrollList.mInfoArray.mLength == 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getOwner()->getBasePointerPriority());
    }
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuFriendList));
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuRecentList));
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuBlackList));
    return (sMenu::mpInstance)->mMenuActiveList.cMenuActiveList::moveActiveList();
}

void uGUICommunityList::cTabDataActiveList::setNoListMessage() {
    u32 t0 = mScrollList.mInfoArray.mLength;
    cGUIInstance* t1 = getOwner()->getInstance(295u, false);
    if (t0 != 0) {
        if (t1 != nullptr) {
            t1->setVisible(false);
        }
    } else {
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 17u), 0u, false);
        } else {
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 17u), 0u, false);
        }
    }
}

void uGUICommunityList::cTabDataActiveList::updateScrollList() {
    if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuActiveList), false)) {
        sMenu::getInstance()->mMenuActiveList.createSortList(false);
    }
    mpOwner->updateScrollList(static_cast<cTabData*>(this));
}

void uGUICommunityList::cTabData::updateScrollList() {
    mpOwner->updateScrollList(this);
}

void uGUICommunityList::cTabDataNearPlayerList::init() {
    mpOwner->initScrollList(static_cast<cTabData*>(this));
}

nMenu::MENU_RET uGUICommunityList::cTabDataNearPlayerList::move() {
    mScrollList.uGUIBase::cScrollList::update(getOwner()->getDeltaTime());
    if (mScrollList.mInfoArray.mLength == 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getOwner()->getBasePointerPriority());
    }
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuFriendList));
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuActiveList));
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuBlackList));
    return (sMenu::mpInstance)->mMenuRecentList.cMenuRecentList::moveRecentList();
}

void uGUICommunityList::cTabDataNearPlayerList::linkInstancePointer(u32 DataPos, cGUIInstNull* pInst) {
    if (DataPos <= 15u) {
        static_cast<uGUICommunityList::cTabDataInData*>(mDataArray.mpArray[DataPos])->setInstancePointer(pInst);
    }
}

void uGUICommunityList::cTabDataInData::setInstancePointer(cGUIInstNull* pInst) {
    mpInst = pInst;
    if (pInst->mDuplicateId != 0xFFFFFFFFu) {
        mpInstMesList00 = pInst->getDuplicateInstanceFromId(11u);
        mpInstFixIcon = pInst->getDuplicateInstanceFromId(294u);
        mpObjMouseOver = mpOwner->getObjectFromId(mpInstMesList00, 41u);
        cGUIObject* t0 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
        if (t0 != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296)) & 247;
        }
    } else {
        mpInstMesList00 = pInst->getInstanceFromId(11u);
        mpInstFixIcon = pInst->getInstanceFromId(294u);
        mpObjMouseOver = mpOwner->getObjectFromId(mpInstMesList00, 41u);
        cGUIObject* t0 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
        if (t0 != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296)) & 247;
        }
    }
}

void uGUICommunityList::cTabDataNearPlayerList::setInDataParam(uGUICommunityList::cTabDataInData* pInData, s32 listType, u32 listIndex) {
    if (pInData == nullptr) {
        return;
    }
    pInData->clearData();
    const CharacterListElementVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecentListRef();
    const CCharacterListElement* pCharListElem = list[listIndex];
    if (pCharListElem == nullptr) {
        return;
    }
    const CFriendInfo* pFriendInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFriendInfoCharId(pCharListElem->m_BaseInfo.m_unCharacterID);
    pInData->mIsDisable = getOwner()->isExclude(pCharListElem->m_BaseInfo.m_unCharacterID);
    pInData->mDispPattern = uGUICommunityList::cTabDataInData::DEFAULT;
    {
        MtString charName;
        cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, pCharListElem->m_BaseInfo.m_CharacterName.m_wstrFirstName.ptr(),
            pCharListElem->m_BaseInfo.m_CharacterName.m_wstrLastName.ptr(), nullptr);
        snprintf(pInData->mpName, uGUICommunityList::cTabDataInData::STR_MAX_LENGTH, "%s", charName.ptr());
    }
    pInData->mJob = pCharListElem->m_CurrentJobInfo.m_ucJob;
    pInData->mLv = pCharListElem->m_CurrentJobInfo.m_ucLv;
    pInData->mServer = static_cast<u8>(pCharListElem->m_usServerID);
    pInData->mLobby = 0;
    setComment(pInData->mpComment, pCharListElem->m_wstrMatchingPlofile.ptr());
    snprintf(pInData->mpUnion, uGUICommunityList::cTabDataInData::STR_MAX_LENGTH, "%s", pCharListElem->m_BaseInfo.m_wstrClanName.ptr());
    pInData->mIsFavorite = false;
    if (pFriendInfo != nullptr) {
        pInData->mIsFavorite = pFriendInfo->m_bFavorite;
    } else {
        pInData->mIsFavorite = false;
    }
    pInData->mOnlineStatus = pCharListElem->m_ucOnlineStatus;
}

void uGUICommunityList::cTabDataNearPlayerList::setNoListMessage() {
    u32 t0 = mScrollList.mInfoArray.mLength;
    cGUIInstance* t1 = getOwner()->getInstance(295u, false);
    if (t0 != 0) {
        if (t1 != nullptr) {
            t1->setVisible(false);
        }
    } else {
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 18u), 0u, false);
        } else {
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 18u), 0u, false);
        }
    }
}

void uGUICommunityList::cTabDataBlackList::init() {
    mpOwner->initScrollList(static_cast<cTabData*>(this));
}

nMenu::MENU_RET uGUICommunityList::cTabDataBlackList::move() {
    mScrollList.uGUIBase::cScrollList::update(getOwner()->getDeltaTime());
    if (mScrollList.mInfoArray.mLength == 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getOwner()->getBasePointerPriority());
    }
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuFriendList));
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuActiveList));
    sMenu::getInstance()->updateMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuRecentList));
    return (sMenu::mpInstance)->mMenuBlackList.cMenuBlackList::moveBlackList();
}

void uGUICommunityList::cTabDataBlackList::linkInstancePointer(u32 DataPos, cGUIInstNull* pInst) {
    if (DataPos <= 15u) {
        static_cast<uGUICommunityList::cTabDataInData*>(mDataArray.mpArray[DataPos])->setInstancePointer(pInst);
    }
}

void uGUICommunityList::cTabDataBlackList::setInDataParam(uGUICommunityList::cTabDataInData* pInData, s32 listType, u32 listIndex) {
    if (pInData == nullptr) {
        return;
    }
    pInData->clearData();
    const CommunityCharacterBaseInfoVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBlackListRef();
    const CCommunityCharacterBaseInfo* pInfo = list[listIndex];
    if (pInfo == nullptr) {
        return;
    }
    pInData->mIsDisable = getOwner()->isExclude(pInfo->m_unCharacterID);
    pInData->mDispPattern = uGUICommunityList::cTabDataInData::DEFAULT;
    {
        MtString charName;
        cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, pInfo->m_CharacterName.m_wstrFirstName.ptr(),
            pInfo->m_CharacterName.m_wstrLastName.ptr(), nullptr);
        snprintf(pInData->mpName, uGUICommunityList::cTabDataInData::STR_MAX_LENGTH, "%s", charName.ptr());
    }
    pInData->mJob = 0;
    pInData->mLv = 0;
    pInData->mServer = 0;
    pInData->mLobby = 0;
    snprintf(pInData->mpComment, uGUICommunityList::cTabDataInData::STR_MAX_LENGTH, "");
    snprintf(pInData->mpUnion, uGUICommunityList::cTabDataInData::STR_MAX_LENGTH, "");
    pInData->mIsFavorite = false;
    pInData->mOnlineStatus = nCharacter::ONLINE_STATUS_NONE;
}

void uGUICommunityList::cTabDataBlackList::setNoListMessage() {
    u32 t0 = mScrollList.mInfoArray.mLength;
    cGUIInstance* t1 = getOwner()->getInstance(295u, false);
    if (t0 != 0) {
        if (t1 != nullptr) {
            t1->setVisible(false);
        }
    } else {
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 19u), 0u, false);
        } else {
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 19u), 0u, false);
        }
    }
}

void uGUICommunityList::cTabDataInData::reflectMessage() {
    bool isVisibleNullList00 = false;
    MT_CHAR lvName[256] = {};
    MT_CHAR lobbyName[256] = {};
    cGUIInstance* pInstJobIcon = getInstancePointer(mpInst, 217);
    cGUIInstance* pInstCommentIcon = getInstancePointer(mpInst, 293);
    cGUIUtility::setVisible(pInstCommentIcon, false);
    if (mDispPattern != 3) {
        if (mLv != 0) {
            snprintf(lvName, sizeof(lvName), "%d", mLv);
            if (mServer != 0) {
                MtStringEx<32> lobbyStr;
                snprintf(lobbyName, sizeof(lobbyName), "%s", cGUIUtility::getServerLobbyStr(lobbyStr, mServer, mLobby, mOnlineStatus));
            } else {
                snprintf(lobbyName, sizeof(lobbyName), "");
            }
        } else {
            snprintf(lvName, sizeof(lvName), "");
            snprintf(lobbyName, sizeof(lobbyName), "");
        }
        mpOwner->setObjectMessage(mpOwner->getObjectFromId(mpInstMesList00, 2), mpName, 0, false);
        mpOwner->setObjectMessage(mpOwner->getObjectFromId(mpInstMesList00, 11), lvName, 0, false);
        mpOwner->setObjectMessage(mpOwner->getObjectFromId(mpInstMesList00, 23), lobbyName, 0, false);
        mpOwner->setObjectMessage(mpOwner->getObjectFromId(mpInstMesList00, 40), mpComment, 0, false);
        mpOwner->setObjectMessage(mpOwner->getObjectFromId(mpInstMesList00, 26), mpUnion, 0, false);
        switch (mAddInfo) {
            case 0:
                cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 38), false);
                break;
            case 2:
                mpOwner->setObjectMessageColor(mpOwner->getObjectFromId(mpInstMesList00, 38), getGMDMessage(2), MtColor(160, 120, 70), 0, false);
                cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 38), true);
                break;
            case 1:
                mpOwner->setObjectMessageColor(mpOwner->getObjectFromId(mpInstMesList00, 38), getGMDMessage(1), MtColor(130, 150, 75), 0, false);
                cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 38), true);
                break;
        }
        cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 11), false);
        cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 23), false);
        cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 26), false);
        cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 40), false);
        cGUIUtility::setVisible(pInstJobIcon, false);
        if (mpComment[0] != '\0') {
            cGUIUtility::setVisible(pInstCommentIcon, true);
        }
        if (mDispPattern == 1) {
            mpOwner->setObjectMessage(mpOwner->getObjectFromId(mpInstMesList00, 37), getGMDMessage(4), 0, false);
        } else if (mDispPattern == 2) {
            mpOwner->setObjectMessage(mpOwner->getObjectFromId(mpInstMesList00, 37), getGMDMessage(5), 0, false);
        } else {
            if (mLv != 0) {
                cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 11), true);
                cGUIUtility::setVisible(pInstJobIcon, true);
                cGUIUtility::setCurrentFrame(static_cast<cGUIInstAnimation*>(pInstJobIcon), mJob - 1, true);
            }
            mpOwner->setObjectMessage(mpOwner->getObjectFromId(mpInstMesList00, 37), "", 0, false);
        }
        switchCommentUnion(mpOwner->mDispMode);
        isVisibleNullList00 = true;
    }
    cGUIInstance* pInst = getInstancePointer(mpInst, 213);
    cGUIUtility::setVisible(pInst, isVisibleNullList00);
}

void uGUICommunityList::cTabDataInData::switchCommentUnion(bool IsComment) {
    if (mpInstMesList00 == nullptr) {
        return;
    }
    if (mDispPattern == APPLY || mDispPattern == CONFIRM) {
        cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 40), IsComment);
    } else {
        if (mLv != 0) {
            cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 23), !IsComment);
        }
        cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 26), !IsComment);
        cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 40), IsComment);
        if (mAddInfo == INFO_FRIEND || mAddInfo == INFO_CLAN) {
            cGUIUtility::setVisible(mpOwner->getObjectFromId(mpInstMesList00, 38), !IsComment);
        }
    }
}

void uGUICommunityList::cTabDataInData::reflectIcon() {
    if (mpInst->mDuplicateId != 0xFFFFFFFFu) {
        cGUIInstance* t0 = mpInst->getDuplicateInstanceFromId(227u);
        if (t0 != nullptr) {
            t0->setVisible(mIsFavorite);
        }
        mOnlineStatusIcon.setOnlineStatus(mOnlineStatus);
    } else {
        cGUIInstance* t1 = mpInst->getInstanceFromId(227u);
        if (t1 != nullptr) {
            t1->setVisible(mIsFavorite);
        }
        mOnlineStatusIcon.setOnlineStatus(mOnlineStatus);
    }
}

void uGUICommunityList::initScrollList(uGUICommunityList::cTabData* pTabData) {
    pTabData->mScrollList.clearInfo();
    cGUIInstance* pInstScrollBar = getInstance(194, false);
    cGUIInstance* pInstNullScroll = getInstance(17, false);
    cGUIObject* pObjWheelArea = getObjectFromId(15, 2);
    pTabData->mScrollList.mpOwner = this;
    pTabData->mScrollList.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUICommunityList::updateScrollListDisp);
    pTabData->mScrollList.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUICommunityList::updateScrollListHide);
    pTabData->mScrollList.cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (u32 idx = 0; idx < pTabData->getDispDataNum(); idx++) {
        cTabDataInData* pData = pTabData->getDataArray(idx);
        pTabData->mScrollDispList[idx].mpInData = pData;
        pTabData->mScrollDispList[idx].mpInstance = pData->mpInst;
        pTabData->mScrollDispList[idx].mpInstMouseCollision = pData->mpInstMesList00;
        pTabData->mScrollDispList[idx].mpObjMouseCollision = pData->mpObjMouseOver;
        pTabData->mScrollDispList[idx].setFocusInstance(
            static_cast<cGUIInstAnimation*>(pData->mpInstMesList00),
            1000012,
            4,
            5,
            7);
        pTabData->mScrollList.addItem(&pTabData->mScrollDispList[idx]);
    }
    const MtFloat2 Rect(static_cast<f32>(pTabData->getCursorXSize()), 24.0f);
    pTabData->mScrollList.setupCursor(getInstance(226, false), Rect, 0.0f);
    pTabData->mScrollList.setDecideEventSMenu();
    pTabData->mScrollList.setSeqChangeCallSetupFunc(true);
}

void uGUICommunityList::updateScrollList(uGUICommunityList::cTabData* pTabData) {
    s32 oldPos = pTabData->mScrollList.getCurrentPos();
    f32 oldSliderPos = pTabData->mScrollList.getSliderPos();
    
    pTabData->mScrollList.clearInfo();
    
    u32 top = 0;
    for (u32 idx = 0; idx < pTabData->getListCount(); ++idx) {
        cScrollItemList* plist = new (16u) cScrollItemList(
            static_cast<f32>(top),
            static_cast<f32>(top + 24),
            pTabData->getListIndex(idx),
            pTabData->getListType(idx));
        top += 24;
        pTabData->mScrollList.addInfo(plist);
    }
    
    cGUIObjPolygon* ppoly = nullptr;
    f32 bar_length = 100.0f;
    f32 visible_top = 0.0f;
    f32 visible_bottom = 100.0f;
    getCastObject(ppoly, 15u, 2u);
    if (ppoly != nullptr) {
        bar_length = ppoly->getSize().y;
        visible_bottom = bar_length;
    }
    pTabData->mScrollList.setupList(bar_length, bar_length, visible_top, visible_bottom, oldPos, oldSliderPos, true);
}

void uGUICommunityList::cTabData::copyExecuteFlag() {
    if (mDataArray.mLength != 0) {
        unsigned int i0_3 = 0;
        MtObject* * v1_1;
        cGUIInstNull* v1_4;
        for (;;) {
            if (static_cast<cTabDataInData*>(mDataArray.mpArray[i0_3])->mpInst == nullptr) {
                v1_1 = mDataArray.mpArray;
                v1_4 = nullptr;
            } else {
                static_cast<cTabDataInData*>(mDataArray.mpArray[i0_3])->mpInst->setExecuteTree(true);
                v1_1 = mDataArray.mpArray;
                v1_4 = static_cast<cTabDataInData*>(mDataArray.mpArray[i0_3])->mpInst;
            }
            cGUIUtility::copyParameter(static_cast<cGUIInstance*>(v1_4), reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*v1_1) + 16)), 3);
            if ((i0_3 + 1u) < mDataArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUICommunityList::cTabData::createData(u32 tabIndex) {
    for (u32 i = 0; i < getDispDataNum(); i++) {
        mDataArray.add(new (16) cTabDataInData);
        mDataArray.at(i)->mpOwner = mpOwner;
        mDataArray.at(i)->mOwnerTabId = tabIndex;
    }
}

void uGUICommunityList::cTabData::linkInstancePointer(u32 DataPos, cGUIInstNull* pInst) {
    static_cast<uGUICommunityList::cTabDataInData*>(mDataArray.mpArray[DataPos])->setInstancePointer(pInst);
}

void uGUICommunityList::cTabData::referenceSetup() {
    u32 i = 0;
    if (mDataArray.mLength != 0) {
        do {
            static_cast<cTabDataInData*>(mDataArray.mpArray[i])->mOnlineStatusIcon.setup(static_cast<uGUIBase*>(static_cast<cTabDataInData*>(mDataArray.mpArray[i])->mpOwner), static_cast<cTabDataInData*>(mDataArray.mpArray[i])->mpInstFixIcon);
            i += 1u;
        } while (i < mDataArray.mLength);
    }
}

s32 uGUICommunityList::cTabData::getSMenuCursorY() {
    if (mScrollList.mpVCtrl != nullptr) {
        return mScrollList.mpVCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

void uGUICommunityList::moveInput() {
    u32 t0 = mRoNo;
    s32 t1 = mTabPos;
    MtObject* * t2 = mTabData.mpArray;
    MtObject* t3 = t2[static_cast<unsigned int>(t1)];
    if (t0 == 1) {
        cTabData* NowTabData = static_cast<cTabData*>(t3);
        cMenuBase* t4 = static_cast<cTabData*>(t3)->getMyMenu();
        bool t6 = t4->mBusyFlag;
        if (t6) {
            return;
        } else {
            mCloseBtn.execute();
            NowTabData->mScrollList.executeCtrl();
        }
    } else {
        if (t0 == 0) {
            cTabData* NowTabData = static_cast<cTabData*>(t3);
            cMenuBase* t10 = static_cast<cTabData*>(t3)->getMyMenu();
            bool t12 = t10->mBusyFlag;
            if (!t12) {
                if (static_cast<cTabData*>(t3)->isMenuListCompListup()) {
                    setInputEvent(73u);
                    return;
                } else {
                    const MtDTI& t0_ = t3->getDTI();
                    MT_CTSTR v0_1 = uGUICommunityList::cTabDataActiveList::DTI.mName;
                    for (const MtDTI* v0_0 = &t0_;;) {
                        const MT_CTSTR t14 = v0_0->mName;
                        if (v0_1 != t14) {
                            if (v0_0->mpParent == nullptr) {
                                return;
                            } else {
                                v0_0 = v0_0->mpParent;
                            }
                        } else {
                            break;
                        }
                    }
                }
            } else {
                return;
            }
        } else {
            return;
        }
    }
    cHorizontalList* t15 = mpTabCtrl;
    if (t15 != nullptr) {
        t15->execute();
    }
}

void uGUICommunityList::moveEvent() {
    if (!mTabData.at(mTabPos)->mScrollList.moveEvent()) {
        switch (getInputEvent()) {
        case 67:
            tabLeft();
            break;
        case 68:
            tabRight();
            break;
        case 70:
            changeDispMode();
            break;
        case 73:
            mRoNo = 1;
            evCtrlTabCommon();
            break;
        }
    }
}

void uGUICommunityList::evCtrlTabCommon() {
    setFlowAndInit(mTabData.at(mTabPos)->getFlowId(), false);
    
    mTabData.at(mTabPos)->copyExecuteFlag();
    mTabData.at(mTabPos)->updateScrollList();
    
    mTabData.at(mOldTabPos)->setFocus(false);
    mTabData.at(mTabPos)->setFocus(true);
    
    mTab.setFocus(mTabPos, true, true);
    
    cGUIObjChildAnimationRoot* pObj = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(201, 11));
    cGUIObjMessage* pMsg = static_cast<cGUIObjMessage*>(pObj->getChildAnimationObjectFromId(3));
    pMsg->setMessage(getGMDMessage(6));
    
    pObj = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(201, 12));
    pMsg = static_cast<cGUIObjMessage*>(pObj->getChildAnimationObjectFromId(3));
    pMsg->setMessage(getGMDMessage(7));
    
    setDispMode(mDispMode);
    
    pObj = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(201, 17));
    pMsg = static_cast<cGUIObjMessage*>(pObj->getChildAnimationObjectFromId(3));
    setObjectMessage(pMsg, getGMDMessage(2), 0, false);
    
    mTabData.at(mTabPos)->setNoListMessage();
    
    const u32 CHAR_LENGTH = 64;
    MT_CHAR LIST_NUM[CHAR_LENGTH] = {};
    snprintf(LIST_NUM, CHAR_LENGTH, "%d/%d", mTabData.at(mTabPos)->getListCount(), mTabData.at(mTabPos)->getMakeArrayDataNum());
    setObjectMessage(getObjectFromId(196, 2), LIST_NUM, 0, false);
    setObjectMessage(getObjectFromId(196, 3), getGMDMessage(3), 0, false);
}

void uGUICommunityList::loop() {
    MtObject* t0 = mTabData.mpArray[static_cast<unsigned int>(mTabPos)];
    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
    if (mRoNo <= 1u) {
        cTabData* NowTabData = static_cast<cTabData*>(t0);
        nMenu::MENU_RET t2 = static_cast<cTabData*>(t0)->move();
        if (t2 != nMenu::MENU_RET_SUCCESS) {
            if (t2 != nMenu::MENU_RET_EXIT) {
                if (t2 == nMenu::MENU_RET_CANCEL) {
                    mExEndType = 1;
                    end();
                    mRoNo = 2;
                } else {
                    if (mReqClose) {
                        end();
                        mRoNo = 2;
                    } else {
                        if (static_cast<cTabData*>(t0)->getRemakeListFlag()) {
                            mRoNo = 0;
                        }
                    }
                }
            } else {
                end();
                mRoNo = 2;
            }
        } else {
            mExEndType = 2;
            end();
            mRoNo = 2;
        }
    }
}

u32 uGUICommunityList::evCtrlTabRight(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUICommunityList::evCtrlTabLeft(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

void uGUICommunityList::setDispMode(bool mode) {
    mDispMode = mode;
    cGUIObjChildAnimationRoot* pObj = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(201, 13));
    cGUIObjMessage* pMsg = static_cast<cGUIObjMessage*>(pObj->getChildAnimationObjectFromId(3));
    if (mDispMode) {
        pMsg->setMessage(getGMDMessage(10));
    } else {
        pMsg->setMessage(getGMDMessage(8));
    }
    pObj = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(201, 17));
    cGUIUtility::setVisible(pObj->getChildAnimationObjectFromId(3), !mDispMode);
    mTabData.at(mTabPos)->switchCommentUnion(mDispMode);
}

u32 uGUICommunityList::evCtrlDecide(cControl::Message* msg) {
    if (mRoNo == 1) {
        setInputEvent(4u);
    }
    return 0;
}

u32 uGUICommunityList::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

s32 uGUICommunityList::getSMenuCursorX() {
    return static_cast<cTabData*>(mTabData.mpArray[static_cast<unsigned int>(mTabPos)])->getSMenuCursorX();
}

s32 uGUICommunityList::getSMenuCursorY() {
    return static_cast<cTabData*>(mTabData.mpArray[static_cast<unsigned int>(mTabPos)])->getSMenuCursorY();
}

u32 uGUICommunityList::evCtrlDispModeChange(cControl::Message* msg) {
    if (mRoNo == 1) {
        setInputEvent(70u);
    }
    return 0;
}

void uGUICommunityList::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    cScrollItemList* pinfo = static_cast<cScrollItemList*>(pListItem);
    if (pinfo != nullptr && pdisp != nullptr) {
        if (pdisp->mpInstance != nullptr) {
            pdisp->mpInstance->setVisible(true);
            pdisp->mpInstance->setExecute(true);
            pdisp->mpInstance->setPositionY(pinfo->mTopPos);
        }
        if (pdisp->mpInData != nullptr) {
            cTabData* pTab = mTabData.at(pdisp->mpInData->mOwnerTabId);
            if (pTab != nullptr) {
                pTab->setInDataParam(pdisp->mpInData, pinfo->mListType, pinfo->mIndex);
                if (pdisp->mpInData != nullptr) {
                    pinfo->mIsDisable = pdisp->mpInData->mIsDisable;
                }
                pdisp->mpInData->reflectMessage();
                pdisp->mpInData->reflectIcon();
            }
        }
    }
}

void uGUICommunityList::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    if (pdisp->mpInstance == nullptr) {
        return;
    }
    pdisp->mpInstance->setVisible(false);
    pdisp->mpInstance->setExecute(false);
}

void uGUICommunityList::createCtrl() {
    deleteControl(mpTabCtrl);
    mpTabCtrl = createControl<cHorizontalList>(mTabNum, nullptr, mTabNum);
    mTab.setupMouseTouchList(mpTabCtrl, -1);
    mpTabCtrl->setMessageEvent(&uGUICommunityList::evCtrlTabLeft, nGUIExt::MOUSE_DECIDE, nullptr);
    mpTabCtrl->setMessageEvent(&uGUICommunityList::evCtrlTabLeft, nGUIExt::TRG_LB, nullptr);
    mpTabCtrl->setMessageEvent(&uGUICommunityList::evCtrlTabRight, nGUIExt::TRG_RB, nullptr);
    mpTabCtrl->setMessageEvent(&uGUICommunityList::evCtrlDispModeChange, nGUIExt::TRG_TOPBTN, nullptr);
    mpTabCtrl->setMessageEvent(&uGUICommunityList::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
    mpTabCtrl->setMessageEvent(&uGUICommunityList::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuCreate(this)) {
        mpTabCtrl->setMessageEvent(&uGUICommunityList::evCtrlCancel, nGUIExt::TRG_START, nullptr);
    }
    mpTabCtrl->setName("CtrlTab");
    mpTabCtrl->setUsePresetSE(true);
    mpTabCtrl->setPresetSE(nGUIExt::MOUSE_DECIDE, 3);
    mpTabCtrl->setTabType(true);
    mpTabCtrl->setFocus(true);
    mpTabCtrl->setTrgLoop(true);
}

void uGUICommunityList::createTabData() {
    mTabData.add(new (16u) cTabDataFriendList());
    mTabData.add(new (16u) cTabDataActiveList());
    mTabData.add(new (16u) cTabDataNearPlayerList());
    mTabData.add(new (16u) cTabDataBlackList());
    
    u32 FlowIdTbl[4] = {
        3,
        9,
        10,
        15,
    };
    
    for (u32 i = 0; i < 4; i++) {
        mTabData.at(i)->setFlowId(FlowIdTbl[i]);
        mTabData.at(i)->setOwner(this);
        mTabData.at(i)->createData(i);
    
        cGUIInstNull* pInst = static_cast<cGUIInstNull*>(getInstance(0xd5, false));
        if (mTabData.at(i)->getDispDataNum() > 0) {
            for (u32 j = 0; j < mTabData.at(i)->getDispDataNum() && pInst != nullptr; j++) {
                mTabData.at(i)->linkInstancePointer(j, pInst);
                while (true) {
                    pInst = static_cast<cGUIInstNull*>(pInst->getNext());
                    if (pInst == nullptr) {
                        break;
                    }
                    if (pInst->getDuplicateId() == 0xd5) {
                        break;
                    }
                }
            }
        }
        mTabData.at(i)->referenceSetup();
        mTabData.at(i)->init();
    }
}

void uGUICommunityList::createDisplay() {
    cGUIInstance* t0 = getInstance(221u, false);
    u32 t1 = mTabNum;
    mTab.setup(static_cast<uGUIBase*>(this), t0, t1, getTabWidth(2u, 3u), uGUIBase::cReferenceUITab::ALIGN_CENTER);
    mGuide.setup(static_cast<uGUIBase*>(this), getInstance(224u, false), 0.0f);
    mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
    cGUIInstance* v0_10 = getInstance(213u, false);
    cGUIInstance* pScrInstParent = v0_10->getParent();
    for (unsigned int i0_11 = 1; i0_11 != 15; i0_11 += 1u) {
        cGUIInstance* t2 = duplicateInstance(v0_10);
        pScrInstParent->addChild(t2);
        cGUIInstNull* pScrInst = static_cast<cGUIInstNull*>(v0_10);
        static_cast<cGUIInstNull*>(t2)->setPositionY(pScrInst->mPosition.y + (24.0f * static_cast<float>(i0_11)));
    }
    mCloseBtn.setup(static_cast<uGUIBase*>(this), getInstance(223u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUICommunityList::evCtrlCancel));
}

void uGUICommunityList::setFixedMessage() {
    setWindowTitle(6u, 9u, 10u, getGMDMessage(11u), getGMDMessage(12u));
    u32 index = 0;
    if (mModeBit & 1u) {
        mTab.setTabMessage(index++, getGMDMessage(13u));
    }
    if (mModeBit & 2u) {
        mTab.setTabMessage(index++, getGMDMessage(14u));
    }
    if (mModeBit & 4u) {
        mTab.setTabMessage(index++, getGMDMessage(15u));
    }
    if (mModeBit & 8u) {
        mTab.setTabMessage(index++, getGMDMessage(0u));
    }
}

void uGUICommunityList::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    u32 t0 = mActionRestrictBit;
    if ((mActionRestrictBit & 4u) != 0) {
        (sMenu::mpInstance)->mMenuFriendList.cMenuFriendList::initFriendList(static_cast<uGUIBase*>(this), 1u, &mDstName, &mDstCharacterId, mpExcludeList);
        (sMenu::mpInstance)->mMenuActiveList.cMenuActiveList::initActiveList(static_cast<uGUIBase*>(this), 2, &mDstName, &mDstCharacterId, mpExcludeList);
    } else {
        (sMenu::mpInstance)->mMenuFriendList.cMenuFriendList::initFriendList(static_cast<uGUIBase*>(this), 0u, static_cast<nCharacterData::stCharacterName*>(nullptr), static_cast<u32*>(nullptr), static_cast<CommunityCharacterBaseInfoVec*>(nullptr));
        sMenu::getInstance()->mMenuActiveList.initActiveList(static_cast<uGUIBase*>(this), static_cast<s32>(t0 & 1u), static_cast<nCharacterData::stCharacterName*>(nullptr), static_cast<u32*>(nullptr), static_cast<CommunityCharacterBaseInfoVec*>(nullptr));
    }
    sMenu::getInstance()->mMenuRecentList.initRecentList(static_cast<uGUIBase*>(this));
    sMenu::getInstance()->mMenuBlackList.initBlackList(static_cast<uGUIBase*>(this));
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    createDisplay();
    createCtrl();
    createTabData();
    setFixedMessage();
    setInstanceVisible(213u, false);
    mRoNo = 0;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICommunityList::loop);
    mBaseF = mBaseF | 16u;
    setInstNull(static_cast<cGUIInstNull*>(getInstance(3u, false)), true);
}

bool uGUICommunityList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_COMMUNITY_GUI"), 129u, 1432718118l))) == nullptr)) {
        return false;
    }
    if ((mpGMDComList == nullptr) && ((mpGMDComList = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_COMMUNITYLIST_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUICommunityList::kill() {
    this->uGUIBase::kill();
    static_cast<sGUIExt*>(sGUI::getInstance())->mpGUICommunityList = nullptr;
    mClearFlag = true;
}

uGUICommunityList::uGUICommunityList(u32 Mode, u32 ActiveModeBit, u32 ActionRestrictBit, bool isChatSubMenu) : uGUIBase(1u, isChatSubMenu) {
    static_cast<sGUIExt*>(sGUI::getInstance())->setOpenCommunityList(this);
    mClearFlag = false;
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    if (ActionRestrictBit & CTRL_CHAT_BIT) {
        orBaseF(BASEF_CTRL_EXECCHAT);
    }
    setEndType(ENDTYPE_EXIT);
    mRoNo = 0;
    mpTabCtrl = nullptr;
    mpGMDComList = nullptr;
    mpGUIRes = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUICommunityList"), 0, false);
    mTabPos = Mode;
    mOldTabPos = Mode;
    mModeBit = ActiveModeBit;
    mActionRestrictBit = ActionRestrictBit;
    if ((ActiveModeBit & (1 << Mode)) == 0) {
        mModeBit |= 1 << Mode;
    }
    mTabNum = 0;
    for (u32 i = 0; i < 32; i++) {
        if (mModeBit & (1 << i)) {
            mTabNum++;
        }
    }
    mExEndType = 0;
    mDispMode = false;
    mpExcludeList = nullptr;
    mReqClose = false;
    mDstCharacterId = 0;
    setOpenSE(36);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqUpdateCommunityCharacterStatus();
}

uGUICommunityList::~uGUICommunityList() {
    if (!mClearFlag) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mpGUICommunityList = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDComList != nullptr) {
        mpGMDComList->release();
        mpGMDComList = nullptr;
    }
    if (mTabData.mLength != 0) {
        u32 v0_0 = mTabData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTabData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTabData.mpArray[i0_3];
                v1_0 = mTabData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTabData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTabData.mpArray));
    }
    mTabData.mpArray = nullptr;
    mTabData.mBufsiz = 0;
    mTabData.mLength = 0;
}

void uGUICommunityList::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

uGUICommunityList::cTabData::~cTabData() {
    // Approximate from the ELF
    if (mDataArray.mLength != 0) {
        u32 v0_0 = mDataArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDataArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDataArray.mpArray[i0_3];
                v1_0 = mDataArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDataArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDataArray.mpArray));
    }
    mDataArray.mpArray = nullptr;
    mDataArray.mBufsiz = 0;
    mDataArray.mLength = 0;
}

const MtDTI& uGUICommunityList::cTabData::getDTI() const {
    return uGUICommunityList::cTabData::DTI;
}

u32 uGUICommunityList::cTabData::getDispDataNum() {
    return 15;
}

u32 uGUICommunityList::cTabData::getMakeArrayDataNum() {
    return 15;
}

bool uGUICommunityList::cTabData::isMenuListCompListup() {
    return false;
}

s32 uGUICommunityList::cTabData::getSMenuCursorX() {
    return 0;
}

bool uGUICommunityList::cTabData::getRemakeListFlag() {
    return false;
}

cMenuBase* uGUICommunityList::cTabData::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuFriendList;
}

u32 uGUICommunityList::cTabData::getListCount() {
    return 0;
}

u32 uGUICommunityList::cTabData::getListIndex(u32 index) {
    return 0;
}

s32 uGUICommunityList::cTabData::getListType(u32 index) {
    return 0;
}

const MtDTI& uGUICommunityList::cTabDataFriendList::getDTI() const {
    return uGUICommunityList::cTabDataFriendList::DTI;
}

u32 uGUICommunityList::cTabDataFriendList::getMakeArrayDataNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getFriendListMax();
}

bool uGUICommunityList::cTabDataFriendList::isMenuListCompListup() {
    return sMenu::getInstance()->mMenuFriendList.mMenuRno[0] == 3;
}

bool uGUICommunityList::cTabDataFriendList::getRemakeListFlag() {
    return sMenu::getInstance()->mMenuFriendList.getRemakeListFlag();
}

cMenuBase* uGUICommunityList::cTabDataFriendList::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuFriendList;
}

u32 uGUICommunityList::cTabDataFriendList::getListCount() {
    return sMenu::getInstance()->mMenuFriendList.getSortCount();
}

u32 uGUICommunityList::cTabDataFriendList::getListIndex(u32 index) {
    if (sMenu::getInstance()->mMenuFriendList.mpSortList != nullptr) {
        return sMenu::getInstance()->mMenuFriendList.mpSortList[index];
    } else {
        return 0;
    }
}

s32 uGUICommunityList::cTabDataFriendList::getListType(u32 index) {
    return static_cast<s32>((sMenu::mpInstance)->mMenuFriendList.cMenuFriendList::getListType(index));
}

const MtDTI& uGUICommunityList::cTabDataActiveList::getDTI() const {
    return uGUICommunityList::cTabDataActiveList::DTI;
}

u32 uGUICommunityList::cTabDataActiveList::getMakeArrayDataNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanMemberMax() + static_cast<sNetworkExt*>(sNetwork::getInstance())->mFriendListMax;
}

bool uGUICommunityList::cTabDataActiveList::isMenuListCompListup() {
    return sMenu::getInstance()->mMenuActiveList.mMenuRno[0] == 2;
}

bool uGUICommunityList::cTabDataActiveList::getRemakeListFlag() {
    return sMenu::getInstance()->mMenuActiveList.getRemakeListFlag();
}

cMenuBase* uGUICommunityList::cTabDataActiveList::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuActiveList;
}

u32 uGUICommunityList::cTabDataActiveList::getListCount() {
    return sMenu::getInstance()->mMenuActiveList.getSortCount();
}

u32 uGUICommunityList::cTabDataActiveList::getListIndex(u32 index) {
    if (sMenu::getInstance()->mMenuActiveList.mpSortList != nullptr) {
        return sMenu::getInstance()->mMenuActiveList.mpSortList[index];
    } else {
        return 0;
    }
}

s32 uGUICommunityList::cTabDataActiveList::getListType(u32 index) {
    if (sMenu::getInstance()->mMenuActiveList.mpListType != nullptr) {
        return static_cast<s32>(sMenu::getInstance()->mMenuActiveList.mpListType[index]);
    } else {
        return 1;
    }
}

const MtDTI& uGUICommunityList::cTabDataNearPlayerList::getDTI() const {
    return uGUICommunityList::cTabDataNearPlayerList::DTI;
}

u32 uGUICommunityList::cTabDataNearPlayerList::getMakeArrayDataNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getRecentListMax();
}

bool uGUICommunityList::cTabDataNearPlayerList::isMenuListCompListup() {
    return sMenu::getInstance()->mMenuRecentList.mMenuRno[0] == 1;
}

bool uGUICommunityList::cTabDataNearPlayerList::getRemakeListFlag() {
    return sMenu::getInstance()->mMenuRecentList.getRemakeListFlag();
}

cMenuBase* uGUICommunityList::cTabDataNearPlayerList::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuRecentList;
}

u32 uGUICommunityList::cTabDataNearPlayerList::getListCount() {
    return sMenu::getInstance()->mMenuRecentList.getSortCount();
}

u32 uGUICommunityList::cTabDataNearPlayerList::getListIndex(u32 index) {
    if (sMenu::getInstance()->mMenuRecentList.mpSortList != nullptr) {
        return sMenu::getInstance()->mMenuRecentList.mpSortList[index];
    } else {
        return 0;
    }
}

const MtDTI& uGUICommunityList::cTabDataBlackList::getDTI() const {
    return uGUICommunityList::cTabDataBlackList::DTI;
}

u32 uGUICommunityList::cTabDataBlackList::getMakeArrayDataNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getBlackListMax();
}

bool uGUICommunityList::cTabDataBlackList::isMenuListCompListup() {
    return sMenu::getInstance()->mMenuBlackList.mMenuRno[0] == 1;
}

bool uGUICommunityList::cTabDataBlackList::getRemakeListFlag() {
    if (sMenu::getInstance()->mMenuBlackList.mpList != nullptr) {
        return sMenu::getInstance()->mMenuBlackList.mpList->getRemakeListFlag();
    } else {
        return false;
    }
}

cMenuBase* uGUICommunityList::cTabDataBlackList::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuBlackList;
}

u32 uGUICommunityList::cTabDataBlackList::getListCount() {
    if (sMenu::getInstance()->mMenuBlackList.mpList != nullptr) {
        return sMenu::getInstance()->mMenuBlackList.mpList->getSortListCount();
    } else {
        return 0;
    }
}

u32 uGUICommunityList::cTabDataBlackList::getListIndex(u32 index) {
    if (sMenu::getInstance()->mMenuBlackList.mpList != nullptr) {
        s32 listIndex = sMenu::getInstance()->mMenuBlackList.mpList->getBaseListIndex(index);
        return (listIndex <= -1) ? 0u : static_cast<unsigned int>(listIndex);
    } else {
        return 0;
    }
}

const MtDTI& uGUICommunityList::getDTI() const {
    return uGUICommunityList::DTI;
}

const MtDTI& uGUICommunityList::cScrollItemList::getDTI() const {
    return uGUICommunityList::cScrollItemList::DTI;
}

uGUICommunityList::cTabData::cTabData() {
    mpOwner = nullptr;
    mFlowId = 0u;
    mDataArray.deleteAll(true);
}

const MtDTI& uGUICommunityList::cTabDataInData::getDTI() const {
    return uGUICommunityList::cTabDataInData::DTI;
}

const MtDTI& uGUICommunityList::cScrollDispList::getDTI() const {
    return uGUICommunityList::cScrollDispList::DTI;
}

inline uGUICommunityList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::MyDTI uGUICommunityList::DTI("uGUICommunityList", &::uGUIBase::DTI, 2816ul, 0u, 0u);

inline uGUICommunityList::cScrollDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cScrollDispList::MyDTI uGUICommunityList::cScrollDispList::DTI("uGUICommunityList::cScrollDispList", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUICommunityList::cScrollItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cScrollItemList::MyDTI uGUICommunityList::cScrollItemList::DTI("uGUICommunityList::cScrollItemList", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUICommunityList::cTabDataInData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataInData::MyDTI uGUICommunityList::cTabDataInData::DTI("uGUICommunityList::cTabDataInData", &::MtObject::DTI, 936ul, 0u, 0u);

inline uGUICommunityList::cTabData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabData::MyDTI uGUICommunityList::cTabData::DTI("uGUICommunityList::cTabData", &::MtObject::DTI, 2320ul, 0u, 0u);

inline uGUICommunityList::cTabDataFriendList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataFriendList::MyDTI uGUICommunityList::cTabDataFriendList::DTI("uGUICommunityList::cTabDataFriendList", &::uGUICommunityList::cTabData::DTI, 2320ul, 0u, 0u);

inline uGUICommunityList::cTabDataActiveList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataActiveList::MyDTI uGUICommunityList::cTabDataActiveList::DTI("uGUICommunityList::cTabDataActiveList", &::uGUICommunityList::cTabData::DTI, 2320ul, 0u, 0u);

inline uGUICommunityList::cTabDataNearPlayerList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataNearPlayerList::MyDTI uGUICommunityList::cTabDataNearPlayerList::DTI("uGUICommunityList::cTabDataNearPlayerList", &::uGUICommunityList::cTabData::DTI, 2320ul, 0u, 0u);

inline uGUICommunityList::cTabDataBlackList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataBlackList::MyDTI uGUICommunityList::cTabDataBlackList::DTI("uGUICommunityList::cTabDataBlackList", &::uGUICommunityList::cTabData::DTI, 2320ul, 0u, 0u);

template MtTypedArray<uGUICommunityList::cTabData>::~MtTypedArray();

template MtTypedArray<uGUICommunityList::cTabDataInData>::~MtTypedArray();

