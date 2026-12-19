// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIRankingBoard.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Ranking.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nQuest.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIRankingBoard::getDTI() const {
    return uGUIRankingBoard::DTI;
}

__attribute__((noinline)) uGUIRankingBoard::~uGUIRankingBoard() {
    // Approximate from the ELF
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

__attribute__((weak)) void uGUIRankingBoard::createProperty(MtPropertyList& s) {
    DDON_STUB("uGUIRankingBoard::createProperty")
    /* stub */
}

bool uGUIRankingBoard::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_RANKINGBOARD_GUI"), 129u, 1439278855l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_GMD", 0u);
}

__attribute__((weak)) void uGUIRankingBoard::setup() {
    DDON_STUB("uGUIRankingBoard::setup")
    /* stub */
}

void uGUIRankingBoard::kill() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingBoardListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingDataRankPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingDataCharacterIdPacket();
    this->uGUIBase::kill();
}

__attribute__((weak)) void uGUIRankingBoard::updatePtr() {
}

__attribute__((weak)) void uGUIRankingBoard::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIRankingBoard::setupListItem")
    /* stub */
}

void uGUIRankingBoard::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    pItem->mpInstNull->setVisible(false);
    pItem->mpInstNull->setExecute(false);
}

__attribute__((weak)) void uGUIRankingBoard::setupRankingItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIRankingBoard::setupRankingItem")
    /* stub */
}

void uGUIRankingBoard::hideRankingItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cRankingItem* pItem = static_cast<cRankingItem*>(pItemBase);
    pItem->mpInstNull->setVisible(false);
    pItem->mpInstNull->setExecute(false);
}

__attribute__((weak)) void uGUIRankingBoard::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIRankingBoard::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::moveInput() {
    DDON_STUB("uGUIRankingBoard::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::moveEvent() {
    DDON_STUB("uGUIRankingBoard::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::updateMove() {
    DDON_STUB("uGUIRankingBoard::updateMove")
    /* stub */
}

void uGUIRankingBoard::updateExit() {
    end();
}

__attribute__((weak)) void uGUIRankingBoard::createList() {
    DDON_STUB("uGUIRankingBoard::createList")
    /* stub */
}

void uGUIRankingBoard::setupList() {
    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setFocus(true);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setFocus(true);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setFocus(false);
    }
    if (mpTypeCtrl != nullptr) {
        mpTypeCtrl->setFocus(false);
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->setFocus(false);
    }
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        mList.mListCtrl.setFocus(true);
    } else {
        mList.mListCtrl.setFocus(false);
    }
}

