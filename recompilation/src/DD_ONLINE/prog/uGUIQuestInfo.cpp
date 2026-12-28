// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nGUIExt.h"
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
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopRmcQuestInfo.h"
#include "uGUIQuestBoardBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestInfo::MyDTI uGUIQuestInfo::DTI("uGUIQuestInfo", &::uGUIBase::DTI, 8032ul, 0u, 0u);

inline uGUIQuestInfo::cRewardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestInfo::cRewardItem::MyDTI uGUIQuestInfo::cRewardItem::DTI("uGUIQuestInfo::cRewardItem", &::uGUIBase::cScrollListItemBase::DTI, 2096ul, 0u, 0u);

inline uGUIQuestInfo::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestInfo::cListInfo::MyDTI uGUIQuestInfo::cListInfo::DTI("uGUIQuestInfo::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

MtObject* uGUIQuestInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestInfo(0u);
}

void* uGUIQuestInfo::operator new(size_t sz, u32 align) {
    return uGUIQuestInfo::getAllocator()->memAlloc(sz, align, uGUIQuestInfo::DTI.getID());
}

MtObject* uGUIQuestInfo::cRewardItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestInfo::cRewardItem;
}

MtObject* uGUIQuestInfo::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestInfo::cListInfo;
}

uGUIQuestInfo::uGUIQuestInfo(u32 initFlags) : uGUIBase(initFlags | 1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpInstNull(nullptr), mFlowId(FLOW_NONE), mDrawItemId(0u), mSelectItemId(0u), mVar(), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpUDCtrl(nullptr), mpLRCtrl(nullptr), mpBtnCtrl(nullptr), mpOwner(nullptr), mpPopDetail(nullptr), mpPopBonus(nullptr), mQuestInfoResult(QUEST_INFO_RESULT_NONE), mDispPos(MtVector3::Zero), mIsCleared(true), mIsUpdateDetail(false), mIsMove(false), mIsOrderEnable(false), mIsEnd(false), mIsUpdateAfterDraw(false), mIsWaitOrderProgress(false), mMode(0u) {
    for (u32 i = 0; i < QI_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setBasePointerPriority(8, 1);
    setArcTag(rArchiveListArray::convTagId("uGUIQuestInfo"), 0, false);
}

uGUIQuestInfo::~uGUIQuestInfo() {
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

void uGUIQuestInfo::createProperty(MtPropertyList& s) {
}

bool uGUIQuestInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUEST_INFO_GUI"), 129u, 1466062383l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIQuestInfo::kill() {
    if (mpPopDetail != nullptr) {
        mpPopDetail->kill();
        mpPopDetail = nullptr;
    }
    if (mpPopBonus != nullptr) {
        mpPopBonus->kill();
        mpPopBonus = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIQuestInfo::move() {
    this->uGUIBase::move();
}

void uGUIQuestInfo::updatePtr() {
    if (mpPopDetail != nullptr) {
        if (!mpPopDetail->isEnable()) {
            mpPopDetail = nullptr;
        }
    }
    if (mpPopBonus == nullptr) {
        return;
    }
    if (mpPopBonus->isEnable()) {
        return;
    }
    mpPopBonus = nullptr;
}

void uGUIQuestInfo::adjustScale() {
    const f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    setInstanceScale(mpInstNullBase, fScaleRate);
    setPos(mDispPos * fScaleRate);
    if (mpPopBonus != nullptr) {
        const MtVector2 pos = getInstanceScreenPos(mMain.mpInstNullBonus, getPos());
        mpPopBonus->setPos(MtVector3(pos.x, pos.y, 0.0f));
    }
    if (mpPopDetail != nullptr) {
        const MtVector2 pos = getInstanceScreenPos(mMain.mpInstNullDetail, getPos());
        mpPopDetail->setPos(MtVector3(pos.x, pos.y, 0.0f));
    }
}

__attribute__((weak)) void uGUIQuestInfo::setup() {
    DDON_STUB("uGUIQuestInfo::setup")
    /* stub */
}

void uGUIQuestInfo::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    pItemBase->mpObjPointerTarget = pInfo->mpObjPointerTarget;
    pItemBase->mpInstPointerTarget = pInfo->mpInstPointerTarget;
}

void uGUIQuestInfo::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
}

u32 uGUIQuestInfo::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    if (mFlowId == 2) {
        const u32 pos = mpUDCtrl != nullptr ? mpUDCtrl->getCurrentPos() : 0;
        if (pos >= mDetail.mScrollCtrl.mInfoArray.length()) {
            const u32 select = mpBtnCtrl != nullptr ? mpBtnCtrl->getCurrentPos() : 0;
            if (select == 0) {
                if (!mIsWaitOrderProgress) {
                    if (mIsOrderEnable && mIndexData.getScheduleId() != nQuest::INVALID_SCHEDULE_ID) {
                        if (msg != nullptr) {
                            msg->changeSE = 4;
                        }
                        setInputEvent(66);
                    } else {
                        if (sQuestManagerExt::getInstance()->getQuestOrderNowNum() < sQuestManagerExt::getInstance()->getQuestOrderMaxNum()) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 300), 1, nullptr, nullptr, 0, 0, true);
                        } else {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 301), 1, nullptr, nullptr, 0, 0, true);
                        }
                        if (msg != nullptr) {
                            msg->changeSE = 20;
                        }
                        setInputEvent(2);
                    }
                    return 1;
                }
            } else {
                return evCtrlCancel(msg);
            }
        }
    }
    return 0;
}

