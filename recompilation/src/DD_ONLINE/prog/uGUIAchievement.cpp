// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIAchievement.h"
#include "Protocol/PacketData/Achievement.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjTextureRef.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAchievement.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const s32 trophy_frame_table[5] = {
    0,
    0,
    2,
    1,
    0,
};

MtObject* uGUIAchievement::MyDTI::newInstance() const {
    return new (16u) uGUIAchievement;
}

MtObject* uGUIAchievement::cCateItem::MyDTI::newInstance() const {
    return new (16u) uGUIAchievement::cCateItem;
}

MtObject* uGUIAchievement::cCateInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAchievement::cCateInfo;
}

MtObject* uGUIAchievement::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIAchievement::cListItem;
}

MtObject* uGUIAchievement::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAchievement::cListInfo;
}

void uGUIAchievement::cListInfo::updateTexLoad() {
    if (!mIsLoading) {
        return;
    }
    if (mpLoader != nullptr) {
        mpLoader->update(0.0f);
        if (mpLoader->isComplete()) {
            cListItem* pItem = static_cast<cListItem*>(mpItem);
            if (pItem != nullptr) {
                if (pItem->mpObjTexRewardIcon != nullptr) {
                    rTexture* pTex = static_cast<rTexture*>(mpLoader->uGUIBase::cArcLoader::createRes(&mpLoader->mSearchId.mStr[0]));
                    if (pTex != nullptr) {
                        pItem->mpObjTexRewardIcon->setReferenceTexture(pTex);
                        if (pItem->mpObjTexRewardIcon != nullptr) {
                            pItem->mpObjTexRewardIcon->setVisible(true);
                        }
                        pTex->release();
                    }
                    mIsLoading = false;
                } else {
                    mIsLoading = false;
                }
            } else {
                mIsLoading = false;
            }
        }
    } else {
        mIsLoading = false;
    }
}

uGUIAchievement::~uGUIAchievement() {
    if (mpGMDWallPaperInfoRes != nullptr) {
        mpGMDWallPaperInfoRes->release();
        mpGMDWallPaperInfoRes = nullptr;
    }
    if (mpGMDWallPaperNameRes != nullptr) {
        mpGMDWallPaperNameRes->release();
        mpGMDWallPaperNameRes = nullptr;
    }
    if (mpGMDCateRes != nullptr) {
        mpGMDCateRes->release();
        mpGMDCateRes = nullptr;
    }
    if (mpGMDInfoRes != nullptr) {
        mpGMDInfoRes->release();
        mpGMDInfoRes = nullptr;
    }
    if (mpGMDMenuCmn != nullptr) {
        mpGMDMenuCmn->release();
        mpGMDMenuCmn = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer() != nullptr) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAchievementGetProgressListPacket();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAchievementGetRewardListPacket();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAchievementGetFurnitureRewardListPacket();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAchievementGetReceiveableRewardListPacket();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAchievementRewardReceivePacket();
    }
}

