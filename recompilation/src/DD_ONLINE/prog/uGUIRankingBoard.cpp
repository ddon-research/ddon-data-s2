// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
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

namespace {
static const f32 rank_icon_frame[4] = {
    0x0p+0f,
    0x1p+0f,
    0x1p+1f,
    0x1.8p+1f,
};
}

namespace {
u32 num = 9008;
}

namespace {
static bool my_rank_debug;
}

MtObject* uGUIRankingBoard::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard;
}

MtObject* uGUIRankingBoard::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cListItem;
}

MtObject* uGUIRankingBoard::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cListInfo;
}

MtObject* uGUIRankingBoard::cRankingItem::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cRankingItem;
}

MtObject* uGUIRankingBoard::cRankingInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cRankingInfo;
}

uGUIRankingBoard::~uGUIRankingBoard() {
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

void uGUIRankingBoard::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "my_rank_debug", &my_rank_debug, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "num", &num, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ランキング更新", static_cast<MT_MFUNC>(&::uGUIRankingBoard::createRank), 0u);
}

__attribute__((weak)) void uGUIRankingBoard::createRank() {
    DDON_STUB("uGUIRankingBoard::createRank")
    /* stub */
}

bool uGUIRankingBoard::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_RANKINGBOARD_GUI"), 129u, 1439278855l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_GMD", 0u);
}

void uGUIRankingBoard::kill() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingBoardListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingDataRankPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingDataCharacterIdPacket();
    this->uGUIBase::kill();
}

void uGUIRankingBoard::updatePtr() {
}

__attribute__((weak)) void uGUIRankingBoard::setup() {
    DDON_STUB("uGUIRankingBoard::setup")
    /* stub */
}

void uGUIRankingBoard::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    pItem->mpInstNull->setVisible(true);
    pItem->mpInstNull->setExecute(true);
    pItem->mpInstNull->setPositionY(mList.mListTop + pInfo->mTopPos);
    const bool isHolding = pInfo->mState == 1 || pInfo->mState == 2 || pInfo->mState == 3;
    const f32 frame = isHolding ? 1.0f : 2.0f;
    pItem->mpObjTexIcon->setCurrentFrame(frame, true);
    if (cGUIUtility::getPastTime(pInfo->mEndTime) < 1209600ull) {
        cGUIUtility::setVisible(pItem->mpInstAnimNewIcon, true);
    } else {
        cGUIUtility::setVisible(pItem->mpInstAnimNewIcon, false);
    }
    if (isHolding) {
        setObjectMessage(pItem->mpObjMsgState, getGMDMsg(20, 0), 0, false);
    } else {
        setObjectMessage(pItem->mpObjMsgState, getGMDMsg(21, 0), 0, false);
    }
    if (sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(nQuest::QUEST_ID(pInfo->mQuestId))) {
        mTempStr = sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(pInfo->mQuestId));
        pInfo->mIsLoadQuestName = false;
    } else {
        mTempStr.format("");
        pInfo->mIsLoadQuestName = true;
        sQuestManagerExt::getInstance()->loadQuestResource(nQuest::QUEST_ID(pInfo->mQuestId));
    }
    setObjectMessage(pItem->mpObjMsgTitle, mTempStr, 0, false);
    setupTimeStr(pInfo->mBeginTime, pInfo->mEndTime);
    setObjectMessage(pItem->mpObjMsgPeriod, getGMDMsg(19, 0), 0, false);
}

void uGUIRankingBoard::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    pItem->mpInstNull->setVisible(false);
    pItem->mpInstNull->setExecute(false);
}