u32 uGUIQuestInfo::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (mFlowId == 2) {
            msg->changeSE = 5;
            setInputEvent(67u);
            return 1;
        }
    } else {
        if (mFlowId == 2) {
            setInputEvent(67u);
            return 1;
        }
    }
    return 0;
}

u32 uGUIQuestInfo::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    if (mFlowId == FLOW_INFO) {
        if (msg != nullptr) {
            if (msg->pSender == mpUDCtrl) {
                const u32 select = mpUDCtrl != nullptr ? mpUDCtrl->getCurrentPos() : 0;
                if (select < mDetail.mScrollCtrl.mInfoArray.length()) {
                    if (mpLRCtrl != nullptr) {
                        mpLRCtrl->setCurrentPos(0, false);
                    }
                } else if (mIsOrderEnable) {
                    if (mpBtnCtrl != nullptr) {
                        mpBtnCtrl->setCurrentPos(0, false);
                    }
                } else {
                    if (mpBtnCtrl != nullptr) {
                        mpBtnCtrl->setCurrentPos(1, false);
                    }
                }
            }
            msg->changeSE = 2;
        }
        setInputEvent(68);
    }
    return 0;
}

u32 uGUIQuestInfo::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mFlowId == FLOW_WAIT || mFlowId == FLOW_INFO) {
            const bool isWait = (mFlowId == FLOW_WAIT);
            if (msg->pSender == mDetail.mScrollCtrl.mpVCtrl) {
                if (isWait) {
                    if (mpOwner != nullptr) {
                        mpOwner->setInfoFlow();
                    }
                    setFocus(true);
                    setFlowId(FLOW_INFO);
                }
                if (mpLRCtrl != nullptr) {
                    mpLRCtrl->setCurrentPos(msg->click_vol, false);
                }
                if (mpUDCtrl != nullptr) {
                    mpUDCtrl->setCurrentPos(mpUDCtrl->getItemNum() - 2, false);
                }
                return evCtrlAdjustCursor(msg);
            }
            if (msg->pSender == mpBtnCtrl) {
                if (isWait) {
                    if (mpOwner != nullptr) {
                        mpOwner->setInfoFlow();
                    }
                    setFocus(true);
                    setFlowId(FLOW_INFO);
                    if (mpUDCtrl != nullptr) {
                        mpUDCtrl->setCurrentPos(mpUDCtrl->getItemNum() - 1, false);
                    }
                    eventAdjustCursor();
                    if (mpBtnCtrl == nullptr || mpBtnCtrl->getCurrentPos() == BTN_YES) {
                        return evCtrlDecide(msg);
                    }
                } else {
                    if (mpUDCtrl != nullptr) {
                        mpUDCtrl->setCurrentPos(mpUDCtrl->getItemNum() - 1, false);
                    }
                    eventAdjustCursor();
                    if (mpBtnCtrl == nullptr || mpBtnCtrl->getCurrentPos() == BTN_YES) {
                        return evCtrlDecide(msg);
                    }
                    return evCtrlCancel(msg);
                }
            }
        }
        msg->changeSE = 0;
    }
    return 0;
}

