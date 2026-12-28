// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIArisenCard.h"
#include "Protocol/PacketData/CharacterCommon.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cAcquirementData.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cEquipData.h"
#include "cGUIControlMgr.h"
#include "cGUIExtNetMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjFreePolygonDDO.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAchievement.h"
#include "rAcquirement.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rRenderTargetTexture.h"
#include "../../XFramework/rTexture.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIArisenCardPop.h"
#include "uGUIArisenCardPopPawn.h"
#include "uGUIBase.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopSkillInfo.h"
#include "uUIMockUp.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIArisenCard::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard(false);
}

void* uGUIArisenCard::operator new(size_t sz, u32 align) {
    return uGUIArisenCard::getAllocator()->memAlloc(sz, align, uGUIArisenCard::DTI.getID());
}

MtObject* uGUIArisenCard::cScrollDispSkillList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollDispSkillList;
}

MtObject* uGUIArisenCard::cScrollSkillList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollSkillList;
}

MtObject* uGUIArisenCard::cScrollDispAbilityList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollDispAbilityList;
}

MtObject* uGUIArisenCard::cScrollAbilityList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollAbilityList;
}

MtObject* uGUIArisenCard::cScrollHistoryDispList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollHistoryDispList;
}

MtObject* uGUIArisenCard::cScrollHistoryInfoList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollHistoryInfoList;
}

uGUIArisenCard::~uGUIArisenCard() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpAchieveRes != nullptr) {
        mpAchieveRes->release();
        mpAchieveRes = nullptr;
    }
    if (mpMenuCmnGMDRes != nullptr) {
        mpMenuCmnGMDRes->release();
        mpMenuCmnGMDRes = nullptr;
    }
    if (mpParamGMDRes != nullptr) {
        mpParamGMDRes->release();
        mpParamGMDRes = nullptr;
    }
    if (mpMockup != nullptr) {
        mpMockup->kill();
        mpMockup = nullptr;
    }
    if (mpSubMenu != nullptr) {
        mpSubMenu->exitGUI();
    }
    mpSubMenu = nullptr;
    if (mpCardPop != nullptr) {
        mpCardPop->exitGUI();
    }
    mpCardPop = nullptr;
    if (mpPawnProfile != nullptr) {
        mpPawnProfile->exitGUI();
    }
    mpPawnProfile = nullptr;
    if (mpItemDetail != nullptr) {
        mpItemDetail->exitGUI();
    }
    mpItemDetail = nullptr;
    if (mpSkillDetail != nullptr) {
        mpSkillDetail->exitGUI();
    }
    mpSkillDetail = nullptr;
}

bool uGUIArisenCard::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ARISEN_CARD_GUI"), 129u, 1473138533l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ARISENCARD_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpAchieveRes == nullptr) && ((mpAchieveRes = static_cast<rAchievementHeader*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ACHIEVEMENTTOTALINFO_ACH"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpMenuCmnGMDRes == nullptr) && ((mpMenuCmnGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENU_COMMON_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpParamGMDRes == nullptr) && ((mpParamGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PARAMETER_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIArisenCard::updatePtr() {
    if (mpMockup != nullptr) {
        if (!mpMockup->isEnable()) {
            mpMockup = nullptr;
        }
    }
    if (mpSubMenu != nullptr) {
        if (!mpSubMenu->isEnable()) {
            mpSubMenu = nullptr;
        }
    }
    if (mpCardPop != nullptr) {
        if (!mpCardPop->isEnable()) {
            mpCardPop = nullptr;
        }
    }
    if (mpItemDetail != nullptr) {
        if (!mpItemDetail->isEnable()) {
            mpItemDetail = nullptr;
        }
    }
    if (mpSkillDetail != nullptr) {
        if (!mpSkillDetail->isEnable()) {
            mpSkillDetail = nullptr;
        }
    }
}

void uGUIArisenCard::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    mpReactiveWindowFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::reactiveWindowCallBack);
    setPlay(true);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
        sMenu* t1 = sMenu::getInstance();
        mIsPlayer = t1->mMenuDispStatus.mCharType == 0;
        mIsMyData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId() == t1->mMenuDispStatus.mMasterId;
        mIsMan = cContextInterface::getSex(t1->mMenuDispStatus.mpRefContext) == 0;
        if (mIsPlayer) {
            if (!mIsMyData) {
                mInitPage = 0;
            }
        } else {
            if (!t1->mMenuDispStatus.mIsMyPawn) {
                mInitPage = 0;
            }
        }
        mpSubMenuNull = static_cast<cGUIInstNull*>(getInstance(969u, false));
        initMockup();
        initItemDetail();
        initSkillDetail();
        mControls.setup(static_cast<uGUIBase*>(this));
        mSKABControls.setup(static_cast<uGUIBase*>(this));
    } else {
        sMenu* t1 = sMenu::getInstance();
        mIsPlayer = t1->mMenuDispStatus.mCharType == 0;
        mIsMyData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId() == t1->mMenuDispStatus.mMasterId;
        mIsMan = cContextInterface::getSex(t1->mMenuDispStatus.mpRefContext) == 0;
        if (mIsPlayer) {
            if (!mIsMyData) {
                mInitPage = 0;
            }
        } else {
            if (!t1->mMenuDispStatus.mIsMyPawn) {
                mInitPage = 0;
            }
        }
        mpSubMenuNull = static_cast<cGUIInstNull*>(getInstance(969u, false));
        initMockup();
        initItemDetail();
        initSkillDetail();
        mControls.setup(static_cast<uGUIBase*>(this));
        mSKABControls.setup(static_cast<uGUIBase*>(this));
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::updateMenuDispWait);
}

void uGUIArisenCard::reactiveWindowCallBack() {
    if (mNowPage != 0) {
        return;
    }
    if (!mIsMoveInitFunc) {
        updateEquipCursor();
    }
}

void uGUIArisenCard::initMockup() {
    uUIMockUp* t0 = new (16u) uUIMockUp;
    if ((mpMockup = t0) == nullptr) {
        return;
    }
    t0->mIsChatSubMenu = isChatSubMenu();
    t0->mIsEnableRotate = false;
    t0->mIsUseEmotion = true;
    t0->setDisp(false);
    sUnit* t1 = sUnit::getInstance();
    t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpMockup), getUnitGroup());
    if (mpResource != nullptr) {
        nGUI::TEXTURE* ptex = mpResource->getTextureFromId(72u);
        if (ptex != nullptr) {
            mpMockup->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(ptex->pTexture));
        }
        mpMockup->mIsHideEnable = true;
    } else {
        mpMockup->mIsHideEnable = true;
    }
}

void uGUIArisenCard::initItemDetail() {
    cGUIInstance* t0 = getInstance(264u, false);
    mpItemDetailNull = static_cast<cGUIInstNull*>(t0);
    uGUIPopDetail01* t2 = mpItemDetail;
    if (t2 != nullptr) {
        t2->mEndType = 0;
        t2->end();
    }
    mpItemDetail = nullptr;
    if ((mpItemDetail = new (16u) uGUIPopDetail01(static_cast<uGUIBase*>(this), mIsChatSubMenu)) == nullptr) {
        return;
    }
    cGUIInstNull* t8 = mpItemDetailNull;
    MtVector4 frame56(getInstancePositionRoot(static_cast<cGUIInstance*>(t8), static_cast<MtVector3*>(nullptr)));
    uGUIPopDetail01* t9 = mpItemDetail;
    f32 t10 = frame56.x;
    f32 t11 = frame56.y;
    f32 t12 = frame56.z;
    t9->mPos.x = t10;
    t9->mPos.y = t11;
    t9->mPos.z = t12;
    t9->mPos.pad_ = 0.0f;
    unsigned char t13 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t9) + 5320);
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t9) + 5320) = t13 | 5;
    sUnit* t14 = sUnit::getInstance();
    unsigned int t15 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    u32 t16 = t14->getNextMoveLineId(mMoveLine);
    uGUIPopDetail01* t18 = mpItemDetail;
    u64 t19 = getUnitGroup();
    t14->addBottom(static_cast<MOVE_LINE>(t16), static_cast<cUnit*>(t18), t19);
    uGUIPopDetail01* t21 = mpItemDetail;
    if (t21 == nullptr) {
        return;
    }
    t21->mIsDraw = false;
}

void uGUIArisenCard::initSkillDetail() {
    uGUIPopSkillInfo* t0 = mpSkillDetail;
    if (t0 != nullptr) {
        t0->mEndType = 0;
        t0->end();
    }
    mpSkillDetail = nullptr;
    if ((mpSkillDetail = new (16u) uGUIPopSkillInfo(mIsChatSubMenu)) == nullptr) {
        return;
    }
    cGUIInstNull* t6 = mpItemDetailNull;
    MtVector4 frame56(getInstancePositionRoot(static_cast<cGUIInstance*>(t6), static_cast<MtVector3*>(nullptr)));
    uGUIPopSkillInfo* t7 = mpSkillDetail;
    f32 t8 = frame56.x;
    f32 t9 = frame56.y;
    f32 t10 = frame56.z;
    t7->mPos.x = t8;
    t7->mPos.y = t9;
    t7->mPos.z = t10;
    t7->mPos.pad_ = 0.0f;
    t7->mMode = 1;
    sUnit* t11 = sUnit::getInstance();
    unsigned int t12 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    u32 t13 = t11->getNextMoveLineId(mMoveLine);
    uGUIPopSkillInfo* t15 = mpSkillDetail;
    u64 t16 = getUnitGroup();
    t11->addBottom(static_cast<MOVE_LINE>(t13), static_cast<cUnit*>(t15), t16);
    uGUIPopSkillInfo* t18 = mpSkillDetail;
    if (t18 == nullptr) {
        return;
    }
    unsigned int t19 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t18) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t18) + 16) = t19 & 0xFFFFF7FFu;
    if ((t19 & 18439u) != 18434) {
        return;
    }
    t18->callbackChangeVisibleTrueToFalse();
}