__attribute__((weak)) void uGUIRankingBoard::adjustListCursor() {
    DDON_STUB("uGUIRankingBoard::adjustListCursor")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::updateList() {
    DDON_STUB("uGUIRankingBoard::updateList")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::setupRankBase() {
    DDON_STUB("uGUIRankingBoard::setupRankBase")
    /* stub */
}

void uGUIRankingBoard::setPlInfoPanel(u32 period, bool isJoin) {
    // Approximate from the ELF
    if (mMyRank.mpInstAnim == nullptr) {
        return;
    }
    if (mMyRank.mpObjMsgPlInfo == nullptr) {
        return;
    }
    switch (period - 1u) {
        case 0:
        {
            mMyRank.mpInstAnim->setCurrentFrame(3.0f, true);
            cGUIObjMessage* t0 = mMyRank.mpObjMsgPlInfo;
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 25u), 0u, false);
            if (mMyRank.mpObjNullState != nullptr) {
                mMyRank.mpObjNullState->setVisible(true);
            }
            break;
        }
        case 1:
        {
            if (isJoin) {
                mMyRank.mpInstAnim->setCurrentFrame(1.0f, true);
                cGUIObjMessage* t1 = mMyRank.mpObjMsgPlInfo;
                setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u), 0u, false);
                if (mMyRank.mpObjNullState != nullptr) {
                    mMyRank.mpObjNullState->setVisible(true);
                }
            } else {
                mMyRank.mpInstAnim->setCurrentFrame(2.0f, true);
                cGUIObjMessage* t4 = mMyRank.mpObjMsgPlInfo;
                setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 28u), 0u, false);
                if (mMyRank.mpObjNullState != nullptr) {
                    mMyRank.mpObjNullState->setVisible(true);
                }
            }
            break;
        }
        case 2:
        {
            mMyRank.mpInstAnim->setCurrentFrame(4.0f, true);
            cGUIObjMessage* t2 = mMyRank.mpObjMsgPlInfo;
            setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 26u), 0u, false);
            if (mMyRank.mpObjNullState != nullptr) {
                mMyRank.mpObjNullState->setVisible(true);
            }
            break;
        }
        case 3:
        {
            mMyRank.mpInstAnim->setCurrentFrame(5.0f, true);
            cGUIObjMessage* t3 = mMyRank.mpObjMsgPlInfo;
            setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 27u), 0u, false);
            if (mMyRank.mpObjNullState != nullptr) {
                mMyRank.mpObjNullState->setVisible(true);
            }
            break;
        }
        default:
        {
            mMyRank.mpInstAnim->setCurrentFrame(0.0f, true);
            setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgPlInfo), "", 0u, false);
            if (mMyRank.mpObjNullState != nullptr) {
                mMyRank.mpObjNullState->setVisible(false);
            }
            break;
        }
    }
}

__attribute__((weak)) void uGUIRankingBoard::setupTimeStr(s64 in_begin, s64 in_end) {
    DDON_STUB("uGUIRankingBoard::setupTimeStr")
    /* stub */
}

void uGUIRankingBoard::clearMyRankSpace() {
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgSortRank), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgRanking), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgRankingUnit), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgClanName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgPt), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgPtUnit), "", 0u, false);
    if (mMyRank.mpObjNullNotJoin != nullptr) {
        mMyRank.mpObjNullNotJoin->setVisible(false);
    }
    if (mMyRank.mpObjNullState == nullptr) {
        return;
    }
    mMyRank.mpObjNullState->setVisible(false);
}

__attribute__((weak)) void uGUIRankingBoard::createRank() {
    DDON_STUB("uGUIRankingBoard::createRank")
    /* stub */
}

void uGUIRankingBoard::setupRank() {
    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setFocus(true);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setFocus(true);
    }
    if (mpTypeCtrl != nullptr) {
        mpTypeCtrl->setFocus(true);
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->setFocus(true);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setFocus(true);
    }
    mList.mListCtrl.setFocus(true);
    if (mRank.mListCtrl.mInfoArray.mLength != 0) {
        mRank.mListCtrl.setFocus(true);
        mRank.mListCtrl.setEnableKey(true);
    } else {
        mRank.mListCtrl.setFocus(false);
    }
}

__attribute__((weak)) void uGUIRankingBoard::adjustRankCursor() {
    DDON_STUB("uGUIRankingBoard::adjustRankCursor")
    /* stub */
}

void uGUIRankingBoard::cancelRank() {
    resetList();
    mRank.mListCtrl.clearCursorFocus();
    mRank.mListCtrl.setSliderPos(0.0f, true);
    mRank.mListCtrl.setListPos(true);
    setFlowId(4u);
    adjustRankCursor();
    if (mFlowId == 6) {
        adjustRankCursor();
    } else {
        if (mFlowId == 4) {
            adjustListCursor();
            setupRankBase();
            resetList();
        }
    }
}