u32 uGUIRankingBoard::evCtrlCancelForce(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

void uGUIRankingBoard::setupRankingItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    const CRankingData* pData = getRankData(index);
    if (pData != nullptr) {
        if (pItemBase == nullptr || pInfoBase == nullptr) {
            return;
        }
        cRankingItem* pItem = static_cast<cRankingItem*>(pItemBase);
        cRankingInfo* pInfo = static_cast<cRankingInfo*>(pInfoBase);
        pItem->mpInstNull->setVisible(true);
        pItem->mpInstNull->setExecute(true);
        pItem->mpInstNull->setPositionY(mRank.mListTop + pInfo->mTopPos);
        MtString charName;
        cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, pData->m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrFirstName.ptr(), pData->m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrLastName.ptr(), nullptr);
        setObjectMessage(pItem->mpObjMsgName, charName, 0, false);
        setObjectMessage(pItem->mpObjMsgClanName, pData->m_CommunityCharacterBaseInfo.m_wstrClanName, 0, false);
        setObjectMessage(pItem->mpObjMsgRanking, getGMDMsgValNum(24, 0, pData->m_unRank, -1, -1), 0, false);
        setObjectMessage(pItem->mpObjMsgRankingUnit, getGMDMsg(4, 0), 0, false);
        setObjectMessage(pItem->mpObjMsgPt, getGMDMsgValNum(18, 0, pData->m_llScore, -1, -1), 0, false);
        setObjectMessage(pItem->mpObjMsgPtUnit, getCmnMsg(18), 0, false);
        setObjectMessage(pItem->mpObjNullSortRank, getGMDMsgValNum(18, 0, pData->m_unSerial, -1, -1), 0, false);
        setObjectMessage(pItem->mpObjMsgSortRank, mTempStr, 0, false);
        pInfo->mRank = pData->m_unRank;
        setObjFrame(pItem->mpObjTexIcon, pData->m_unRank <= 3 ? rank_icon_frame[pData->m_unRank] : 0.0f);
        if (index % 2 == 0) {
            cGUIUtility::setVisible(pItem->mpObjTexBase, true);
        } else {
            cGUIUtility::setVisible(pItem->mpObjTexBase, false);
        }
    } else {
        hideRankingItem(pItemBase);
    }
}

void uGUIRankingBoard::hideRankingItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cRankingItem* pItem = static_cast<cRankingItem*>(pItemBase);
    pItem->mpInstNull->setVisible(false);
    pItem->mpInstNull->setExecute(false);
}

u32 uGUIRankingBoard::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId != 6) {
        if (mFlowId != 4) {
            return 0;
        } else {
            s32 v1_0;
            if (mList.mListCtrl.getCtrl() == nullptr) {
                v1_0 = 0;
            } else {
                v1_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
            }
            if (static_cast<unsigned int>(v1_0) >= (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3864))) {
                return 0;
            }
            unsigned long v3_0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3880)) + (static_cast<long>(v1_0) * 8)) + 0);
            if (v3_0 == 0) {
                return 0;
            }
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_0) + 48)) != 3) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_0) + 48)) != 5) {
                    return 0;
                }
            }
            if (mRank.mTotalNum == 0) {
                return 0;
            }
        }
    }
    setInputEvent(66u);
    return 0;
}

u32 uGUIRankingBoard::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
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

void uGUIRankingBoard::requestServer() {
    mIsCompleteRequest = false;
    if (isRequest(1)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetBoardList);
            mServerCommandStatusRsv = 0x1aa;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetBoardList);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetBoardList);
            mServerCommandStatus = 0x1aa;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetBoardList);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(8)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetClanMember);
            mServerCommandStatusRsv = 0x121;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetClanMember);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetClanMember);
            mServerCommandStatus = 0x121;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetClanMember);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(4)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetDataCharId);
            mServerCommandStatusRsv = 0x1ad;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetDataCharId);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetDataCharId);
            mServerCommandStatus = 0x1ad;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetDataCharId);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(2)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetDataRank);
            mServerCommandStatusRsv = 0x1ab;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetDataRank);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetDataRank);
            mServerCommandStatus = 0x1ab;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetDataRank);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        mIsCompleteRequest = true;
    }
}