void uGUIQuestInfo::updateMove() {
    if (mIsWaitOrderProgress) {
        if (sQuestManagerExt::getInstance()->isQuestOrderProgress(mIndexData.getScheduleId())) {
            order();
            mIsWaitOrderProgress = false;
        }
    }
    if (mIsEnd) {
        setEndType(ENDTYPE_KILL);
        setFlowId(FLOW_END);
        return;
    }
    if (mFlowId == FLOW_ORDER_WAIT) {
        updateOrderWait();
    } else if (mFlowId == FLOW_WAIT) {
        updateWait();
    }
    if (!mIsUpdateDetail) {
        mMain.mBtnYes.setEnable(mIsOrderEnable);
        bool isDrawName = false;
        cListInfo* pInfo = static_cast<cListInfo*>(mDetail.mScrollCtrl.getInfo(mDetail.mReward.mRewardIndex));
        if (pInfo != nullptr && pInfo->mIsReward) {
            isDrawName = pInfo->mIsMouseCheck;
        }
        for (u32 i = 0; i < 5; ++i) {
            uGUIBase::cReferenceUIIconItem& icon = mDetail.mReward.mReward[i].mIcon;
            icon.update();
            icon.setAutoDispName(isDrawName, true);
        }
        mDetail.mScrollCtrl.update(getDeltaTime());
        mMain.mBtnYes.update();
        mMain.mBtnNo.update();
        updateItemDetail();
    }
    mTexLoader.update(getDeltaTime());
}

void uGUIQuestInfo::updateExit() {
    end();
    if (mpPopDetail != nullptr) {
        mpPopDetail->mIsDraw = false;
    }
    if (mpPopBonus == nullptr) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) != 18434) {
        return;
    }
    mpPopBonus->callbackChangeVisibleTrueToFalse();
}

void uGUIQuestInfo::order() {
    mQuestInfoResult = QUEST_INFO_RESULT_DECIDE;
    u32 next_flow = FLOW_WAIT;
    if (nQuest::getQuestLogDispType(mIndexData.getQuestType()) == 2) {
        sQuestManagerExt::getInstance()->requestOrderLightQuest(mIndexData.getScheduleId());
        next_flow = FLOW_ORDER_WAIT;
    }
    mIsMove = false;
    setFlowId(next_flow);
    clearFocus();
}

void uGUIQuestInfo::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpUDCtrl != nullptr) {
        mpUDCtrl->mCtrlF = mpUDCtrl->mCtrlF | 8u;
    }
    if (mpLRCtrl != nullptr) {
        mpLRCtrl->mCtrlF = mpLRCtrl->mCtrlF | 8u;
    }
    if (mpBtnCtrl != nullptr) {
        mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF | 8u;
    }
    clearFocus();
    u32 v8_0 = mFlowId;
    if (v8_0 != 4) {
        if (v8_0 != 2) {
            if (v8_0 == 1) {
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            }
            return;
        } else {
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpUDCtrl != nullptr) {
                mpUDCtrl->mCtrlF = mpUDCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
            adjustCursor();
            return;
        }
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestInfo::updateExit);
        return;
    }
}

void uGUIQuestInfo::updateItemDetail() {
    bool isMouseOver = false;
    cControl* pCtrl = mDetail.mScrollCtrl.getCtrl();
    if (pCtrl && pCtrl->isMouseOver()) {
        const s32 pos = pCtrl->getMouseOverClickVol();
        if (pos >= 0 && pos < cRewardItem::reward_num) {
            const u32 item_id = mDetail.mReward.mReward[pos].mIcon.getItemId();
            if (mDrawItemId != item_id) {
                setupItemDetail(item_id);
            }
            return;
        }
    }
    if (!isMouseOver) {
        if (mSelectItemId) {
            if (mDrawItemId != mSelectItemId) {
                setupItemDetail(mSelectItemId);
            }
        } else {
            hideItemDetail();
        }
    }
}

void uGUIQuestInfo::clearFocus() {
    for (u32 i = 0; i < 5; ++i) {
        mDetail.mReward.mReward[i].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    }
    mMain.mBtnYes.setFocus(false);
    mMain.mBtnNo.uGUIBase::cReferenceUIButton::setFocus(false);
    mDetail.mScrollCtrl.setAutoDispPointer(false);
}