__attribute__((weak)) void uGUIRankingBoard::updateQuestName() {
    DDON_STUB("uGUIRankingBoard::updateQuestName")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::changeType(u32 in_type) {
    DDON_STUB("uGUIRankingBoard::changeType")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::resetList() {
    DDON_STUB("uGUIRankingBoard::resetList")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::requestServer() {
    DDON_STUB("uGUIRankingBoard::requestServer")
    /* stub */
}

bool uGUIRankingBoard::requestGetBoardList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingBoardList();
}

void uGUIRankingBoard::callbackGetBoardList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestServer();
}

__attribute__((weak)) bool uGUIRankingBoard::requestGetDataRank() {
    DDON_STUB("uGUIRankingBoard::requestGetDataRank")
    return {};
}

void uGUIRankingBoard::callbackGetDataRank() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFDu;
    requestServer();
    if (!isCompleteRequest()) {
        return;
    }
    if (!mIsRankReq) {
        return;
    }
    createRank();
    if (mReqType == 1) {
        if (mRank.mPage.mpInstance != nullptr) {
            mRank.mPage.mpInstance->setVisible(false);
        }
    } else {
        if (mpPageCtrl != nullptr) {
            mRank.mPage.mNum = mpPageCtrl->getCurrentPos();
        } else {
            mRank.mPage.mNum = 0;
        }
        mRank.mPage.changeString();
        if (mRank.mPage.mpInstance != nullptr) {
            mRank.mPage.mpInstance->setVisible(true);
        }
    }
}

__attribute__((weak)) bool uGUIRankingBoard::requestGetDataCharId() {
    DDON_STUB("uGUIRankingBoard::requestGetDataCharId")
    return {};
}

void uGUIRankingBoard::callbackGetDataCharId() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestServer();
    if (!isCompleteRequest()) {
        return;
    }
    createRank();
}

bool uGUIRankingBoard::requestGetClanMember() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
        cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        return t0->getClanMemberList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanId());
    } else {
        return false;
    }
}

__attribute__((weak)) void uGUIRankingBoard::callbackGetClanMember() {
    DDON_STUB("uGUIRankingBoard::callbackGetClanMember")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::eventChangeType() {
    DDON_STUB("uGUIRankingBoard::eventChangeType")
    /* stub */
}

void uGUIRankingBoard::eventAdjustTab() {
    // Approximate from the ELF
    if (mFlowId != 6) {
        return;
    }
    cHorizontalList* t0 = mpTabCtrl;
    if (t0 != nullptr) {
        if (static_cast<unsigned int>(t0->getCurrentPos()) <= 1) {
            mRank.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0->getCurrentPos()), true, true);
            if (mpTabCtrl != nullptr) {
                if (mpTabCtrl->getCurrentPos() != static_cast<int>(mReqTab)) {
                    mReqTab = static_cast<u32>(mpTabCtrl->getCurrentPos());
                    mReqPage = 0;
                    if (mpPageCtrl != nullptr) {
                        mpPageCtrl->setCurrentPos(0, false);
                    }
                    mRank.mListCtrl.setSliderPos(0.0f, true);
                    if (mReqTab == 0) {
                        mRequestFlag = mRequestFlag | 2u;
                        requestServer();
                    }
                }
            } else {
                if (mReqTab != 0) {
                    mReqTab = 0;
                    mReqPage = 0;
                    if (mpPageCtrl != nullptr) {
                        mpPageCtrl->setCurrentPos(0, false);
                    }
                    mRank.mListCtrl.setSliderPos(0.0f, true);
                    if (mReqTab == 0) {
                        mRequestFlag = mRequestFlag | 2u;
                        requestServer();
                    }
                }
            }
        } else {
            if (mpTabCtrl->getCurrentPos() != static_cast<int>(mReqTab)) {
                mReqTab = static_cast<u32>(mpTabCtrl->getCurrentPos());
                mReqPage = 0;
                if (mpPageCtrl != nullptr) {
                    mpPageCtrl->setCurrentPos(0, false);
                }
                mRank.mListCtrl.setSliderPos(0.0f, true);
                if (mReqTab == 0) {
                    mRequestFlag = mRequestFlag | 2u;
                    requestServer();
                }
            }
        }
    } else {
        mRank.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
        if (mpTabCtrl != nullptr) {
            if (mpTabCtrl->getCurrentPos() != static_cast<int>(mReqTab)) {
                mReqTab = static_cast<u32>(mpTabCtrl->getCurrentPos());
                mReqPage = 0;
                if (mpPageCtrl != nullptr) {
                    mpPageCtrl->setCurrentPos(0, false);
                }
                mRank.mListCtrl.setSliderPos(0.0f, true);
                if (mReqTab == 0) {
                    mRequestFlag = mRequestFlag | 2u;
                    requestServer();
                }
            }
        } else {
            if (mReqTab != 0) {
                mReqTab = 0;
                mReqPage = 0;
                if (mpPageCtrl != nullptr) {
                    mpPageCtrl->setCurrentPos(0, false);
                }
                mRank.mListCtrl.setSliderPos(0.0f, true);
                if (mReqTab == 0) {
                    mRequestFlag = mRequestFlag | 2u;
                    requestServer();
                }
            }
        }
    }
    setFlowId(5u);
}

