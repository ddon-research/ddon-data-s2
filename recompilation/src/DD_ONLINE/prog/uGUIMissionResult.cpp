// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMissionResult.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/GP.h"
#include "../../generated/shared/GpCourseEffect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

alignas(4) unsigned char uGUIMissionResult_mChargeEffectTable_bytes[12] __asm__("_ZN17uGUIMissionResult18mChargeEffectTableE") = {0x18, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00};

MtObject* uGUIMissionResult::MyDTI::newInstance() const {
    return new (16u) uGUIMissionResult;
}

void* uGUIMissionResult::operator new(size_t sz, u32 align) {
    return uGUIMissionResult::getAllocator()->memAlloc(sz, align, uGUIMissionResult::DTI.getID());
}

MtObject* uGUIMissionResult::cPointList::MyDTI::newInstance() const {
    return new (16u) uGUIMissionResult::cPointList;
}

MtObject* uGUIMissionResult::cItemList::MyDTI::newInstance() const {
    return new (16u) uGUIMissionResult::cItemList;
}

MtObject* uGUIMissionResult::cChargeEffectInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMissionResult::cChargeEffectInfo;
}

MtObject* uGUIMissionResult::cResultScrollItem::MyDTI::newInstance() const {
    return new (16u) uGUIMissionResult::cResultScrollItem;
}

MtObject* uGUIMissionResult::cResultScrollInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMissionResult::cResultScrollInfo;
}

uGUIMissionResult::uGUIMissionResult() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGUISystemMsg(nullptr), mpGUIPopDetail(nullptr), mpInstNullList(nullptr), mpInstNullItemDetail(nullptr), mpObjMsgCntDown(nullptr), mpVLCmnCtrl(nullptr), mpHLPageCtrl(nullptr), mpHLReward(nullptr), mpHLDestReward(nullptr), mpFinishCtrl(nullptr), mDialogIdx(-1), mRnoRwdDialog(RNORD_INIT), mSizeItemIcon(0.0f), mCount(60.0f), mCountIntOld(30), mCountScore(1.0f), mCountScoreUValOld(0u), mCountScoreT(1.0f), mCountScoreTUValOld(0u), mCountScoreTechB(1.0f), mCountScoreTechBUValOld(0u), mIsOnceUpdate(false), mpObjMsgTitle(nullptr), mpCtrlTab(nullptr), mpObjMsgNoPointList(nullptr), mpObjMsgNoRewardList(nullptr), mpInstScoreBase(nullptr), mpInstUpdate(nullptr), mNowTab(RESULT_TAB_START), mIsSetup(false) {
    memset(mRows, 0, sizeof(mRows));
    mChargeEffectEnableList.deleteAll(true);
    orBaseF(BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIMissionResult"), 0u, false);
}

uGUIMissionResult::~uGUIMissionResult() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->kill();
        mpGUIPopDetail = nullptr;
    }
    if (mResultData.mResPointList.mLength != 0) {
        u32 v0_0 = mResultData.mResPointList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mResultData.mResPointList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mResultData.mResPointList.mpArray[i0_3];
                v1_0 = mResultData.mResPointList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mResultData.mResPointList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mResultData.mResPointList.mpArray));
    }
    mResultData.mResPointList.mpArray = nullptr;
    mResultData.mResPointList.mBufsiz = 0;
    mResultData.mResPointList.mLength = 0;
    if (mResultData.mRewardList.mLength != 0) {
        u32 v3_0 = mResultData.mRewardList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mResultData.mRewardList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mResultData.mRewardList.mpArray[i3_3];
                v4_0 = mResultData.mRewardList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mResultData.mRewardList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mResultData.mRewardList.mpArray));
    }
    mResultData.mRewardList.mpArray = nullptr;
    mResultData.mRewardList.mBufsiz = 0;
    mResultData.mRewardList.mLength = 0;
    if (mResultData.mDestRewardList.mLength != 0) {
        u32 v6_0 = mResultData.mDestRewardList.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mResultData.mDestRewardList.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mResultData.mDestRewardList.mpArray[i6_3];
                v7_0 = mResultData.mDestRewardList.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mResultData.mDestRewardList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mResultData.mDestRewardList.mpArray));
    }
    mResultData.mDestRewardList.mpArray = nullptr;
    mResultData.mDestRewardList.mBufsiz = 0;
    mResultData.mDestRewardList.mLength = 0;
}

bool uGUIMissionResult::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MISSION_RESULT_GUI"), 129u, 1442307639l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_MISSIONRESULT_RES_GMD", 0u);
}

void uGUIMissionResult::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
        setupResultData();
        initResultWindow();
        initResultController();
        uGUIPopDetail01* t1 = new (16u) uGUIPopDetail01(static_cast<uGUIBase*>(this), false);
        mpGUIPopDetail = t1;
        t1->mIsDraw = false;
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 5320) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 5320)) | 1;
        sUnit* t2 = sUnit::getInstance();
        t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIPopDetail), getUnitGroup());
    } else {
        setupResultData();
        initResultWindow();
        initResultController();
        uGUIPopDetail01* t1 = new (16u) uGUIPopDetail01(static_cast<uGUIBase*>(this), false);
        mpGUIPopDetail = t1;
        t1->mIsDraw = false;
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 5320) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 5320)) | 1;
        sUnit* t2 = sUnit::getInstance();
        t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIPopDetail), getUnitGroup());
    }
    mpGUIPopDetail->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMissionResult::updateInit);
}