void uGUIAchievement::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIAchievement::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ACHIEVEMENT_GUI"), 129u, 1464852386l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDRes == nullptr) {
        if ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDMenuCmn == nullptr) {
        if ((mpGMDMenuCmn = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENU_COMMON_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDInfoRes == nullptr) {
        if ((mpGMDInfoRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ACHIEVEMENT_INFO_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDCateRes == nullptr) {
        if ((mpGMDCateRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ACHIEVEMENT_CATEGORY_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDWallPaperNameRes == nullptr) {
        if ((mpGMDWallPaperNameRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ARISENCARD_BACKGROUND_NAME_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDWallPaperInfoRes == nullptr) {
        if ((mpGMDWallPaperInfoRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ARISENCARD_BACKGROUND_INFO_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    return true;
}

void uGUIAchievement::updatePtr() {
    if (mpSystemMsg == nullptr) {
        return;
    }
    if (mpSystemMsg->isEnable()) {
        return;
    }
    mpSystemMsg = nullptr;
}

void uGUIAchievement::kill() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    this->uGUIBase::kill();
}

__attribute__((weak)) void uGUIAchievement::setup() {
    DDON_STUB("uGUIAchievement::setup")
    /* stub */
}

u32 uGUIAchievement::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(70u);
    return 1;
}

void uGUIAchievement::setupCateItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    if (pItemBase->mpInstBase != nullptr) {
        pItemBase->mpInstBase->setPositionY(pInfoBase->mBottomPos - static_cast<float>(mCate.mListHeight));
    }
    cCateItem* pItem = static_cast<cCateItem*>(pItemBase);
    cCateInfo* pInfo = static_cast<cCateInfo*>(pInfoBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), pInfo->mpName, 0u, false);
    if (pItem->mpInstAnimGetIcon == nullptr) {
        return;
    }
    pItem->mpInstAnimGetIcon->setVisible(pInfo->mIsReceiveEnable);
}

void uGUIAchievement::hideCateItem(uGUIBase::cScrollListItemBase* pItemBase) {
}

void uGUIAchievement::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    cGUIUtility::setPosY(pItem->mpInstBase, mList.mListTop + pInfo->mTopPos);
    const bool isReward = pInfo->mRewardType != REWARD_TYPE_NONE;
    const u32 seq_id = isReward ? 1000000u : 1u;
    setSequenceId(pItem->mpInstAnimMsg, seq_id, true);
    setStatusGauge(static_cast<cGUIObject*>(pItem->mpObjTexGauge), nullptr, static_cast<f32>(pInfo->mNum), static_cast<f32>(pInfo->mMax), false);
    setMsgAnalyzerWork(0u, static_cast<s32>(pInfo->mNum));
    setMsgAnalyzerWork(1u, static_cast<s32>(pInfo->mMax));
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), getMsg(5u), 0u, false);
    if (isReward) {
        cGUIUtility::setVisible(pItem->mpInstAnimGetIcon, pInfo->mIsReceiveEnable);
        const u32 msg_index = pInfo->mIsReceiveEnable ? 10u : (pInfo->mIsReceived ? 11u : 9u);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgGetStatus), getMsg(msg_index), 0u, false);
        switch (pInfo->mRewardType) {
        case REWARD_TYPE_WALL_PAPER:
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), getWallPaperName(pInfo->mMsgIndex), 0u, false);
            setMsgAnalyzerWork(0u, static_cast<s32>(pInfo->mMax));
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgExp), getWallPaperInfo(pInfo->mMsgIndex), 0u, false);
            pInfo->mIsLoading = true;
            pInfo->updateTexLoad();
            cGUIUtility::setVisible(pItem->mpInstAnimIconRef, true);
            {
                const u32 seq_id = pInfo->isComplete() ? 1u : 1000001u;
                setSequenceId(pItem->mpInstAnimIconRef, seq_id, false);
            }
            break;
        case REWARD_TYPE_FURNITURE:
            {
                MtString str;
                cGUIUtility::makeItemName(str, pInfo->mItemId, 0u);
                setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), str.ptr(), 0u, false);
                mTempStr.format("%s\n%s", static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(pInfo->mMsgIndex), getInfoMsg(pInfo->mMsgIndex));
                setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgExp), mTempStr.ptr(), 0u, false);
                pItem->mItemIcon.setIconFromId(pInfo->mItemId);
                pItem->mItemIcon.setVisible(true);
            }
            break;
        default:
            break;
        }
    } else {
        const f32 icon_frame = static_cast<f32>(pInfo->mCategory);
        setObjFrame(static_cast<cGUIObject*>(pItem->mpObjTexIcon00), icon_frame);
        setObjFrame(static_cast<cGUIObject*>(pItem->mpObjTexIcon01), icon_frame);
        const f32 trophy_frame = static_cast<f32>(pInfo->mTrophyFrame);
        setObjFrame(static_cast<cGUIObject*>(pItem->mpObjColIcon00), trophy_frame);
        setObjFrame(static_cast<cGUIObject*>(pItem->mpObjColIcon01), trophy_frame);
        setObjFrame(static_cast<cGUIObject*>(pItem->mpObjTexIconLight), trophy_frame);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(pInfo->mMsgIndex), 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgExp), getInfoMsg(pInfo->mMsgIndex), 0u, false);
        cGUIUtility::setVisible(pItem->mpInstAnimIcon, true);
    }
}

void uGUIAchievement::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgExp), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgGetStatus), "", 0u, false);
    if (pItem->mpObjTexRewardIcon != nullptr) {
        pItem->mpObjTexRewardIcon->setVisible(false);
    }
    if (pItem->mpInstAnimGetIcon != nullptr) {
        pItem->mpInstAnimGetIcon->setVisible(false);
    }
    if (pItem->mpInstAnimIconRef != nullptr) {
        pItem->mpInstAnimIconRef->setVisible(false);
    }
    if (pItem->mpInstAnimIcon != nullptr) {
        pItem->mpInstAnimIcon->setVisible(false);
    }
    if (pItem->mItemIcon.mpInstances.elems[0] != nullptr) {
        pItem->mItemIcon.mpInstances.elems[0]->cGUIInstance::setVisible(false);
    }
    if (pItem->mItemIcon.mpInstances.elems[1] != nullptr) {
        pItem->mItemIcon.mpInstances.elems[1]->cGUIInstance::setVisible(false);
    }
    if (pItem->mItemIcon.mpInstances.elems[2] == nullptr) {
        return;
    }
    pItem->mItemIcon.mpInstances.elems[2]->cGUIInstance::setVisible(false);
}

