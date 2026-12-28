// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIArisenCardPop.h"
#include "Protocol/PacketData/Achievement.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "Protocol/UserSession/S2C.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAchievement.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIArisenCard.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIArisenCardPop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCardPop::MyDTI uGUIArisenCardPop::DTI("uGUIArisenCardPop", &::uGUIBase::DTI, 11856ul, 0u, 0u);

inline uGUIArisenCardPop::cScrollDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCardPop::cScrollDispList::MyDTI uGUIArisenCardPop::cScrollDispList::DTI("uGUIArisenCardPop::cScrollDispList", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

inline uGUIArisenCardPop::cScrollListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCardPop::cScrollListInfo::MyDTI uGUIArisenCardPop::cScrollListInfo::DTI("uGUIArisenCardPop::cScrollListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIArisenCardPop::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCardPop;
}

void* uGUIArisenCardPop::operator new(size_t sz, u32 align) {
    return uGUIArisenCardPop::getAllocator()->memAlloc(sz, align, uGUIArisenCardPop::DTI.getID());
}

MtObject* uGUIArisenCardPop::cScrollDispList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCardPop::cScrollDispList;
}

MtObject* uGUIArisenCardPop::cScrollListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCardPop::cScrollListInfo;
}

uGUIArisenCardPop::uGUIArisenCardPop() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpBGGMDRes(nullptr), mpAchieveRes(nullptr), mpCategoryGMDRes(nullptr), mpArisenCardGMDRes(nullptr), mpCard(nullptr), mpSliderCtrl(nullptr), mMode(MODE_NUM), mIsSliderMode(false), mIsMan(true), mListNum(0u), mCategoryNo(0u), mResultNo(-1), mMotionNo(0u), mFrameNo(0u), mInitMotionNo(0u), mInitFrameNo(0u), mIsMainListPointerDisp(false), mIsChangeBG(false), mpOtherActiveBar(nullptr), mpEmotionFrameActiveBar(nullptr) {
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIArisenCardPop"), 0u, false);
}

uGUIArisenCardPop::~uGUIArisenCardPop() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpBGGMDRes != nullptr) {
        mpBGGMDRes->release();
        mpBGGMDRes = nullptr;
    }
    if (mpAchieveRes != nullptr) {
        mpAchieveRes->release();
        mpAchieveRes = nullptr;
    }
    if (mpCategoryGMDRes != nullptr) {
        mpCategoryGMDRes->release();
        mpCategoryGMDRes = nullptr;
    }
    if (mpArisenCardGMDRes != nullptr) {
        mpArisenCardGMDRes->release();
        mpArisenCardGMDRes = nullptr;
    }
    if (mMode == 0) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearArisenCardBGListPacket();
    }
}