void uGUIMissionResult::setupResultData() {
    mResultData.mDestRewardList.deleteAll(true);
    mResultData.mResPointList.deleteAll(true);
    mResultData.mRewardList.deleteAll(true);
    
    const nQuest::cCycleContentsResultInfo& resultData = sQuestManagerExt::getInstance()->getCycleContentsResultInfo();
    const MtTypedArray<nQuest::cCycleContentsResultRewardInfo>& resultRewardList = resultData.getRewardItemIdList();
    
    if (sQuestManagerExt::getInstance()->getNowCallEntryBoardContentsType() == nNetSv::CONTENT_TYPE_CYCLE) {
        mResultData.mResTitle = resultData.getSituationName();
    } else {
        mResultData.mResTitle = "";
    }
    
    u32 pointListLength = resultData.getPointList().length();
    for (u32 idx = 0; idx < pointListLength; ++idx) {
        const nQuest::cCycleContentsResultPointInfo* pInfo = resultData.getPointList()[idx];
        if (pInfo == nullptr) {
            continue;
        }
    
        switch (pInfo->getType()) {
        case nQuest::cCycleContentsResultPointInfo::RESULT_POINT_TYPE_ENEMY: {
            u32 enemyID = pInfo->getEnemyId();
            u32 enemyNum = pInfo->getEnemyNum();
            MtString name = "";
            MtString strNum = "";
            MtString strPt = "";
            nGUIExt::StringEnemyName nameEm;
            static_cast<sGUIExt*>(sGUI::getInstance())->getEnemyName(nameEm, enemyID, 1, nErosionEnemyBase::EROSION_LEVEL_NONE, false);
            strNum.format("%d", enemyNum);
            u32 addPoint = pInfo->getPoint();
            strPt.format("%d", addPoint);
            addPointList(nameEm, strNum, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 78),
                         strPt, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 18));
            break;
        }
        case nQuest::cCycleContentsResultPointInfo::RESULT_POINT_TYPE_EXTRA_BONUS: {
            MtString name = "";
            MtString strPt = "";
            u32 msgID = pInfo->getExtraBonusNo();
            name = sQuestManagerExt::getInstance()->getCycleContentsExtraBonusMsg(msgID);
            u32 addPoint = pInfo->getPoint();
            strPt.format("%d", addPoint);
            addPointList(name, "", "", strPt, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 18));
            break;
        }
        default: {
            break;
        }
        }
    }
    
    for (u32 idx = 0; idx < pointListLength; ++idx) {
        const nQuest::cCycleContentsResultPointInfo* pInfo = resultData.getPointList()[idx];
        if (pInfo == nullptr) {
            continue;
        }
        if (pInfo->getType() == nQuest::cCycleContentsResultPointInfo::RESULT_POINT_TYPE_BREAK_REGION) {
            MtString strPt = "";
            u32 addPoint = pInfo->getPoint();
            strPt.format("%d", addPoint);
            addPointList(getGMDMsg(22, 0), "", "", strPt, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 18));
        }
    }
    
    u32 pointDownRate = resultData.getPointDownRate();
    u32 deadCount = resultData.getDieCount();
    if (pointDownRate > 0) {
        cPointList* pPointElem = new (16u) cPointList();
        if (pPointElem != nullptr) {
            mResultData.mResPointList.add(pPointElem);
            MtString strColor;
            cGUIUtility::makeColorTag(strColor, sGUIExt::FONT_COLOR_ITEM_INFO_DOWN);
            pPointElem->mStrName.format("%s%s</COL>", static_cast<MT_CTSTR>(strColor), getGMDMsg(10, 0));
            pPointElem->mStrNum.format("%s%d</COL>", static_cast<MT_CTSTR>(strColor), deadCount);
            pPointElem->mStrNumClass.format("%s%s</COL>", static_cast<MT_CTSTR>(strColor), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 77));
            pPointElem->mStrPt.format("%s-%d</COL>", static_cast<MT_CTSTR>(strColor), pointDownRate);
            pPointElem->mStrPtClass.format("%s%%</COL>", static_cast<MT_CTSTR>(strColor));
        }
    }
    
    u32 pointTimeRate = resultData.getClearTimeBonusRate();
    f32 timeBonusRate = static_cast<f32>(pointTimeRate) / 100.0f;
    if (timeBonusRate > 1.0f) {
        cPointList* pPointElem = new (16u) cPointList();
        if (pPointElem != nullptr) {
            mResultData.mResPointList.add(pPointElem);
            pPointElem->mStrName.format("%s", getGMDMsg(16, 0));
            pPointElem->mStrNum = "";
            pPointElem->mStrNumClass = "";
            pPointElem->mStrPt.format("×%.1f", timeBonusRate);
            pPointElem->mStrPtClass = "";
        }
    }
    
    u32 pointTimeBonus = resultData.getTechnicalScoreTimeBonus();
    if (pointTimeBonus > 0) {
        cPointList* pPointElem = new (16u) cPointList();
        if (pPointElem != nullptr) {
            mResultData.mResPointList.add(pPointElem);
            pPointElem->mStrName.format("%s", getGMDMsg(15, 0));
            pPointElem->mStrNum = "";
            pPointElem->mStrNumClass = "";
            pPointElem->mStrPt.format("%d", pointTimeBonus);
            pPointElem->mStrPtClass.format("%s", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 18));
        }
    }
    
    {
        mResultData.mIsDestTarget = resultData.hasRegionBreakReward();
        u32 rewardListLength = resultData.getRewardItemIdList().length();
        for (u32 idx = 0; idx < rewardListLength; ++idx) {
            const nQuest::cCycleContentsResultRewardInfo* pInfo = resultData.getRewardItemIdList()[idx];
            if (pInfo == nullptr) {
                continue;
            }
            nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE type = pInfo->getType();
            if (type == nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_ITEM) {
                cItemList* pItemElem = new (16u) cItemList();
                if (pItemElem == nullptr) {
                    continue;
                }
                mResultData.mRewardList.add(pItemElem);
                pItemElem->mItemNo = pInfo->getItemId();
                pItemElem->mItemNum = pInfo->getItemNum();
            }
            if (mResultData.mIsDestTarget && type == nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_REGION_BREAK) {
                cItemList* pItemElem = new (16u) cItemList();
                if (pItemElem == nullptr) {
                    continue;
                }
                mResultData.mDestRewardList.add(pItemElem);
                pItemElem->mItemNo = pInfo->getItemId();
                pItemElem->mItemNum = pInfo->getItemNum();
            }
        }
    }
    
    {
        u32 rewardListLength = resultData.getRewardItemIdList().length();
        for (u32 idx = 0; idx < rewardListLength; ++idx) {
            const nQuest::cCycleContentsResultRewardInfo* pInfo = resultData.getRewardItemIdList()[idx];
            if (pInfo == nullptr) {
                continue;
            }
            nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE type = pInfo->getType();
            switch (type) {
            case nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_EXTRA_JOB_POINT: {
                mResultData.mBonusJP += pInfo->getJobPoint();
                break;
            }
            case nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_EXTRA_EXP: {
                mResultData.mBonusEXP += pInfo->getExp();
                break;
            }
            default: {
                break;
            }
            }
        }
    }
    
    mResultData.mScoreTech = resultData.getTechnicalScore();
    mResultData.mScoreThis = resultData.getResultPoint();
    mResultData.mBonusScore = resultData.getResultBonusPoint();
    mResultData.mScoreTotal = resultData.getResultPointTotal();
    mResultData.mScoreBestTech = resultData.getBestTechnicalScore();
    mResultData.mIsNewTechScore = resultData.isNewRecord();
    mResultData.mIsDestTarget = resultData.hasRegionBreakReward();
    mResultData.mIsRanking = resultData.isCreateRanking();
    
    if (sGame::getInstance() != nullptr) {
        mResultData.mIsCharge = false;
        setChargeEffect();
        if (mChargeEffectEnableList.length() > 0) {
            mResultData.mIsCharge = true;
        }
    }
}