void uGUIRankingBoard::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    setCtrlFocus(mpDecideCtrl, false);
    setCtrlFocus(mpCancelCtrl, false);
    setCtrlFocus(mpTypeCtrl, false);
    setCtrlFocus(mpPageCtrl, false);
    setCtrlFocus(mpTabCtrl, false);
    mList.mListCtrl.setFocus(false);
    mRank.mListCtrl.setEnableKey(false);
    switch (mFlowId) {
    case FLOW_INIT:
        createList();
        mFlowId = FLOW_LIST;
    case FLOW_LIST:
        setupList();
        adjustListCursor();
        setupRankBase();
        break;
    case FLOW_GET_RANK:
        setCtrlFocus(mpCancelCtrl, true);
        break;
    case FLOW_RANK:
        setupRank();
        adjustRankCursor();
        break;
    case FLOW_STATUS:
        setupStatus();
        break;
    case FLOW_END:
        setDraw(false);
        setNextFunc(&uGUIRankingBoard::updateExit);
        break;
    }
}

void uGUIRankingBoard::updateMove() {
    switch (mFlowId) {
    case FLOW_GET_LIST:
        if (isCompleteRequest()) {
            setFlowId(FLOW_INIT);
        }
        break;
    case FLOW_GET_RANK:
        if (isCompleteRequest()) {
            setFlowId(FLOW_RANK);
        }
        break;
    case FLOW_UPDATE_LIST:
        if (isCompleteRequest()) {
            updateList();
            u32 flow = mSaveFlowId;
            mSaveFlowId = 0;
            setFlowId(flow);
            resetList();
        }
        break;
    }
    switch (mFlowId) {
    case FLOW_LIST:
        if (mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime())) {
            eventAdjustCursor();
        }
        break;
    case FLOW_RANK:
        mRank.mPage.uGUIBase::cReferenceUINumPager::update();
        mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
        break;
    case FLOW_STATUS:
        mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
        if (sMenu::getInstance()->getMenuDispStatus()->moveDispStatus() == nMenu::MENU_RET_EXIT) {
            setFlowId(FLOW_RANK);
            setDraw(true);
        }
        break;
    }
    mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
    mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
    updateQuestName();
    switch (mFlowId) {
    case FLOW_INIT:
    case FLOW_LIST:
        mList.mListCtrl.setEnableKey(true);
        mRank.mListCtrl.setEnableKey(false);
        setInstanceVisible(mList.mpInstAnimFrame, true);
        setInstanceVisible(mRank.mpInstAnimFrame, false);
        break;
    case FLOW_RANK:
        mList.mListCtrl.setEnableKey(false);
        mRank.mListCtrl.setEnableKey(true);
        setInstanceVisible(mList.mpInstAnimFrame, false);
        setInstanceVisible(mRank.mpInstAnimFrame, true);
        break;
    }
}

void uGUIRankingBoard::updateExit() {
    end();
}

void uGUIRankingBoard::updateList() {
    const nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingBoardListPacket();
    if (pData == nullptr) {
        return;
    }
    const u32 listNum = mList.mListCtrl.getInfoNum();
    const MtTypedArray<CDataRankingBoard>& rankData = pData->RankingBoardList();
    const CDataRankingBoard* pParam;
    u32 rankDataNum = rankData.length();
    for (u32 idx = 0; idx < listNum; idx++) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.getInfo(idx));
        if (pInfo == nullptr) {
            continue;
        }
        const u32 boarId = pInfo->mBoardId;
        u32 updateRegisterdNum = 0;
        s64 updateModified = 0;
        u8 updateState = 0;
        for (u32 idx_rankList = 0; idx_rankList < rankDataNum; idx_rankList++) {
            pParam = rankData[idx_rankList];
            if (pParam != nullptr && boarId == pParam->m_unId) {
                updateRegisterdNum = pParam->m_unRegisterdNum;
                updateModified = pParam->m_llModified;
                updateState = pParam->m_ucState;
            }
        }
        pInfo->mRegisterdNum = updateRegisterdNum;
        pInfo->mModifiedTime = updateModified;
        if (updateState != 0) {
            pInfo->mState = updateState;
        }
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingBoardListPacket();
}