bool uGUIArisenCardPop::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_CARD_GUI"), 129u, 1428024849l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDRes == nullptr) {
        if ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ARISENCARD_POP_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpBGGMDRes == nullptr) {
        if ((mpBGGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ARISENCARD_BACKGROUND_NAME_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpAchieveRes == nullptr) {
        if ((mpAchieveRes = static_cast<rAchievementHeader*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ACHIEVEMENTTOTALINFO_ACH"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpCategoryGMDRes == nullptr) {
        if ((mpCategoryGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ACHIEVEMENT_CATEGORY_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpArisenCardGMDRes == nullptr) {
        if ((mpArisenCardGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ARISENCARD_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    return true;
}

void uGUIArisenCardPop::updatePtr() {
    if (mpCard == nullptr) {
        return;
    }
    if (mpCard->isEnable()) {
        return;
    }
    mpCard = nullptr;
}

void uGUIArisenCardPop::setup() {
    this->uGUIBase::setup();
    bool t2 = mIsEndLoadResource;
    if (!t2) {
        return;
    }
    sGUI* t3 = sGUI::getInstance();
    u32 t4 = static_cast<sGUIExt*>(t3)->issuePriority(11u);
    setPriority(t4, true);
    setPlay(true);
    u32 t8 = mMode;
    if (t8 != 0) {
        if (t8 == 1) {
            initAchieve();
            unsigned long t10 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2128);
            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIArisenCardPop::requestAchieveServer);
                mServerCommandStatusRsv = 450;
                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIArisenCardPop::callbackAchieveServer);
                mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                unsigned long t19 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                unsigned long t23 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 664);
                cGUIInstance* t21 = getInstance(176u, false);
                mClose.setup(static_cast<uGUIBase*>(this), t21, static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIArisenCardPop::evCtrlCancel));
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCardPop::updateWaitInit);
                f32 t24 = mPos.x;
                f32 t25 = mPos.y;
                float t26 = 8.0f;
                mBasePointerPos.x = t24 + t26;
                float t27 = -4.0f;
                mBasePointerPos.y = t25 + t27;
            } else {
                mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIArisenCardPop::requestAchieveServer);
                mServerCommandStatus = 450;
                mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIArisenCardPop::callbackAchieveServer);
                mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2108) = 0;
                unsigned long t19 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                unsigned long t23 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 664);
                cGUIInstance* t21 = getInstance(176u, false);
                mClose.setup(static_cast<uGUIBase*>(this), t21, static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIArisenCardPop::evCtrlCancel));
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCardPop::updateWaitInit);
                f32 t24 = mPos.x;
                f32 t25 = mPos.y;
                float t26 = 8.0f;
                mBasePointerPos.x = t24 + t26;
                float t27 = -4.0f;
                mBasePointerPos.y = t25 + t27;
            }
            cGUIInstance* t28 = getInstance(79u, false);
            mpOtherActiveBar = static_cast<cGUIInstAnimation*>(t28);
        } else {
            if (t8 == 2) {
                initEmotion();
                initEmotionFrame();
                initEmotionList();
                setCategoryFocus(true);
                cGUIInstance* t17 = getInstance(176u, false);
                mClose.setup(static_cast<uGUIBase*>(this), t17, static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIArisenCardPop::evCtrlCancel));
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCardPop::updateWait);
                f32 t24 = mPos.x;
                f32 t25 = mPos.y;
                float t26 = 8.0f;
                mBasePointerPos.x = t24 + t26;
                float t27 = -4.0f;
                mBasePointerPos.y = t25 + t27;
                cGUIInstance* t28 = getInstance(79u, false);
                mpOtherActiveBar = static_cast<cGUIInstAnimation*>(t28);
            } else {
                f32 t24 = mPos.x;
                f32 t25 = mPos.y;
                float t26 = 8.0f;
                mBasePointerPos.x = t24 + t26;
                float t27 = -4.0f;
                mBasePointerPos.y = t25 + t27;
                cGUIInstance* t28 = getInstance(79u, false);
                mpOtherActiveBar = static_cast<cGUIInstAnimation*>(t28);
            }
        }
    } else {
        initImage();
        unsigned long t12 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2128);
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIArisenCardPop::requestBGServer);
            mServerCommandStatusRsv = 468;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIArisenCardPop::callbackBGServer);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
            unsigned long t20 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
            unsigned long t23 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 664);
            cGUIInstance* t21 = getInstance(175u, false);
            mClose.setup(static_cast<uGUIBase*>(this), t21, static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIArisenCardPop::evCtrlCancel));
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCardPop::updateWaitInit);
            f32 t24 = mPos.x;
            f32 t25 = mPos.y;
            float t26 = 8.0f;
            mBasePointerPos.x = t24 + t26;
            float t27 = -4.0f;
            mBasePointerPos.y = t25 + t27;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIArisenCardPop::requestBGServer);
            mServerCommandStatus = 468;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIArisenCardPop::callbackBGServer);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2108) = 0;
            unsigned long t20 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
            unsigned long t23 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 664);
            cGUIInstance* t21 = getInstance(175u, false);
            mClose.setup(static_cast<uGUIBase*>(this), t21, static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIArisenCardPop::evCtrlCancel));
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCardPop::updateWaitInit);
            f32 t24 = mPos.x;
            f32 t25 = mPos.y;
            float t26 = 8.0f;
            mBasePointerPos.x = t24 + t26;
            float t27 = -4.0f;
            mBasePointerPos.y = t25 + t27;
        }
        cGUIInstance* t28 = getInstance(79u, false);
        mpOtherActiveBar = static_cast<cGUIInstAnimation*>(t28);
    }
}

void uGUIArisenCardPop::initImage() {
    setPlayingFlow(getFlow(8), true);
    play(0.0f);
    cGUIInstNull* pnull;
    cGUIInstNull* ppos;
    cGUIInstAnimation* pinst;
    cGUIObjMessage* pmsg;
    getCastObject(pmsg, 158, 18);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0), 0, false);
    }
    cGUIInstance* pInstScrollBar = getInstance(71, false);
    cGUIInstance* pInstNullScroll = getInstance(72, false);
    cGUIObject* pObjWheelArea = getObjectFromId(94, 4);
    mScrollBG.mpOwner = this;
    mScrollBG.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUIArisenCardPop::updateBGDisp);
    mScrollBG.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUIArisenCardPop::updateBGHide);
    mScrollBG.cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (u32 idx = 0; idx < BG_MAX; idx++) {
        mScrollBG.addItem(&mDispBG[idx]);
    }
    f32 posy;
    f32 ofsy;
    getCastInstance(pinst, 58);
    applyCast(mDispBG[0].mpInstPointerTarget, pinst);
    applyCast(mDispBG[0].mpInstMouseCollision, mDispBG[0].mpInstPointerTarget);
    getCastObject(mDispBG[0].mpText, mDispBG[0].mpInstPointerTarget, 6);
    getCastInstance(pnull, 72);
    getCastInstance(ppos, 73);
    if (pinst != nullptr && pnull != nullptr && ppos != nullptr) {
        mScrollBG.setNullDefaultPos(pnull->getPositionY());
        posy = pinst->getPositionY();
        mListBasePosY = posy;
        ofsy = ppos->getPositionY() - mScrollBG.getNullDefaultPos();
        mListOfsY = ofsy;
        for (u32 idx = 1; idx < BG_MAX; idx++) {
            applyCast(mDispBG[idx].mpInstPointerTarget, ManageDuplicate(pinst, pnull));
            applyCast(mDispBG[idx].mpInstMouseCollision, mDispBG[idx].mpInstPointerTarget);
            getCastObject(mDispBG[idx].mpText, mDispBG[idx].mpInstPointerTarget, 6);
            if (mDispBG[idx].mpInstPointerTarget != nullptr) {
                mDispBG[idx].mpInstPointerTarget->setExecute(false);
                mDispBG[idx].mpInstPointerTarget->setVisible(false);
                static_cast<cGUIInstNull*>(mDispBG[idx].mpInstPointerTarget)->setPositionY(posy + ofsy * idx);
            }
        }
    }
    MtFloat2 size;
    size.x = getVariableInitParamS32FromId(16);
    size.y = getVariableInitParamS32FromId(24);
    mMainCursor.setup(this, getInstance(168, false), size, size.y);
    mMainCursor.setVisible(false);
    mMainCursor.setPosTargetY(mListBasePosY, false);
    mMainCursor.setIsPosPointerReqAuto(false);
}

