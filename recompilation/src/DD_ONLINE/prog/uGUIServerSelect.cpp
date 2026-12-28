// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIServerSelect.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Server.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using CCharacterListElement = CDataCharacterListElement;
namespace nNet { namespace CharElement { bool isOnline(const CCharacterListElement& elem); } }

MtObject* uGUIServerSelectBase::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectBase;
}

MtObject* uGUIServerSelectBase::cScrollDistList::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectBase::cScrollDistList;
}

MtObject* uGUIServerSelectBase::cScrollInfoList::MyDTI::newInstance() const {
    void* t1 = MtMemoryAllocator::getAllocator(uGUIServerSelectBase::cScrollInfoList::DTI)->memAlloc(sizeof(uGUIServerSelectBase::cScrollInfoList), 16u, uGUIServerSelectBase::cScrollInfoList::DTI.getID());
    uGUIServerSelectBase::cScrollInfoList* t2 = static_cast<uGUIServerSelectBase::cScrollInfoList*>(t1);
    // workaround
    t2->mpItem = nullptr;
    t2->mTopPos = 0.0f;
    t2->mBottomPos = 0.0f;
    t2->mMouseTopPos = 0.0f;
    t2->mMouseBottomPos = 0.0f;
    t2->mItemType = 0;
    t2->mIsVisible = false;
    t2->mIsMouseCheck = false;
    t2->mIsCheckScroll = true;
    t2->mIsDisable = false;
    new (&t2->mNames.elems[0]) MtString();
    new (&t2->mNames.elems[1]) MtString();
    new (&t2->mNames.elems[2]) MtString();
    return new (t1) uGUIServerSelectBase::cScrollInfoList(*t2);
}

MtObject* uGUIServerSelectBase::cGUIMember::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectBase::cGUIMember;
}

MtObject* uGUIServerSelectBase::cName::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectBase::cName;
}

uGUIServerSelectBase::uGUIServerSelectBase() : uGUIsMenuBase(0u, false) {
    mpGUIRes = nullptr;
    mpINST_Null = nullptr;
    mpINST_Null_info = nullptr;
    mpSE = nullptr;
    mSwitch = SW_sleep;
    mSelectServerNo = 0;
    memset(&mData, 0, sizeof(mData));
    mNameArray.setAutoDelete(true);
    mGUIMemberArray.setAutoDelete(true);
    mpCtrl = nullptr;
    mSleep = true;
    mIsUpdate = false;
    mIsDecide = mIsCancel = false;
    mVAR_sw = 3;
    mVAR_change_flow = 4;
    mTimer = 0.0f;
    mServerResult = RESULT_SERVER_NONE;
    mListPos = 0;
    mIsChangeWait = false;
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIServerSelect"), 0, false);
}

uGUIServerSelectBase::~uGUIServerSelectBase() {
    if (mpSE != nullptr) {
        mpSE->release();
        mpSE = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIServerSelectBase::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIServerSelectBase::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SERVER_SELECT_GUI"), 129u, 1448858338l))) == nullptr)) {
        return false;
    }
    if ((mpSE == nullptr) && ((mpSE = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_TITLE_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_SERVER_SELECT_RES_GMD", 0u);
}

__attribute__((weak)) void uGUIServerSelectBase::setup() {
    DDON_STUB("uGUIServerSelectBase::setup")
    /* stub */
}

u32 uGUIServerSelectBase::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    mRefNumPager.mNum = 0;
    mRefNumPager.changeString();
    return 0;
}

u32 uGUIServerSelectBase::evCtrlDecide(cControl::Message* msg) {
    if (mNameArray.mLength != 0) {
        setInputEvent(4u);
        mRefNumPager.mNum = 0;
        mRefNumPager.changeString();
    }
    return 0;
}

u32 uGUIServerSelectBase::evCtrlTop(cControl::Message* msg) {
    if (mSwitch == 0) {
        if (!sMenu::getInstance()->mMenuServerList.isGetCommunityList()) {
            setInputEvent(7u);
        } else {
            setInputEvent(66u);
        }
    } else {
        if (mSwitch == 1) {
            setInputEvent(7u);
        } else {
            setInputEvent(66u);
        }
    }
    return 0;
}

__attribute__((weak)) void uGUIServerSelectBase::setupArray() {
    DDON_STUB("uGUIServerSelectBase::setupArray")
    /* stub */
}

void uGUIServerSelectBase::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (Index < mNameArray.mLength) {
        if (pDispItem != nullptr) {
            if (pListItem != nullptr) {
                MtObject* t0 = mNameArray.getBuffer()[static_cast<int>(Index)];
                cScrollDistList* pDisp = static_cast<cScrollDistList*>(pDispItem);
                setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgTitle), static_cast<cName*>(t0)->mNames.elems[0].ptr(), 0u, false);
                setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgNum), static_cast<cName*>(t0)->mNames.elems[2].ptr(), 0u, false);
                setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgInfo), static_cast<cName*>(t0)->mNames.elems[1].ptr(), 0u, false);
                cGUIInstance* t1 = getInstance(203u, false);
                if (t1 != nullptr) {
                    cGUIInstNull* pInstList = static_cast<cGUIInstNull*>(t1);
                    pDisp->mpInstance->setPositionY(pListItem->mTopPos + pInstList->mPosition.y);
                } else {
                    pDisp->mpInstance->setPositionY(0.0f + pListItem->mTopPos);
                }
            }
        }
    }
}