void uGUIArisenCard::updateMenuDispWait() {
    if (sMenu::getInstance()->mMenuDispStatus.mMenuRno[0] != 6) {
        return;
    }
    cContextInterface::getContextPlayerInfo(sMenu::getInstance()->mMenuDispStatus.getContext());
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true));
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::updateServerWait);
}

void uGUIArisenCard::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpAchieveRes != nullptr) {
        mpAchieveRes->release();
        mpAchieveRes = nullptr;
    }
    if (mpMenuCmnGMDRes != nullptr) {
        mpMenuCmnGMDRes->release();
        mpMenuCmnGMDRes = nullptr;
    }
    if (mpParamGMDRes != nullptr) {
        mpParamGMDRes->release();
        mpParamGMDRes = nullptr;
    }
    if (mpMockup != nullptr) {
        mpMockup->kill();
        mpMockup = nullptr;
    }
    if (mpSubMenu != nullptr) {
        mpSubMenu->mEndType = 0;
        mpSubMenu->end();
    }
    mpSubMenu = nullptr;
    if (mpCardPop != nullptr) {
        mpCardPop->mEndType = 0;
        mpCardPop->end();
    }
    mpCardPop = nullptr;
    if (mpPawnProfile != nullptr) {
        mpPawnProfile->mEndType = 0;
        mpPawnProfile->end();
    }
    mpPawnProfile = nullptr;
    if (mpItemDetail != nullptr) {
        mpItemDetail->mEndType = 0;
        mpItemDetail->end();
    }
    mpItemDetail = nullptr;
    if (mpSkillDetail != nullptr) {
        mpSkillDetail->mEndType = 0;
        mpSkillDetail->end();
    }
    mpSkillDetail = nullptr;
}

void uGUIArisenCard::moveInput() {
    if (!manageEnv()) {
        return;
    }
    mClose.execute();
    if (mInputEventId == 0) {
        switch (mNowPage) {
            case 0:
            {
                mControls.moveInput();
                if (mpCtrl != nullptr) {
                    mpCtrl->execute();
                }
                break;
            }
            case 1:
            {
                mControls.moveInput();
                if (mpCtrl != nullptr) {
                    mpCtrl->execute();
                }
                break;
            }
            case 2:
            {
                mSKABControls.moveInput();
                if (mpCtrl != nullptr) {
                    mpCtrl->execute();
                }
                break;
            }
            case 3:
            {
                mHistoryScrollbar.executeCtrl();
                if (mpCtrl != nullptr) {
                    mpCtrl->execute();
                }
                break;
            }
            case 4:
            {
                if (mpPageCtrl != nullptr) {
                    mpPageCtrl->execute();
                    mPager.execute();
                    if (mpCtrl != nullptr) {
                        mpCtrl->execute();
                    }
                } else {
                    mPager.execute();
                    if (mpCtrl != nullptr) {
                        mpCtrl->execute();
                    }
                }
                break;
            }
            default:
            {
                if (mpCtrl != nullptr) {
                    mpCtrl->execute();
                }
                break;
            }
        }
    } else {
        if (mpCtrl != nullptr) {
            mpCtrl->execute();
        }
    }
}

bool uGUIArisenCard::manageEnv() {
    if (mIsMoveInitFunc) {
        return false;
    }
    if (mIsMoveMatchingProfile) {
        return false;
    }
    if (mpCardPop != nullptr) {
        if (mpCardPop->mResult == uGUIBase::RESULT_EXIT) {
            if (mpCardPop->getResultNo() != -1) {
                switch (mpCardPop->getMode()) {
                    case uGUIArisenCardPop::MODE_IMAGE:
                        updateBGDisp(static_cast<u16>(mpCardPop->getResultNo()), true, false);
                        break;
                    case uGUIArisenCardPop::MODE_ACHIEVE:
                        updateAchievementDisp(mpCardPop->getAchieveUid(), mpCardPop->getAchieveIndex(), true, false);
                        break;
                    case uGUIArisenCardPop::MODE_EMOTION:
                        updateEmotionDisp(static_cast<u16>(mpCardPop->getMotionNo()), mpCardPop->getFrameNo(), true, false);
                        break;
                }
            }
            if (mpCardPop != nullptr) {
                mpCardPop->exitGUI();
            }
            mpCardPop = nullptr;
        }
        return false;
    }
    if (mpPawnProfile != nullptr) {
        if (mpPawnProfile->mResult == uGUIBase::RESULT_EXIT) {
            if (mpPawnProfile->mSelectButton == uGUIArisenCardPopPawn::BUTTON_OK) {
                mIsUpdateEditData = true;
                mPawnComment = mpPawnProfile->getMessage();
                setInputEvent(INPUTEVENT_CHANGEPAWNPROFILE);
            }
            if (mpPawnProfile != nullptr) {
                mpPawnProfile->exitGUI();
            }
            mpPawnProfile = nullptr;
        }
        return false;
    }
    if (mpSubMenu != nullptr) {
        return false;
    }
    return true;
}

void uGUIArisenCard::updateBGDisp(u16 BgNo, bool IsSave, bool IsInit) {
    if (mEditData.m_ucBackgroundID == BgNo && !IsInit) {
        return;
    }
    if (IsSave) {
        mIsUpdateEditData = true;
        mEditData.m_ucBackgroundID = BgNo;
    } else if (IsInit) {
        mEditData.m_ucBackgroundID = BgNo;
    }
    MtString str;
    str.format("%s%02d", "cardback_", BgNo);
    mEquipBG.request(str.ptr(), "RES_ID_TEX", 0.0f);
}

void uGUIArisenCard::updateAchievementDisp(u32 Uid, u32 Index, bool IsSave, bool IsInit) {
    if (!mIsPlayer) {
        return;
    }
    if (mEditData.m_Title.m_unUid == Uid && !IsInit) {
        return;
    }
    if (IsSave) {
        mIsUpdateEditData = true;
        mEditData.m_Title.m_unUid = Uid;
        mEditData.m_Title.m_unIndex = Index;
    } else if (IsInit) {
        mEditData.m_Title.m_unUid = Uid;
        mEditData.m_Title.m_unIndex = Index;
    }
    if (mpAchieveName != nullptr) {
        if (Uid != 0) {
            setObjectMessage(mpAchieveName, static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(Uid), 0, false);
        } else {
            setObjectMessage(mpAchieveName, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 77), 0, false);
        }
    }
}

void uGUIArisenCard::moveEvent() {
    switch (getInputEvent()) {
    case INPUTEVENT_NONE:
        return;
    case INPUTEVENT_END:
        setExit();
        return;
    case INPUTEVENT_TABCHANGE:
        updatePageDisp();
        return;
    case INPUTEVENT_CHANGESKILLMODE:
        updateSkillDetail();
        return;
    case INPUTEVENT_CHANGEWATCHEQUIP:
        updateEquipCursor();
        return;
    case INPUTEVENT_CHANGEPAWNPROFILE: {
        MtString str;
        cGUIUtility::replaceNGWord(str, mPawnComment);
        setObjectMessage(mpPawnComment, str, 0u, false);
        return;
    }
    case INPUTEVENT_STARTSUBMENU:
        startSubMenu();
        return;
    case INPUTEVENT_ORB_PAGE:
    case INPUTEVENT_NUMPAGER_CLICK_L:
    case INPUTEVENT_NUMPAGER_CLICK_R:
        updateOrbPage();
        return;
    default:
        break;
    }
    switch (mNowPage) {
    case TAB_SKILL:
        if (mSkillScrollbar.moveEvent()) {
            mSKABControls.setCurrentPos(MGR_ID_SKAB_LR, SKAB_CURSOR_SKILL);
            updateSkillDetail();
        }
        for (u32 idx = 0; idx < ABILITY_LINE_NUM; idx++) {
            if (mAbilityScrollbar[idx].moveEvent()) {
                mSKABControls.setCurrentPos(MGR_ID_SKAB_LR, SKAB_CURSOR_ABILITY_START + idx);
                updateSkillDetail();
            }
        }
        break;
    case TAB_HISTORY:
        mHistoryScrollbar.moveEvent();
        break;
    }
}

void uGUIArisenCard::updatePageDisp() {
    static const u32 flow_tbl[TAB_NUM] = {35, 3, 10, 14, 9};
    static const u32 pawn_flow_tbl[TAB_NUM] = {36, 37, 38, 39, 20};
    if (mpCtrl == nullptr) {
        return;
    }
    mNowPage = mExecTabPage[mpCtrl->getCurrentPos()];
    if (mIsPlayer) {
        setPlayingFlow(getFlow(flow_tbl[mNowPage]), true);
    } else {
        setPlayingFlow(getFlow(pawn_flow_tbl[mNowPage]), true);
    }
    play(0.0f);
    mTab.setFocus(mNowPage, true, true);
    switch (mNowPage) {
    case TAB_PROFILE:
    case TAB_STATUS:
        updateEquipCursor();
        offDispSkillDetail();
        break;
    case TAB_SKILL:
        offDispItemDetail();
        updateSkillDetail();
        break;
    case TAB_HISTORY:
        offDispItemDetail();
        offDispSkillDetail();
        if (!mIsPlayer) {
            cMenuDispStatus* pst = &sMenu::getInstance()->mMenuDispStatus;
            if (pst->isMyPawn()) {
                sGame::getInstance()->getCharData()->setRefPawnHistry(mPawnId, pst->getPawnData());
            }
        }
        break;
    case TAB_ACHIEVEMENT:
        offDispItemDetail();
        offDispSkillDetail();
        if (mpPageCtrl != nullptr) {
            mpPageCtrl->setCurrentPos(0, false);
        }
        updateOrbPage();
        break;
    }
}