bool uGUIArisenCardPop::requestBGServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAvailableBackgroundList();
}

void uGUIArisenCardPop::callbackBGServer() {
    const nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES* pdata = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getArisenCardBGListPacket();
    if (pdata == nullptr) {
        return;
    }
    const MtTypedArray<CDataCommonU32>& list = pdata->BackgroundIdList();
    f32 ofsy = mListOfsY;
    f32 posy = mListBasePosY;
    for (u32 idx = 0; idx < list.length(); idx++) {
        cScrollListInfo* pinfo = new (16u) cScrollListInfo(posy, posy + ofsy, idx, 0);
        mScrollBG.addInfo(pinfo);
        posy += ofsy;
    }
    f32 sizeh = 100.0f;
    cGUIObjPolygon* ppoly = nullptr;
    getCastObject(ppoly, 94, 4);
    if (ppoly != nullptr) {
        sizeh = ppoly->getSize().y;
    }
    mScrollBG.setupList(sizeh, sizeh, 0.0f, sizeh, 0, 0.0f, true);
    if (mScrollBG.getCtrl() != nullptr) {
        mScrollBG.getCtrl()->setMessageEvent(&uGUIArisenCardPop::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mScrollBG.getCtrl()->setMessageEvent(&uGUIArisenCardPop::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mScrollBG.getCtrl()->setPresetSE(5, 5);
        mScrollBG.getCtrl()->setPresetSE(4, 4);
    }
    setBGFocus();
    mMainCursor.setVisible(true);
    setNextFunc(&uGUIArisenCardPop::updateWait);
}

u32 uGUIArisenCardPop::evCtrlCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

void uGUIArisenCardPop::updateWaitInit() {
    static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
    updateWait();
}

__attribute__((weak)) void uGUIArisenCardPop::initAchieve() {
    DDON_STUB("uGUIArisenCardPop::initAchieve")
    /* stub */
}

bool uGUIArisenCardPop::requestAchieveServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementProgress();
}

void uGUIArisenCardPop::callbackAchieveServer() {
    nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES* pdata = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementGetProgressListPacket();
        struct stSort {
            static bool sort(const CDataAchievementProgress* pLeft, const CDataAchievementProgress* pRight, u32 param) {
                return pLeft->m_AchieveIdenfier.m_unIndex > pRight->m_AchieveIdenfier.m_unIndex;
            }
        };
        pdata->m_AchievementProgressList.sort(stSort::sort, 0);
        mScrollMenu.setFocus(true);
        mScrollList.setFocus(true);
        initAchieveList();
        setCategoryFocus(true);
        setNextFunc(&uGUIArisenCardPop::updateWait);
}

__attribute__((weak)) void uGUIArisenCardPop::initEmotion() {
    DDON_STUB("uGUIArisenCardPop::initEmotion")
    /* stub */
}

void uGUIArisenCardPop::initEmotionFrame() {
    mCloseFrame.setup(this, getInstance(178, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&uGUIArisenCardPop::evCtrlEmotionFrameCancel));
    getCastInstance(mpEmotion, 162);
    if (mpEmotion != nullptr) {
        mpEmotion->setVisible(false);
    }
    cGUIInstAnimation* pinst;
    getCastInstance(pinst, 161);
    cGUIObjMessage* pmsg;
    getCastObject(pmsg, pinst, 22);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7), 0, false);
    }
    getCastObject(mpEmotionName, pinst, 23);
    getCastInstance(pinst, 163);
    mEmotionJobIcon.setup(this, pinst);
    cContextInstHm* pcontext = sContextManager::getInstance()->getContextMyPlayer();
    mEmotionJobIcon.set(cContextInterface::getJob(pcontext));
    MtFloat2 size;
    size.x = static_cast<f32>(getVariableInitParamS32FromId(20));
    size.y = static_cast<f32>(getVariableInitParamS32FromId(24));
    mMainCursor.setup(this, getInstance(169, false), size, size.y);
    mMainCursor.setVisible(false);
    mMainCursor.setPosTargetY(mListBasePosY, false);
    mMainCursor.setIsPosPointerReqAuto(false);
    size.x = static_cast<f32>(getVariableInitParamS32FromId(22));
    mSubCursor.setup(this, getInstance(170, false), size, size.y);
    mSubCursor.setVisible(false);
    mSubCursor.setIsPosPointerReqAuto(false);
    getCastInstance(pinst, 164);
    u32 initpos = 0;
    mSlider.setup(this, pinst, getVariableInitParamS32FromId(23), 20, initpos, nullptr, nullptr);
    mSlider.setVisibleDefaultObj(false);
    mSlider.setVisibleTexDecideObj(false);
    mSlider.setPosPointerReqAuto(true, getBasePointerPriority() - 1);
    setSliderActive(false);
    deleteControl(mpSliderCtrl);
    mpSliderCtrl = createControl<cVerticalList>(2, nullptr, 0);
    if (mpSliderCtrl != nullptr) {
        mpSliderCtrl->setMessageEvent(&uGUIArisenCardPop::evCtrlEmotionFrameCancel, static_cast<nGUIExt::MSG_REASON>(5), nullptr);
        mpSliderCtrl->setMessageEvent(&uGUIArisenCardPop::evCtrlEmotionFrameDecide, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
        mpSliderCtrl->setMessageEvent(&uGUIArisenCardPop::evCtrlEmotionFrameMoveUD, nGUIExt::TRG_UP, nullptr);
        mpSliderCtrl->setMessageEvent(&uGUIArisenCardPop::evCtrlEmotionFrameMoveUD, nGUIExt::TRG_DOWN, nullptr);
        mpSliderCtrl->setMessageEvent(&uGUIArisenCardPop::evCtrlEmotionFrameCancel, static_cast<nGUIExt::MSG_REASON>(8), nullptr);
        mpSliderCtrl->setMessageEvent(&uGUIArisenCardPop::evCtrlEmotionFrameMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpSliderCtrl->setUsePresetSE(true);
        mpSliderCtrl->setTrgLoop(true);
        mpSliderCtrl->setCurrentPos(0, false);
        mpSliderCtrl->setFocus(true);
        mpSliderCtrl->addMouseTouchListLight(mSlider.getInstance(), mSlider.getMouseOverObject(), 0, -1);
    }
    mSliderButton.setup(this, getInstance(181, false), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 3), -1.0f);
    mSliderButton.addMouseTouchList(mpSliderCtrl, 1, -1, true);
    mSliderButton.setPosPointerReqAuto(true, getBasePointerPriority() - 1);
    mSliderButton.setFocus(false);
}