__attribute__((weak)) u32 uGUIRankingBoard::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIRankingBoard::evCtrlDecide")
    return {};
}

u32 uGUIRankingBoard::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIRankingBoard::evCtrlCancelForce(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIRankingBoard::evCtrlChangeType(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIRankingBoard::evCtrlPage(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

inline uGUIRankingBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::MyDTI uGUIRankingBoard::DTI("uGUIRankingBoard", &::uGUIBase::DTI, 8912ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIRankingBoard::MyDTI::newInstance() const {
    DDON_STUB("uGUIRankingBoard::MyDTI::newInstance")
    return nullptr;
}

uGUIRankingBoard::stList::stList() : mpObjPolyMaskBottom(static_cast<cGUIObjPolygon*>(nullptr)), mpObjPolyMaskCenter(static_cast<cGUIObjPolygon*>(nullptr)), mpObjPolyMaskTop(static_cast<cGUIObjPolygon*>(nullptr)), mpObjMsgNotice(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTitleSub(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTitle(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnimFrame(static_cast<cGUIInstAnimation*>(nullptr)) {
    mPointerPos.x = MtVector2::Zero.x;
    mPointerPos.y = MtVector2::Zero.y;
    mListTop = 0.0f;
    mListOffset = 0.0f;
}

const MtDTI& uGUIRankingBoard::cListItem::getDTI() const {
    return uGUIRankingBoard::cListItem::DTI;
}

inline uGUIRankingBoard::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cListItem::MyDTI uGUIRankingBoard::cListItem::DTI("uGUIRankingBoard::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 152ul, 0u, 0u);

MtObject* uGUIRankingBoard::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cListItem;
}

uGUIRankingBoard::stRanking::stRanking() {
    DDON_STUB("uGUIRankingBoard::stRanking::stRanking")
    /* stub */
}

const MtDTI& uGUIRankingBoard::cRankingItem::getDTI() const {
    return uGUIRankingBoard::cRankingItem::DTI;
}

inline uGUIRankingBoard::cRankingItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cRankingItem::MyDTI uGUIRankingBoard::cRankingItem::DTI("uGUIRankingBoard::cRankingItem", &::uGUIBase::cScrollListItemBase::DTI, 184ul, 0u, 0u);

MtObject* uGUIRankingBoard::cRankingItem::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cRankingItem;
}

const MtDTI& uGUIRankingBoard::cListInfo::getDTI() const {
    return uGUIRankingBoard::cListInfo::DTI;
}

inline uGUIRankingBoard::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cListInfo::MyDTI uGUIRankingBoard::cListInfo::DTI("uGUIRankingBoard::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 96ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIRankingBoard::cListInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIRankingBoard::cListInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIRankingBoard::cRankingInfo::getDTI() const {
    return uGUIRankingBoard::cRankingInfo::DTI;
}

inline uGUIRankingBoard::cRankingInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cRankingInfo::MyDTI uGUIRankingBoard::cRankingInfo::DTI("uGUIRankingBoard::cRankingInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIRankingBoard::cRankingInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cRankingInfo;
}