void uGUIArisenCard::updateSkillDetail() {
    if (mpSkillDetail == nullptr) {
        return;
    }
    switch (mSKABControls.getCurrentPos(MGR_ID_SKAB_LR)) {
    case SKAB_CURSOR_SKILL: {
        cScrollSkillList* plist = static_cast<cScrollSkillList*>(mSkillScrollbar.getInfo(mSkillScrollbar.getCurrentPos()));
        if (plist != nullptr) {
            if (isEffectiveSkill(plist->mSkillNo)) {
                mpSkillDetail->setupInfo(mSkillScrollbar.getCurrentPos() < mCustomSkillNum ? uGUIPopSkillInfo::TYPE_CUSTOM : uGUIPopSkillInfo::TYPE_NORMAL, plist->mJobId, plist->mSkillNo, plist->mLv, true, 0, 0, 0, 0);
            } else {
                offDispSkillDetail();
                return;
            }
        }
        break;
    }
    case SKAB_CURSOR_ABILITY_L:
    case SKAB_CURSOR_ABILITY_R: {
        uGUIBase::cScrollList* pscroll = &mAbilityScrollbar[mSKABControls.getCurrentPos(MGR_ID_SKAB_LR) - SKAB_CURSOR_ABILITY_START];
        cScrollAbilityList* plist = static_cast<cScrollAbilityList*>(pscroll->getInfo(pscroll->getCurrentPos()));
        if (plist != nullptr) {
            mpSkillDetail->setupInfo(uGUIPopSkillInfo::TYPE_ABILITY, 0, plist->mSkillNo, plist->mLv, true, 0, 0, 0, 0);
        }
        break;
    }
    default:
        offDispSkillDetail();
        return;
    }
    mpSkillDetail->setDraw(true);
}

void uGUIArisenCard::updateEquipCursor() {
    for (u32 idx = 0; idx < EQICON_NUM; ++idx) {
        mIcon[idx].setFocus(false);
    }
    
    s32 pos = getIconPos();
    mIcon[pos].setFocus(true);
    
    mEquipPos = getInstanceScreenPos(mpEquipIcon[pos], MtVector3::Zero);
    
    const cEquipData& equip = cContextInterface::getContextEquipConst(sMenu::getInstance()->getMenuDispStatus()->getContext());
    u32 slot = mCTEquipCategoryTable[pos];
    u16 itemid = equip.getEquip(slot, 0, true);
    if (itemid != 0) {
        const cItemParam* pItemParam = equip.getEquipParam(slot, nCharacterData::EQUIP_TYPE_PERFORMANCE, true);
        if (pItemParam != nullptr) {
            MtString tmpItemName;
            cGUIUtility::makeItemName(tmpItemName, itemid, pItemParam->getCraftPlusParam());
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(tmpItemName.ptr(), 1, false, nKeyCustom::KEY_CUSTOM_NOTHING);
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(cGUIUtility::getItemName(itemid), 1, false, nKeyCustom::KEY_CUSTOM_NOTHING);
        }
    
        if (mpItemDetail != nullptr) {
            mpItemDetail->setItemParam(const_cast<cItemParam*>(equip.getEquipParam(slot, nCharacterData::EQUIP_TYPE_PERFORMANCE, true)), sItemManager::getInstance()->getItemParam(itemid), nCharacterData::EQUIP_SLOT_TYPE_START);
            mpItemDetail->setDraw(true);
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(cGUIUtility::getEquipPartsName(mpParamGMDRes, pos), 1, false, nKeyCustom::KEY_CUSTOM_NOTHING);
        offDispItemDetail();
    }
}

void uGUIArisenCard::startSubMenu() {
    if (mpSubMenu != nullptr) {
        mpSubMenu->exitGUI();
    }
    mpSubMenu = nullptr;
    mpSubMenu = createPopCmd01(false);
    if (mpSubMenu == nullptr) {
        return;
    }
    if (mpSubMenuNull != nullptr) {
        mpSubMenu->setPos(MtVector3(mpSubMenuNull->getPositionX(), mpSubMenuNull->getPositionY(), 0.0f));
    } else {
        mpSubMenu->setPos(MtVector3(120.0f, 450.0f, 0.0f));
    }
    if (mIsPlayer) {
        if (sQuestManagerExt::getInstance()->isEnableMenu_MatchingProf()) {
            mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 68), &uGUIArisenCard::startEditProfile, this, uGUIPopBase::MODE_DEFAULT, -1);
        } else {
            mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 68), &uGUIArisenCard::startEditProfile, this, uGUIPopBase::MODE_DISABLE, 227);
        }
        mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 69), &uGUIArisenCard::startEditBG, this, uGUIPopBase::MODE_DEFAULT, -1);
        mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 70), &uGUIArisenCard::startEditPose, this, uGUIPopBase::MODE_DEFAULT, -1);
        mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 71), &uGUIArisenCard::startEditTitle, this, uGUIPopBase::MODE_DEFAULT, -1);
    } else {
        mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 68), &uGUIArisenCard::startEditPawnProfile, this, uGUIPopBase::MODE_DEFAULT, -1);
        mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 69), &uGUIArisenCard::startEditBG, this, uGUIPopBase::MODE_DEFAULT, -1);
        mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 70), &uGUIArisenCard::startEditPose, this, uGUIPopBase::MODE_DEFAULT, -1);
    }
    offDispItemDetail();
}

void uGUIArisenCard::updateOrbPage() {
    if (mpPageCtrl != nullptr) {
        const u32 pos = mpPageCtrl->getCurrentPos();
        mPager.mNum = static_cast<s32>(pos);
        mPager.changeString();
        cGUIInstance* t0 = getInstance(1006u, false);
        if (t0 != nullptr) {
            t0->setVisible(pos == 0);
            cGUIUtility::setExecuteTree(getInstance(1006u, false), pos == 0);
            cGUIInstance* t1 = getInstance(1007u, false);
            if (t1 != nullptr) {
                t1->setVisible(pos != 0);
            }
            cGUIUtility::setExecuteTree(getInstance(1007u, false), pos != 0);
        } else {
            cGUIUtility::setExecuteTree(getInstance(1006u, false), pos == 0);
            cGUIInstance* t1 = getInstance(1007u, false);
            if (t1 != nullptr) {
                t1->setVisible(pos != 0);
            }
            cGUIUtility::setExecuteTree(getInstance(1007u, false), pos != 0);
        }
    } else {
        mPager.mNum = 0;
        mPager.changeString();
        cGUIInstance* t0 = getInstance(1006u, false);
        if (t0 != nullptr) {
            t0->setVisible(true);
            cGUIUtility::setExecuteTree(getInstance(1006u, false), true);
            cGUIInstance* t1 = getInstance(1007u, false);
            if (t1 != nullptr) {
                t1->setVisible(false);
            }
            cGUIUtility::setExecuteTree(getInstance(1007u, false), false);
        } else {
            cGUIUtility::setExecuteTree(getInstance(1006u, false), true);
            cGUIInstance* t1 = getInstance(1007u, false);
            if (t1 != nullptr) {
                t1->setVisible(false);
            }
            cGUIUtility::setExecuteTree(getInstance(1007u, false), false);
        }
    }
}

void uGUIArisenCard::updateServerWait() {
    const cContextPlayerInfo* pplinfo = cContextInterface::getContextPlayerInfo(sMenu::getInstance()->mMenuDispStatus.getContext());
    if (pplinfo == nullptr) {
        return;
    }
    const u8 t0 = pplinfo->mCurrentJob_pri;
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(t0) == nullptr) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillData(t0) == nullptr) {
        return;
    }
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isCompleteMaintenanceRequest()) {
        return;
    }
    initDisp();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::updateWait1st);
}

void uGUIArisenCard::initDisp() {
    mGuide.setup(this, getInstance(0x38b, false), 0.0f);
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblACGuide[2] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_X, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU)
    };
    for (u32 i = 0; i < 2; ++i) {
        mTblGuide[i].copy(tblACGuide[i]);
    }
    mGuide.setGuideTable(mTblGuide);
    cMenuDispStatus* pst = sMenu::getInstance()->getMenuDispStatus();
    const cContextInstHm* pcontext = pst->getContext();
    const cContextPlayerInfo* pplinfo = cContextInterface::getContextPlayerInfo(pcontext);
    if (pplinfo == nullptr) {
        setExit();
        return;
    }
    if (mIsPlayer) {
        const cCharacterData* pdata = pst->getCharData();
        if (pdata->getValidInfo() == 0) {
            setExit();
            return;
        }
        initHeader(pcontext, pplinfo, pdata->getValidInfo());
        initEquip(pcontext, pplinfo);
        initProfile(pcontext, pplinfo, pdata);
        initCardEdit(&pdata->getCardArisenInfoConst());
        initStatus(pcontext, pplinfo, &pdata->getJobInfo(pplinfo->mCurrentJob_pri), true);
        initSkillAbility();
        initSkill(pcontext, pplinfo);
        initAbility(pplinfo, pdata->getMaxAbilityCost());
        initHistory(pdata);
        initAchievement(pdata);
        initDevoteOrb(pdata->getCardDogmaOrbConst(), pdata->getCardJobOrbTreeConst(), true);
    } else {
        const cCharacterData::stPawnData* ppawn = pst->getPawnData();
        mPawnId = pst->getMasterId();
        if (ppawn->mValidInfoBit == 0) {
            setExit();
            return;
        }
        initHeaderPawn(pcontext, pplinfo, ppawn, ppawn->mValidInfoBit);
        initEquip(pcontext, pplinfo);
        initPawnInfo(ppawn, pst->getPawnType());
        initCardEdit(&ppawn->mCardInfo);
        initStatus(pcontext, pplinfo, ppawn->getJobInfo(pplinfo->mCurrentJob_pri), pst->getPawnType() == cMenuDispStatus::PAWN_TYPE_MAIN);
        initSkillAbility();
        initSkill(pcontext, pplinfo);
        initAbility(pplinfo, ppawn->getMaxAbilityCost());
        initHistoryPawn(ppawn);
        initRentalInfo(ppawn->mCardPawnValue);
        initDevoteOrb(ppawn->mCardDogmaOrb, ppawn->mCardJobOrbTree, pst->isMyPawn());
    }
    mSKABControls.setCategoryFocus(0, true);
    mClose.setup(this, getInstance(0x12e, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIArisenCard::evCtrlCancel));
    setVisible(true);
    updatePageDisp();
}