void uGUIArisenCardPop::initEmotionList() {
    mScrollList.clearInfo();
    for (u32 idx = 0; idx < LIST_MAX; idx++) {
        if (mDispList[idx].mpText != nullptr) {
            setObjectMessage(mDispList[idx].mpText, "", 0, false);
        }
    }
    f32 posy = mListBasePosY;
    f32 ofsy = mListOfsY;
    mListNum = static_cast<sGUIExt*>(sGUI::getInstance())->getProfileEmotionCtgrMsgNum(mCategoryNo);
    for (u32 idx = 0; idx < mListNum; idx++) {
        cScrollListInfo* pinfo = new (16u) cScrollListInfo(posy, posy + ofsy, idx, 0);
        mScrollList.addInfo(pinfo);
        posy += ofsy;
    }
    f32 sizeh = 100.0f;
    cGUIObjPolygon* ppoly = nullptr;
    getCastObject(ppoly, 95, 4);
    if (ppoly != nullptr) {
        sizeh = ppoly->getSize().y;
    }
    mScrollList.setupList(sizeh, sizeh, 0.0f, sizeh, 0, 0.0f, true);
    if (mScrollList.getCtrl() != nullptr) {
        mScrollList.getCtrl()->setMessageEvent(&uGUIArisenCardPop::evCtrlCancelSub, nGUIExt::TRG_CANCEL, nullptr);
        mScrollList.getCtrl()->setMessageEvent(&uGUIArisenCardPop::evCtrlDecideSub, nGUIExt::TRG_DECIDE, nullptr);
        mScrollList.getCtrl()->setPresetSE(5, 5);
        mScrollList.getCtrl()->setPresetSE(4, 4);
    }
    initListFocus();
}

void uGUIArisenCardPop::setCategoryFocus(bool IsFocus) {
    for (u32 idx = 0; idx < MENU_MAX; idx++) {
        if (mDispMenu[idx].mpInstPointerTarget != nullptr) {
            static_cast<cGUIInstAnimation*>(mDispMenu[idx].mpInstPointerTarget)->setSequenceId(1);
        }
    }
    if (IsFocus) {
        mScrollMenu.setEnableKey(true);
        mScrollList.setEnableKey(false);
        mIsMainListPointerDisp = true;
        mScrollMenu.setAutoDispPointer(true);
        mScrollList.setAutoDispPointer(false);
        if (mDispMenu[mCategoryNo].mpInstPointerTarget != nullptr) {
            static_cast<cGUIInstAnimation*>(mDispMenu[mCategoryNo].mpInstPointerTarget)->setSequenceId(4);
        }
        mMainCursor.setVisible(true);
        mSubCursor.setVisible(false);
    } else {
        mScrollMenu.setEnableKey(false);
        mScrollList.setEnableKey(true);
        mIsMainListPointerDisp = false;
        mScrollMenu.setAutoDispPointer(false);
        mScrollList.setAutoDispPointer(true);
        if (mDispMenu[mCategoryNo].mpInstPointerTarget != nullptr) {
            static_cast<cGUIInstAnimation*>(mDispMenu[mCategoryNo].mpInstPointerTarget)->setSequenceId(5);
        }
        mMainCursor.setVisible(false);
        mSubCursor.setVisible(true);
    }
}