__attribute__((weak)) void uGUIMissionResult::initResultWindow() {
    DDON_STUB("uGUIMissionResult::initResultWindow")
    /* stub */
}

__attribute__((weak)) void uGUIMissionResult::initResultController() {
    DDON_STUB("uGUIMissionResult::initResultController")
    /* stub */
}

void uGUIMissionResult::updateInit() {
    mIsSetup = true;
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 16384u;
    if ((t0 & 18439u) == 18434) {
        if (((t0 | 16384u) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    mScrollList.setFocus(false);
    if (mResultScrollItem[1].mpInstBase != nullptr) {
        mResultScrollItem[1].mpInstBase->setVisible(false);
    }
    mNowTab = 0;
    setRewardTab();
}

u32 uGUIMissionResult::evFinishCtrlExit(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

void uGUIMissionResult::updateRewardItemDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cResultScrollItem* pItem = static_cast<cResultScrollItem*>(pDispItem);
    cResultScrollInfo* pInfo = static_cast<cResultScrollInfo*>(pListItem);
    const f32 offsetY = 5.0f;
    if (pItem == nullptr || pInfo == nullptr) {
        return;
    }
    if (pItem->mpInstBase == nullptr) {
        return;
    }
    u32 rewardDist = getVariableInitParamU32FromId(10);
    if (mResultData.mIsDestTarget) {
        pItem->mpInstBase->setPositionY(rewardDist * Index + offsetY);
    } else {
        if (Index == 1) {
            pItem->mpInstBase->setVisible(false);
            return;
        }
        if (Index >= 2) {
            pItem->mpInstBase->setPositionY(rewardDist * (Index - 1) + offsetY);
        } else {
            pItem->mpInstBase->setPositionY(rewardDist * Index + offsetY);
        }
    }
    if (pItem->mpInstHeader != nullptr) {
        cGUIObjMessage* pObjMsg;
        getCastObject(pObjMsg, pItem->mpInstHeader, 2);
        if (pObjMsg != nullptr) {
            setObjectMessage(pObjMsg, pInfo->mpListHeader, 0, false);
            switch (Index) {
            case 0: {
                f32 posY = pItem->mpInstBase->getPositionY() + pInfo->mDistY;
                for (u32 idx = 0; idx < 8; idx++) {
                    mRewardIcon[idx].setPositionY(posY + offsetY);
                }
                if (pItem->mpInstNoReward != nullptr) {
                    bool isNoReward = mResultData.mRewardList.length() == 0;
                    pItem->mpInstNoReward->setVisible(isNoReward);
                    if (isNoReward) {
                        cGUIObject* pObj;
                        getCastObject(pObj, pItem->mpInstNoReward, 3);
                        if (pObj != nullptr) {
                            setObjectMessage(pObj, getGMDMsg(6, 0), 0, false);
                        }
                    }
                }
                break;
            }
            case 1: {
                f32 posY = pItem->mpInstBase->getPositionY() + pInfo->mDistY;
                for (u32 idx = 0; idx < 8; idx++) {
                    mRewardDestIcon[idx].setPositionY(posY + offsetY);
                }
                if (pItem->mpInstNoReward != nullptr) {
                    bool isNoReward = mResultData.mDestRewardList.length() == 0;
                    pItem->mpInstNoReward->setVisible(isNoReward);
                    if (isNoReward) {
                        cGUIObject* pObj;
                        getCastObject(pObj, pItem->mpInstNoReward, 3);
                        if (pObj != nullptr) {
                            setObjectMessage(pObj, getGMDMsg(6, 0), 0, false);
                        }
                    }
                }
                break;
            }
            case 2:
                if (mResultData.mIsCharge && sGame::getInstance() != nullptr && sGame::getInstance()->getCharData()->getOptionData().mIsDispCharges) {
                    mCharge.setVisible(true);
                    f32 posY = pItem->mpInstBase->getPositionY() + pInfo->mDistY;
                    mCharge.setPositionY(posY + offsetY);
                } else {
                    pItem->mpInstBase->setVisible(false);
                    pItem->mpInstBase->setExecute(false);
                    mCharge.setVisible(false);
                }
                break;
            }
        }
    }
}

void uGUIMissionResult::updateRewardItemHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    if (pDispItem->mpInstBase == nullptr) {
        return;
    }
    pDispItem->mpInstBase->setVisible(false);
    pDispItem->mpInstBase->setExecute(false);
}

u32 uGUIMissionResult::evCtrlTabMove(cControl::Message* msg) {
    setInputEvent(70u);
    return 1;
}

u32 uGUIMissionResult::evVLCtrlMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIMissionResult::evVLCtrlToFinish(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (mNowTab == 1) {
                msg->pSender->setCurrentPos(1, false);
            } else {
                if (mNowTab == 0) {
                    msg->pSender->setCurrentPos(2, false);
                }
            }
            setInputEvent(67u);
            return 1;
        }
    }
    return 0;
}