void uGUIArisenCard::updateWait1st() {
    setNextFunc(&uGUIArisenCard::updateWait);
    cMenuDispStatus* pst = sMenu::getInstance()->getMenuDispStatus();
    mIsEditEnable = mIsPlayer ? mIsMyData : pst->isMyPawn();
    mIsMoveInitFunc = false;
    updateWait();
}

void uGUIArisenCard::updateWait() {
    mgrMockup();
    mClose.update();
    updateBtnGuide();
    switch (mNowPage) {
    case TAB_PROFILE:
        mClanEmblem.updateArcLoader(getDeltaTime());
        mEquipBG.update(getDeltaTime());
        if (mpSubMenu == nullptr && isWindowActive()) {
            setPointerPosReq(mEquipPos);
            updatePointerGuide();
        }
        updateEquipIcon();
        break;
    case TAB_STATUS:
        setPointerPosReq(mEquipPos);
        updatePointerGuide();
        mEquipBG.update(getDeltaTime());
        updateEquipIcon();
        break;
    case TAB_SKILL:
        updateSkillAbility();
        mSkillScrollbar.update(getDeltaTime());
        for (u32 idx = 0; idx < ABILITY_LINE_NUM; ++idx) {
            mAbilityScrollbar[idx].update(getDeltaTime());
        }
        for (u32 idx = 0; idx < SKILL_LIST_NUM; ++idx) {
            mSkillDispList[idx].mIcon.update();
        }
        for (u32 idx = 0; idx < ABILITY_LINE_NUM; ++idx) {
            for (u32 num = 0; num < ABILITY_DISP_Y_MAX; ++num) {
                mAbilityDispList[idx][num].mIcon.update();
            }
        }
        break;
    case TAB_HISTORY:
        mHistoryScrollbar.update(getDeltaTime());
        break;
    case TAB_ACHIEVEMENT:
        mPager.update();
        for (u32 i = 0; i < 10; ++i) {
            mOrbJobIcon[i].update();
        }
        break;
    default:
        break;
    }
}

void uGUIArisenCard::mgrMockup() {
    if (mpMockup == nullptr) {
        return;
    }
    bool t0 = mpMockup->isComplete();
    if (mMockupState == 1) {
        mpMockup->setDisp(t0);
        if (mpLoadIcon != nullptr) {
            mpLoadIcon->setVisible(t0);
        }
        if (t0) {
            mMockupState = 0;
        }
    } else {
        if (mMockupState == 0) {
            mpMockup->setDisp(t0);
            if (mpLoadIcon != nullptr) {
                mpLoadIcon->setVisible(!t0);
            }
        }
    }
}

void uGUIArisenCard::updateSkillAbility() {
    for (u32 idx = 0; idx < 10; idx++) {
        mSkillDispList[idx].mIcon.setFocus(false);
    }
    for (u32 idx = 0; idx < 2; idx++) {
        for (u32 num = 0; num < 7; num++) {
            mAbilityDispList[idx][num].mIcon.setFocus(false);
        }
    }
    uGUIBase::cReferenceUIIconSkill* picon = nullptr;
    switch (mSKABControls.getCurrentPos(0)) {
    case 0: {
        cScrollDispSkillList* pdisp = static_cast<cScrollDispSkillList*>(mSkillScrollbar.getCurrentItem());
        if (pdisp != nullptr) {
            picon = &pdisp->mIcon;
        }
        break;
    }
    case 1: {
        cScrollDispAbilityList* pdisp = static_cast<cScrollDispAbilityList*>(mAbilityScrollbar[0].getCurrentItem());
        if (pdisp != nullptr) {
            picon = &pdisp->mIcon;
        }
        break;
    }
    case 2: {
        cScrollDispAbilityList* pdisp = static_cast<cScrollDispAbilityList*>(mAbilityScrollbar[1].getCurrentItem());
        if (pdisp != nullptr) {
            picon = &pdisp->mIcon;
        }
        break;
    }
    default:
        break;
    }
    if (picon != nullptr) {
        picon->setFocus(true);
    }
}

void uGUIArisenCard::updateMatching() {
    nMenu::MENU_RET t0 = sMenu::getInstance()->mMatchingProfile.moveMatchingProfile();
    if (t0 != nMenu::MENU_RET_SUCCESS) {
        if (t0 != nMenu::MENU_RET_CANCEL) {
            if (t0 == nMenu::MENU_RET_EXIT) {
                sMenu* t1 = sMenu::getInstance();
                cContextInterface::getContextPlayerInfo(t1->mMenuDispStatus.getContext());
                initMatchingProfile(static_cast<const cContextPlayerInfo*>(nullptr), t1->mMenuDispStatus.getCharData());
                mIsMoveMatchingProfile = false;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::updateWait);
            }
        } else {
            mIsMoveMatchingProfile = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::updateWait);
        }
    } else {
        sMenu* t1 = sMenu::getInstance();
        cContextInterface::getContextPlayerInfo(t1->mMenuDispStatus.getContext());
        initMatchingProfile(static_cast<const cContextPlayerInfo*>(nullptr), t1->mMenuDispStatus.getCharData());
        mIsMoveMatchingProfile = false;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::updateWait);
    }
}

void uGUIArisenCard::initMatchingProfile(const cContextPlayerInfo* pPlInfo, const cCharacterData* pData) {
    cGUIInstAnimation* pinst = static_cast<cGUIInstAnimation*>(getInstance(0x360, false));
    cGUIObjMessage* pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x78));
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, cGUIUtility::getPlayPurposeMainStr(this, pData->mCharData.mMatchProfile.mPlayPurposeMain), 0, false);
    }
    pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x7a));
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(pData->getEntryJob()), 0, false);
    }
    pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x7c));
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, cGUIUtility::getPlayStyleStr(this, pData->mCharData.mMatchProfile.mPlayStyle), 0, false);
    }
    pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x82));
    if (pmsg != nullptr) {
        if (pData->getInviteWait()) {
            setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x58), 0, false);
        } else {
            setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x59), 0, false);
        }
    }
    pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x7d));
    if (pmsg != nullptr) {
        pmsg->setAnalyzeTag(false);
        MtString str;
        cGUIUtility::replaceNGWord(str, pData->mCharData.mMatchProfile.mComment, 0);
        setObjectMessage(pmsg, str.ptr(), 0, false);
    }
}

u32 uGUIArisenCard::evCtrlCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIArisenCard::evCtrlDecide(cControl::Message* pMsg) {
    return 0;
}

u32 uGUIArisenCard::evCtrlTabLR(cControl::Message* pMsg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIArisenCard::evCtrlEquipMoveUD(cControl::Message* pMsg) {
    setInputEvent(70u);
    return 1;
}

u32 uGUIArisenCard::evCtrlEquipMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->click_vol <= 7) {
            mControls.setCurrentPos(0u, 0);
            mControls.setCurrentPos(1u, pMsg->mouse_hit_id);
        } else {
            mControls.setCurrentPos(0u, 1);
            mControls.setCurrentPos(2u, pMsg->mouse_hit_id);
        }
        setInputEvent(70u);
        pMsg->changeSE = 20;
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIArisenCard::evCtrlEquipMoveLR(cControl::Message* pMsg) {
    setInputEvent(70u);
    return 1;
}