void uGUIArisenCardPop::updateWait() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    if (mIsSliderMode) {
        if (mpSliderCtrl != nullptr) {
            if (mpSliderCtrl->getCurrentPos() == 1) {
                mSlider.uGUIBase::cReferenceUIEditSlider::setFocus(false);
                mSliderButton.uGUIBase::cReferenceUIButton::setFocus(true);
            } else {
                if (mpSliderCtrl->getCurrentPos() == 0) {
                    mSlider.uGUIBase::cReferenceUIEditSlider::setFocus(true);
                    mSliderButton.uGUIBase::cReferenceUIButton::setFocus(false);
                }
            }
        }
        mCloseFrame.uGUIBase::cReferenceUICloseBtn::update();
        (&mSlider)->update();
        (&mSliderButton)->update();
    }
    mMainCursor.uGUIBase::cReferenceUIVlCursor::update();
    mSubCursor.uGUIBase::cReferenceUIVlCursor::update();
    mScrollBG.uGUIBase::cScrollList::update(getDeltaTime());
    mScrollMenu.uGUIBase::cScrollList::update(getDeltaTime());
    mScrollList.uGUIBase::cScrollList::update(getDeltaTime());
}

void uGUIArisenCardPop::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpBGGMDRes != nullptr) {
        mpBGGMDRes->release();
        mpBGGMDRes = nullptr;
    }
    if (mpAchieveRes != nullptr) {
        mpAchieveRes->release();
        mpAchieveRes = nullptr;
    }
    if (mpCategoryGMDRes != nullptr) {
        mpCategoryGMDRes->release();
        mpCategoryGMDRes = nullptr;
    }
    if (mpArisenCardGMDRes == nullptr) {
        return;
    }
    mpArisenCardGMDRes->release();
    mpArisenCardGMDRes = nullptr;
}

void uGUIArisenCardPop::setFocusForActiveBar(bool IsActive) {
    if (mpEmotionFrameActiveBar != nullptr) {
        if (mIsSliderMode) {
            mpEmotionFrameActiveBar->setVisible(IsActive);
            if (mMode != 0) {
                if (mpOtherActiveBar != nullptr) {
                    mpOtherActiveBar->setVisible(!IsActive);
                }
            } else {
                this->uGUIBase::setFocusForActiveBar(!IsActive);
            }
        } else {
            mpEmotionFrameActiveBar->setVisible(false);
            if (mMode != 0) {
                if (mpOtherActiveBar != nullptr) {
                    mpOtherActiveBar->setVisible(IsActive);
                }
            } else {
                this->uGUIBase::setFocusForActiveBar(IsActive);
            }
        }
    } else {
        if (mMode != 0) {
            if (mpOtherActiveBar != nullptr) {
                mpOtherActiveBar->setVisible(IsActive);
            }
        } else {
            this->uGUIBase::setFocusForActiveBar(IsActive);
        }
    }
}

void uGUIArisenCardPop::moveInput() {
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        return;
    }
    if (moveInputSlider()) {
        return;
    }
    mClose.execute();
    if (mMode != 2) {
        if (mMode == 1) {
            mScrollList.executeCtrl();
            mScrollMenu.executeCtrl();
        } else {
            if (mMode == 0) {
                mScrollBG.executeCtrl();
            }
        }
    } else {
        mScrollList.executeCtrl();
        mScrollMenu.executeCtrl();
    }
}

bool uGUIArisenCardPop::moveInputSlider() {
    if (mIsSliderMode) {
        if (mpSliderCtrl != nullptr) {
            if (mInputEventId == 0) {
                if (mpSliderCtrl->mCurrentPos != 0) {
                    if (mSlider.executeMouse()) {
                        if (mpSliderCtrl != nullptr) {
                            mpSliderCtrl->setCurrentPos(0, false);
                        }
                        setInputEvent(82u);
                    }
                } else {
                    if (mSlider.execute(false)) {
                        setInputEvent(82u);
                    }
                }
            }
            mpSliderCtrl->execute();
            mCloseFrame.execute();
        } else {
            sleepSlider();
        }
        return true;
    } else {
        return false;
    }
}