u32 uGUIMissionResult::evHLPageMove(cControl::Message* msg) {
    if (mNowTab == 1) {
        setInputEvent(68u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIMissionResult::evHLItemMove(cControl::Message* msg) {
    if (mNowTab == 0) {
        if (mpVLCmnCtrl != nullptr) {
            if (mpVLCmnCtrl->getCurrentPos() != 1) {
                if (mpVLCmnCtrl->getCurrentPos() == 0) {
                    setInputEvent(69u);
                    return 1;
                } else {
                    return 0;
                }
            } else {
                setInputEvent(69u);
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIMissionResult::evHLItemMoveMouse(cControl::Message* msg) {
    if (mNowTab == 0) {
        if (mpVLCmnCtrl != nullptr) {
            if (msg != nullptr) {
                if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                    if (static_cast<unsigned int>(msg->click_vol) <= 2) {
                        mpVLCmnCtrl->setCurrentPos(msg->click_vol, false);
                        setInputEvent(66u);
                        return 1;
                    } else {
                        return 0;
                    }
                } else {
                    setInputEvent(69u);
                    return 1;
                }
            } else {
                setInputEvent(69u);
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

void uGUIMissionResult::addPointList(MtString name, MtString num, MtString numClass, MtString pt, MtString ptClass) {
    cPointList* pPointElem = new (16u) cPointList();
    if (pPointElem != nullptr) {
        pPointElem->mStrName = name;
        pPointElem->mStrNum = num;
        pPointElem->mStrNumClass = numClass;
        pPointElem->mStrPt = pt;
        pPointElem->mStrPtClass = ptClass;
        mResultData.mResPointList.add(pPointElem);
    }
}

void uGUIMissionResult::setChargeEffect() {
    mChargeEffectEnableList.deleteAll(true);
    const u32 gmEffectNum = 3;
    const u32 courseNum = sGame::getInstance()->getChargeCourseNum();
    for (u32 i = 0; i < courseNum; i++) {
        sGame::chargeCourseParam* pParam = sGame::getInstance()->getChargeCourseIndex(i);
        if (pParam == nullptr) {
            continue;
        }
        if (!pParam->mIsEnable) {
            continue;
        }
        const CGPCourseInfo* pInfo = sGame::getInstance()->getChargeInfo(pParam->mCourseId);
        const MtTypedArray<CDataCommonU32>& effectList = pInfo->m_EffectUIDList;
        for (u32 j = 0; j < effectList.length(); j++) {
            const CGPCourseEffectParam* pEffect = sGame::getInstance()->getChargeEffectUID(effectList[j]->m_unvalue);
            for (u32 k = 0; k < gmEffectNum; k++) {
                if (pEffect->m_unEffectID == mChargeEffectTable[k]) {
                    switch (pEffect->m_unEffectID) {
                    case nGpCourse::GP_COURSE_EFFECT_JOB_POINT_UP:
                        if (mResultData.mBonusJP == 0) {
                            continue;
                        }
                        break;
                    case nGpCourse::GP_COURSE_EFFECT_GM_POINT_UP:
                        if (mResultData.mBonusScore == 0) {
                            continue;
                        }
                        break;
                    case nGpCourse::GP_COURSE_EFFECT_GM_REWARD_EXP_UP:
                        if (mResultData.mBonusEXP == 0) {
                            continue;
                        }
                        break;
                    default:
                        break;
                    }
                    cChargeEffectInfo* pCEInfo = new (16u) cChargeEffectInfo();
                    if (pCEInfo != nullptr) {
                        pCEInfo->mCourseId = pParam->mCourseId;
                        pCEInfo->mEffectId = pEffect->m_unEffectID;
                        mChargeEffectEnableList.add(pCEInfo);
                    }
                }
            }
        }
    }
}

void uGUIMissionResult::setRewardTab() {
    mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
    setPlayingFlow(getFlow(3u), true);
    setCommon();
    mpVLCmnCtrl->resetItemNum(3, static_cast<const u32*>(nullptr), 0);
    mpVLCmnCtrl->setCurrentPos(0, false);
    if (mpHLReward != nullptr) {
        mpHLReward->setCurrentPos(0, false);
    }
    setControl();
    mScrollList.setFocus(true);
    if (mResultData.mIsDestTarget) {
        if (mResultScrollItem[1].mpInstBase != nullptr) {
            mResultScrollItem[1].mpInstBase->setVisible(true);
        }
    }
    if (mScore.mpInst != nullptr) {
        mScore.mpInst->setSequenceId(0xF4241u);
    }
    u32 itemNum = mResultData.mRewardList.mLength;
    cReferenceUIIconItem* p0_3 = &mRewardIcon[0];
    for (unsigned int i0_11 = 0; i0_11 != 8; p0_3 += 1, i0_11 = i0_11 + 1u) {
        if (i0_11 < itemNum) {
            rItemList::rItemParam* t1 = sItemManager::getInstance()->getItemParam(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mResultData.mRewardList.getBuffer()[i0_11]) + 8));
            if (t1 != nullptr) {
                p0_3->setIconFromParam(t1);
                p0_3->setNum(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mResultData.mRewardList.getBuffer()[i0_11]) + 12));
                if (p0_3->mpInstances.elems[1] != nullptr) {
                    p0_3->mpInstances.elems[1]->cGUIInstance::setVisible(true);
                }
                if (p0_3->mpInstances.elems[0] != nullptr) {
                    p0_3->mpInstances.elems[0]->cGUIInstance::setVisible(true);
                }
                if (p0_3->mpInstances.elems[2] != nullptr) {
                    p0_3->mpInstances.elems[2]->cGUIInstance::setVisible(true);
                }
                p0_3->setVisible(true);
                p0_3->setExecuteTree(true, 3u);
            } else {
                p0_3->setEmpty();
                p0_3->setVisible(false);
                p0_3->setExecuteTree(false, 3u);
            }
        } else {
            p0_3->setEmpty();
            p0_3->setVisible(false);
            p0_3->setExecuteTree(false, 3u);
        }
    }
    cReferenceUIIconItem* p2_3 = &mRewardDestIcon[0];
    itemNum = mResultData.mDestRewardList.mLength;
    for (unsigned int i2_11 = 0; i2_11 != 8; p2_3 += 1, i2_11 = i2_11 + 1u) {
        if (i2_11 < itemNum) {
            rItemList::rItemParam* t8 = sItemManager::getInstance()->getItemParam(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mResultData.mDestRewardList.getBuffer()[i2_11]) + 8));
            if (t8 != nullptr) {
                p2_3->setIconFromParam(t8);
                p2_3->setNum(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mResultData.mDestRewardList.getBuffer()[i2_11]) + 12));
                if (p2_3->mpInstances.elems[1] != nullptr) {
                    p2_3->mpInstances.elems[1]->cGUIInstance::setVisible(true);
                }
                if (p2_3->mpInstances.elems[0] != nullptr) {
                    p2_3->mpInstances.elems[0]->cGUIInstance::setVisible(true);
                }
                if (p2_3->mpInstances.elems[2] != nullptr) {
                    p2_3->mpInstances.elems[2]->cGUIInstance::setVisible(true);
                }
                p2_3->setVisible(true);
                p2_3->setExecuteTree(true, 3u);
            } else {
                p2_3->setEmpty();
                p2_3->setVisible(false);
                p2_3->setExecuteTree(false, 3u);
            }
        } else {
            p2_3->setEmpty();
            p2_3->setVisible(false);
            p2_3->setExecuteTree(false, 3u);
        }
    }
    const u32 enableEffectNum = mChargeEffectEnableList.mLength;
    if (enableEffectNum != 0) {
        for (unsigned int i4_3 = 0;;) {
            MtObject* t15 = mChargeEffectEnableList.getBuffer()[static_cast<int>(i4_3)];
            mResultData.mIsCharge = true;
            mCharge.addData(static_cast<cChargeEffectInfo*>(t15)->mEffectId, 96u, static_cast<MT_CTSTR>(nullptr));
            if (enableEffectNum != (i4_3 + 1u)) {
                i4_3 += 1u;
            } else {
                break;
            }
        }
        if (mCharge.mpInstance != nullptr) {
            mCharge.mpInstance->setVisible(true);
        }
    }
    mCloseButton.execute();
    updateDisp();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMissionResult::updateRewardWait);
}

void uGUIMissionResult::setScoreTab() {
    mTab.uGUIBase::cReferenceUITab::setFocus(1u, true, true);
    setPlayingFlow(getFlow(5u), true);
    setCommon();
    mpVLCmnCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
    mpVLCmnCtrl->setCurrentPos(0, false);
    setControl();
    if (mScore.mpInst != nullptr) {
        if (isRanking()) {
            mScore.mpInst->setSequenceId(0xF4243u);
        } else {
            mScore.mpInst->setSequenceId(0xF4241u);
        }
    }
    mCloseButton.execute();
    updateDisp();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMissionResult::updateScoreWait);
}