void uGUIRankingBoard::resetList() {
    const u32 index = getCtrlPos(mList.mListCtrl.getCtrl());
    if (index == mReqIndex) {
        bool isReq = false;
        if (mReqTab != TAB_WHOLE || mReqType != TYPE_DEFAULT || mReqPage != 0) {
            isReq = true;
        }
        mReqPage = 0;
        mReqType = TYPE_DEFAULT;
        mReqTab = TAB_WHOLE;
        setCtrlPos(mpTabCtrl, 0);
        setCtrlPos(mpTypeCtrl, 0);
        setCtrlPos(mpPageCtrl, 0);
        adjustRankTab();
        if (isReq) {
            setRequest(REQ_FLAG_GET_DATA_RANK);
            requestServer();
        } else {
            setCtrlPos(mRank.mListCtrl.getCtrl(), 0);
        }
    } else {
        mReqIndex = index;
        if (isDispRanking()) {
            stopRequestServerMove();
            setRequest(REQ_FLAG_GET_DATA_CHARACTER_ID);
            setRequest(REQ_FLAG_GET_DATA_RANK);
            mReqNo = getCtrlPos(mList.mListCtrl.getCtrl());
            requestServer();
            mIsRankReq = true;
        } else {
            mIsRankReq = false;
            mRank.mListCtrl.clear();
        }
        clearMyRankSpace();
        mRank.mPage.setVisible(false);
    }
}

void uGUIRankingBoard::updateQuestName() {
    for (u32 i = 0; i < mList.mListCtrl.getInfoNum(); i++) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.getInfo(i));
        if (pInfo == nullptr || !pInfo->mIsLoadQuestName) {
            continue;
        }
        cListItem* pItem = static_cast<cListItem*>(pInfo->mpItem);
        if (pItem == nullptr) {
            continue;
        }
        if (sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(nQuest::QUEST_ID(pInfo->mQuestId))) {
            pInfo->mIsLoadQuestName = false;
            if (pItem->mpObjMsgTitle != nullptr) {
                setObjectMessage(pItem->mpObjMsgTitle, sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(pInfo->mQuestId)), 0, false);
            }
        }
    }
    if (mRank.mIsLoadQuestName) {
        if (sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(nQuest::QUEST_ID(mRank.mQuestId))) {
            mTempStr = sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(mRank.mQuestId));
            setObjectMessage(mRank.mpObjMsgContentsTitle, mTempStr, 0, false);
            mRank.mIsLoadQuestName = false;
            mRank.mQuestId = 0;
        }
    }
}

