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

const MtDTI& uGUIAchievement::getDTI() const {
    return uGUIAchievement::DTI;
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

__attribute__((weak)) void uGUIAchievement::setup() {
    DDON_STUB("uGUIAchievement::setup")
    /* stub */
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

__attribute__((weak)) void uGUIAchievement::setFlowId(u32 flow_id, bool is_create_list, bool is_keep_pos) {
    DDON_STUB("uGUIAchievement::setFlowId")
    /* stub */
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

__attribute__((weak)) void uGUIAchievement::moveEvent() {
    DDON_STUB("uGUIAchievement::moveEvent")
    /* stub */
}

void uGUIAchievement::updateMove() {
    // Approximate from the ELF
    mMain.mClose.uGUIBase::cReferenceUICloseBtn::update();
    mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
    f32 t0 = getDeltaTime();
    mCate.mListCtrl.uGUIBase::cScrollList::update(t0);
    mList.mListCtrl.uGUIBase::cScrollList::update(t0);
    mList.mList[0].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mList.mList[1].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mList.mList[2].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mList.mList[3].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mList.mList[4].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mList.mList[5].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mList.mList[6].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mList.mList[7].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    if (mList.mListCtrl.length() != 0) {
        u32 v0_0 = mList.mListCtrl.length();
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (i0_3 >= v0_0) {
                v1_0 = v0_0;
            } else {
                if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(i0_3)] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    static_cast<uGUIAchievement::cListInfo*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(i0_3)])->updateTexLoad();
                    v1_0 = mList.mListCtrl.length();
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mFlowId == 5) {
        if (mpSystemMsg != nullptr) {
            if (mpSystemMsg->mResult == RESULT_EXIT) {
                s32 t1 = mpSystemMsg->getChoicePos(-1);
                if (static_cast<unsigned int>(t1) <= 2) {
                    if (mFilter == static_cast<unsigned int>(t1)) {
                        if (mpSystemMsg != nullptr) {
                            mpSystemMsg->mEndType = 0;
                            mpSystemMsg->end();
                        }
                        mpSystemMsg = nullptr;
                        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                        setFlowId(mNextFlowId, false, false);
                    } else {
                        mFilter = static_cast<u32>(t1);
                        if (mpSystemMsg != nullptr) {
                            mpSystemMsg->mEndType = 0;
                            mpSystemMsg->end();
                        }
                        mpSystemMsg = nullptr;
                        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                        setFlowId(mNextFlowId, true, false);
                    }
                } else {
                    if (mpSystemMsg != nullptr) {
                        mpSystemMsg->mEndType = 0;
                        mpSystemMsg->end();
                    }
                    mpSystemMsg = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    setFlowId(mNextFlowId, false, false);
                }
            }
        } else {
            mpSystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            setFlowId(mNextFlowId, false, false);
        }
    }
}

void uGUIAchievement::updateExit() {
    end();
}

__attribute__((weak)) void uGUIAchievement::init() {
    DDON_STUB("uGUIAchievement::init")
    /* stub */
}

__attribute__((weak)) void uGUIAchievement::setupCate() {
    DDON_STUB("uGUIAchievement::setupCate")
    /* stub */
}

void uGUIAchievement::setupCateItem(u32 index, MT_CTSTR pName, s32& top_pos, s32& list_pos, bool isReceiveEnable) {
    // Approximate from the ELF
    if (index <= 6u) {
        uGUIAchievement::cCateInfo* t0 = new (16u) uGUIAchievement::cCateInfo;
        t0->mTopPos = static_cast<float>(top_pos);
        s32 t1 = list_pos;
        s32 t2 = mCate.mListHeight;
        t0->mBottomPos = static_cast<float>(t1 + t2);
        t0->mMouseTopPos = static_cast<float>(t1);
        t0->mMouseBottomPos = static_cast<float>(t1 + t2);
        t0->mpName = pName;
        t0->mIsReceiveEnable = isReceiveEnable;
        if (t0 != nullptr) {
            u32 t3 = mCate.mListCtrl.mInfoArray.mLength;
            u32 t4 = mCate.mListCtrl.mInfoArray.mBufsiz;
            if (t3 < t4) {
                mCate.mListCtrl.mInfoArray.mLength = t3 + 1u;
                mCate.mListCtrl.mInfoArray.mpArray[t3] = static_cast<MtObject*>(t0);
                s32 t8 = list_pos;
                list_pos = t2 + t8;
                top_pos = list_pos;
            } else {
                void* t5 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t4 + 32u) * 8, 16u);
                memset(t5, 0, static_cast<size_t>(t4 + 32u) * 8);
                memcpy(t5, static_cast<const void*>(mCate.mListCtrl.mInfoArray.mpArray), static_cast<size_t>(mCate.mListCtrl.mInfoArray.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCate.mListCtrl.mInfoArray.mpArray));
                mCate.mListCtrl.mInfoArray.mpArray = static_cast<MtObject* *>(t5);
                mCate.mListCtrl.mInfoArray.mBufsiz = t4 + 32u;
                u32 t6 = mCate.mListCtrl.mInfoArray.mLength;
                mCate.mListCtrl.mInfoArray.mLength = t6 + 1u;
                mCate.mListCtrl.mInfoArray.mpArray[t6] = static_cast<MtObject*>(t0);
                s32 t7 = mCate.mListHeight;
                s32 t8 = list_pos;
                list_pos = t7 + t8;
                top_pos = list_pos;
            }
        } else {
            s32 t8 = list_pos;
            list_pos = t2 + t8;
            top_pos = list_pos;
        }
    }
}