void uGUIMissionResult::setCommon() {
    if (mpObjMsgTitle != nullptr) {
        setObjectMessage(mpObjMsgTitle, mResultData.mResTitle, 0, false);
    }
    if (mScoreTotal.mpInst != nullptr) {
        mScoreTotal.mpInst->setSequenceId(0xf4242);
    }
    if (isRanking()) {
        mpInstScoreBase->setSequenceId(0xf4244);
        if (mScoreTotal.mpInst != nullptr) {
            mScoreTotal.mpInst->setSequenceId(0xf4242);
        }
        if (mScoreTechBest.mpInst != nullptr) {
            mScoreTechBest.mpInst->setSequenceId(0xf4245);
        }
    } else {
        mpInstScoreBase->setSequenceId(1);
        if (mScoreTotal.mpInst != nullptr) {
            mScoreTotal.mpInst->setSequenceId(1);
        }
        if (mScoreTechBest.mpInst != nullptr) {
            mScoreTechBest.mpInst->setVisible(false);
        }
    }
    if (mpInstUpdate != nullptr) {
        mpInstUpdate->setVisible(false);
    }
    if (mpInstNullItemDetail != nullptr) {
        mpGUIPopDetail->setPos(mpInstNullItemDetail->mMat.pos());
    }
    if (mpHLReward != nullptr) {
        mpHLReward->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mPager.getOwnerCtrl() != nullptr) {
        mPager.getOwnerCtrl()->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpFinishCtrl != nullptr) {
        mpFinishCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpHLDestReward != nullptr) {
        mpHLDestReward->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
}

void uGUIMissionResult::setControl() {
    for (;;) {
        cVerticalList* t0 = mpVLCmnCtrl;
        if (t0 == nullptr) {
            goto region_b256af;
        } else {
            t0->mCtrlF = t0->mCtrlF & 0xFFFFFFF7u;
            if (mNowTab != 1) {
                if (mNowTab != 0) {
                    goto region_b256af;
                } else {
                    if (t0->getCurrentPos() == 1) {
                        if (mResultData.mIsDestTarget) {
                            if (mpHLReward != nullptr) {
                                mpHLReward->mCtrlF = mpHLReward->mCtrlF | 8u;
                            }
                            break;
                        } else {
                            t0->setCurrentPos(2 - t0->mOldPos, false);
                        }
                    } else {
                        if (t0->getCurrentPos() == 2) {
                            goto region_b25624;
                        } else {
                            if (t0->getCurrentPos() != 0) {
                                goto region_b256af;
                            } else {
                                if (mpHLReward != nullptr) {
                                    mpHLReward->mCtrlF = mpHLReward->mCtrlF & 0xFFFFFFF7u;
                                }
                                goto region_b25676;
                            }
                        }
                    }
                }
            } else {
                if (t0->getCurrentPos() == 1) {
                    goto region_b25624;
                } else {
                    if (t0->getCurrentPos() != 0) {
                        goto region_b256af;
                    } else {
                        if (mpHLReward != nullptr) {
                            mpHLReward->mCtrlF = mpHLReward->mCtrlF | 8u;
                        }
                        goto region_b255f3;
                    }
                }
            }
        }
    }
    if (mPager.getOwnerCtrl() != nullptr) {
        mPager.getOwnerCtrl()->mCtrlF = mPager.getOwnerCtrl()->mCtrlF | 8u;
    }
    if (mpFinishCtrl != nullptr) {
        mpFinishCtrl->mCtrlF = mpFinishCtrl->mCtrlF | 8u;
    }
    if (mpHLDestReward != nullptr) {
        mpHLDestReward->mCtrlF = mpHLDestReward->mCtrlF & 0xFFFFFFF7u;
    }
    goto region_b256af;
    region_b25676:;
    if (mPager.getOwnerCtrl() != nullptr) {
        mPager.getOwnerCtrl()->mCtrlF = mPager.getOwnerCtrl()->mCtrlF | 8u;
    }
    if (mpFinishCtrl != nullptr) {
        mpFinishCtrl->mCtrlF = mpFinishCtrl->mCtrlF | 8u;
    }
    goto region_b2569c;
    region_b255f3:;
    if (mPager.getOwnerCtrl() != nullptr) {
        mPager.getOwnerCtrl()->mCtrlF = mPager.getOwnerCtrl()->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpFinishCtrl != nullptr) {
        mpFinishCtrl->mCtrlF = mpFinishCtrl->mCtrlF | 8u;
    }
    goto region_b2569c;
    region_b25624:;
    if (mpHLReward != nullptr) {
        mpHLReward->mCtrlF = mpHLReward->mCtrlF | 8u;
    }
    if (mPager.getOwnerCtrl() != nullptr) {
        mPager.getOwnerCtrl()->mCtrlF = mPager.getOwnerCtrl()->mCtrlF | 8u;
    }
    if (mpFinishCtrl != nullptr) {
        mpFinishCtrl->mCtrlF = mpFinishCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    region_b2569c:;
    if (mpHLDestReward != nullptr) {
        mpHLDestReward->mCtrlF = mpHLDestReward->mCtrlF | 8u;
    }
    region_b256af:;
}

void uGUIMissionResult::updateDisp() {
    if (mpVLCmnCtrl == nullptr ||
        mpHLPageCtrl == nullptr ||
        mpHLReward == nullptr ||
        mpHLDestReward == nullptr) {
        return;
    }
    
    if (mNowTab == 1) {
        mpObjMsgNoRewardList->setVisible(mResultData.mResPointList.length() == 0);
        s32 sPosPage = mpHLPageCtrl->getCurrentPos();
        if (sPosPage >= 0) {
            for (u32 i = 0; i < 5; i++) {
                u32 uIdx = sPosPage * 5 + i;
                if (uIdx >= mResultData.mResPointList.length()) {
                    cGUIUtility::setVisible(mRows[i].mpInst, false);
                    continue;
                }
                cGUIUtility::setVisible(mRows[i].mpInst, true);
                setObjectMessage(mRows[i].mpObjMsgName, mResultData.mResPointList[uIdx]->mStrName, 0, false);
                setObjectMessage(mRows[i].mpObjMsgNum, mResultData.mResPointList[uIdx]->mStrNum, 0, false);
                setObjectMessage(mRows[i].mpObjMsgNumClass, mResultData.mResPointList[uIdx]->mStrNumClass, 0, false);
                setObjectMessage(mRows[i].mpObjMsgPt, mResultData.mResPointList[uIdx]->mStrPt, 0, false);
                setObjectMessage(mRows[i].mpObjMsgPtClass, mResultData.mResPointList[uIdx]->mStrPtClass, 0, false);
            }
        }
    }
    
    updateCursor();
    updateDetail();
}

void uGUIMissionResult::updateRewardWait() {
    if (mpVLCmnCtrl == nullptr) {
        return;
    }
    
    for (u32 i = 0; i < ITEMDISP_MAX; ++i) {
        mRewardIcon[i].update();
    }
    
    for (u32 i = 0; i < ITEMDISP_MAX; ++i) {
        mRewardDestIcon[i].update();
    }
    
    mCharge.update();
    
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mMode != sGUIExt::cSCM::MODE_NONE) {
        hideDetail();
        unFocusRewardIcon();
        return;
    }
    
    if (mpVLCmnCtrl != nullptr) {
        mpVLCmnCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    
    switch (mpVLCmnCtrl->getCurrentPos()) {
    case REWARD_VLID_ITEM:
    case REWARD_VLID_ITEM_DEST:
        mScrollList.update(getDeltaTime());
    
        if (mpGUIPopDetail != nullptr && mpInstNullItemDetail != nullptr) {
            if (mpGUIPopDetail->getPos() == MtVector3::Zero ||
                mpGUIPopDetail->getPos() != mpInstNullItemDetail->getMatrix().pos() ||
                mpGUIPopDetail->getPos().x < 0.0f ||
                mpGUIPopDetail->getPos().y < 0.0f) {
                hideDetail();
                mpGUIPopDetail->setPos(mpInstNullItemDetail->getMatrix().pos());
            } else {
                if (!mpGUIPopDetail->isVisible()) {
                    updateDetail();
                    updateCursor();
                }
            }
        }
        break;
    case REWARD_VLID_FINISH:
        mBtnFinish.update();
        break;
    default:
        break;
    }
    
    mCloseButton.update();
}

void uGUIMissionResult::updateScoreWait() {
    if (mpVLCmnCtrl == nullptr) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mMode != sGUIExt::cSCM::MODE_NONE) {
        return;
    }
    mpVLCmnCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
    switch (mpVLCmnCtrl->getCurrentPos()) {
    case 0:
        mPager.update();
        if (mpInstNullList != nullptr) {
            MtVector3 pos = mpInstNullList->mMat.pos();
            setPointerPosReq(MtVector2(pos.x, pos.y));
        }
        break;
    case 1:
        mBtnFinish.update();
        break;
    }
    mCloseButton.update();
}

void uGUIMissionResult::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->kill();
        mpGUIPopDetail = nullptr;
    }
    if (mResultData.mResPointList.mLength != 0) {
        u32 v0_0 = mResultData.mResPointList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mResultData.mResPointList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mResultData.mResPointList.mpArray[i0_3];
                v1_0 = mResultData.mResPointList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mResultData.mResPointList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mResultData.mResPointList.mpArray));
    }
    mResultData.mResPointList.mpArray = nullptr;
    mResultData.mResPointList.mBufsiz = 0;
    mResultData.mResPointList.mLength = 0;
    if (mResultData.mRewardList.mLength != 0) {
        u32 v3_0 = mResultData.mRewardList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mResultData.mRewardList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mResultData.mRewardList.mpArray[i3_3];
                v4_0 = mResultData.mRewardList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mResultData.mRewardList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mResultData.mRewardList.mpArray));
    }
    mResultData.mRewardList.mpArray = nullptr;
    mResultData.mRewardList.mBufsiz = 0;
    mResultData.mRewardList.mLength = 0;
    if (mChargeEffectEnableList.mLength != 0) {
        u32 v6_0 = mChargeEffectEnableList.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mChargeEffectEnableList.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mChargeEffectEnableList.mpArray[i6_3];
                v7_0 = mChargeEffectEnableList.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mChargeEffectEnableList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mChargeEffectEnableList.mpArray));
    }
    mChargeEffectEnableList.mpArray = nullptr;
    mChargeEffectEnableList.mBufsiz = 0;
    mChargeEffectEnableList.mLength = 0;
}