void uGUIArisenCardPop::moveEvent() {
    if (mScrollBG.moveEvent()) {
        updateBGCursor();
        if (mScrollBG.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
            updateBG();
        }
    } else if (mScrollMenu.moveEvent()) {
        switch (mMode) {
        case MODE_ACHIEVE:
            updateAchieveCategoryCursor();
            break;
        case MODE_EMOTION:
            updateEmotionCategoryCursor();
            break;
        }
    } else if (mScrollList.moveEvent()) {
        updateSubListCursor();
        setCategoryFocus(false);
        if (mScrollList.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
            switch (mMode) {
            case MODE_ACHIEVE:
                decideAchieve();
                break;
            case MODE_EMOTION:
                decideEmotion();
                break;
            }
        }
    } else {
        switch (getInputEvent()) {
        case INPUTEVENT_END:
            if (mMode == MODE_IMAGE) {
                decideBG();
            } else {
                setEnd();
            }
            break;
        case INPUTEVENT_BG_CURSORMOVE:
            updateBGCursor();
            break;
        case INPUTEVENT_BG_CHANGE:
            updateBG();
            break;
        case INPUTEVENT_BG_EXIT:
            decideBG();
            break;
        case INPUTEVENT_ACHIEVE_CATEGORYMOVE:
        case INPUTEVENT_ACHIEVE_CHANGECATEGORY:
            updateAchieveCategoryCursor();
            break;
        case INPUTEVENT_ACHIEVE_LISTMOVE:
        case INPUTEVENT_EMOTION_LISTMOVE:
            updateSubListCursor();
            break;
        case INPUTEVENT_ACHIEVE_CHANGELIST:
        case INPUTEVENT_EMOTION_CHANGELIST:
            decideEmotionMenu();
            break;
        case INPUTEVENT_ACHIEVE_CHANGE:
            decideAchieveList();
            break;
        case INPUTEVENT_EMOTION_CATEGORYMOVE:
        case INPUTEVENT_EMOTION_CHANGECATEGORY:
            updateEmotionCategoryCursor();
            break;
        case INPUTEVENT_EMOTION_STARTSLIDER:
            decideEmotionList();
            break;
        case INPUTEVENT_EMOTION_ENDSLIDER_CANCEL:
            if (mInitMotionNo != mMotionNo || mInitFrameNo != mFrameNo) {
                mMotionNo = mInitMotionNo;
                mFrameNo = mInitFrameNo;
                if (mpCard != nullptr) {
                    mpCard->setMotion(mMotionNo, mFrameNo, -1.0f);
                }
            }
            sleepSlider();
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5);
            break;
        case INPUTEVENT_EMOTION_ENDSLIDER_DECIDE:
            selectEmotion();
            mSliderButton.setFocus(true);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4);
            break;
        case INPUTEVENT_EMOTION_MOVESLIDER:
            updateSlider();
            break;
        }
    }
}

void uGUIArisenCardPop::updateSubListCursor() {
    mScrollList.setListPos(mScrollList.getCurrentPos(), false);
    mSubCursor.setPosTargetY(mListBasePosY + mScrollList.getCurrentPos() * mListOfsY, false);
    initListFocus();
}

void uGUIArisenCardPop::decideAchieve() {
    if (mIsMainListPointerDisp) {
        decideAchieveMenu();
    } else {
        decideAchieveList();
    }
}

void uGUIArisenCardPop::sleepSlider() {
    if (mpEmotion != nullptr) {
        mpEmotion->setVisible(false);
    }
    setSliderActive(false);
    mScrollList.setAutoDispPointer(true);
    initListFocus();
    setFocusForActiveBar(true);
}

u32 uGUIArisenCardPop::evCtrlDecide(cControl::Message* pMsg) {
    if (mMode != 2) {
        if (mMode == 1) {
            if (mListNum != 0) {
                setInputEvent(73u);
            }
            return 1;
        } else {
            if (mMode == 0) {
                setInputEvent(68u);
                return 1;
            } else {
                return 0;
            }
        }
    } else {
        if (mListNum != 0) {
            setInputEvent(78u);
        }
        return 1;
    }
}

u32 uGUIArisenCardPop::evCtrlCancelSub(cControl::Message* pMsg) {
    if (mMode == 2) {
        setInputEvent(77u);
        return 1;
    } else {
        if (mMode == 1) {
            setInputEvent(72u);
            return 1;
        } else {
            return 0;
        }
    }
}

u32 uGUIArisenCardPop::evCtrlDecideSub(cControl::Message* pMsg) {
    if (mMode == 2) {
        setInputEvent(79u);
        return 1;
    } else {
        if (mMode == 1) {
            setInputEvent(74u);
            return 1;
        } else {
            return 0;
        }
    }
}

u32 uGUIArisenCardPop::evCtrlEmotionFrameCancel(cControl::Message* pMsg) {
    setInputEvent(80u);
    return 1;
}

u32 uGUIArisenCardPop::evCtrlEmotionFrameDecide(cControl::Message* pMsg) {
    if (mpSliderCtrl != nullptr) {
        if (mpSliderCtrl->mCurrentPos == 1) {
            setInputEvent(81u);
        }
    }
    return 1;
}

u32 uGUIArisenCardPop::evCtrlEmotionFrameMouseClick(cControl::Message* pMsg) {
    if (mpSliderCtrl != nullptr) {
        if (mpSliderCtrl->mCurrentPos == 1) {
            setInputEvent(81u);
        }
    }
    return 1;
}

u32 uGUIArisenCardPop::evCtrlEmotionFrameMoveUD(cControl::Message* pMsg) {
    setInputEvent(83u);
    return 1;
}

void uGUIArisenCardPop::setMode(u32 Mode) {
    mMode = Mode;
}