u32 uGUIAchievement::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId == 4) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
            if ((pInfo != nullptr) && pInfo->mIsReceiveEnable) {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                setInputEvent(66u);
                return 1;
            }
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
            setInputEvent(0u);
            return 0;
        }
        if (msg != nullptr) {
            msg->changeSE = 0;
        }
        setInputEvent(0u);
    } else {
        if (mFlowId == 3) {
            if (mList.mListCtrl.mInfoArray.mLength != 0) {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                setInputEvent(66u);
                return 1;
            }
            if (msg != nullptr) {
                msg->changeSE = 20;
            }
            setInputEvent(2u);
        }
    }
    return 0;
}

u32 uGUIAchievement::evCtrlMenu(cControl::Message* msg) {
    if ((mFlowId - 3u) <= 1u) {
        if (msg != nullptr) {
            msg->changeSE = 4;
        }
        setInputEvent(67u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIAchievement::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 1;
}

u32 uGUIAchievement::evCtrlStart(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(69u);
    return 1;
}

void uGUIAchievement::updateMove() {
    mMain.mClose.update();
    mMain.mGuide.update();
    const f32 delta_time = getDeltaTime();
    mCate.mListCtrl.update(delta_time);
    mList.mListCtrl.update(delta_time);
    for (u32 i = 0; i < stList::list_num; i++) {
        mList.mList[i].mItemIcon.update();
    }
    for (u32 i = 0; i < mList.mListCtrl.length(); i++) {
        cListInfo* pInfo = getListInfo(i);
        if (pInfo != nullptr) {
            pInfo->updateTexLoad();
        }
    }
    if (mFlowId == FLOW_FILTER) {
        updateFilter();
    }
}

void uGUIAchievement::updateExit() {
    end();
}

void uGUIAchievement::setFlowId(u32 flow_id, bool is_create_list, bool is_keep_pos) {
    mFlowId = flow_id;
    setCtrlFocus(mpDecideCtrl, false);
    setCtrlFocus(mpMenuCtrl, false);
    setCtrlFocus(mpCancelCtrl, false);
    mCate.mListCtrl.setEnableKey(false);
    mList.mListCtrl.setEnableKey(false);
    mCate.mListCtrl.setAutoDispCursorPointer(false);
    mList.mListCtrl.setAutoDispPointer(false);
    mMain.mGuide.clearGuide();
    switch (mFlowId) {
    case FLOW_INIT:
        init();
        setupCate();
        mFlowId = FLOW_CATE;
    case FLOW_CATE:
        setCtrlFocus(mpDecideCtrl, true);
        setCtrlFocus(mpMenuCtrl, true);
        setCtrlFocus(mpCancelCtrl, true);
        mList.mListCtrl.clearCursorFocus();
        mCate.mListCtrl.setDecide(false);
        mCate.mListCtrl.setEnableKey(true);
        mCate.mListCtrl.setAutoDispCursorPointer(true);
        adjustCateCursor();
        if (is_create_list) {
            createList(is_keep_pos);
        }
        mMain.mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_X, getMenuCmnMsg(20), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
        break;
    case FLOW_LIST:
        setCtrlFocus(mpDecideCtrl, true);
        setCtrlFocus(mpMenuCtrl, true);
        setCtrlFocus(mpCancelCtrl, true);
        mList.mListCtrl.setFocus(true);
        mList.mListCtrl.setEnableKey(true);
        mList.mListCtrl.setAutoDispPointer(true);
        mCate.mListCtrl.setDecide(true);
        mCate.mListCtrl.clearCursorFocus();
        if (is_create_list) {
            createList(is_keep_pos);
        }
        adjustListCursor();
        mMain.mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_X, getMenuCmnMsg(20), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
        break;
    case FLOW_FILTER:
        setupFilter();
        break;
    case FLOW_END:
        setDraw(false);
        setNextFunc(&uGUIAchievement::updateExit);
        break;
    }
    if (mFlowId == FLOW_LIST && mList.mListCtrl.length() == 0) {
        setFlowId(FLOW_CATE, false, false);
    }
}

void uGUIAchievement::init() {
    setObjectMessage(mMain.mpObjMsgTitle, getMsg(0), 0, false);
    setObjectMessage(mMain.mpObjMsgTitleSub, getMsg(1), 0, false);
    setMessageHorizontalInterval(mMain.mpObjMsgTitle, mMain.mpObjMsgTitleSub, 8.0f, true);
    const nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementGetRewardListPacket();
    if (pData != nullptr) {
        MtStringEx<64> arc_name;
        const MtTypedArray<CDataAchievementRewardProgress>& list = pData->m_BackgroundProgressList;
        for (u32 i = 0; i < list.length(); i++) {
            const CDataAchievementRewardProgress* pProgress = list[i];
            if (pProgress != nullptr) {
                uGUIBase::cTexArcLoader* pLoader = new (16u) uGUIBase::cTexArcLoader();
                pLoader->setId(pProgress->m_unRewardId);
                arc_name.format("cardback_icon_%02d_ID", pProgress->m_unRewardId - 1);
                pLoader->request(arc_name.ptr(), "RES_ID_TEX", 0.0f);
                mList.mWallPaperTexLoader.add(pLoader);
            }
        }
    }
}

void uGUIAchievement::setupCate() {
    mCate.mListCtrl.clear();
    mCate.mListCtrl.clearInfo();
    s32 top_pos = 0;
    s32 list_pos = 0;
    setupCateHeader(0, getMsg(2), top_pos, list_pos);
    setupCateItem(0, getCateMsg(0), top_pos, list_pos, false);
    setupCateItem(1, getCateMsg(1), top_pos, list_pos, false);
    setupCateItem(2, getCateMsg(2), top_pos, list_pos, false);
    setupCateItem(3, getCateMsg(3), top_pos, list_pos, false);
    setupCateItem(4, getCateMsg(4), top_pos, list_pos, false);
    setupCateHeader(1, getMsg(3), top_pos, list_pos);
    setupCateItem(5, getMsg(6), top_pos, list_pos, mReceiveEnableWallPaperList.length() != 0);
    setupCateItem(6, getMsg(8), top_pos, list_pos, mReceiveEnableFurnitureList.length() != 0);
    const s32 select_pos = mMode == 1 ? 5 : 0;
    mCate.mListCtrl.setupList(mCate.mpInstAnimMask, 3, 2, 4, select_pos, 0.0f, true);
}

void uGUIAchievement::createList(bool is_keep_pos) {
    const s32 cate = mCate.mListCtrl.getListPos();
    const bool isReward = cate >= CATE_REWARD_TOP;
    const u32 flow_id = isReward ? 4 : 3;
    setPlayingFlow(getFlow(flow_id), true);
    play(0.0f);
    clearList();
    cListInfo* pInfo;
    uGUIBase::cTexArcLoader* pLoader;
    MtTypedArray<cListInfo> sort_list;
    sort_list.setAutoDelete(false);
    switch (cate) {
    case CATE_ADV:
    case CATE_BATTLE:
    case CATE_GROW:
    case CATE_COLLECT:
    case CATE_OTHER: {
        const u32 cateSv = cate + 1;
        const nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementGetProgressListPacket();
        if (pData != nullptr) {
            const MtTypedArray<CDataAchievementProgress>& list = pData->m_AchievementProgressList;
            for (u32 i = 0; i < list.length(); i++) {
                const CAchievementProgress* pList = list[i];
                if (pList == nullptr) {
                    continue;
                }
                const cAchievementData* pRes = static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementData(pList->m_AchieveIdenfier.m_unUid);
                if (pRes == nullptr || pRes->mCategory != cateSv) {
                    continue;
                }
                pInfo = new (16u) cListInfo;
                pInfo->mCategory = cate;
                pInfo->mSortId = pList->m_AchieveIdenfier.m_unIndex;
                pInfo->mMsgIndex = pList->m_AchieveIdenfier.m_unUid;
                pInfo->mMax = pRes->mTargetNum;
                pInfo->mNum = pList->m_unCurrentNum < pInfo->mMax ? pList->m_unCurrentNum : pInfo->mMax;
                pInfo->mTrophyFrame = pRes->mTrophy < sizeof(trophy_frame_table) / sizeof(trophy_frame_table[0]) ? trophy_frame_table[pRes->mTrophy] : 0;
                sort_list.add(pInfo);
            }
        }
        break;
    }
    case CATE_WALL: {
        const nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementGetRewardListPacket();
        if (pData != nullptr) {
            const MtTypedArray<CDataAchievementRewardProgress>& list = pData->m_BackgroundProgressList;
            for (u32 i = 0; i < list.length(); i++) {
                const CDataAchievementRewardProgress* pList = list[i];
                if (pList == nullptr) {
                    continue;
                }
                pInfo = new (16u) cListInfo;
                pInfo->mRewardId = pList->m_unRewardId;
                pInfo->mMsgIndex = pInfo->mRewardId - 1;
                pInfo->mMax = pList->m_unTargetNum;
                pInfo->mNum = pList->m_unCurrentNum;
                pInfo->mSortId = pInfo->mMax;
                pInfo->mRewardType = REWARD_TYPE_WALL_PAPER;
                pInfo->mIsReceived = pList->m_bIsRecieved;
                pInfo->mIsReceiveEnable = isReceiveEnable(mReceiveEnableWallPaperList, pInfo->mRewardId);
                for (u32 j = 0; j < mList.mWallPaperTexLoader.length(); j++) {
                    pLoader = mList.mWallPaperTexLoader[j];
                    if (pLoader != nullptr && pLoader->getId() == pInfo->mRewardId) {
                        pInfo->mpLoader = pLoader;
                        break;
                    }
                }
                sort_list.add(pInfo);
            }
        }
        break;
    }
    case CATE_FURNITURE: {
        const nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementGetFurnitureRewardListPacket();
        if (pData != nullptr) {
            MtStringEx<64> arc_name;
            const MtTypedArray<CDataAchievementFurnitureReward>& list = pData->m_RewardList;
            for (u32 i = 0; i < list.length(); i++) {
                const CDataAchievementFurnitureReward* pList = list[i];
                if (pList == nullptr) {
                    continue;
                }
                const CAchievementProgress* pProgress = getAchieveProgress(pList->m_AchieveIdenfier);
                const cAchievementData* pRes = static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementData(pList->m_AchieveIdenfier.m_unUid);
                if (pProgress != nullptr && pRes != nullptr) {
                    pInfo = new (16u) cListInfo;
                    pInfo->mRewardId = pList->m_unRewardId;
                    pInfo->mItemId = pList->m_unFurnitureItemId;
                    pInfo->mSortId = pList->m_unSortId;
                    pInfo->mCategory = pRes->mCategory - 1;
                    pInfo->mMsgIndex = pList->m_AchieveIdenfier.m_unUid;
                    pInfo->mMax = pRes->mTargetNum;
                    pInfo->mNum = pProgress->m_unCurrentNum < pInfo->mMax ? pProgress->m_unCurrentNum : pInfo->mMax;
                    pInfo->mRewardType = REWARD_TYPE_FURNITURE;
                    pInfo->mIsReceived = pList->m_bIsRecieved;
                    pInfo->mIsReceiveEnable = isReceiveEnable(mReceiveEnableFurnitureList, pInfo->mRewardId);
                    sort_list.add(pInfo);
                }
            }
        }
        break;
    }
    }
    struct stSort {
        static bool sort(const cListInfo* pA, const cListInfo* pB, u32 param) {
            return pA->mSortId > pB->mSortId;
        }
    };
    sort_list.sort(stSort::sort, 0);
    u32 total = 0;
    u32 count = 0;
    for (u32 i = 0; i < sort_list.length(); i++) {
        pInfo = sort_list[i];
        total++;
        if (pInfo->isComplete()) {
            count++;
        }
        switch (mFilter) {
        case FILTER_COMPLETE:
            if (!pInfo->isComplete()) {
                if (pInfo != nullptr) {
                    delete pInfo;
                    pInfo = nullptr;
                }
            }
            break;
        case FILTER_UNCOMPLETE:
            if (pInfo->isComplete()) {
                if (pInfo != nullptr) {
                    delete pInfo;
                    pInfo = nullptr;
                }
            }
            break;
        }
        if (pInfo != nullptr) {
            pInfo->mTopPos = mList.mListOffset * mList.mListCtrl.length();
            pInfo->mBottomPos = pInfo->mTopPos + mList.mListOffset;
            mList.mListCtrl.addInfo(pInfo);
        }
    }
    const f32 disp_range = cGUIUtility::getSize(mList.mpObjPolyMaskCenter).y;
    const f32 visible_top = -cGUIUtility::getSize(mList.mpObjPolyMaskTop).y;
    const f32 visible_bottom = disp_range + cGUIUtility::getSize(mList.mpObjPolyMaskBottom).y;
    if (is_keep_pos) {
        const s32 keep_list_pos = mList.mListCtrl.getListPos();
        const f32 keep_slider_pos = mList.mListCtrl.getSliderPos();
        mList.mListCtrl.setupList(disp_range, disp_range, visible_top, visible_bottom, keep_list_pos, keep_slider_pos, true);
    } else {
        mList.mListCtrl.setupList(disp_range, disp_range, visible_top, visible_bottom, 0, 0.0f, true);
    }
    mList.mListCtrl.setMsgEventFunc(&uGUIAchievement::evCtrlListClick);
    const u32 list_num = mList.mListCtrl.length();
    MT_CTSTR notice_msg = list_num == 0 ? getMsg(14) : "";
    setObjectMessage(mList.mpObjMsgNotice, notice_msg, 0, false);
    const bool isEnableKey = mFlowId == FLOW_LIST && list_num != 0;
    mList.mListCtrl.setEnableKey(isEnableKey);
    mList.mListCtrl.clearCursorFocus();
    {
        cCateInfo* pInfo = getCateInfo();
        if (pInfo != nullptr) {
            setObjectMessage(mMain.mpObjMsgCategory, pInfo->mpName, 0, false);
        }
    }
    setObjectMessage(mMain.mpObjMsgPerVal, "", 0, false);
    setObjectMessage(mMain.mpObjMsgPerUnit, "", 0, false);
    setObjectMessage(mMain.mpObjMsgExp, "", 0, false);
    setObjectMessage(mMain.mpObjMsgNum, "", 0, false);
    switch (cate) {
    case CATE_ADV:
    case CATE_BATTLE:
    case CATE_GROW:
    case CATE_COLLECT:
    case CATE_OTHER: {
        setObjFrame(mMain.mpObjTexIcon, static_cast<f32>(cate));
        s32 per = total == 0 ? 100 : static_cast<s32>(static_cast<f32>(count) / static_cast<f32>(total) * 100.0f);
        mTempStr.format("%d", per);
        setObjectMessage(mMain.mpObjMsgPerVal, mTempStr.ptr(), 0, false);
        setObjectMessage(mMain.mpObjMsgPerUnit, getMsg(4), 0, false);
        setStatusGauge(mMain.mpObjTexGauge, nullptr, static_cast<f32>(count), static_cast<f32>(total), false);
        break;
    }
    case CATE_WALL:
        setObjFrame(mMain.mpObjTexIcon, 10.0f);
        setObjectMessage(mMain.mpObjMsgExp, getMsg(7), 0, false);
        setMsgAnalyzerWork(0, count);
        setMsgAnalyzerWork(1, total);
        setObjectMessage(mMain.mpObjMsgNum, getMsg(5), 0, false);
        break;
    case CATE_FURNITURE:
        setObjFrame(mMain.mpObjTexIcon, 11.0f);
        setObjectMessage(mMain.mpObjMsgExp, getMsg(12), 0, false);
        setMsgAnalyzerWork(0, count);
        setMsgAnalyzerWork(1, total);
        setObjectMessage(mMain.mpObjMsgNum, getMsg(5), 0, false);
        break;
    }
}

void uGUIAchievement::setupFilter() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 1;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDMenuCmn, 22u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 15u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 16u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t3 = mpSystemMsg;
        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDMenuCmn, 21u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t4 = mpSystemMsg;
        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setCancelChoicePos(3, -1);
        sUnit* t5 = sUnit::getInstance();
        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 1;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDMenuCmn, 22u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 15u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 16u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t3 = mpSystemMsg;
        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDMenuCmn, 21u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t4 = mpSystemMsg;
        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setCancelChoicePos(3, -1);
        sUnit* t5 = sUnit::getInstance();
        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUIAchievement::moveInput() {
    if ((mFlowId - 3u) <= 1u) {
        mMain.mClose.execute();
        mCate.mListCtrl.executeCtrl();
        mList.mListCtrl.executeCtrl();
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
        if (mpMenuCtrl != nullptr) {
            mpMenuCtrl->execute();
        }
    }
    if (mpCancelCtrl == nullptr) {
        return;
    }
    mpCancelCtrl->execute();
}

void uGUIAchievement::moveEvent() {
    const u32 inputevent = getInputEvent();
    if (mCate.mListCtrl.moveEvent()) {
        if (inputevent == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
            decideCate(mCate.mListCtrl.getCtrl() != nullptr && mCate.mListCtrl.getCtrl()->getCurrentPos() != mCate.mListCtrl.getCtrl()->getOldPos());
            return;
        } else if (inputevent == INPUTEVENT_SCROLLLIST_MOUSE_SELECT) {
            if (mFlowId == FLOW_LIST) {
                cancelList();
            }
        }
        adjustCateCursor();
        if (mCate.mListCtrl.getCtrl() != nullptr && mCate.mListCtrl.getCtrl()->getCurrentPos() != mCate.mListCtrl.getCtrl()->getOldPos()) {
            createList(false);
        }
    } else if (mList.mListCtrl.moveEvent()) {
        if (inputevent == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
            decideList();
            return;
        } else if (inputevent == INPUTEVENT_SCROLLLIST_MOUSE_SELECT) {
            if (mFlowId == FLOW_CATE) {
                decideCate(mCate.mListCtrl.getCtrl() != nullptr && mCate.mListCtrl.getCtrl()->getCurrentPos() != mCate.mListCtrl.getCtrl()->getOldPos());
            }
        }
        adjustListCursor();
    } else {
        switch (inputevent) {
        case INPUTEVENT_DECIDE:
            eventDecide();
            break;
        case INPUTEVENT_MENU:
            eventMenu();
            break;
        case INPUTEVENT_CANCEL:
            eventCancel();
            break;
        case INPUTEVENT_START_BTN:
        case INPUTEVENT_CLOSE:
            setFlowId(FLOW_END, false, false);
            break;
        case INPUTEVENT_ADJUST_CURSOR:
            eventAdjustCursor();
            break;
        }
    }
}

void uGUIAchievement::decideList() {
    uGUIAchievement::cListInfo * pInfo = getListInfo();
    if (pInfo != nullptr && pInfo->mIsReceiveEnable) {
        mReceiveList.deleteAll(true);
        mReceiveList.add(new (16u) CDataAchieveRewardCommon(pInfo->mRewardType, pInfo->mRewardId));
        setRequest(4);
        switch (mCate.mListCtrl.getListPos()) {
        case 5:
            setRequest(1);
            break;
        case 6:
            setRequest(2);
            break;
        default:
            break;
        }
        requestServer(4, true);
    }
}

void uGUIAchievement::eventAdjustCursor() {
    if (mFlowId == FLOW_CATE) {
        adjustCateCursor();
        createList(false);
    } else if (mFlowId == FLOW_LIST) {
        adjustListCursor();
    }
}

bool uGUIAchievement::evCtrlListClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (static_cast<unsigned int>(msg->current) < mList.mListCtrl.mInfoArray.mLength) {
                cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[msg->current]);
                if ((pInfo != nullptr) && pInfo->mIsReceiveEnable) {
                    return true;
                }
                msg->changeSE = 0;
                setInputEvent(13u);
                cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
                if (pScrollList != nullptr) {
                    pScrollList->mIsInputEvent = true;
                }
                return false;
            } else {
                msg->changeSE = 0;
                setInputEvent(13u);
                cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
                if (pScrollList != nullptr) {
                    pScrollList->mIsInputEvent = true;
                }
                return false;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

void uGUIAchievement::setupCateItem(u32 index, MT_CTSTR pName, s32& top_pos, s32& list_pos, bool isReceiveEnable) {
    if (index < CATE_NUM) {
        cCateInfo* pInfo = new (16u) cCateInfo;
        pInfo->mTopPos = top_pos;
        pInfo->mBottomPos = list_pos + mCate.mListHeight;
        pInfo->mMouseTopPos = list_pos;
        pInfo->mMouseBottomPos = list_pos + mCate.mListHeight;
        pInfo->mpName = pName;
        pInfo->mIsReceiveEnable = isReceiveEnable;
        mCate.mListCtrl.addInfo(pInfo);
        list_pos += mCate.mListHeight;
        top_pos = list_pos;
    }
}

void uGUIAchievement::requestNext() {
    if (isRequest(REQ_FLAG_RECEIVE_REWARD)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAchievement::requestReceiveReward);
            mServerCommandStatusRsv = cNetGameServer::COM_ACHIEVEMENT_REWARD_RECEIVE;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackReceiveReward);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAchievement::requestReceiveReward);
            mServerCommandStatus = cNetGameServer::COM_ACHIEVEMENT_REWARD_RECEIVE;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackReceiveReward);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_PROGRESS_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAchievement::requestGetProgressList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_ACHIEVEMENT_PROGRESS;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackGetProgressList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAchievement::requestGetProgressList);
            mServerCommandStatus = cNetGameServer::COM_GET_ACHIEVEMENT_PROGRESS;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackGetProgressList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_REWARD_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAchievement::requestGetRewardList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_ACHIEVEMENT_REWARD;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackGetRewardList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAchievement::requestGetRewardList);
            mServerCommandStatus = cNetGameServer::COM_GET_ACHIEVEMENT_REWARD;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackGetRewardList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_FURNITURE_REWARD_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAchievement::requestGetFurnitureRewardList);
            mServerCommandStatusRsv = cNetGameServer::COM_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackGetFurnitureRewardList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAchievement::requestGetFurnitureRewardList);
            mServerCommandStatus = cNetGameServer::COM_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackGetFurnitureRewardList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_RECEIVABLE_REWARD_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAchievement::requestGetReceiveableRewardList);
            mServerCommandStatusRsv = cNetGameServer::COM_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackGetReceiveableRewardList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAchievement::requestGetReceiveableRewardList);
            mServerCommandStatus = cNetGameServer::COM_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAchievement::callbackGetReceiveableRewardList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    }
    if (mRequestFlag == 0) {
        setFlowId(mNextFlowId, mIsNextInit, true);
        mIsNextInit = false;
    } else if (mFlowId != FLOW_WAIT_SERVER) {
        setFlowId(FLOW_WAIT_SERVER, false, false);
    }
}