void uGUIMissionResult::updatePtr() {
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIPopDetail == nullptr) {
        return;
    }
    if (mpGUIPopDetail->isEnable()) {
        return;
    }
    mpGUIPopDetail = nullptr;
}

__attribute__((weak)) void uGUIMissionResult::move() {
    DDON_STUB("uGUIMissionResult::move")
    /* stub */
}

void uGUIMissionResult::updateExit() {
    end();
}

void uGUIMissionResult::updateWaitRwdDialog() {
    const nQuest::cCycleContentsResultInfo& resultData = sQuestManagerExt::getInstance()->getCycleContentsResultInfo();
    const MtTypedArray<nQuest::cCycleContentsResultRewardInfo>& resultRewardList = resultData.getRewardItemIdList();
    switch (mRnoRwdDialog) {
    case 0:
        mDialogIdx = -1;
        mRnoRwdDialog = 1;
        if (mpGUISystemMsg != nullptr) { mpGUISystemMsg->exitGUI(); }
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        break;
    case 1: {
        MtString strMsg;
        u32 uRewardNum = resultRewardList.length();
        for (u32 i = 0; i < uRewardNum; i++) {
            nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE type = resultRewardList[i]->getType();
            bool bCreate = false;
            bool hasBonus = false;
            u32 uValue = 0;
            u32 uBonusValue = 0;
            MtString strUnit;
            switch (type) {
            case nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_GOLD:
                uValue = resultRewardList[i]->getGold(); strUnit = "<UNIT GOLD>"; bCreate = true; break;
            case nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_RIM:
                uValue = resultRewardList[i]->getRim(); strUnit = "<UNIT RIM>"; bCreate = true; break;
            case nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_JOB_POINT:
                uValue = resultRewardList[i]->getJobPoint(); uBonusValue = mResultData.mBonusJP; hasBonus = uBonusValue != 0; strUnit = "<UNIT JP>"; bCreate = true; break;
            case nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_EXP:
                uValue = resultRewardList[i]->getExp(); uBonusValue = mResultData.mBonusEXP; hasBonus = uBonusValue != 0; strUnit = "<UNIT XP>"; bCreate = true; break;
            case nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_BLOOD_ORB:
                uValue = resultRewardList[i]->getBloodOrb(); strUnit = "<UNIT BO>"; bCreate = true; break;
            default: break;
            }
            if (bCreate) {
                if (strMsg.length() == 0) { strMsg.format("%s\n\n", getGMDMsg(23, 0)); }
                bool isShowCharge = sGame::getInstance() == nullptr || !sGame::getInstance()->mCharData.mCharData.mOption.mIsDispCharges;
                if (hasBonus && mResultData.mIsCharge && !isShowCharge) {
                    strMsg.format("%s%d%s(+%d)%s\n", static_cast<MT_CTSTR>(strMsg), uValue, static_cast<MT_CTSTR>(strUnit), uBonusValue, getGMDMsg(4, 0));
                } else {
                    strMsg.format("%s%d%s%s\n", static_cast<MT_CTSTR>(strMsg), uValue, static_cast<MT_CTSTR>(strUnit), getGMDMsg(4, 0));
                }
            }
        }
        if (strMsg.length() != 0) {
            if (mpGUISystemMsg != nullptr) { mpGUISystemMsg->exitGUI(); }
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            mpGUISystemMsg = new (16u) uGUISystemMsg(0, 0, false);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->setText(strMsg, -1);
                mpGUISystemMsg->setMode(0);
                mpGUISystemMsg->setPointerPosPrio(8);
                sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
            }
            mRnoRwdDialog = 2;
        }
        if (mpGUISystemMsg == nullptr) { mRnoRwdDialog = 3; }
        break;
    }
    case 2:
        if (mpGUISystemMsg == nullptr || mpGUISystemMsg->getResult() == uGUIBase::RESULT_EXIT) {
            if (mpGUISystemMsg != nullptr) { mpGUISystemMsg->exitGUI(); }
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            mRnoRwdDialog = 3;
        }
        break;
    }
}