void uGUIQuestInfo::adjustCursor() {
    if (mpLRCtrl != nullptr) {
        mpLRCtrl->mCtrlF = mpLRCtrl->mCtrlF | 8u;
    }
    if (mpBtnCtrl != nullptr) {
        mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF | 8u;
    }
    if (mpPopDetail != nullptr) {
        mpPopDetail->mIsDraw = false;
        mMain.mGuide.setDispBit(0u);
    }
    mDrawItemId = 0;
    mSelectItemId = 0;
    if (mpPopBonus != nullptr) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16) = t0 | 2048u;
        if ((t0 & 18439u) == 18434) {
            if (((t0 | 2048u) & 18439u) != 18434) {
                mpPopBonus->callbackChangeVisibleTrueToFalse();
            }
        }
    }
    clearFocus();
    s32 v4_9;
    if (mpUDCtrl == nullptr) {
        v4_9 = 0;
    } else {
        v4_9 = mpUDCtrl->getCurrentPos();
    }
    s32 v5_10;
    if (mpLRCtrl == nullptr) {
        v5_10 = 0;
    } else {
        v5_10 = mpLRCtrl->getCurrentPos();
    }
    if (static_cast<unsigned int>(v4_9) >= mDetail.mScrollCtrl.mInfoArray.mLength) {
        cHorizontalList* t2 = mpBtnCtrl;
        if (t2 != nullptr) {
            t2->mCtrlF = t2->mCtrlF & 0xFFFFFFF7u;
            if (t2->mCurrentPos != 0) {
                mMain.mBtnNo.uGUIBase::cReferenceUIButton::setFocus(true);
                return;
            }
        }
        (&mMain.mBtnYes)->setFocus(true);
        return;
    } else {
        mDetail.mScrollCtrl.setListPos(static_cast<u32>(v4_9), false);
        if (static_cast<unsigned int>(v4_9) < mDetail.mScrollCtrl.mInfoArray.mLength) {
            MtObject* * v6_1 = mDetail.mScrollCtrl.mInfoArray.mpArray;
            if (v6_1[v4_9] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v6_1[v4_9]) + 56)) != 0) {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v6_1[v4_9]) + 8)) != 0) {
                        if (static_cast<unsigned int>(v5_10) <= 4) {
                            if (mpLRCtrl != nullptr) {
                                mpLRCtrl->mCtrlF = mpLRCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                            (&mDetail.mReward.mReward[static_cast<unsigned int>(v5_10)].mIcon)->setFocus(true);
                            u32 t1 = mDetail.mReward.mReward[static_cast<unsigned int>(v5_10)].mIcon.getItemId();
                            mSelectItemId = t1;
                            setupItemDetail(t1);
                            return;
                        }
                    }
                }
            }
        }
    }
    u32 v8_0;
    if (mDetail.mScrollCtrl.mpOwner == nullptr) {
        v8_0 = 10;
    } else {
        v8_0 = mDetail.mScrollCtrl.mpOwner->getBasePointerPriority();
    }
    mDetail.mScrollCtrl.mIsAutoDispPointer = true;
    mDetail.mScrollCtrl.mPointerPrio = v8_0;
}

void uGUIQuestInfo::moveInput() {
    if (mpOwner != nullptr && mpOwner->mInputEventId != 0) {
        return;
    }
    if (mQuestInfoResult != 0) {
        return;
    }
    switch (mFlowId) {
        case FLOW_WAIT:
            if (mIsMove) {
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            } else if (!mIsUpdateDetail && mIndexData.getScheduleId() != nQuest::INVALID_SCHEDULE_ID) {
                if (mpLRCtrl != nullptr) {
                    mpLRCtrl->execute();
                }
                if (mpBtnCtrl != nullptr) {
                    mpBtnCtrl->execute();
                }
            }
            break;
        case FLOW_INFO:
            mIsOrderEnable = sQuestManagerExt::getInstance()->isEnableOrderButton(mIndexData.getScheduleId());
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mpUDCtrl != nullptr) {
                mpUDCtrl->execute();
            }
            if (mpLRCtrl != nullptr) {
                mpLRCtrl->execute();
            }
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->execute();
            }
            mDetail.mScrollCtrl.executeCtrl();
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            break;
    }
}

void uGUIQuestInfo::moveEvent() {
    switch (getInputEvent()) {
    case 66:
        eventDecide();
        break;
    case 67:
        eventCancel();
        break;
    case 68:
        eventAdjustCursor();
        break;
    }
}

void uGUIQuestInfo::eventDecide() {
    if (mFlowId != 2) {
        return;
    }
    if (mIsWaitOrderProgress) {
        return;
    }
    mIsWaitOrderProgress = true;
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    t0->reqQuestOrder(mIndexData.getScheduleId());
    sQuestManagerExt* t2 = sQuestManagerExt::getInstance();
    bool t3 = t2->isQuestOrderProgress(mIndexData.getScheduleId());
    if (!t3) {
        return;
    }
    order();
    mIsWaitOrderProgress = false;
}