bool uGUIAchievement::requestReceiveReward() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->achievementReceiveReward(mReceiveList);
}

void uGUIAchievement::callbackReceiveReward() {
    nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementRewardReceivePacket();
    if (t0 != nullptr) {
        setupReceiveEnableList(t0->m_RewardList);
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAchievementRewardReceivePacket();
    if (mReceiveList.mLength != 0) {
        u32 v0_0 = mReceiveList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mReceiveList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mReceiveList.mpArray[i0_3];
                v1_0 = mReceiveList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReceiveList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mReceiveList.mpArray));
    }
    mReceiveList.mpArray = nullptr;
    mReceiveList.mBufsiz = 0;
    mReceiveList.mLength = 0;
    sGUI* t1 = sGUI::getInstance();
    static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(mpGMDRes, 13u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
    mRequestFlag = mRequestFlag & 0xFFFFFFEFu;
    requestNext();
}

bool uGUIAchievement::requestGetProgressList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementProgress();
}

void uGUIAchievement::callbackGetProgressList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestNext();
}

bool uGUIAchievement::requestGetRewardList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementReward();
}

void uGUIAchievement::callbackGetRewardList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFDu;
    requestNext();
}

bool uGUIAchievement::requestGetFurnitureRewardList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFurnitureReward();
}