void uGUIRankingBoard::createList() {
    mList.mListCtrl.clearInfo();
    const nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingBoardListPacket();
    if (pData != nullptr) {
        const MtTypedArray<CDataRankingBoard>& list = pData->m_RankingBoardList;
        const CDataRankingBoard* pParam;
        s32 list_num = list.mLength;
        for (s32 i = 0; i < list_num; ++i) {
            pParam = list[i];
            if (pParam != nullptr) {
                cListInfo* pInfo = new (16) cListInfo();
                pInfo->mBoardId = pParam->m_unId;
                pInfo->mQuestId = pParam->m_unQuestId;
                pInfo->mState = pParam->m_ucState;
                pInfo->mRegisterdNum = pParam->m_unRegisterdNum;
                pInfo->mBeginTime = pParam->m_llBegin;
                pInfo->mEndTime = pParam->m_llEnd;
                pInfo->mExpireTime = pParam->m_llExpire;
                pInfo->mModifiedTime = pParam->m_llModified;
                pInfo->mTopPos = mList.mListOffset * i;
                pInfo->mBottomPos = pInfo->mTopPos + mList.mListOffset;
                mList.mListCtrl.addInfo(pInfo);
            }
        }
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingBoardListPacket();
        if (list_num == 0) {
            setObjectMessage(mList.mpObjMsgNotice, getGMDMsg(12, 0), 0, false);
        }
    }
    const f32 disp_range = mList.mListOffset * 7.0f;
    const f32 visible_top = -cGUIUtility::getSize(mList.mpObjPolyMaskTop).y;
    const f32 visible_bottom = disp_range + cGUIUtility::getSize(mList.mpObjPolyMaskBottom).y;
    mList.mListCtrl.setupList(disp_range, disp_range, visible_top, visible_bottom, 0, 0.0f, true);
    setObjectMessage(mList.mpObjMsgTitle, getGMDMsg(17, 0), 0, false);
    setObjectMessage(mList.mpObjMsgTitleSub, getGMDMsg(16, 0), 0, false);
    setMessageHorizontalInterval(mList.mpObjMsgTitle, mList.mpObjMsgTitleSub, 8.0f, true);
    mRank.mTab.setTabMessage(0, getGMDMsg(21, 0));
    mRank.mTab.setTabMessage(1, getGMDMsg(23, 0));
    mRank.mTab.setVisible(false);
    adjustRankTab();
    resetList();
    mIsUpdateNextFrame = true;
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

void uGUIRankingBoard::adjustListCursor() {
    for (u32 i = 0; i < mList.mListCtrl.mInfoArray.length(); i++) {
        uGUIRankingBoard::cListInfo* pInfo = static_cast<uGUIRankingBoard::cListInfo*>(mList.mListCtrl.mInfoArray[i]);
        if (pInfo == nullptr) {
            continue;
        }
        const f32 frame = (pInfo->mState == 1 || pInfo->mState == 2) ? 1.0f : (pInfo->mState == 3 ? 1.0f : 2.0f);
        uGUIRankingBoard::cListItem* pItem = static_cast<uGUIRankingBoard::cListItem*>(pInfo->mpItem);
        if (pItem == nullptr) {
            continue;
        }
        pItem->mpObjTexIcon->setCurrentFrame(frame, true);
        if (cGUIUtility::getPastTime(pInfo->mEndTime) < 1209600ull) {
            if (pItem->mpInstAnimNewIcon != nullptr) {
                pItem->mpInstAnimNewIcon->setVisible(true);
            }
        } else {
            if (pItem->mpInstAnimNewIcon != nullptr) {
                pItem->mpInstAnimNewIcon->setVisible(false);
            }
        }
    }
}

void uGUIRankingBoard::setupRankBase() {
    cListInfo* pInfo = getListInfo();
    if (pInfo == nullptr) {
        return;
    }
    if (sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(nQuest::QUEST_ID(pInfo->mQuestId))) {
        mTempStr = sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(pInfo->mQuestId));
        mRank.mIsLoadQuestName = false;
        mRank.mQuestId = 0;
    } else {
        mTempStr.format("");
        sQuestManagerExt::getInstance()->loadQuestResource(nQuest::QUEST_ID(pInfo->mQuestId));
        mRank.mQuestId = pInfo->mQuestId;
        mRank.mIsLoadQuestName = true;
    }
    setObjectMessage(mRank.mpObjMsgContentsTitle, mTempStr, 0, false);
    setupTimeStr(pInfo->mBeginTime, pInfo->mEndTime);
    setObjectMessage(mRank.mpObjMsgPeriod, getGMDMsg(5, 0), 0, false);
    setupTimeStr(pInfo->mModifiedTime);
    setObjectMessage(mRank.mpObjMsgUpdate, getGMDMsg(6, 0), 0, false);
    switch (pInfo->mState) {
    case 1:
        setObjectMessage(mRank.mpObjMsgNotice, getGMDMsg(7, 0), 0, false);
        break;
    case 2:
    case 4:
        setObjectMessage(mRank.mpObjMsgNotice, getGMDMsg(8, 0), 0, false);
        break;
    default:
        setObjectMessage(mRank.mpObjMsgNotice, "", 0, false);
        break;
    }
    mRank.mTotalNum = pInfo->mRegisterdNum < 5000 ? pInfo->mRegisterdNum : 5000;
    if (mpPageCtrl != nullptr) {
        u32 page_num = mRank.mTotalNum / 50;
        if (mRank.mTotalNum % 50 != 0) {
            page_num++;
        }
        if (page_num == 0) {
            page_num++;
        }
        mpPageCtrl->resetItemNum(page_num, nullptr, 0);
        mRank.mPage.setOwnerCtrl(mpPageCtrl);
    }
    if (mRank.mTotalNum == 0 && (pInfo->mState == 3 || pInfo->mState == 5)) {
        setObjectMessage(mRank.mpObjMsgNotice, getGMDMsg(13, 0), 0, false);
    }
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

void uGUIRankingBoard::adjustRankCursor() {
    for (u32 i = 0; i < mRank.mListCtrl.getInfoNum(); i++) {
        cRankingInfo* pInfo = static_cast<cRankingInfo*>(mRank.mListCtrl.getInfo(i));
        if (pInfo != nullptr) {
            cRankingItem* pItem = static_cast<cRankingItem*>(pInfo->mpItem);
            if (pItem != nullptr) {
                setObjFrame(pItem->mpObjTexIcon, pInfo->mRank <= 3 ? rank_icon_frame[pInfo->mRank] : 0.0f);
                if ((i & 1) != 0) {
                    cGUIUtility::setVisible(pItem->mpObjTexBase, false);
                } else {
                    cGUIUtility::setVisible(pItem->mpObjTexBase, true);
                }
            }
        }
    }
}

void uGUIRankingBoard::moveInput() {
    if (mIsUpdateNextFrame) {
        setupPointerDefaultPos();
        adjustListCursor();
        mIsUpdateNextFrame = false;
    }
    if (mFlowId == FLOW_STATUS) {
        return;
    }
    mList.mClose.execute();
    mRank.mClose.execute();
    mRank.mListCtrl.executeCtrl();
    mList.mListCtrl.executeCtrl();
    if (mpTypeCtrl != nullptr) {
        mpTypeCtrl->execute();
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->execute();
    }
    if (mFlowId == FLOW_RANK) {
        if (mReqType != TYPE_MYRANK) {
            mRank.mPage.execute();
            if (mpPageCtrl != nullptr) {
                mpPageCtrl->execute();
            }
        }
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
}

void uGUIRankingBoard::moveEvent() {
    if (mFlowId == FLOW_LIST || mFlowId == FLOW_RANK) {
        if (mList.mListCtrl.moveEvent()) {
            if (mFlowId == FLOW_RANK) {
                cancelRank();
            }
            eventAdjustCursor();
            if (mList.mListCtrl.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
                if (mFlowId == FLOW_LIST) {
                    decideList();
                }
            }
        } else if (mRank.mListCtrl.moveEvent()) {
            if (mFlowId == FLOW_LIST) {
                setFlowId(FLOW_RANK);
            }
            eventAdjustCursor();
            if (mRank.mListCtrl.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
                eventDecide();
            }
        }
    }
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        eventDecide();
        break;
    case INPUTEVENT_CANCEL:
        eventCancel();
        break;
    case INPUTEVENT_CANCEL_FORCE:
        setFlowId(FLOW_END);
        break;
    case INPUTEVENT_CHANGE_TYPE:
        eventChangeType();
        break;
    case INPUTEVENT_NUMPAGER_CLICK_L:
    case INPUTEVENT_NUMPAGER_CLICK_R:
    case INPUTEVENT_PAGE:
        eventPage();
        break;
    case INPUTEVENT_ADJUST_TAB:
        eventAdjustTab();
        break;
    }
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

void uGUIRankingBoard::eventChangeType() {
    if (mFlowId == FLOW_RANK) {
        switch (mpTypeCtrl->getCurrentPos()) {
        case 0: {
            u32 my_id = 0;
            if (my_rank_debug) {
                my_id = num;
            } else {
                my_id = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId();
            }
            const u32 list_num = mpMyRankList != nullptr ? mpMyRankList->length() : 0;
            const CRankingData* pData = nullptr;
            for (u32 i = 0; i < list_num; i++) {
                const CRankingData* t1 = mpMyRankList->at(i);
                if (t1 != nullptr && t1->m_CommunityCharacterBaseInfo.m_unCharacterID == my_id) {
                    pData = t1;
                    break;
                }
            }
            if (pData != nullptr) {
                mSaveRankPos = mRank.mListCtrl.getCurrentPos();
                changeType(TYPE_MYRANK);
                setFlowId(FLOW_GET_RANK);
            }
            break;
        }
        case 1:
            changeType(TYPE_DEFAULT);
            setFlowId(FLOW_GET_RANK);
            break;
        }
    }
}

void uGUIRankingBoard::eventAdjustTab() {
    if (mFlowId != FLOW_RANK) {
        return;
    }
    adjustRankTab();
    changeTab(getCtrlPos(mpTabCtrl));
    setFlowId(FLOW_GET_RANK);
}

void uGUIRankingBoard::changeType(u32 in_type) {
    if (mReqType != in_type) {
        mReqType = in_type;
        setCtrlPos(mpTypeCtrl, mReqType);
        switch (mReqType) {
        case TYPE_DEFAULT:
            mReqPage = getCtrlPos(mpPageCtrl);
            break;
        case TYPE_MYRANK: {
            u32 my_id = 0;
            if (my_rank_debug) {
                my_id = num;
            } else {
                my_id = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId();
            }
            const u32 list_num = mpMyRankList != nullptr ? mpMyRankList->length() : 0;
            const CRankingData* pData = nullptr;
            for (u32 i = 0; i < list_num; i++) {
                const CRankingData* t1 = mpMyRankList->at(i);
                if (t1 != nullptr && t1->m_CommunityCharacterBaseInfo.m_unCharacterID == my_id) {
                    pData = t1;
                    break;
                }
            }
            if (pData == nullptr) {
                return;
            }
            s32 serial = pData->m_unSerial;
            serial--;
            if (serial == 0) {
                mReqPage = 0;
            } else {
                mReqPage = serial / 50u;
            }
            break;
        }
        }
        mIsRankReq = true;
        setRequest(REQ_FLAG_GET_DATA_RANK);
        requestServer();
    }
}

void uGUIRankingBoard::setupTimeStr(s64 in_begin, s64 in_end) {
    MtTime begin(in_begin);
    MtTime end(in_end);
    MtString sstr;
    MtString estr;
    cGUIUtility::makeDateTimeString(begin, sstr, 0x38u);
    cGUIUtility::makeDateTimeString(end, estr, 0x38u);
    setMsgAnalyzerWork(0u, sstr);
    setMsgAnalyzerWork(1u, estr);
}

void uGUIRankingBoard::setPlInfoPanel(u32 period, bool isJoin) {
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

bool uGUIRankingBoard::requestGetBoardList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingBoardList();
}

void uGUIRankingBoard::callbackGetBoardList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestServer();
}

bool uGUIRankingBoard::requestGetClanMember() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
        cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        return t0->getClanMemberList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanId());
    } else {
        return false;
    }
}