void uGUIArisenCardPop::updateBGDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr) {
        return;
    }
    cGUIInstAnimation* pinst = static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget);
    if (pinst != nullptr) {
        pinst->setExecute(true);
        pinst->setVisible(true);
        pinst->setPositionY(mListBasePosY + (mListOfsY * static_cast<float>(Index)));
        if (mScrollBG.mpVCtrl != nullptr) {
            if (mScrollBG.mpVCtrl->getCurrentPos() == static_cast<int>(Index)) {
                pinst->setSequenceId(4u);
            }
        } else {
            if (Index == 0) {
                pinst->setSequenceId(4u);
            }
        }
    }
    const nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES* pdata = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getArisenCardBGListPacket();
    if (pdata == nullptr) {
        return;
    }
    if (Index < pdata->m_BackgroundIdList.mLength) {
        if (static_cast<CDataCommonU32*>(pdata->m_BackgroundIdList.mpArray[Index])->m_unvalue != 0) {
            cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
            cGUIObjMessage* t0 = pdisp->mpText;
            if (t0 != nullptr) {
                setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpBGGMDRes, static_cast<CDataCommonU32*>(pdata->m_BackgroundIdList.mpArray[Index])->m_unvalue - 1u), 0u, false);
            }
        }
    }
}

void uGUIArisenCardPop::updateBGHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem->mpInstPointerTarget == nullptr) {
        return;
    }
    pDispItem->mpInstPointerTarget->setExecute(false);
    pDispItem->mpInstPointerTarget->setVisible(false);
}

void uGUIArisenCardPop::updateAchieveMenuDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cGUIInstAnimation* pinst = static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget);
    if (pinst != nullptr) {
        pinst->setExecute(true);
        pinst->setVisible(true);
        pinst->setPositionY(mMenuBasePosY + (mMenuOfsY * static_cast<float>(Index)));
        if (mScrollMenu.mpVCtrl != nullptr) {
            if (mScrollMenu.mpVCtrl->getCurrentPos() == static_cast<int>(Index)) {
                pinst->setSequenceId(4u);
            }
        } else {
            if (Index == 0) {
                pinst->setSequenceId(4u);
            }
        }
    }
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    cGUIObjMessage* t0 = pdisp->mpText;
    if (t0 == nullptr) {
        return;
    }
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpCategoryGMDRes, Index), 0u, false);
}

void uGUIArisenCardPop::updateAchieveMenuHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem->mpInstPointerTarget == nullptr) {
        return;
    }
    pDispItem->mpInstPointerTarget->setExecute(false);
    pDispItem->mpInstPointerTarget->setVisible(false);
}

void uGUIArisenCardPop::updateAchieveDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cGUIInstAnimation* pinst = static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget);
    if (pinst != nullptr) {
        pinst->setExecute(true);
        pinst->setVisible(true);
        pinst->setPositionY(mListBasePosY + (mListOfsY * static_cast<float>(Index)));
        if (mScrollList.mpVCtrl != nullptr) {
            if (mScrollList.mpVCtrl->getCurrentPos() == static_cast<int>(Index)) {
                pinst->setSequenceId(4u);
            }
        } else {
            if (Index == 0) {
                pinst->setSequenceId(4u);
            }
        }
    }
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    cGUIObjMessage* t0 = pdisp->mpText;
    if (t0 == nullptr) {
        return;
    }
    if (mListNum != 0) {
        cScrollListInfo* pinfo = static_cast<cScrollListInfo*>(pListItem);
        if (pinfo->mMsgId != 0xFFFFFFFFu) {
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(pinfo->mMsgId), 0u, false);
        } else {
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpArisenCardGMDRes, 77u), 0u, false);
        }
    } else {
        setObjectMessage(static_cast<cGUIObject*>(t0), "", 0u, false);
    }
}

void uGUIArisenCardPop::updateAchieveHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem->mpInstPointerTarget == nullptr) {
        return;
    }
    pDispItem->mpInstPointerTarget->setExecute(false);
    pDispItem->mpInstPointerTarget->setVisible(false);
}

void uGUIArisenCardPop::initAchieveList() {
    mScrollList.clearInfo();
    for (u32 idx = 0; idx < LIST_MAX; idx++) {
        if (mDispList[idx].mpText != nullptr) {
            setObjectMessage(mDispList[idx].mpText, "", 0, false);
        }
    }
    f32 posy = mListBasePosY;
    f32 ofsy = mListOfsY;
    const nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES* pdata = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAchievementGetProgressListPacket();
    const MtTypedArray<CDataAchievementProgress>& list = pdata->AchievementProgressList();
    u32 len = list.length();
    u32 num = 0;
    for (u32 idx = 0; idx < len; idx++) {
        const CDataAchievementProgress* pList = list[idx];
        if (pList == nullptr) {
            continue;
        }
        const cAchievementData* pinfo = static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementData(pList->m_AchieveIdenfier.m_unUid);
        if (pinfo == nullptr) {
            continue;
        }
        if (pinfo->mCategory != mScrollMenu.getCurrentPos() + 1) {
            continue;
        }
        if (pinfo->mTargetNum > pList->m_unCurrentNum) {
            continue;
        }
        cScrollListInfo* plist = new (16u) cScrollListInfo(posy, posy + ofsy, idx, pList->m_AchieveIdenfier.m_unUid);
        mScrollList.addInfo(plist);
        posy += ofsy;
        num++;
    }
    if (mScrollMenu.getCurrentPos() == 4) {
        cScrollListInfo* plist = new (16u) cScrollListInfo(posy, posy + ofsy, len, -1);
        mScrollList.addInfo(plist);
        num++;
    }
    mListNum = num;
    f32 sizeh = 100.0f;
    cGUIObjPolygon* ppoly = nullptr;
    getCastObject(ppoly, 95, 4);
    if (ppoly != nullptr) {
        sizeh = ppoly->getSize().y;
    }
    mScrollList.setupList(sizeh, sizeh, 0.0f, sizeh, 0, 0.0f, true);
    if (mScrollList.getCtrl() != nullptr) {
        mScrollList.getCtrl()->setMessageEvent(&uGUIArisenCardPop::evCtrlCancelSub, nGUIExt::TRG_CANCEL, nullptr);
        mScrollList.getCtrl()->setMessageEvent(&uGUIArisenCardPop::evCtrlDecideSub, nGUIExt::TRG_DECIDE, nullptr);
        mScrollList.getCtrl()->setPresetSE(5, 5);
        mScrollList.getCtrl()->setPresetSE(4, 4);
    }
    initListFocus();
}