void uGUIAchievement::callbackGetFurnitureRewardList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestNext();
}

bool uGUIAchievement::requestGetReceiveableRewardList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementReceivableReward();
}

void uGUIAchievement::callbackGetReceiveableRewardList() {
    const nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementGetReceiveableRewardListPacket();
    if (pData != nullptr) {
        setupReceiveEnableList(pData->m_RewardList);
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAchievementGetReceiveableRewardListPacket();
    mRequestFlag = mRequestFlag & 0xFFFFFFF7u;
    requestNext();
}

void uGUIAchievement::setupReceiveEnableList(const AchieveRewardCommonVec& list) {
    mReceiveEnableWallPaperList.deleteAll(true);
    mReceiveEnableFurnitureList.deleteAll(true);
    for (u32 i = 0; i < list.length(); i++) {
        const CAchieveRewardCommon* pList = list[i];
        if (pList != nullptr) {
            if (pList->m_ucType == REWARD_TYPE_FURNITURE) {
                mReceiveEnableFurnitureList.add(new (16u) CDataAchieveRewardCommon(*pList));
            } else if (pList->m_ucType == REWARD_TYPE_WALL_PAPER) {
                mReceiveEnableWallPaperList.add(new (16u) CDataAchieveRewardCommon(*pList));
            }
        }
    }
    if (mCate.mListCtrl.length() != 0) {
        {
            cCateInfo* pInfo = static_cast<cCateInfo*>(mCate.mListCtrl.getInfo(CATE_WALL));
            if (pInfo != nullptr) {
                pInfo->mIsReceiveEnable = mReceiveEnableWallPaperList.length() != 0;
            }
        }
        {
            cCateInfo* pInfo = static_cast<cCateInfo*>(mCate.mListCtrl.getInfo(CATE_FURNITURE));
            if (pInfo != nullptr) {
                pInfo->mIsReceiveEnable = mReceiveEnableFurnitureList.length() != 0;
            }
        }
        mCate.mListCtrl.setupAllItem();
    }
}

const MtDTI& uGUIAchievement::getDTI() const {
    return uGUIAchievement::DTI;
}

const MtDTI& uGUIAchievement::cListItem::getDTI() const {
    return uGUIAchievement::cListItem::DTI;
}

const MtDTI& uGUIAchievement::cListInfo::getDTI() const {
    return uGUIAchievement::cListInfo::DTI;
}

const MtDTI& uGUIAchievement::cCateInfo::getDTI() const {
    return uGUIAchievement::cCateInfo::DTI;
}

const MtDTI& uGUIAchievement::cCateItem::getDTI() const {
    return uGUIAchievement::cCateItem::DTI;
}

inline uGUIAchievement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAchievement::MyDTI uGUIAchievement::DTI("uGUIAchievement", &::uGUIBase::DTI, 10336ul, 0u, 0u);

inline uGUIAchievement::cCateItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAchievement::cCateItem::MyDTI uGUIAchievement::cCateItem::DTI("uGUIAchievement::cCateItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUIAchievement::cCateInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAchievement::cCateInfo::MyDTI uGUIAchievement::cCateInfo::DTI("uGUIAchievement::cCateInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIAchievement::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAchievement::cListItem::MyDTI uGUIAchievement::cListItem::DTI("uGUIAchievement::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 608ul, 0u, 0u);

inline uGUIAchievement::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAchievement::cListInfo::MyDTI uGUIAchievement::cListInfo::DTI("uGUIAchievement::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 88ul, 0u, 0u);

template MtTypedArray<uGUIAchievement::cListInfo>::~MtTypedArray();

template MtTypedArray<uGUIBase::cScrollListInfoBase>::~MtTypedArray();

template MtTypedArray<uGUIBase::cScrollListItemBase>::~MtTypedArray();

template MtTypedArray<uGUIBase::cTexArcLoader>::~MtTypedArray();

template cControl* uGUIBase::createControl<cControl>(int, const unsigned int*, int);