void uGUIServerSelectBase::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollDistList* pDisp = static_cast<cScrollDistList*>(pDispItem);
    setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgNum), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgInfo), "", 0u, false);
}

void uGUIServerSelectBase::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIServerSelectBase::changeFlow(u32 sw, bool force) {
    bool t0 = this->uGUIsMenuBase::changeFlow(sw, force);
    if (mSwitch == 2) {
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
        if ((t1 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mSleep = true;
        mRefNumPager.mNum = 0;
        mRefNumPager.changeString();
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateSleep);
        mIsDecide = false;
        mIsCancel = false;
        return t0;
    } else {
        mIsDecide = false;
        mIsCancel = false;
        return t0;
    }
}

void uGUIServerSelectBase::setSleep(bool b) {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = !b ? (t0 | 2048u) : (t0 & 0xFFFFF7FFu);
    if ((t0 & 18439u) == 18434) {
        if (((!b ? (t0 | 2048u) : (t0 & 0xFFFFF7FFu)) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    mSleep = b;
    if (b) {
        mRefNumPager.mNum = 0;
        mRefNumPager.changeString();
    }
    mpCurrentFunc = !b ? static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateInit) : static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateSleep);
}

uGUIServerSelectBase::cName* uGUIServerSelectBase::addListName(MT_CTSTR str, MT_CTSTR info, u32 index, u32 nowNum, u32 maxNum) {
    cName* pName = new (16u) cName();
    mNameArray.add(pName);
    pName->mNames.elems[STR_DATA_NAME] = str;
    pName->mNames.elems[STR_DATA_INFO] = info;
    pName->mIndex = index;
    if (nowNum == 0 || maxNum == 0) {
        pName->mNames.elems[STR_DATA_NUM] = "";
    } else {
        f32 par = static_cast<f32>(nowNum) / static_cast<f32>(maxNum);
        if (par >= 0.6f) {
            pName->mNames.elems[STR_DATA_NUM] = getGMDMsg(6, 0);
        }
    }
    return pName;
}

void uGUIServerSelectBase::setListInfo() {
    s32 oldPos = mList.getCurrentPos();
    mList.clearInfo();
    f32 top = 0.0f;
    f32 bottom = 0.0f;
    for (u32 i = 0; i < mNameArray.length(); i++) {
        bottom = top + mData.mVAR_param_spacing;
        cName* pName = mNameArray[i];
        cScrollInfoList* pInfo = new (16u) cScrollInfoList(top, bottom, pName->mNames.elems[STR_DATA_NAME], pName->mNames.elems[STR_DATA_INFO], pName->mNames.elems[STR_DATA_NUM], i);
        mList.addInfo(pInfo);
        top = bottom;
    }
    cGUIInstNull* pMaskInst = static_cast<cGUIInstNull*>(getInstance(15, false));
    mList.setupList(pMaskInst, 4, 2, 3, oldPos, 0.0f, true);
}

void uGUIServerSelectBase::updateSleep() {
}

void uGUIServerSelectBase::playLobbySE() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSE, 103u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uGUIServerSelectBase::setServerResult(uGUIBase* pBase, uGUIServerSelectBase::RESULT_SERVER result) {
    if (pBase == nullptr) {
        return;
    }
    uGUIServerSelectBase* pUnit = static_cast<uGUIServerSelectBase*>(pBase);
    pUnit->mServerResult = result;
}

void uGUIServerSelectBase::updateInit() {
    mIsUpdate = true;
    switch (mSwitch) {
    case SW_server_select:
        setObjectMessage(mData.mpOBJ_msg_top_m_top00, getGMDMsg(2, 0), 0, false);
        setObjectMessage(mData.mpOBJ_msg_top_m_top01, getGMDMsg(3, 0), 0, false);
        break;
    case SW_roby_select:
    {
        cGUIObjMessage* pMes;
        getCastObjectMessage(pMes, 210, 2, mServerName);
        CGameServerListInfo* pInfo = sMenu::getInstance()->getMenuServerList()->getSelectServerInfo();
        if (pInfo != nullptr) {
            getCastObjectMessage(pMes, 210, 6, pInfo->m_wstrBrief);
        }
        setObjectMessage(mData.mpOBJ_msg_top_m_top00, getGMDMsg(4, 0), 0, false);
        setObjectMessage(mData.mpOBJ_msg_top_m_top01, getGMDMsg(5, 0), 0, false);
        break;
    }
    default:
        break;
    }
    cStr tmpStr;
    tmpStr.format("%d", mNameArray.size());
    setListInfo();
    updateWait();
    setNextFunc(&uGUIServerSelectBase::updateWait);
}

void uGUIServerSelectBase::updateWait() {
    if (mpCtrl == nullptr) {
        return;
    }
    bool isGet = mSwitch == SW_server_select && sMenu::getInstance()->mMenuServerList.isGetCommunityList();
    cGUIUtility::setVisible(mpINST_Null_info, isGet);
    mRefBtnGuideMain.setVisible(!isGet);
    mRefBtnGuideMain.update();
    mRefBtnGuideSub.update();
    mList.update(getDeltaTime());
    mCloseButton.update();
    mIsUpdate = false;
    managedMember();
}

void uGUIServerSelectBase::managedMember() {
    MtStringEx<128> tmp;
    if (mNameArray.size() == 0) {
        for (u32 i = 0; i < mGUIMemberArray.size(); i++) {
            mGUIMemberArray[i]->mInst.setVisible(false);
        }
        setObjectMessage(mData.mpOBJ_msg_login_m_num[0], "00", 0, false);
        setObjectMessage(mData.mpOBJ_msg_login_m_num[1], "00", 0, false);
        mRefNumPager.setNum(0);
        mRefNumPager.setMax(1);
        return;
    }
    nDDOUtility::cArray<s32, 2> counts = {};
    s32 guiIndex = 0;
    s32 dispIndex = 0;
    const u32 serverId = getServerId();
    const u32 friendSize = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFriendListRef().size();
    const u32 clanNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanMemberListRef().size();
    if (mIsChangeWait) {
        mIsChangeWait = false;
        mRefNumPager.setNum(0);
    }
    if (mListPos != mList.getCurrentPos()) {
        mIsChangeWait = true;
    }
    mListPos = mList.getCurrentPos();
    const s32 nowPage = mRefNumPager.getNum();
    const s32 startIdx = nowPage * mGUIMemberArray.size();
    const s32 endIdx = startIdx + mGUIMemberArray.size();
    for (u32 i = 0; i < mGUIMemberArray.size(); i++) {
        mGUIMemberArray[i]->mInst.setVisible(false);
    }
    for (u32 i = 0; i < clanNum; i++) {
        CClanMemberInfo* pMember = static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanMemberListRef()[i];
        if (pMember == nullptr) { continue; }
        u32 charId = pMember->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId() == charId) { continue; }
        if (!::nNet::CharElement::isOnline(pMember->m_CharacterListElement)) { continue; }
        if (pMember->m_CharacterListElement.m_usServerID != serverId) { continue; }
        counts[PTN_CLAN]++;
        if (guiIndex >= static_cast<s32>(mGUIMemberArray.size())) { continue; }
        cGUIMember* pGUI = mGUIMemberArray[guiIndex];
        if (pGUI == nullptr) { continue; }
        if (dispIndex++ < startIdx) { continue; }
        pGUI->mInst.setVisible(true);
        pGUI->setPatern(PTN_CLAN);
        setObjectMessage(pGUI->mpMesTitle, cGUIUtility::makeCharName(tmp, pMember->m_CharacterListElement.m_BaseInfo.m_CharacterName), 0, false);
        guiIndex++;
    }
    for (u32 i = 0; i < friendSize; i++) {
        CFriendInfo* pMember = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFriendListRef()[i];
        if (pMember == nullptr) { continue; }
        if (!::nNet::CharElement::isOnline(pMember->m_CharacterListElement)) { continue; }
        if (pMember->m_CharacterListElement.m_usServerID != serverId) { continue; }
        counts[PTN_FRIEND]++;
        if (guiIndex >= static_cast<s32>(mGUIMemberArray.size())) { continue; }
        cGUIMember* pGUI = mGUIMemberArray[guiIndex];
        if (pGUI == nullptr) { continue; }
        if (dispIndex++ < startIdx) { continue; }
        pGUI->mInst.setVisible(true);
        pGUI->setPatern(PTN_FRIEND);
        setObjectMessage(pGUI->mpMesTitle, cGUIUtility::makeCharName(tmp, pMember->m_CharacterListElement.m_BaseInfo.m_CharacterName), 0, false);
        guiIndex++;
    }
    tmp.format("%02d", counts[PTN_CLAN]);
    setObjectMessage(mData.mpOBJ_msg_login_m_num[0], tmp, 0, false);
    tmp.format("%02d", counts[PTN_FRIEND]);
    setObjectMessage(mData.mpOBJ_msg_login_m_num[1], tmp, 0, false);
    s32 pageNum = counts[PTN_CLAN] + counts[PTN_FRIEND];
    if (pageNum == 0) { pageNum = 1; }
    s32 pageMax = static_cast<u32>(pageNum) / mGUIMemberArray.size();
    if (static_cast<u32>(pageNum) % mGUIMemberArray.size() != 0) { pageMax++; }
    mRefNumPager.setMax(pageMax);
}

void uGUIServerSelectBase::updateExit() {
    if (!mIsFlowEnd) {
        return;
    }
    end();
}

void uGUIServerSelectBase::updateWaitServer() {
    updateWait();
    if (mServerResult != RESULT_SERVER_ERROR) {
        return;
    }
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(true);
    }
    mList.setFocus(true);
    mServerResult = RESULT_SERVER_NONE;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateWait);
}