void uGUIRankingBoard::callbackGetClanMember() {
    const ClanMemberInfoVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanMemberInfoListRef();
    const u32 list_num = list.length();
    u32 my_id = 0;
    if (my_rank_debug) {
        my_id = num;
    } else {
        my_id = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId();
    }
    bool isFindMyId = false;
    mCharIdList.deleteAll(true);
    for (u32 i = 0; i < list_num; i++) {
        if (list[i] != nullptr) {
            const u32 id = list[i]->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
            mCharIdList.add(new (16u) CDataCommonU32(id));
            if (id == my_id) {
                isFindMyId = true;
            }
        }
    }
    if (!isFindMyId) {
        mCharIdList.add(new (16u) CDataCommonU32(my_id));
    }
    clearRequest(REQ_FLAG_GET_CLAN_MEMBER);
    requestServer();
}

bool uGUIRankingBoard::requestGetDataCharId() {
    s32 v0_0;
    if (mList.mListCtrl.getCtrl() == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
    }
    bool v1_0;
    if (static_cast<unsigned int>(v0_0) < mList.mListCtrl.mInfoArray.mLength) {
        MtObject* t0 = mList.mListCtrl.mInfoArray.mpArray[v0_0];
        if (t0 != nullptr) {
            mpMyRankList = nullptr;
            mpRankList = nullptr;
            mRank.mListCtrl.clear();
            cListInfo* pInfo = static_cast<cListInfo*>(t0);
            v1_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingDataCharacterId(pInfo->mBoardId, mCharIdList);
        } else {
            v1_0 = false;
        }
    } else {
        v1_0 = false;
    }
    return v1_0;
}