void uGUIQuestInfo::cancelInfo() {
    mIsMove = false;
    setFlowId(1u);
    mQuestInfoResult = 2;
    clearFocus();
}

void uGUIQuestInfo::setFocus(bool isFocus) {
    mIsMove = isFocus;
    mQuestInfoResult = 0;
    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), isFocus);
}

void uGUIQuestInfo::setIndexData(nQuest::SCHEDULE_ID scheduleId) {
    if (scheduleId == nQuest::INVALID_SCHEDULE_ID) {
        clearDetail();
        return;
    }
    if (scheduleId != mIndexData.getScheduleId() || mIsCleared) {
        mIndexData = nQuest::cGUIInfoData(scheduleId);
        if (nQuest::getQuestLogDispType(mIndexData.getQuestType()) == nQuest::QUEST_UI_DISP_TYPE_MAIN) {
            mTexLoader.request(mIndexData.getQuestIdU32(), false);
        }
        mQuestInfoResult = 0;
        mIsUpdateDetail = true;
        setFlowId(FLOW_WAIT);
    }
}

void uGUIQuestInfo::clearDetail() {
    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimEmblem), false);
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgTitle), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimPeriod), false);
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgPeriod), "", 0u, false);
    if (mMain.mpObjTexPeriod != nullptr) {
        mMain.mpObjTexPeriod->setVisible(false);
    }
    setInstanceVisible(static_cast<cGUIInstance*>(mDetail.mScrollCtrl.getInstNullScroll()), false);
    if (mDetail.mScrollCtrl.mBar.mpInstance != nullptr) {
        mDetail.mScrollCtrl.mBar.mpInstance->setVisible(false);
    }
    clearFocus();
    mIndexData.resetInfoData();
    mQuestInfoResult = 0;
    mIsCleared = true;
}

__attribute__((weak)) void uGUIQuestInfo::setupDetail() {
    DDON_STUB("uGUIQuestInfo::setupDetail")
    /* stub */
}

void uGUIQuestInfo::addInfo(cGUIInstance* pInst, cGUIObject* pObj, s32& list_pos, s32& length, bool isReward) {
    uGUIQuestInfo::cListInfo* t0 = new (16u) uGUIQuestInfo::cListInfo;
    s32 t1 = list_pos;
    t0->mTopPos = static_cast<float>(t1);
    t0->mBottomPos = static_cast<float>(t1 + (length));
    t0->mpInstPointerTarget = pInst;
    t0->mpObjPointerTarget = pObj;
    t0->mIsReward = isReward;
    if (isReward) {
        t0->mItemType = 1;
        t0->mMouseTopPos = static_cast<float>(t1);
        t0->mMouseBottomPos = 42.0f + static_cast<float>(t1);
        mDetail.mReward.mRewardIndex = mDetail.mScrollCtrl.length();
    }
    if (t0 != nullptr) {
        u32 t2 = mDetail.mScrollCtrl.mInfoArray.mLength;
        u32 t3 = mDetail.mScrollCtrl.mInfoArray.mBufsiz;
        if (t2 < t3) {
            mDetail.mScrollCtrl.mInfoArray.mLength = t2 + 1u;
            mDetail.mScrollCtrl.mInfoArray.mpArray[t2] = static_cast<MtObject*>(t0);
            list_pos = (length) + (list_pos);
            length = 0;
        } else {
            void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
            memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
            memcpy(t4, static_cast<const void*>(mDetail.mScrollCtrl.mInfoArray.mpArray), static_cast<size_t>(mDetail.mScrollCtrl.mInfoArray.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDetail.mScrollCtrl.mInfoArray.mpArray));
            mDetail.mScrollCtrl.mInfoArray.mpArray = static_cast<MtObject* *>(t4);
            mDetail.mScrollCtrl.mInfoArray.mBufsiz = t3 + 32u;
            u32 t5 = mDetail.mScrollCtrl.mInfoArray.mLength;
            mDetail.mScrollCtrl.mInfoArray.mLength = t5 + 1u;
            mDetail.mScrollCtrl.mInfoArray.mpArray[t5] = static_cast<MtObject*>(t0);
            list_pos = (length) + (list_pos);
            length = 0;
        }
    } else {
        list_pos = (length) + (list_pos);
        length = 0;
    }
}