u32 uGUIArisenCard::evCtrlStartSubMenu(cControl::Message* pMsg) {
    if (mpSubMenu == nullptr) {
        if (mNowPage == 0) {
            if (mIsPlayer) {
                if (!mIsMyData) {
                    return 0;
                } else {
                    setInputEvent(73u);
                    return 1;
                }
            } else {
                if (sMenu::getInstance()->mMenuDispStatus.isMyPawn()) {
                    setInputEvent(73u);
                    return 1;
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIArisenCard::evCtrlSKABMoveLR(cControl::Message* pMsg) {
    if (pMsg == nullptr) {
        return 0;
    }
    switch (pMsg->reason) {
    case nGUIExt::TRG_RIGHT:
        switch (mSKABControls.getOldPos(MGR_ID_SKAB_LR)) {
        case SKAB_CURSOR_SKILL:
            if (mAbilityNum == 0) {
                mSKABControls.setCurrentPos(MGR_ID_SKAB_LR, SKAB_CURSOR_SKILL);
                setInputEvent(INPUTEVENT_UPDATEABILITY);
                return 1;
            }
            break;
        case SKAB_CURSOR_ABILITY_L:
            if (mSKABControls.getCurrentPos(MGR_ID_ABILITY_L) >= static_cast<s32>(mSKABControls.mControl[MGR_ID_ABILITY_R].mItemNum)) {
                mSKABControls.setCurrentPos(MGR_ID_SKAB_LR, SKAB_CURSOR_ABILITY_L);
            } else {
                mSKABControls.setCurrentPos(MGR_ID_ABILITY_R, mSKABControls.getCurrentPos(MGR_ID_ABILITY_L));
            }
            break;
        case SKAB_CURSOR_ABILITY_R:
            break;
        default:
            return 0;
        }
        setInputEvent(INPUTEVENT_CHANGESKILLMODE);
        return 1;
    case nGUIExt::TRG_LEFT:
        switch (mSKABControls.getOldPos(MGR_ID_SKAB_LR)) {
            case SKAB_CURSOR_SKILL:
        setInputEvent(INPUTEVENT_CHANGESKILLMODE);
        return 1;
    case SKAB_CURSOR_ABILITY_L:
        setInputEvent(INPUTEVENT_CHANGESKILLMODE);
        return 1;
    case SKAB_CURSOR_ABILITY_R:
        mSKABControls.setCurrentPos(MGR_ID_ABILITY_L, mSKABControls.getCurrentPos(MGR_ID_ABILITY_R));
        break;
        default:
            return 0;
        }
        setInputEvent(INPUTEVENT_CHANGESKILLMODE);
        return 1;
    }
    return 0;
}

u32 uGUIArisenCard::evCtrlOrbPage(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        pMsg->changeSE = 2;
    }
    setInputEvent(74u);
    return 1;
}

__attribute__((weak)) void uGUIArisenCard::initHeader(const cContextInstHm* pContext, const cContextPlayerInfo* pPlInfo, u32 ValidInfo) {
    DDON_STUB("uGUIArisenCard::initHeader")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initEquip(const cContextInstHm* pContext, const cContextPlayerInfo* pPlInfo) {
    DDON_STUB("uGUIArisenCard::initEquip")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initProfile(const cContextInstHm* pContext, const cContextPlayerInfo* pPlInfo, const cCharacterData* pData) {
    DDON_STUB("uGUIArisenCard::initProfile")
    /* stub */
}

void uGUIArisenCard::initCardEdit(const cCharacterData::stCardArisenInfo* pEditInfo) {
    if (pEditInfo == nullptr) {
        return;
    }
    updateBGDisp(pEditInfo->mBgNo, false, true);
    updateAchievementDisp(pEditInfo->mTitleUId, pEditInfo->mTitleNo, false, true);
    updateEmotionDisp(pEditInfo->mMotNo, pEditInfo->mMotFrame, false, true);
    mMockupState = MOCKUP_ST_SETMOT;
    mIsUpdateEditData = false;
}

__attribute__((weak)) void uGUIArisenCard::initStatus(const cContextInstHm* pContext, const cContextPlayerInfo* pPlInfo, const nJobParam::cJobInfo* pJobInfo, bool IsExpDisp) {
    DDON_STUB("uGUIArisenCard::initStatus")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initSkill(const cContextInstHm* pContext, const cContextPlayerInfo* pPlInfo) {
    DDON_STUB("uGUIArisenCard::initSkill")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initAbility(const cContextPlayerInfo* pPlInfo, u32 AbilityMaxCost) {
    DDON_STUB("uGUIArisenCard::initAbility")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initHistory(const cCharacterData* pData) {
    DDON_STUB("uGUIArisenCard::initHistory")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initAchievement(const cCharacterData* pData) {
    DDON_STUB("uGUIArisenCard::initAchievement")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initDevoteOrb(const cCharacterData::stCardDogmaOrb& Orb, const cCharacterData::stCardJobOrbTree& jobOrb, bool isDispJobOrb) {
    DDON_STUB("uGUIArisenCard::initDevoteOrb")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initHeaderPawn(const cContextInstHm* pContext, const cContextPlayerInfo* pPlInfo, const cCharacterData::stPawnData* pPawn, u32 ValidInfo) {
    DDON_STUB("uGUIArisenCard::initHeaderPawn")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initPawnInfo(const cCharacterData::stPawnData* pPawn, u32 PawnType) {
    DDON_STUB("uGUIArisenCard::initPawnInfo")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initHistoryPawn(const cCharacterData::stPawnData* pPawn) {
    DDON_STUB("uGUIArisenCard::initHistoryPawn")
    /* stub */
}

void uGUIArisenCard::initRentalInfo(const cCharacterData::stCardPawnTotalValue& PawnValue) {
    cGUIInstAnimation* pinst = nullptr;
    cGUIInstNull* pnull = nullptr;
    cGUIInstNull* ppos = nullptr;
    cGUIInstNull* porg = nullptr;
    cGUIObjMessage* pmsg = nullptr;
    MtString str;
    
    getCastObject(pmsg, 466u, 17u);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 61u), 0u, false);
    }
    
    getCastInstance(pinst, 469u);
    getCastObject(pmsg, pinst, 14u);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 62u), 0u, false);
    }
    getCastObject(pmsg, pinst, 20u);
    if (pmsg != nullptr) {
        str.format("%d", PawnValue.mRentalNum);
        setObjectMessage(pmsg, str, 0u, false);
    }
    getCastObject(pmsg, pinst, 18u);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 63u), 0u, false);
    }
    getCastObject(pmsg, pinst, 21u);
    if (pmsg != nullptr) {
        str.format("%d", PawnValue.mBattleNum);
        setObjectMessage(pmsg, str, 0u, false);
    }
    getCastObject(pmsg, pinst, 19u);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
    }
    getCastObject(pmsg, pinst, 22u);
    if (pmsg != nullptr) {
        str.format("%d", PawnValue.mCraftNum);
        setObjectMessage(pmsg, str, 0u, false);
    }
    
    getCastInstance(pnull, 465u);
    getCastInstance(ppos, 481u);
    getCastInstance(porg, 477u);
    if (pnull != nullptr && ppos != nullptr && porg != nullptr) {
        f32 posy = porg->getPositionY();
        f32 ofsy = ppos->getPositionY() - posy;
        initRentalReview(porg, 0u, posy, PawnValue);
        posy += ofsy;
        initRentalReview(static_cast<cGUIInstNull*>(ManageDuplicate(porg, pnull)), 1u, posy, PawnValue);
        posy += ofsy;
        initRentalReview(static_cast<cGUIInstNull*>(ManageDuplicate(porg, pnull)), 2u, posy, PawnValue);
    }
}

void uGUIArisenCard::initHpStamina(const cContextInstHm* pContext) {
    MtString str;
    const cContextInstHm* pPartyContext = getPartyContext(pContext);
    const cContextPlayerInfo* pPlInfo = (pPartyContext != nullptr)
        ? cContextInterface::getContextPlayerInfo(pPartyContext)
        : cContextInterface::getContextPlayerInfo(pContext);
    cGUIInstAnimation* pinst = static_cast<cGUIInstAnimation*>(getInstance(0x36c, false));
    cGUIObjMessage* pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x6a));
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x33), 0, false);
    }
    str.format("%d", static_cast<u32>(pPlInfo->getFinalMaxHP()));
    pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x50));
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, str, 0, false);
    }
    str.format("%s%d", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x23), static_cast<u32>(pPlInfo->getFinalMaxHP()));
    cGUIObjMessage* pmsg2 = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x24));
    if (pmsg2 != nullptr) {
        setObjectMessage(pmsg2, str, 0, false);
    }
    setMessageHorizontalInterval(pmsg, pmsg2, 8.0f, false);
    pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x6b));
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x34), 0, false);
    }
    str.format("%d", static_cast<u32>(pPlInfo->mBaseInfo.mFinalMaxStamina_pri));
    pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x52));
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, str, 0, false);
    }
    str.format("%s%d", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x23), static_cast<u32>(pPlInfo->mBaseInfo.mFinalMaxStamina_pri));
    pmsg2 = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, 0x51));
    if (pmsg2 != nullptr) {
        setObjectMessage(pmsg2, str, 0, false);
    }
    setMessageHorizontalInterval(pmsg, pmsg2, 8.0f, false);
}

void uGUIArisenCard::setElementIcon(cGUIInstAnimation* pIcon, f32 PosX, const cContextPlayerInfo* pPlInfo, s32 Id) {
    setInstanceVisibleTree(pIcon, true);
    setInstanceExecuteTree(pIcon, true);
    pIcon->setPositionX(PosX);
    pIcon->setCurrentFrame(static_cast<f32>(Id), true);
    MtString str;
    switch (Id) {
        case 0:
            str.format("%d", pPlInfo->getFireResistTotal());
            break;
        case 1:
            str.format("%d", pPlInfo->getIceResistTotal());
            break;
        case 2:
            str.format("%d", pPlInfo->getThunderResistTotal());
            break;
        case 3:
            str.format("%d", pPlInfo->getHolyResistTotal());
            break;
        case 4:
            str.format("%d", pPlInfo->getDarkResistTotal());
            break;
        default:
            str.format("%d", 0);
            break;
    }
    cGUIObjMessage* pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pIcon, 37u));
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, str.ptr(), 0u, false);
    }
}

void uGUIArisenCard::updateSkillDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr) {
        return;
    }
    if (pListItem == nullptr) {
        return;
    }
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pDispItem->mpInstBase), true);
    if (pDispItem->mpInstBase != nullptr) {
        pDispItem->mpInstBase->setVisible(true);
        if (pDispItem->mpInstBase != nullptr) {
            pDispItem->mpInstBase->setPositionY(pListItem->mMouseTopPos);
        }
    }
    cScrollSkillList* pInfo = static_cast<cScrollSkillList*>(pListItem);
    if (pInfo->mIsCustomSkill) {
        updateCustomSkillIcon(Index, static_cast<cScrollDispSkillList*>(pDispItem), pInfo);
    } else {
        cScrollDispSkillList* pItem = static_cast<cScrollDispSkillList*>(pDispItem);
        if (pItem->mpPlate != nullptr) {
            cGUIObject* t0 = getObjectFromId(static_cast<cGUIInstance*>(pItem->mpPlate), 131u);
            if (t0 != nullptr) {
                setObjectMessage(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillName(pInfo->mJobId, pInfo->mSkillNo), 0u, false);
            }
        }
        if (pInfo->mSkillNo != 0) {
            pItem->mIcon.setImage(pInfo->mIconNo);
        }
    }
}

void uGUIArisenCard::updateSkillHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollDispSkillList* pItem = static_cast<cScrollDispSkillList*>(pDispItem);
    setObjectMessage(getObjectFromId(static_cast<cGUIInstance*>(pItem->mpPlate), 94u), "", 0u, false);
    setObjectMessage(getObjectFromId(static_cast<cGUIInstance*>(pItem->mpPlate), 139u), "", 0u, false);
    setObjectMessage(getObjectFromId(static_cast<cGUIInstance*>(pItem->mpPlate), 131u), "", 0u, false);
    setObjectMessage(getObjectFromId(static_cast<cGUIInstance*>(pItem->mpPlate), 152u), "", 0u, false);
    setObjectMessage(getObjectFromId(static_cast<cGUIInstance*>(pItem->mpPlate), 153u), "", 0u, false);
    pItem->mIcon.setEmpty();
    if (pDispItem->mpInstBase != nullptr) {
        pDispItem->mpInstBase->setVisible(false);
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pDispItem->mpInstBase), false);
    } else {
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(nullptr), false);
    }
}