void uGUIServerSelectBase::moveInput() {
    if (mServerResult == RESULT_SERVER_WAIT) {
        if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateWaitServer))) {
            if (mpCtrl != nullptr) {
                mpCtrl->setFocus(false);
            }
            mList.setFocus(false);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateWaitServer);
        }
    }
    if (mSleep) {
        return;
    }
    mList.executeCtrl();
    mpCtrl->execute();
    mCloseButton.execute();
    if (mpINST_Null_info == nullptr) {
        return;
    }
    if ((mpINST_Null_info->mAttr & 1u) == 0) {
        return;
    }
    mRefNumPager.execute();
}

void uGUIServerSelectBase::moveEvent() {
    mList.moveEvent();
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (static_cast<int>(getInputEvent()) <= 51) {
            if (getInputEvent() != 4) {
                if (getInputEvent() != 5) {
                    if (getInputEvent() == 14) {
                        mIsDecide = true;
                        mIsCancel = true;
                    }
                } else {
                    mIsCancel = true;
                }
            } else {
                mIsDecide = true;
                mIsCancel = true;
            }
        } else {
            if (getInputEvent() == 52) {
                mRefNumPager.addNum(-1);
            } else {
                if (getInputEvent() == 53) {
                    mRefNumPager.addNum(1);
                }
            }
        }
    } else {
        if (getInputEvent() == 66) {
            mRefNumPager.addNum(1);
        }
    }
}