void uGUIMissionResult::updateDetail() {
    cControl* pCtrl = nullptr;
    uGUIBase::cReferenceUIIconItem* tmpIcon = nullptr;
    u32 itemNum = 0;
    
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isMouseMove()) {
        if (mpHLReward != nullptr && mpHLReward->isMouseOver()) {
            tmpIcon = mRewardIcon;
            itemNum = mResultData.mRewardList.length();
            pCtrl = mpHLReward;
        }
        if (mpHLDestReward != nullptr && mpHLDestReward->isMouseOver()) {
            tmpIcon = mRewardDestIcon;
            itemNum = mResultData.mDestRewardList.length();
            pCtrl = mpHLDestReward;
        }
        if (pCtrl != nullptr) {
            const s32 currentPos = pCtrl->getMouseOverPos();
            if (currentPos < itemNum && tmpIcon != nullptr) {
                const u32 itemID = tmpIcon[currentPos].getItemId();
                showDetail(itemID);
                return;
            }
        }
    }
    
    if (mpHLReward != nullptr && !mpHLReward->isCtrlF(cControl::CTRLF_DISABLEKEY)) {
        tmpIcon = mRewardIcon;
        itemNum = mResultData.mRewardList.length();
        pCtrl = mpHLReward;
    }
    if (mpHLDestReward != nullptr && !mpHLDestReward->isCtrlF(cControl::CTRLF_DISABLEKEY)) {
        tmpIcon = mRewardDestIcon;
        itemNum = mResultData.mDestRewardList.length();
        pCtrl = mpHLDestReward;
    }
    if (pCtrl != nullptr) {
        const s32 currentPos = pCtrl->getCurrentPos();
        if (currentPos < itemNum && tmpIcon != nullptr) {
            const u32 itemID = tmpIcon[currentPos].getItemId();
            showDetail(itemID);
            return;
        }
    }
    
    hideDetail();
}

void uGUIMissionResult::updateCursor() {
    switch (mNowTab) {
    case RESULT_TAB_REWARD:
        updateRewardTabCursor();
        break;
    case RESULT_TAB_SCORE:
        updateScoreTabCursor();
        break;
    }
}

void uGUIMissionResult::moveInput() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mMode != 0) {
        return;
    }
    if (mRnoRwdDialog != 3) {
        return;
    }
    if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMissionResult::updateRewardWait)) {
        if (mpHLReward != nullptr) {
            mpHLReward->execute();
        }
        if (mpHLDestReward != nullptr) {
            mpHLDestReward->execute();
        }
    }
    mCloseButton.execute();
    if (mpCtrlTab != nullptr) {
        mpCtrlTab->execute();
    }
    if (mpFinishCtrl != nullptr) {
        mpFinishCtrl->execute();
    }
    if (mpVLCmnCtrl != nullptr) {
        mpVLCmnCtrl->execute();
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMissionResult::updateScoreWait))) {
        return;
    }
    mPager.execute();
    if (mpHLPageCtrl == nullptr) {
        return;
    }
    mpHLPageCtrl->execute();
}