void uGUIArisenCard::setupCustomSkillIcon(u32 Index, cGUIInstance* pInst) {
    if (Index >= 10) {
        return;
    }
    uGUIArisenCard::cScrollDispSkillList* pdisplist = &mSkillDispList[Index];
    if (Index == 0) {
        applyCast(pdisplist->mpInstBase, pInst);
        getCastInstance(pdisplist->mpPlate, 430);
        pdisplist->mIcon.setup(
            this,
            getInstance(438, false),
            getInstance(439, false),
            getInstance(440, false));
        getCastInstance(pdisplist->mpInstPointerTarget, 437);
        setInstanceExecuteTree(pdisplist->mpInstBase, false);
    } else {
        applyCast(pdisplist->mpInstBase, pInst != nullptr ? ManageDuplicateAuto(pInst) : nullptr);
        if (pdisplist->mpInstBase == nullptr) {
            return;
        }
        applyCast(pdisplist->mpPlate, pdisplist->mpInstBase->getDuplicateInstanceFromId(430));
        pdisplist->mIcon.setup(
            this,
            pdisplist->mpInstBase->getDuplicateInstanceFromId(438),
            pdisplist->mpInstBase->getDuplicateInstanceFromId(439),
            pdisplist->mpInstBase->getDuplicateInstanceFromId(440));
        applyCast(pdisplist->mpInstPointerTarget, pdisplist->mpInstBase->getDuplicateInstanceFromId(437));
    }
    cGUIUtility::setVisible(pdisplist->mpInstBase, false);
    cGUIObjMessage* pmsg = nullptr;
    getCastObject(pmsg, pdisplist->mpPlate, 152);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10), 0, false);
    }
    pdisplist->mIcon.setType(uGUIBase::cReferenceUIIconSkill::TYPE_SKILL);
    pdisplist->mIcon.setLevelVisible(false);
    applyCast(pdisplist->mpInstMouseCollision, pdisplist->mpPlate);
    getCastObject(pdisplist->mpObjMouseCollision, pdisplist->mpPlate, 160);
    mSkillScrollbar.addItem(pdisplist);
}

void uGUIArisenCard::updateCustomSkillIcon(u32 Index, uGUIArisenCard::cScrollDispSkillList* pDispInfo, uGUIArisenCard::cScrollSkillList* pItemInfo) {
    cGUIInstAnimation* pplate = pDispInfo->mpPlate;
    if (pplate != nullptr) {
        const nGUIExt::CUSTOM_SKILL_PALLET pallet_index = static_cast<nGUIExt::CUSTOM_SKILL_PALLET>(Index % 4);
        cGUIObjMessage* pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pplate, 0x5e));
        if (pmsg != nullptr) {
            if (mIsPlayer) {
                nGUIExt::StringKeyCustomIconTag icon_tag;
                cGUIUtility::getCustomSkillIconTagForTrgBtn(icon_tag, pallet_index);
                setObjectMessage(pmsg, icon_tag, 0, false);
            }
        }
        pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pplate, 0x8b));
        if (pmsg != nullptr) {
            if (mIsPlayer) {
                nGUIExt::StringKeyCustomIconTag icon_tag;
                cGUIUtility::getCustomSkillIconTagForBtn(icon_tag, pallet_index);
                setObjectMessage(pmsg, icon_tag, 0, false);
            }
        }
        pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pplate, 0x83));
        if (pmsg != nullptr) {
            if (pItemInfo->mSkillNo != 0xff) {
                setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(pItemInfo->mJobId, pItemInfo->mSkillNo), 0, false);
            } else {
                setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x4b), 0, false);
            }
        }
        pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pplate, 0x98));
        if (pmsg != nullptr) {
            if (pItemInfo->mSkillNo != 0xff) {
                setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0xa), 0, false);
            }
        }
        pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pplate, 0x99));
        if (pmsg != nullptr) {
            if (pItemInfo->mSkillNo != 0xff) {
                MtString str;
                str.format("%d", pItemInfo->mLv);
                setObjectMessage(pmsg, str, 0, false);
            }
        }
    }
    if (pItemInfo->mSkillNo != 0xff) {
        pDispInfo->mIcon.setImage(pItemInfo->mIconNo);
        pDispInfo->mIcon.setLevel(pItemInfo->mLv);
    }
}

void uGUIArisenCard::updateAbilityDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollDispAbilityList* pdisp = static_cast<cScrollDispAbilityList*>(pDispItem);
    cScrollAbilityList* pinfo = static_cast<cScrollAbilityList*>(pListItem);
    
    if (pdisp->mpInstPointerTarget != nullptr) {
        cGUIInstNull* pinst = static_cast<cGUIInstNull*>(pdisp->mpInstPointerTarget);
        setInstanceExecuteTree(pinst, true);
        setInstanceVisibleTree(pinst, true);
        pinst->setPositionY(mAbilityBasePosY + mAbilityOfsY * static_cast<f32>(Index));
    }
    
    cGUIInstAnimation* pplate = pdisp->mpPlate;
    if (pplate != nullptr) {
        cGUIObjMessage* pmsg = nullptr;
        getCastObject(pmsg, pplate, 130);
        if (pmsg != nullptr) {
            setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pinfo->mSkillNo), 0, false);
        }
    
        getCastObject(pmsg, pplate, 131);
        if (pmsg != nullptr) {
            MtString str;
            str.format("%d", pinfo->mCost);
            setObjectMessage(pmsg, str, 0, false);
        }
    
        getCastObject(pmsg, pplate, 133);
        if (pmsg != nullptr) {
            MtString str;
            str.format("%d", pinfo->mLv);
            setObjectMessage(pmsg, str, 0, false);
        }
    }
    
    if (pinfo->mSkillNo != 0 && pinfo->mSkillNo != static_cast<u32>(-1)) {
        pdisp->mIcon.setImage(pinfo->mIconNo);
        pdisp->mIcon.setLevel(pinfo->mLv);
    } else {
        pdisp->mIcon.setEmpty();
    }
}

void uGUIArisenCard::updateAbilityHide(uGUIBase::cScrollListItemBase* pDispItem) {
    pDispItem->mpInstPointerTarget->setExecute(false);
    pDispItem->mpInstPointerTarget->setVisible(false);
}

void uGUIArisenCard::setupAbilityIcon(uGUIArisenCard::cScrollDispAbilityList& List, cGUIInstNull* pInst, f32 PosX, bool IsOrg) {
    List.mpInstPointerTarget = static_cast<cGUIInstance*>(pInst);
    if (pInst != nullptr) {
        pInst->setPositionX(PosX);
        if (IsOrg) {
            List.mpPlate = static_cast<cGUIInstAnimation*>(getInstance(431u, false));
            cGUIInstance* t0 = getInstance(447u, false);
            cGUIInstance* t1 = getInstance(448u, false);
            List.mIcon.setup(static_cast<uGUIBase*>(this), t0, t1, getInstance(449u, false));
            setInstanceVisibleTree(static_cast<cGUIInstance*>(pInst), false);
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pInst), false);
            cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(List.mpPlate), 132u);
            if (t4 != nullptr) {
                setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
            }
            List.mpInstMouseCollision = static_cast<cGUIInstance*>(List.mpPlate);
            List.mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(List.mpPlate), 135u);
            List.mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_ABILITY;
            List.mIcon.setLevelVisible(false);
        } else {
            List.mpPlate = static_cast<cGUIInstAnimation*>(pInst->getDuplicateInstanceFromId(431u));
            cGUIInstance* t2 = pInst->getDuplicateInstanceFromId(447u);
            cGUIInstance* t3 = pInst->getDuplicateInstanceFromId(448u);
            List.mIcon.setup(static_cast<uGUIBase*>(this), t2, t3, pInst->getDuplicateInstanceFromId(449u));
            cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(List.mpPlate), 132u);
            if (t4 != nullptr) {
                setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
            }
            List.mpInstMouseCollision = static_cast<cGUIInstance*>(List.mpPlate);
            List.mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(List.mpPlate), 135u);
            List.mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_ABILITY;
            List.mIcon.setLevelVisible(false);
        }
    } else {
        if (IsOrg) {
            List.mpPlate = static_cast<cGUIInstAnimation*>(getInstance(431u, false));
            cGUIInstance* t0 = getInstance(447u, false);
            cGUIInstance* t1 = getInstance(448u, false);
            List.mIcon.setup(static_cast<uGUIBase*>(this), t0, t1, getInstance(449u, false));
            setInstanceVisibleTree(static_cast<cGUIInstance*>(pInst), false);
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pInst), false);
            cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(List.mpPlate), 132u);
            if (t4 != nullptr) {
                setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
            }
            List.mpInstMouseCollision = static_cast<cGUIInstance*>(List.mpPlate);
            List.mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(List.mpPlate), 135u);
            List.mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_ABILITY;
            List.mIcon.setLevelVisible(false);
        }
    }
}