MtObject* uGUIServerSelect::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelect;
}

void uGUIServerSelect::updateWait() {
    mIsUpdate = true;
    this->uGUIServerSelectBase::updateWait();
}

MtObject* uGUIServerSelectSMENU::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectSMENU;
}

void uGUIServerSelectSMENU::setup() {
    uGUIServerSelectBase::setup();
    cGUIInstAnimation* pInst = static_cast<cGUIInstAnimation*>(getInstance(2u, false));
    if (pInst) {
        MtVector4 v = pInst->getColorScale();
        v.w = 1.0f;
        pInst->setColorScale(v);
    }
}

s32 uGUIServerSelectSMENU::getSMenuCursorX() {
    return 0;
}

s32 uGUIServerSelectSMENU::getSMenuCursorY() {
    if (mList.mpVCtrl != nullptr) {
        return mList.mpVCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

MtObject* uGUIServerSelectSMENUserver::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectSMENUserver;
}

void uGUIServerSelectSMENUserver::updateInit() {
    this->uGUIServerSelectBase::updateInit();
}

void uGUIServerSelectSMENUserver::updateWait() {
    setDraw(true);
    if (mNameArray.size() != sMenu::getInstance()->getMenuServerList()->getMenuNum() && sMenu::getInstance()->getMenuServerList()->isListRefresh()) {
        mIsUpdate = true;
        clearArray();
        for (u32 i = 0; i < sMenu::getInstance()->getMenuServerList()->getMenuNum(); i++) {
            s32 serverIndex = sMenu::getInstance()->getMenuServerList()->getServerIndex(i);
            if (serverIndex == -1) {
                continue;
            }
            CGameServerListInfo* pServerInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetServerListPacket()->m_ServerList[serverIndex];
            if (pServerInfo->m_wstrName.length() == 0) {
                continue;
            }
            cName* pName = addListName(pServerInfo->m_wstrName, pServerInfo->m_wstrBrief, pServerInfo->m_usId, 0, 0);
            if (pName != nullptr) {
                pName->mNames[2] = pServerInfo->m_wstrTrafficName;
            }
        }
        setListInfo();
    }
    uGUIServerSelectBase::updateWait();
}

const MtDTI& uGUIServerSelectBase::getDTI() const {
    return uGUIServerSelectBase::DTI;
}

const MtDTI& uGUIServerSelect::getDTI() const {
    return uGUIServerSelect::DTI;
}

const MtDTI& uGUIServerSelectSMENU::getDTI() const {
    return uGUIServerSelectSMENU::DTI;
}

const MtDTI& uGUIServerSelectSMENUserver::getDTI() const {
    return uGUIServerSelectSMENUserver::DTI;
}

uGUIServerSelectBase::cScrollInfoList::cScrollInfoList(f32 Top, f32 Bottom, MT_CTSTR Name, MT_CTSTR Info, MT_CTSTR Num, u32 Index) : uGUIBase::cScrollListInfoBase(Top, Bottom) {
    mIndex = Index;
    mNames[STR_DATA_NAME] = Name;
    mNames[STR_DATA_INFO] = Info;
    mNames[STR_DATA_NUM] = Num;
}

const MtDTI& uGUIServerSelectBase::cScrollInfoList::getDTI() const {
    return uGUIServerSelectBase::cScrollInfoList::DTI;
}

const MtDTI& uGUIServerSelectBase::cName::getDTI() const {
    return uGUIServerSelectBase::cName::DTI;
}

const MtDTI& uGUIServerSelectBase::cGUIMember::getDTI() const {
    return uGUIServerSelectBase::cGUIMember::DTI;
}

const MtDTI& uGUIServerSelectBase::cScrollDistList::getDTI() const {
    return uGUIServerSelectBase::cScrollDistList::DTI;
}

inline uGUIServerSelectBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::MyDTI uGUIServerSelectBase::DTI("uGUIServerSelectBase", &::uGUIsMenuBase::DTI, 5552ul, 0u, 0u);

inline uGUIServerSelectBase::cScrollDistList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::cScrollDistList::MyDTI uGUIServerSelectBase::cScrollDistList::DTI("uGUIServerSelectBase::cScrollDistList", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

inline uGUIServerSelectBase::cScrollInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::cScrollInfoList::MyDTI uGUIServerSelectBase::cScrollInfoList::DTI("uGUIServerSelectBase::cScrollInfoList", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

inline uGUIServerSelectBase::cGUIMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::cGUIMember::MyDTI uGUIServerSelectBase::cGUIMember::DTI("uGUIServerSelectBase::cGUIMember", &::MtObject::DTI, 72ul, 0u, 0u);

inline uGUIServerSelectBase::cName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::cName::MyDTI uGUIServerSelectBase::cName::DTI("uGUIServerSelectBase::cName", &::MtObject::DTI, 40ul, 0u, 0u);

inline uGUIServerSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelect::MyDTI uGUIServerSelect::DTI("uGUIServerSelect", &::uGUIServerSelectBase::DTI, 5552ul, 0u, 0u);

inline uGUIServerSelectSMENU::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectSMENU::MyDTI uGUIServerSelectSMENU::DTI("uGUIServerSelectSMENU", &::uGUIServerSelectBase::DTI, 5552ul, 0u, 0u);

inline uGUIServerSelectSMENUserver::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectSMENUserver::MyDTI uGUIServerSelectSMENUserver::DTI("uGUIServerSelectSMENUserver", &::uGUIServerSelectSMENU::DTI, 5552ul, 0u, 0u);

template MtTypedArray<uGUIServerSelectBase::cName>::~MtTypedArray();

template MtTypedArray<uGUIServerSelectBase::cGUIMember>::~MtTypedArray();