void uGUIMissionResult::moveEvent() {
    switch (getInputEvent() - 52u) {
        case 0:
        {
            if (mpVLCmnCtrl != nullptr) {
                if (mNowTab == 1) {
                    mpVLCmnCtrl->setCurrentPos(0, false);
                    updateDisp();
                } else {
                    updateDisp();
                }
            } else {
                updateDisp();
            }
            break;
        }
        case 1:
        {
            if (mpVLCmnCtrl != nullptr) {
                if (mNowTab == 1) {
                    mpVLCmnCtrl->setCurrentPos(0, false);
                    updateDisp();
                } else {
                    updateDisp();
                }
            } else {
                updateDisp();
            }
            break;
        }
        case 14:
        {
            setControl();
            updateDisp();
            break;
        }
        case 15:
        {
            setControl();
            updateDisp();
            break;
        }
        case 16:
        {
            if (mpVLCmnCtrl != nullptr) {
                if (mNowTab == 1) {
                    mpVLCmnCtrl->setCurrentPos(0, false);
                    updateDisp();
                } else {
                    updateDisp();
                }
            } else {
                updateDisp();
            }
            break;
        }
        case 17:
        {
            updateDisp();
            break;
        }
        case 18:
        {
            evTabMove();
            break;
        }
        case 19:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMissionResult::updateExit);
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIMissionResult::evTabMove() {
    mCountScoreT = 0.0f;
    mCountScore = 0.0f;
    mCountScoreTechB = 0.0f;
    s32 t0 = mpCtrlTab->getCurrentPos();
    unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 | 16384u;
    if ((t1 & 18439u) == 18434) {
        if (((t1 | 16384u) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    mScrollList.setFocus(false);
    if (mResultScrollItem[1].mpInstBase != nullptr) {
        mResultScrollItem[1].mpInstBase->setVisible(false);
    }
    if (t0 == 1) {
        mNowTab = 1;
        setScoreTab();
    } else {
        if (t0 == 0) {
            mNowTab = 0;
            setRewardTab();
        }
    }
}

void uGUIMissionResult::updateRewardTabCursor() {
    if (mNowTab != RESULT_TAB_REWARD) {
        return;
    }
    if (mpVLCmnCtrl == nullptr) {
        return;
    }
    unFocusRewardIcon();
    mScrollList.setFocus(false);
    mScrollList.setAutoDispPointer(false);
    switch (mpVLCmnCtrl->getCurrentPos()) {
        case REWARD_VLID_ITEM: {
            if (mResultData.mRewardList.mLength > 0) {
                if (mpHLReward != nullptr) {
                    s32 itemPos = mpHLReward->getCurrentPos();
                    mRewardIcon[itemPos].setFocus(true);
                }
            } else {
                mScrollList.setFocus(true);
                mScrollList.setCurrentPos(SCROLL_ITEM_ITEM);
                mScrollList.setListPos(SCROLL_ITEM_ITEM, false);
                mScrollList.setAutoDispPointer(true);
            }
            break;
        }
        case REWARD_VLID_ITEM_DEST: {
            if (mResultData.mDestRewardList.mLength > 0) {
                if (mpHLDestReward != nullptr) {
                    s32 itemPos = mpHLDestReward->getCurrentPos();
                    mRewardDestIcon[itemPos].setFocus(true);
                }
            } else {
                mScrollList.setFocus(true);
                mScrollList.setCurrentPos(SCROLL_ITEM_DESTITEM);
                mScrollList.setListPos(SCROLL_ITEM_DESTITEM, false);
                mScrollList.setAutoDispPointer(true);
            }
            break;
        }
        default: {
            break;
        }
    }
    mBtnFinish.setFocus(mpVLCmnCtrl->getCurrentPos() == REWARD_VLID_FINISH);
}

void uGUIMissionResult::showDetail(u32 itemID) {
    if (mpGUIPopDetail == nullptr) {
        return;
    }
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(itemID);
    if (pItemParam == nullptr) {
        hideDetail();
        return;
    }
    if (mpInstNullItemDetail == nullptr) {
        return;
    }
    mpGUIPopDetail->setPos(mpInstNullItemDetail->mMat.pos());
    mpGUIPopDetail->setItemParam(nullptr, pItemParam, nCharacterData::EQUIP_SLOT_TYPE_START);
    mpGUIPopDetail->setDraw(true);
    mpGUIPopDetail->setVisible(true);
}

const MtDTI& uGUIMissionResult::getDTI() const {
    return uGUIMissionResult::DTI;
}

uGUIMissionResult::stResultData::stResultData() : mIsCharge(false), mScoreTech(0), mScoreThis(0), mBonusScore(0), mScoreTotal(0), mBonusJP(0), mBonusEXP(0), mIsDestTarget(false), mIsNewTechScore(false), mScoreBestTech(0), mIsRanking(false) {
    mResTitle = "";
    mResPointList.deleteAll(true);
    mRewardList.deleteAll(true);
    mDestRewardList.deleteAll(true);
}

const MtDTI& uGUIMissionResult::cResultScrollInfo::getDTI() const {
    return uGUIMissionResult::cResultScrollInfo::DTI;
}

const MtDTI& uGUIMissionResult::cResultScrollItem::getDTI() const {
    return uGUIMissionResult::cResultScrollItem::DTI;
}

const MtDTI& uGUIMissionResult::cChargeEffectInfo::getDTI() const {
    return uGUIMissionResult::cChargeEffectInfo::DTI;
}

const MtDTI& uGUIMissionResult::cItemList::getDTI() const {
    return uGUIMissionResult::cItemList::DTI;
}

const MtDTI& uGUIMissionResult::cPointList::getDTI() const {
    return uGUIMissionResult::cPointList::DTI;
}

inline uGUIMissionResult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMissionResult::MyDTI uGUIMissionResult::DTI("uGUIMissionResult", &::uGUIBase::DTI, 11488ul, 0u, 0u);

inline uGUIMissionResult::cPointList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMissionResult::cPointList::MyDTI uGUIMissionResult::cPointList::DTI("uGUIMissionResult::cPointList", &::MtObject::DTI, 48ul, 0u, 0u);

inline uGUIMissionResult::cItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMissionResult::cItemList::MyDTI uGUIMissionResult::cItemList::DTI("uGUIMissionResult::cItemList", &::MtObject::DTI, 16ul, 0u, 0u);

inline uGUIMissionResult::cChargeEffectInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMissionResult::cChargeEffectInfo::MyDTI uGUIMissionResult::cChargeEffectInfo::DTI("uGUIMissionResult::cChargeEffectInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline uGUIMissionResult::cResultScrollItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMissionResult::cResultScrollItem::MyDTI uGUIMissionResult::cResultScrollItem::DTI("uGUIMissionResult::cResultScrollItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUIMissionResult::cResultScrollInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMissionResult::cResultScrollInfo::MyDTI uGUIMissionResult::cResultScrollInfo::DTI("uGUIMissionResult::cResultScrollInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

template MtTypedArray<uGUIMissionResult::cChargeEffectInfo>::~MtTypedArray();

template MtTypedArray<uGUIMissionResult::cItemList>::~MtTypedArray();

template MtTypedArray<uGUIMissionResult::cPointList>::~MtTypedArray();