void uGUIArisenCard::updateHistoryDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollHistoryDispList* pdisp = static_cast<cScrollHistoryDispList*>(pDispItem);
    if (pdisp == nullptr) {
        return;
    }
    if (pdisp->getInstance() != nullptr) {
        pdisp->getInstance()->setExecute(true);
        pdisp->getInstance()->setVisible(true);
        pdisp->getInstance()->setPositionY(mHistoryBaseY + Index * mHistoryOfsY);
    }
    cMenuDispStatus* pst = sMenu::getInstance()->getMenuDispStatus();
    const cCharacterData* pdata = pst->getCharData();
    if (pdata == nullptr) {
        return;
    }
    if (pdisp->mpName != nullptr) {
        u32 id = pdata->mCharData.mCardHistory.mData[Index].Value0;
    if (pdata->mCharData.mCardHistory.mData[Index].Type == 1) {
            setMsgAnalyzerWork(0, static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(id));
            setObjectMessage(pdisp->mpName, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x4f), 0, false);
        } else {
            setObjectMessage(pdisp->mpName, static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(id), 0, false);
        }
    }
    if (pdisp->mpTime != nullptr) {
        MtString str;
        cGUIUtility::makeDateTimeString(pdata->mCharData.mCardHistory.mData[Index].Time, str, cGUIUtility::MTSTYPE_DATE);
        setObjectMessage(pdisp->mpTime, str, 0, false);
    }
}

void uGUIArisenCard::updateHistoryHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    if (static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget) == nullptr) {
        return;
    }
    static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget)->setExecute(false);
    static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget)->setVisible(false);
}

void uGUIArisenCard::updateHistoryPawnDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollHistoryDispList* pdisp = static_cast<cScrollHistoryDispList*>(pDispItem);
    if (pdisp != nullptr) {
        if (pdisp->getInstance() != nullptr) {
            pdisp->getInstance()->setExecute(true);
            pdisp->getInstance()->setVisible(true);
            pdisp->getInstance()->setPositionY(mHistoryBaseY + mHistoryOfsY * static_cast<f32>(Index));
        }
    
        cMenuDispStatus* pst = sMenu::getInstance()->getMenuDispStatus();
        const cCharacterData::stPawnData* ppawn = pst->getPawnData();
        if (ppawn != nullptr) {
            const cCharacterData::stCardPawnRental& info = ppawn->mCardPawnRentalList[Index];
    
            if (pdisp->mpName != nullptr) {
                MtString str;
                str.format("%s %s", info.mSubject.mFirstName, info.mSubject.mLastName);
                setMsgAnalyzerWork(0, str);
                setObjectMessage(pdisp->mpName, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMsgPawnFeedbackComment(), info.mValue.mType), 0, false);
            }
    
            if (pdisp->mpText != nullptr) {
                setObjectMessage(pdisp->mpText, cGUIUtility::GetPawnFeedbackComment(this, info.mValue.mType, info.mValue.mValue, info.mValue.mCommentNo), 0, false);
            }
    
            for (u32 idx = 0; idx < VALUE_STAR_NUM; idx++) {
                if (pdisp->mpStar[idx] != nullptr) {
                    pdisp->mpStar[idx]->setVisible(true);
                    pdisp->mpStar[idx]->setCurrentFrame(idx < info.mValue.mValue ? 0.0f : 1.0f, true);
                }
            }
    
            if (pdisp->mpTime != nullptr) {
                MtString str;
                cGUIUtility::makeDateTimeString(info.mReturnDate, str, cGUIUtility::MTSTYPE_DATE);
                setObjectMessage(pdisp->mpTime, str, 0, false);
            }
        }
    }
}

void uGUIArisenCard::updateHistoryPawnHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    if (static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget) != nullptr) {
        static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget)->setExecute(false);
        static_cast<cGUIInstAnimation*>(pDispItem->mpInstPointerTarget)->setVisible(false);
    }
    cScrollHistoryDispList* pdisp = static_cast<cScrollHistoryDispList*>(pDispItem);
    if (pdisp->mpIcon == nullptr) {
        return;
    }
    pdisp->mpIcon->setVisible(false);
}

void uGUIArisenCard::initHistoryPawnList(cGUIInstAnimation* pInst, cGUIInstAnimation* pIcon, u32 Index) {
    mHistoryList[Index].mpIcon = pIcon;
    mHistoryList[Index].mpInstPointerTarget = static_cast<cGUIInstance*>(pInst);
    mHistoryList[Index].mpName = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(pInst), 131u));
    mHistoryList[Index].mpText = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(pInst), 202u));
    mHistoryList[Index].mpTime = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(pInst), 201u));
    mHistoryList[Index].mpStar[0] = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(pInst), 2u));
    mHistoryList[Index].mpStar[1] = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(pInst), 4u));
    mHistoryList[Index].mpStar[2] = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(pInst), 5u));
    mHistoryList[Index].mpStar[3] = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(pInst), 6u));
    mHistoryList[Index].mpStar[4] = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(pInst), 7u));
}

void uGUIArisenCard::initOrb(cGUIInstAnimation* pInst, f32 PosY, const u16* pOrbRelease) {
    if (pInst != nullptr) {
        pInst->setExecute(true);
        pInst->setVisible(true);
        pInst->setPositionY(PosY);
        cGUIObject* t0 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 102u);
        if (t0 != nullptr) {
            t0->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[1] * 9) >> 3), true);
            cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 115u);
            if (t1 != nullptr) {
                t1->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[2] * 9) >> 3), true);
                cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 140u);
                if (t2 != nullptr) {
                    t2->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[3] * 9) >> 3), true);
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                } else {
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                }
            } else {
                cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 140u);
                if (t2 != nullptr) {
                    t2->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[3] * 9) >> 3), true);
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                } else {
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                }
            }
        } else {
            cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 115u);
            if (t1 != nullptr) {
                t1->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[2] * 9) >> 3), true);
                cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 140u);
                if (t2 != nullptr) {
                    t2->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[3] * 9) >> 3), true);
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                } else {
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                }
            } else {
                cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 140u);
                if (t2 != nullptr) {
                    t2->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[3] * 9) >> 3), true);
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                } else {
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                }
            }
        }
    } else {
        cGUIObject* t0 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 102u);
        if (t0 != nullptr) {
            t0->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[1] * 9) >> 3), true);
            cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 115u);
            if (t1 != nullptr) {
                t1->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[2] * 9) >> 3), true);
                cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 140u);
                if (t2 != nullptr) {
                    t2->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[3] * 9) >> 3), true);
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                } else {
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                }
            } else {
                cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 140u);
                if (t2 != nullptr) {
                    t2->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[3] * 9) >> 3), true);
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                } else {
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                }
            }
        } else {
            cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 115u);
            if (t1 != nullptr) {
                t1->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[2] * 9) >> 3), true);
                cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 140u);
                if (t2 != nullptr) {
                    t2->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[3] * 9) >> 3), true);
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                } else {
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                }
            } else {
                cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 140u);
                if (t2 != nullptr) {
                    t2->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[3] * 9) >> 3), true);
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                } else {
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 150u);
                    if (t3 != nullptr) {
                        t3->setCurrentFrame(static_cast<float>(static_cast<unsigned int>(pOrbRelease[4] * 9) >> 3), true);
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    } else {
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 126u);
                        if (t4 != nullptr) {
                            t4->setCurrentFrame(static_cast<float>(static_cast<unsigned int>((*pOrbRelease) * 9) / 5), true);
                        }
                    }
                }
            }
        }
    }
}

void uGUIArisenCard::initRentalReview(cGUIInstNull* pNull, u32 Idx, f32 PosY, const cCharacterData::stCardPawnTotalValue& PawnValue) {
    static const u32 obj_id_tbl[VALUE_STAR_NUM] = {
        2u, 4u, 5u, 6u, 7u,
    };
    cGUIInstAnimation* pinst = nullptr;
    cGUIInstAnimation* pstr = nullptr;
    MtString title;
    u32 type = RENTAL_REVIEW_CRAFT;
    
    if (pNull == nullptr) {
        return;
    }
    
    pNull->setExecute(true);
    pNull->setVisible(true);
    pNull->setPositionY(PosY);
    
    switch (Idx) {
        case RENTAL_REVIEW_LOOKS:
        default: {
            getCastInstance(pinst, 468u);
            getCastInstance(pstr, 467u);
            title.format("%s", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u));
            type = RENTAL_REVIEW_LOOKS;
            break;
        }
        case RENTAL_REVIEW_BATTLE: {
            pinst = static_cast<cGUIInstAnimation*>(pNull->getDuplicateInstanceFromId(468u));
            pstr = static_cast<cGUIInstAnimation*>(pNull->getDuplicateInstanceFromId(467u));
            title.format("%s", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u));
            type = RENTAL_REVIEW_BATTLE;
            break;
        }
        case RENTAL_REVIEW_CRAFT: {
            pinst = static_cast<cGUIInstAnimation*>(pNull->getDuplicateInstanceFromId(468u));
            pstr = static_cast<cGUIInstAnimation*>(pNull->getDuplicateInstanceFromId(467u));
            title.format("%s", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 67u));
            type = RENTAL_REVIEW_CRAFT;
            break;
        }
    }
    
    const s32 valuetype = getPawnValueFromType(PawnValue, type);
    const cCharacterData::stCardPawnValue* pvalue = (valuetype >= 0) ? &PawnValue.mValues[static_cast<u32>(valuetype)] : nullptr;
    
    if (pinst != nullptr) {
        pinst->setExecute(true);
        pinst->setVisible(true);
        cGUIObjMessage* pmsg = nullptr;
        getCastObject(pmsg, pinst, 18u);
        if (pmsg != nullptr) {
            setObjectMessage(pmsg, title, 0u, false);
        }
        getCastObject(pmsg, pinst, 13u);
        if (pmsg != nullptr) {
            if (pvalue != nullptr) {
                setObjectMessage(pmsg, cGUIUtility::GetPawnFeedbackComment(this, static_cast<u8>(type), pvalue->mValue, pvalue->mCommentNo), 0u, false);
            } else {
                setObjectMessage(pmsg, "", 0u, false);
            }
        }
    }
    
    if (pstr != nullptr) {
        pstr->setExecute(true);
        pstr->setVisible(true);
        u32 idx = 0;
        const u32 max = (pvalue != nullptr) ? pvalue->mValue : 0u;
        cGUIObjTexture* ptex = nullptr;
        for (; idx < max; idx++) {
            getCastObject(ptex, pstr, obj_id_tbl[idx]);
            if (ptex != nullptr) {
                ptex->setCurrentFrame(0.0f, true);
            }
        }
        for (; idx < VALUE_STAR_NUM; idx++) {
            getCastObject(ptex, pstr, obj_id_tbl[idx]);
            if (ptex != nullptr) {
                ptex->setCurrentFrame(1.0f, true);
            }
        }
    }
}