void uGUIRankingBoard::callbackGetDataCharId() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestServer();
    if (!isCompleteRequest()) {
        return;
    }
    createRank();
}

bool uGUIRankingBoard::requestGetDataRank() {
    s32 v0_0;
    if (mList.mListCtrl.getCtrl() == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
    }
    bool b2_0;
    if (static_cast<unsigned int>(v0_0) < mList.mListCtrl.mInfoArray.mLength) {
        MtObject* v1_9 = mList.mListCtrl.mInfoArray.mpArray[v0_0];
        if (v1_9 == nullptr) {
            b2_0 = false;
        } else {
            mpRankList = nullptr;
            mRank.mListCtrl.clear();
            s32 v1_1 = mReqNo;
            cVerticalList* v1_0 = mList.mListCtrl.getCtrl();
            s32 v1_10;
            if (v1_0 == nullptr) {
                v1_10 = 0;
            } else {
                v1_10 = v1_0->getCurrentPos();
            }
            if (v1_1 != v1_10) {
                b2_0 = true;
            } else {
                cListInfo* pInfo = static_cast<cListInfo*>(v1_9);
                b2_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingDataRank(pInfo->mBoardId, (mReqPage * 50u) | 1u, static_cast<u8>(50));
            }
        }
    } else {
        b2_0 = false;
    }
    return b2_0;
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

const MtDTI& uGUIRankingBoard::getDTI() const {
    return uGUIRankingBoard::DTI;
}

uGUIRankingBoard::stRanking::stRanking() : mpInstNull(nullptr), mpInstAnimFrame(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpObjMsgContentsTitle(nullptr), mpObjMsgPeriod(nullptr), mpObjMsgUpdate(nullptr), mpObjMsgNotice(nullptr), mpObjMsgRank(nullptr), mpObjMsgName(nullptr), mpObjMsgClan(nullptr), mpObjMsgPoint(nullptr), mpObjPolyMaskTop(nullptr), mpObjPolyMaskCenter(nullptr), mpObjPolyMaskBottom(nullptr), mPointerPos(MtVector2::Zero), mDispTab(0), mType(0), mTotalNum(0), mListTop(0.0f), mListOffset(0.0f), mQuestId(0), mIsLoadQuestName(false) {
}

const MtDTI& uGUIRankingBoard::cRankingInfo::getDTI() const {
    return uGUIRankingBoard::cRankingInfo::DTI;
}

const MtDTI& uGUIRankingBoard::cRankingItem::getDTI() const {
    return uGUIRankingBoard::cRankingItem::DTI;
}

const MtDTI& uGUIRankingBoard::cListInfo::getDTI() const {
    return uGUIRankingBoard::cListInfo::DTI;
}

const MtDTI& uGUIRankingBoard::cListItem::getDTI() const {
    return uGUIRankingBoard::cListItem::DTI;
}

inline uGUIRankingBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::MyDTI uGUIRankingBoard::DTI("uGUIRankingBoard", &::uGUIBase::DTI, 8912ul, 0u, 0u);

inline uGUIRankingBoard::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cListItem::MyDTI uGUIRankingBoard::cListItem::DTI("uGUIRankingBoard::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 152ul, 0u, 0u);

inline uGUIRankingBoard::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cListInfo::MyDTI uGUIRankingBoard::cListInfo::DTI("uGUIRankingBoard::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 96ul, 0u, 0u);

inline uGUIRankingBoard::cRankingItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cRankingItem::MyDTI uGUIRankingBoard::cRankingItem::DTI("uGUIRankingBoard::cRankingItem", &::uGUIBase::cScrollListItemBase::DTI, 184ul, 0u, 0u);

inline uGUIRankingBoard::cRankingInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cRankingInfo::MyDTI uGUIRankingBoard::cRankingInfo::DTI("uGUIRankingBoard::cRankingInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