__attribute__((weak)) void uGUIAchievement::createList(bool is_keep_pos) {
    DDON_STUB("uGUIAchievement::createList")
    /* stub */
}

__attribute__((weak)) void uGUIAchievement::decideList() {
    DDON_STUB("uGUIAchievement::decideList")
    /* stub */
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

__attribute__((weak)) void uGUIAchievement::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIAchievement::setupListItem")
    /* stub */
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

__attribute__((weak)) void uGUIAchievement::requestNext() {
    DDON_STUB("uGUIAchievement::requestNext")
    /* stub */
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

__attribute__((weak)) void uGUIAchievement::setupReceiveEnableList(const AchieveRewardCommonVec& list) {
    DDON_STUB("uGUIAchievement::setupReceiveEnableList")
    /* stub */
}

__attribute__((weak)) void uGUIAchievement::eventAdjustCursor() {
    DDON_STUB("uGUIAchievement::eventAdjustCursor")
    /* stub */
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

u32 uGUIAchievement::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(70u);
    return 1;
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

__attribute__((weak)) MtObject* uGUIAchievement::MyDTI::newInstance() const {
    DDON_STUB("uGUIAchievement::MyDTI::newInstance")
    return nullptr;
}

uGUIAchievement::stCateList::stCateList() : mpInstAnimMask(static_cast<cGUIInstAnimation*>(nullptr)) {
    mListHeight = 0;
    mHeadHeight = 0;
    mListToHead = 0;
}

const MtDTI& uGUIAchievement::cCateItem::getDTI() const {
    return uGUIAchievement::cCateItem::DTI;
}

MtObject* uGUIAchievement::cCateItem::MyDTI::newInstance() const {
    return new (16u) uGUIAchievement::cCateItem;
}

const MtDTI& uGUIAchievement::cListItem::getDTI() const {
    return uGUIAchievement::cListItem::DTI;
}

__attribute__((weak)) MtObject* uGUIAchievement::cListItem::MyDTI::newInstance() const {
    DDON_STUB("uGUIAchievement::cListItem::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIAchievement::cCateInfo::getDTI() const {
    return uGUIAchievement::cCateInfo::DTI;
}

MtObject* uGUIAchievement::cCateInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAchievement::cCateInfo;
}

const MtDTI& uGUIAchievement::cListInfo::getDTI() const {
    return uGUIAchievement::cListInfo::DTI;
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

MtObject* uGUIAchievement::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAchievement::cListInfo;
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