u32 uGUIArisenCard::startEditProfile(MtObject* pDummy, MtObject* pUnit) {
    sMenu::getInstance()->mMatchingProfile.initMatchingProfile(true, mBasePointerPrio - mPointerPrioRange);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::updateMatching);
    mIsMoveMatchingProfile = true;
    if (mpItemDetail != nullptr) {
        mpItemDetail->mIsDraw = false;
    }
    return 0;
}

u32 uGUIArisenCard::startEditPawnProfile(MtObject* pDummy, MtObject* pUnit) {
    if (mpPawnProfile != nullptr) {
        constexpr u32 t1 = 0x530;
        // workaround
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(mpPawnProfile) + t1) = 0;
        mpPawnProfile->end();
    }
    mpPawnProfile = nullptr;
    mpPawnProfile = new (16u) uGUIArisenCardPopPawn;
    if (mpPawnProfile != nullptr) {
        uGUIArisenCardPopPawn* t2 = mpPawnProfile;
        constexpr u32 t5 = 0x69c;
        constexpr u32 t6 = 0x6a0;
        // workaround
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t2) + t5) =
            getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + t6);
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t2) + t6) = 1;
        t2->setInitComment(mPawnComment.ptr());
    
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(getMoveLine())),
                      mpPawnProfile, getUnitGroup());
        if (mpItemDetail != nullptr) {
            mpItemDetail->mIsDraw = false;
        }
    }
    return 0;
}

u32 uGUIArisenCard::startEditBG(MtObject* pDummy, MtObject* pUnit) {
    if (mpCardPop != nullptr) {
        mpCardPop->mEndType = ENDTYPE_KILL;
        mpCardPop->end();
    }
    mpCardPop = nullptr;
    mpCardPop = new (16u) uGUIArisenCardPop();
    if (mpCardPop != nullptr) {
        mpCardPop->setMode(uGUIArisenCardPop::MODE_IMAGE);
        uGUIArisenCardPop* t9 = mpCardPop;
        t9->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        t9->mPointerPrioRange = 1;
        MtVector4 pos(getInstancePositionRoot(mpItemDetailNull, nullptr));
        uGUIArisenCardPop* t1 = mpCardPop;
        f32 t2 = pos.x;
        f32 t3 = pos.y;
        f32 t4 = pos.z;
        t1->mPos.x = t2;
        t1->mPos.y = t3;
        t1->mPos.z = t4;
        t1->mPos.pad_ = 0.0f;
        t1->setArisenCard(this);
        sUnit* t5 = sUnit::getInstance();
        u32 t6 = t5->getNextMoveLineId(getMoveLine());
        uGUIArisenCardPop* t7 = mpCardPop;
        u64 t8 = getUnitGroup();
        t5->addBottom(static_cast<MOVE_LINE>(t6), t7, t8);
    }
    return 0;
}

u32 uGUIArisenCard::startEditPose(MtObject* pDummy, MtObject* pUnit) {
    if (mpMockup == nullptr) {
        return 0;
    }
    if (mpCardPop != nullptr) {
        mpCardPop->mEndType = ENDTYPE_KILL;
        mpCardPop->end();
    }
    mpCardPop = nullptr;
    mpCardPop = new (16u) uGUIArisenCardPop();
    if (mpCardPop != nullptr) {
        mpCardPop->setMode(uGUIArisenCardPop::MODE_EMOTION);
        uGUIArisenCardPop* t1 = mpCardPop;
        u32 t2 = mEditData.m_usMotionID;
        u32 t3 = mEditData.m_unMotionFrameNo;
        bool t4 = mIsMan;
        // workaround
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t1) + 0x2df8) = t2;
        // workaround
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t1) + 0x2e00) = t2;
        // workaround
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t1) + 0x2dfc) = t3;
        // workaround
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t1) + 0x2e04) = t3;
        // workaround
        *reinterpret_cast<bool*>(reinterpret_cast<u8*>(t1) + 0x90d) = t4;
        t1->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        t1->mPointerPrioRange = 1;
        MtVector4 pos(getInstancePositionRoot(mpItemDetailNull, nullptr));
        t1 = mpCardPop;
        f32 t5 = pos.x;
        f32 t6 = pos.y;
        f32 t7 = pos.z;
        t1->mPos.x = t5;
        t1->mPos.y = t6;
        t1->mPos.z = t7;
        t1->mPos.pad_ = 0.0f;
        t1->setArisenCard(this);
        sUnit* t8 = sUnit::getInstance();
        u32 t9 = t8->getNextMoveLineId(getMoveLine());
        uGUIArisenCardPop* t10 = mpCardPop;
        u64 t11 = getUnitGroup();
        t8->addBottom(static_cast<MOVE_LINE>(t9), t10, t11);
    }
    return 0;
}

u32 uGUIArisenCard::startEditTitle(MtObject* pDummy, MtObject* pUnit) {
    if (mpCardPop != nullptr) {
        mpCardPop->mEndType = ENDTYPE_KILL;
        mpCardPop->end();
    }
    mpCardPop = nullptr;
    mpCardPop = new (16u) uGUIArisenCardPop();
    if (mpCardPop != nullptr) {
        mpCardPop->setMode(uGUIArisenCardPop::MODE_ACHIEVE);
        MtVector4 pos(getInstancePositionRoot(mpItemDetailNull, nullptr));
        uGUIArisenCardPop* t1 = mpCardPop;
        f32 t2 = pos.x;
        f32 t3 = pos.y;
        f32 t4 = pos.z;
        t1->mPos.x = t2;
        t1->mPos.y = t3;
        t1->mPos.z = t4;
        t1->mPos.pad_ = 0.0f;
        t1->setArisenCard(this);
        sUnit* t5 = sUnit::getInstance();
        u32 t6 = t5->getNextMoveLineId(getMoveLine());
        uGUIArisenCardPop* t7 = mpCardPop;
        u64 t8 = getUnitGroup();
        t5->addBottom(static_cast<MOVE_LINE>(t6), t7, t8);
    }
    return 0;
}

void uGUIArisenCard::setMotion(u32 MotNo, u32 FrameNo, f32 Hokan) {
    uUIMockUp* t0 = mpMockup;
    if (t0 == nullptr) {
        return;
    }
    t0->setMotion(MotNo, rCharacterEdit::toF32(static_cast<unsigned short>(FrameNo), 0.01f), Hokan);
}

u32 uGUIArisenCard::getMotionMaxFrame(u32 MotNo) {
    if (mpMockup != nullptr) {
        return static_cast<unsigned int>(static_cast<long>(mpMockup->getMotionMaxFrame(MotNo)));
    } else {
        return 0;
    }
}

const MtDTI& uGUIArisenCard::getDTI() const {
    return uGUIArisenCard::DTI;
}

const MtDTI& uGUIArisenCard::cScrollHistoryInfoList::getDTI() const {
    return uGUIArisenCard::cScrollHistoryInfoList::DTI;
}

const MtDTI& uGUIArisenCard::cScrollAbilityList::getDTI() const {
    return uGUIArisenCard::cScrollAbilityList::DTI;
}

const MtDTI& uGUIArisenCard::cScrollSkillList::getDTI() const {
    return uGUIArisenCard::cScrollSkillList::DTI;
}

const MtDTI& uGUIArisenCard::cScrollDispSkillList::getDTI() const {
    return uGUIArisenCard::cScrollDispSkillList::DTI;
}

const MtDTI& uGUIArisenCard::cScrollDispAbilityList::getDTI() const {
    return uGUIArisenCard::cScrollDispAbilityList::DTI;
}

const MtDTI& uGUIArisenCard::cScrollHistoryDispList::getDTI() const {
    return uGUIArisenCard::cScrollHistoryDispList::DTI;
}

inline uGUIArisenCard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCard::MyDTI uGUIArisenCard::DTI("uGUIArisenCard", &::uGUIBase::DTI, 26752ul, 0u, 0u);

inline uGUIArisenCard::cScrollDispSkillList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCard::cScrollDispSkillList::MyDTI uGUIArisenCard::cScrollDispSkillList::DTI("uGUIArisenCard::cScrollDispSkillList", &::uGUIBase::cScrollListItemBase::DTI, 288ul, 0u, 0u);

inline uGUIArisenCard::cScrollSkillList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCard::cScrollSkillList::MyDTI uGUIArisenCard::cScrollSkillList::DTI("uGUIArisenCard::cScrollSkillList", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIArisenCard::cScrollDispAbilityList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCard::cScrollDispAbilityList::MyDTI uGUIArisenCard::cScrollDispAbilityList::DTI("uGUIArisenCard::cScrollDispAbilityList", &::uGUIBase::cScrollListItemBase::DTI, 288ul, 0u, 0u);

inline uGUIArisenCard::cScrollAbilityList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCard::cScrollAbilityList::MyDTI uGUIArisenCard::cScrollAbilityList::DTI("uGUIArisenCard::cScrollAbilityList", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIArisenCard::cScrollHistoryDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCard::cScrollHistoryDispList::MyDTI uGUIArisenCard::cScrollHistoryDispList::DTI("uGUIArisenCard::cScrollHistoryDispList", &::uGUIBase::cScrollListItemBase::DTI, 168ul, 0u, 0u);

inline uGUIArisenCard::cScrollHistoryInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIArisenCard::cScrollHistoryInfoList::MyDTI uGUIArisenCard::cScrollHistoryInfoList::DTI("uGUIArisenCard::cScrollHistoryInfoList", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