void uGUIQuestInfo::setupItemIcon(u32& count, u32 id, u32 num, bool isRandom, bool isOffset) {
    if (count > 4) {
        return;
    }
    stReward& item = mDetail.mReward.mReward[count];
    if (count != 0) {
        const f32 base_pos = cGUIUtility::getPosX(mDetail.mReward.mReward[0].mpInstNull);
        const f32 offset = count * mVar.param_itemlist + (isOffset ? mVar.param_spacing_reward : 0);
        cGUIUtility::setPosX(item.mpInstNull, base_pos + offset);
    }
    if (!isRandom) {
        if (id == 0 || num == 0) {
            return;
        }
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(id);
        item.mIcon.setIconFromId(id);
        if (pParam != nullptr && pParam->mCategory != rItemList::CATEGORY_ARMS) {
            item.mIcon.setNum(num);
        }
    } else {
        item.mIcon.setUnknown(false);
    }
    setInstanceVisible(item.mpInstNull, true);
    ++count;
}

void uGUIQuestInfo::setupItemDetail(u32 item_id) {
    if (mpPopDetail == nullptr) {
        return;
    }
    mpPopDetail->mIsDraw = false;
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(item_id);
    if (pParam == nullptr) {
        return;
    }
    mpPopDetail->setItemParam(static_cast<cItemParam*>(nullptr), pParam, nCharacterData::EQUIP_SLOT_TYPE_START);
    mpPopDetail->mIsDraw = true;
    if (static_cast<int>(mpPopDetail->mRefPageDot.mDispPageNum) > 1) {
        if (mpPopDetail->isVisible()) {
            mMain.mGuide.setDispBit(1u);
        }
    }
    mDrawItemId = item_id;
    if (mpPopBonus == nullptr) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) != 18434) {
        return;
    }
    mpPopBonus->callbackChangeVisibleTrueToFalse();
}

const MtDTI& uGUIQuestInfo::getDTI() const {
    return uGUIQuestInfo::DTI;
}

const MtDTI& uGUIQuestInfo::cRewardItem::getDTI() const {
    return uGUIQuestInfo::cRewardItem::DTI;
}

uGUIQuestInfo::stDetail::stDetail() : mpInstNullImage(nullptr), mpInstNullLv(nullptr), mpInstNullTerms(nullptr), mpInstNullCaption(nullptr), mpInstNullPointHeader(nullptr), mpInstNullPoint(nullptr), mpInstNullAreaPoint(nullptr), mpInstNullReward(nullptr), mpInstAnimTerms(nullptr), mpObjMsgLvRecmd(nullptr), mpObjMsgLv(nullptr), mpObjMsgLvVal(nullptr), mpObjMsgTermsHeader(nullptr), mpObjMsgTerms(nullptr), mpObjMsgCaption(nullptr), mpObjMsgClient(nullptr), mpObjMsgPointHeader(nullptr), mpObjMsgArea(nullptr), mpObjMsgAreaPt(nullptr), mpObjMsgAreaPtVal(nullptr), mpObjNullCaption(nullptr), mpObjTexImage(nullptr), mpObjTexIconTermsIcon(nullptr), mpObjTexIconPointIcon(nullptr), mpObjTexCaptionBg(nullptr), mpObjTexCaptionBottom(nullptr), mpObjPolyMask(nullptr), mDefaultCaptionBgSize(0.0f), mDefaultCaptionBottomPos(0.0f), mpInstAnimIconClear(nullptr), mpInstNullClanPoint(nullptr), mpInstNullClanTerms(nullptr), mpObjMsgClan(nullptr), mpObjMsgClanPt(nullptr), mpObjMsgClanPtVal(nullptr), mpObjTexIconClanTermsIcon(nullptr), mpObjMsgClanTermsHeader(nullptr), mpObjMsgClanClearPtVal(nullptr) {
}

const MtDTI& uGUIQuestInfo::cListInfo::getDTI() const {
    return uGUIQuestInfo::cListInfo::DTI;
}

void uGUIQuestInfo::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (mIsReward && pCtrl != nullptr && mpItem != nullptr) {
        cRewardItem* pItem = static_cast<cRewardItem*>(mpItem);
        const u32 num = pItem->mRewardNum < cRewardItem::reward_num ? pItem->mRewardNum : cRewardItem::reward_num;
        for (u32 i = 0; i < num; i++) {
            pItem->mReward[i].mIcon.addMouseTouchList(pCtrl, pos, i);
        }
    }
}