void uGUIArisenCardPop::updateEmotionMenuDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cGUIInstAnimation* pinst = static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget);
    if (pinst != nullptr) {
        pinst->setExecute(true);
        pinst->setVisible(true);
        pinst->setPositionY(mMenuBasePosY + (mMenuOfsY * static_cast<float>(Index)));
        if (mScrollMenu.mpVCtrl != nullptr) {
            if (mScrollMenu.mpVCtrl->getCurrentPos() == static_cast<int>(Index)) {
                pinst->setSequenceId(4u);
            }
        } else {
            if (Index == 0) {
                pinst->setSequenceId(4u);
            }
        }
    }
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    cGUIObjMessage* t0 = pdisp->mpText;
    if (t0 == nullptr) {
        return;
    }
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgEmotionCtgrMessage(Index), 0u, false);
}

void uGUIArisenCardPop::updateEmotionMenuHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem->mpInstPointerTarget == nullptr) {
        return;
    }
    pDispItem->mpInstPointerTarget->setExecute(false);
    pDispItem->mpInstPointerTarget->setVisible(false);
}

void uGUIArisenCardPop::updateEmotionDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cGUIInstAnimation* pinst = static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget);
    if (pinst != nullptr) {
        pinst->setExecute(true);
        pinst->setVisible(true);
        pinst->setPositionY(mListBasePosY + (mListOfsY * static_cast<float>(Index)));
        if (mScrollList.mpVCtrl != nullptr) {
            if (mScrollList.mpVCtrl->getCurrentPos() == static_cast<int>(Index)) {
                pinst->setSequenceId(4u);
            }
        } else {
            if (Index == 0) {
                pinst->setSequenceId(4u);
            }
        }
    }
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    cGUIObjMessage* t0 = pdisp->mpText;
    if (t0 == nullptr) {
        return;
    }
    if (mListNum != 0) {
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgProfileEmotionMessageFromIndex(mCategoryNo, Index), 0u, false);
    } else {
        setObjectMessage(static_cast<cGUIObject*>(t0), "", 0u, false);
    }
}

void uGUIArisenCardPop::updateEmotionHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem->mpInstPointerTarget == nullptr) {
        return;
    }
    pDispItem->mpInstPointerTarget->setExecute(false);
    pDispItem->mpInstPointerTarget->setVisible(false);
}

void uGUIArisenCardPop::wakeupSlider() {
    if (mpEmotion == nullptr) {
        return;
    }
    
    u32 cur = mScrollList.getCurrentPos();
    
    if (mMotionNo == static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionNo(mCategoryNo, cur, mIsMan)) {
        setSliderPos(mFrameNo, true);
    } else {
        setSliderPos(0, true);
    }
    updateEmotion();
    
    mScrollList.setAutoDispPointer(false);
    setListSelected();
    
    mpEmotion->setVisible(true);
    
    if (mpSliderCtrl != nullptr) {
        mpSliderCtrl->setCurrentPos(0, false);
    }
    
    setSliderActive(true);
    
    setFocusForActiveBar(true);
    
    mSliderButton.setFocus(false);
    
    if (mpEmotionName != nullptr) {
        setObjectMessage(mpEmotionName, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgProfileEmotionMessageFromIndex(mCategoryNo, cur), 0, false);
    }
}

void uGUIArisenCardPop::updateEmotion() {
    if (mpCard != nullptr) {
        mMotionNo = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionNo(mCategoryNo, mScrollList.getCurrentPos(), mIsMan);
        mFrameNo = getFrameNoFromSliderPos();
        mpCard->setMotion(mMotionNo, mFrameNo, -1.0f);
    }
}

const MtDTI& uGUIArisenCardPop::getDTI() const {
    return uGUIArisenCardPop::DTI;
}

const MtDTI& uGUIArisenCardPop::cScrollListInfo::getDTI() const {
    return uGUIArisenCardPop::cScrollListInfo::DTI;
}

const MtDTI& uGUIArisenCardPop::cScrollDispList::getDTI() const {
    return uGUIArisenCardPop::cScrollDispList::DTI;
}

