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

const MtDTI& uGUIArisenCard::getDTI() const {
    return uGUIArisenCard::DTI;
}

void* uGUIArisenCard::operator new(size_t sz, u32 align) {
    return uGUIArisenCard::getAllocator()->memAlloc(sz, align, uGUIArisenCard::DTI.getID());
}

u32 uGUIArisenCard::getMotionMaxFrame(u32 MotNo) {
    if (mpMockup != nullptr) {
        return static_cast<unsigned int>(static_cast<long>(mpMockup->getMotionMaxFrame(MotNo)));
    } else {
        return 0;
    }
}

void uGUIArisenCard::setMotion(u32 MotNo, u32 FrameNo, f32 Hokan) {
    uUIMockUp* t0 = mpMockup;
    if (t0 == nullptr) {
        return;
    }
    t0->setMotion(MotNo, rCharacterEdit::toF32(static_cast<unsigned short>(FrameNo), 0.01f), Hokan);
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

__attribute__((weak)) void uGUIArisenCard::moveEvent() {
    DDON_STUB("uGUIArisenCard::moveEvent")
    /* stub */
}

__attribute__((weak)) bool uGUIArisenCard::manageEnv() {
    DDON_STUB("uGUIArisenCard::manageEnv")
    return {};
}

void uGUIArisenCard::updateMenuDispWait() {
    if (sMenu::getInstance()->mMenuDispStatus.mMenuRno[0] != 6) {
        return;
    }
    cContextInterface::getContextPlayerInfo(sMenu::getInstance()->mMenuDispStatus.getContext());
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true));
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::updateServerWait);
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

void uGUIArisenCard::updateWait1st() {
    // Approximate from the ELF
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIArisenCard::updateWait);
    bool* v0_0;
    if (mIsPlayer) {
        v0_0 = &mIsMyData;
    } else {
        v0_0 = &(sMenu::mpInstance)->mMenuDispStatus.mIsMyPawn;
    }
    mIsEditEnable = *v0_0;
    mIsMoveInitFunc = false;
    updateWait();
}

__attribute__((weak)) void uGUIArisenCard::updateWait() {
    DDON_STUB("uGUIArisenCard::updateWait")
    /* stub */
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
    // Approximate from the ELF
    if (pMsg != nullptr) {
        if (pMsg->reason == nGUIExt::TRG_LEFT) {
            s32 t0 = mSKABControls.getOldPos(0u);
            if (t0 != 2) {
                if (t0 != 1) {
                    if (t0 != 0) {
                        return 0;
                    }
                }
            } else {
                mSKABControls.setCurrentPos(2u, mSKABControls.getCurrentPos(3u));
            }
            setInputEvent(69u);
            return 1;
        } else {
            if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                s32 t1 = mSKABControls.getOldPos(0u);
                if (t1 != 2) {
                    if (t1 == 1) {
                        s32 t2 = mSKABControls.getCurrentPos(2u);
                        if (t2 < static_cast<int>(mSKABControls.mControl[3].mItemNum)) {
                            mSKABControls.setCurrentPos(3u, mSKABControls.getCurrentPos(2u));
                        } else {
                            mSKABControls.setCurrentPos(0u, 1);
                        }
                        setInputEvent(69u);
                        return 1;
                    } else {
                        if (t1 == 0) {
                            if (mAbilityNum == 0) {
                                mSKABControls.setCurrentPos(0u, 0);
                                setInputEvent(68u);
                            } else {
                                setInputEvent(69u);
                            }
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    setInputEvent(69u);
                    return 1;
                }
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

u32 uGUIArisenCard::evCtrlOrbPage(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        pMsg->changeSE = 2;
    }
    setInputEvent(74u);
    return 1;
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

__attribute__((weak)) void uGUIArisenCard::initDisp() {
    DDON_STUB("uGUIArisenCard::initDisp")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initHeader(const cContextInstHm* pContext, const cContextPlayerInfo* pPlInfo, u32 ValidInfo) {
    DDON_STUB("uGUIArisenCard::initHeader")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initHeaderPawn(const cContextInstHm* pContext, const cContextPlayerInfo* pPlInfo, const cCharacterData::stPawnData* pPawn, u32 ValidInfo) {
    DDON_STUB("uGUIArisenCard::initHeaderPawn")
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

__attribute__((weak)) void uGUIArisenCard::initPawnInfo(const cCharacterData::stPawnData* pPawn, u32 PawnType) {
    DDON_STUB("uGUIArisenCard::initPawnInfo")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initHpStamina(const cContextInstHm* pContext) {
    DDON_STUB("uGUIArisenCard::initHpStamina")
    /* stub */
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

__attribute__((weak)) void uGUIArisenCard::initAchievement(const cCharacterData* pData) {
    DDON_STUB("uGUIArisenCard::initAchievement")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initHistory(const cCharacterData* pData) {
    DDON_STUB("uGUIArisenCard::initHistory")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initHistoryPawn(const cCharacterData::stPawnData* pPawn) {
    DDON_STUB("uGUIArisenCard::initHistoryPawn")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initDevoteOrb(const cCharacterData::stCardDogmaOrb& Orb, const cCharacterData::stCardJobOrbTree& jobOrb, bool isDispJobOrb) {
    DDON_STUB("uGUIArisenCard::initDevoteOrb")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initRentalInfo(const cCharacterData::stCardPawnTotalValue& PawnValue) {
    DDON_STUB("uGUIArisenCard::initRentalInfo")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::updatePageDisp() {
    DDON_STUB("uGUIArisenCard::updatePageDisp")
    /* stub */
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

void uGUIArisenCard::setupCustomSkillIcon(u32 Index, cGUIInstance* pInst) {
    // Approximate from the ELF
    if (Index <= 9u) {
        if (Index != 0) {
            if (pInst != nullptr) {
                cGUIInstance* t0 = ManageDuplicate(pInst, pInst->getParent());
                if ((mSkillDispList[Index].mpInstBase = static_cast<cGUIInstNull*>(t0)) != nullptr) {
                    mSkillDispList[Index].mpPlate = static_cast<cGUIInstAnimation*>(t0->getDuplicateInstanceFromId(430u));
                    cGUIInstance* t1 = mSkillDispList[Index].mpInstBase->getDuplicateInstanceFromId(438u);
                    cGUIInstance* t2 = mSkillDispList[Index].mpInstBase->getDuplicateInstanceFromId(439u);
                    mSkillDispList[Index].mIcon.setup(static_cast<uGUIBase*>(this), t1, t2, mSkillDispList[Index].mpInstBase->getDuplicateInstanceFromId(440u));
                    mSkillDispList[Index].mpInstPointerTarget = mSkillDispList[Index].mpInstBase->getDuplicateInstanceFromId(437u);
                    if (mSkillDispList[Index].mpInstBase != nullptr) {
                        mSkillDispList[Index].mpInstBase->setVisible(false);
                        cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 152u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                            mSkillDispList[Index].mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_SKILL;
                            mSkillDispList[Index].mIcon.setLevelVisible(false);
                            mSkillDispList[Index].mpInstMouseCollision = static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate);
                            mSkillDispList[Index].mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 160u);
                            u32 t6 = mSkillScrollbar.mItemArray.mLength;
                            u32 t7 = mSkillScrollbar.mItemArray.mBufsiz;
                            if (t6 < t7) {
                                mSkillScrollbar.mItemArray.mLength = t6 + 1u;
                                mSkillScrollbar.mItemArray.mpArray[t6] = static_cast<MtObject*>(&mSkillDispList[Index]);
                            } else {
                                void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                                memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                                memcpy(t8, static_cast<const void*>(mSkillScrollbar.mItemArray.mpArray), static_cast<size_t>(mSkillScrollbar.mItemArray.mLength) * 8);
                                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSkillScrollbar.mItemArray.mpArray));
                                mSkillScrollbar.mItemArray.mpArray = static_cast<MtObject* *>(t8);
                                mSkillScrollbar.mItemArray.mBufsiz = t7 + 32u;
                                u32 t9 = mSkillScrollbar.mItemArray.mLength;
                                mSkillScrollbar.mItemArray.mLength = t9 + 1u;
                                mSkillScrollbar.mItemArray.mpArray[t9] = static_cast<MtObject*>(&mSkillDispList[Index]);
                            }
                        } else {
                            mSkillDispList[Index].mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_SKILL;
                            mSkillDispList[Index].mIcon.setLevelVisible(false);
                            mSkillDispList[Index].mpInstMouseCollision = static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate);
                            mSkillDispList[Index].mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 160u);
                            u32 t6 = mSkillScrollbar.mItemArray.mLength;
                            u32 t7 = mSkillScrollbar.mItemArray.mBufsiz;
                            if (t6 < t7) {
                                mSkillScrollbar.mItemArray.mLength = t6 + 1u;
                                mSkillScrollbar.mItemArray.mpArray[t6] = static_cast<MtObject*>(&mSkillDispList[Index]);
                            } else {
                                void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                                memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                                memcpy(t8, static_cast<const void*>(mSkillScrollbar.mItemArray.mpArray), static_cast<size_t>(mSkillScrollbar.mItemArray.mLength) * 8);
                                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSkillScrollbar.mItemArray.mpArray));
                                mSkillScrollbar.mItemArray.mpArray = static_cast<MtObject* *>(t8);
                                mSkillScrollbar.mItemArray.mBufsiz = t7 + 32u;
                                u32 t9 = mSkillScrollbar.mItemArray.mLength;
                                mSkillScrollbar.mItemArray.mLength = t9 + 1u;
                                mSkillScrollbar.mItemArray.mpArray[t9] = static_cast<MtObject*>(&mSkillDispList[Index]);
                            }
                        }
                    } else {
                        cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 152u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                            mSkillDispList[Index].mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_SKILL;
                            mSkillDispList[Index].mIcon.setLevelVisible(false);
                            mSkillDispList[Index].mpInstMouseCollision = static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate);
                            mSkillDispList[Index].mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 160u);
                            u32 t6 = mSkillScrollbar.mItemArray.mLength;
                            u32 t7 = mSkillScrollbar.mItemArray.mBufsiz;
                            if (t6 < t7) {
                                mSkillScrollbar.mItemArray.mLength = t6 + 1u;
                                mSkillScrollbar.mItemArray.mpArray[t6] = static_cast<MtObject*>(&mSkillDispList[Index]);
                            } else {
                                void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                                memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                                memcpy(t8, static_cast<const void*>(mSkillScrollbar.mItemArray.mpArray), static_cast<size_t>(mSkillScrollbar.mItemArray.mLength) * 8);
                                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSkillScrollbar.mItemArray.mpArray));
                                mSkillScrollbar.mItemArray.mpArray = static_cast<MtObject* *>(t8);
                                mSkillScrollbar.mItemArray.mBufsiz = t7 + 32u;
                                u32 t9 = mSkillScrollbar.mItemArray.mLength;
                                mSkillScrollbar.mItemArray.mLength = t9 + 1u;
                                mSkillScrollbar.mItemArray.mpArray[t9] = static_cast<MtObject*>(&mSkillDispList[Index]);
                            }
                        } else {
                            mSkillDispList[Index].mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_SKILL;
                            mSkillDispList[Index].mIcon.setLevelVisible(false);
                            mSkillDispList[Index].mpInstMouseCollision = static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate);
                            mSkillDispList[Index].mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 160u);
                            u32 t6 = mSkillScrollbar.mItemArray.mLength;
                            u32 t7 = mSkillScrollbar.mItemArray.mBufsiz;
                            if (t6 < t7) {
                                mSkillScrollbar.mItemArray.mLength = t6 + 1u;
                                mSkillScrollbar.mItemArray.mpArray[t6] = static_cast<MtObject*>(&mSkillDispList[Index]);
                            } else {
                                void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                                memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                                memcpy(t8, static_cast<const void*>(mSkillScrollbar.mItemArray.mpArray), static_cast<size_t>(mSkillScrollbar.mItemArray.mLength) * 8);
                                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSkillScrollbar.mItemArray.mpArray));
                                mSkillScrollbar.mItemArray.mpArray = static_cast<MtObject* *>(t8);
                                mSkillScrollbar.mItemArray.mBufsiz = t7 + 32u;
                                u32 t9 = mSkillScrollbar.mItemArray.mLength;
                                mSkillScrollbar.mItemArray.mLength = t9 + 1u;
                                mSkillScrollbar.mItemArray.mpArray[t9] = static_cast<MtObject*>(&mSkillDispList[Index]);
                            }
                        }
                    }
                }
            } else {
                mSkillDispList[Index].mpInstBase = nullptr;
            }
        } else {
            mSkillDispList[Index].mpInstBase = static_cast<cGUIInstNull*>(pInst);
            mSkillDispList[Index].mpPlate = static_cast<cGUIInstAnimation*>(getInstance(430u, false));
            cGUIInstance* t3 = getInstance(438u, false);
            cGUIInstance* t4 = getInstance(439u, false);
            mSkillDispList[Index].mIcon.setup(static_cast<uGUIBase*>(this), t3, t4, getInstance(440u, false));
            mSkillDispList[Index].mpInstPointerTarget = getInstance(437u, false);
            setInstanceExecuteTree(static_cast<cGUIInstance*>(mSkillDispList[Index].mpInstBase), false);
            if (mSkillDispList[Index].mpInstBase != nullptr) {
                mSkillDispList[Index].mpInstBase->setVisible(false);
                cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 152u);
                if (t5 != nullptr) {
                    setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                    mSkillDispList[Index].mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_SKILL;
                    mSkillDispList[Index].mIcon.setLevelVisible(false);
                    mSkillDispList[Index].mpInstMouseCollision = static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate);
                    mSkillDispList[Index].mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 160u);
                    u32 t6 = mSkillScrollbar.mItemArray.mLength;
                    u32 t7 = mSkillScrollbar.mItemArray.mBufsiz;
                    if (t6 < t7) {
                        mSkillScrollbar.mItemArray.mLength = t6 + 1u;
                        mSkillScrollbar.mItemArray.mpArray[t6] = static_cast<MtObject*>(&mSkillDispList[Index]);
                    } else {
                        void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                        memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                        memcpy(t8, static_cast<const void*>(mSkillScrollbar.mItemArray.mpArray), static_cast<size_t>(mSkillScrollbar.mItemArray.mLength) * 8);
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSkillScrollbar.mItemArray.mpArray));
                        mSkillScrollbar.mItemArray.mpArray = static_cast<MtObject* *>(t8);
                        mSkillScrollbar.mItemArray.mBufsiz = t7 + 32u;
                        u32 t9 = mSkillScrollbar.mItemArray.mLength;
                        mSkillScrollbar.mItemArray.mLength = t9 + 1u;
                        mSkillScrollbar.mItemArray.mpArray[t9] = static_cast<MtObject*>(&mSkillDispList[Index]);
                    }
                } else {
                    mSkillDispList[Index].mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_SKILL;
                    mSkillDispList[Index].mIcon.setLevelVisible(false);
                    mSkillDispList[Index].mpInstMouseCollision = static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate);
                    mSkillDispList[Index].mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 160u);
                    u32 t6 = mSkillScrollbar.mItemArray.mLength;
                    u32 t7 = mSkillScrollbar.mItemArray.mBufsiz;
                    if (t6 < t7) {
                        mSkillScrollbar.mItemArray.mLength = t6 + 1u;
                        mSkillScrollbar.mItemArray.mpArray[t6] = static_cast<MtObject*>(&mSkillDispList[Index]);
                    } else {
                        void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                        memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                        memcpy(t8, static_cast<const void*>(mSkillScrollbar.mItemArray.mpArray), static_cast<size_t>(mSkillScrollbar.mItemArray.mLength) * 8);
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSkillScrollbar.mItemArray.mpArray));
                        mSkillScrollbar.mItemArray.mpArray = static_cast<MtObject* *>(t8);
                        mSkillScrollbar.mItemArray.mBufsiz = t7 + 32u;
                        u32 t9 = mSkillScrollbar.mItemArray.mLength;
                        mSkillScrollbar.mItemArray.mLength = t9 + 1u;
                        mSkillScrollbar.mItemArray.mpArray[t9] = static_cast<MtObject*>(&mSkillDispList[Index]);
                    }
                }
            } else {
                cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 152u);
                if (t5 != nullptr) {
                    setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                    mSkillDispList[Index].mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_SKILL;
                    mSkillDispList[Index].mIcon.setLevelVisible(false);
                    mSkillDispList[Index].mpInstMouseCollision = static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate);
                    mSkillDispList[Index].mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 160u);
                    u32 t6 = mSkillScrollbar.mItemArray.mLength;
                    u32 t7 = mSkillScrollbar.mItemArray.mBufsiz;
                    if (t6 < t7) {
                        mSkillScrollbar.mItemArray.mLength = t6 + 1u;
                        mSkillScrollbar.mItemArray.mpArray[t6] = static_cast<MtObject*>(&mSkillDispList[Index]);
                    } else {
                        void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                        memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                        memcpy(t8, static_cast<const void*>(mSkillScrollbar.mItemArray.mpArray), static_cast<size_t>(mSkillScrollbar.mItemArray.mLength) * 8);
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSkillScrollbar.mItemArray.mpArray));
                        mSkillScrollbar.mItemArray.mpArray = static_cast<MtObject* *>(t8);
                        mSkillScrollbar.mItemArray.mBufsiz = t7 + 32u;
                        u32 t9 = mSkillScrollbar.mItemArray.mLength;
                        mSkillScrollbar.mItemArray.mLength = t9 + 1u;
                        mSkillScrollbar.mItemArray.mpArray[t9] = static_cast<MtObject*>(&mSkillDispList[Index]);
                    }
                } else {
                    mSkillDispList[Index].mIcon.mType = uGUIBase::cReferenceUIIconSkill::TYPE_SKILL;
                    mSkillDispList[Index].mIcon.setLevelVisible(false);
                    mSkillDispList[Index].mpInstMouseCollision = static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate);
                    mSkillDispList[Index].mpObjMouseCollision = getObjectFromId(static_cast<cGUIInstance*>(mSkillDispList[Index].mpPlate), 160u);
                    u32 t6 = mSkillScrollbar.mItemArray.mLength;
                    u32 t7 = mSkillScrollbar.mItemArray.mBufsiz;
                    if (t6 < t7) {
                        mSkillScrollbar.mItemArray.mLength = t6 + 1u;
                        mSkillScrollbar.mItemArray.mpArray[t6] = static_cast<MtObject*>(&mSkillDispList[Index]);
                    } else {
                        void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                        memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                        memcpy(t8, static_cast<const void*>(mSkillScrollbar.mItemArray.mpArray), static_cast<size_t>(mSkillScrollbar.mItemArray.mLength) * 8);
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSkillScrollbar.mItemArray.mpArray));
                        mSkillScrollbar.mItemArray.mpArray = static_cast<MtObject* *>(t8);
                        mSkillScrollbar.mItemArray.mBufsiz = t7 + 32u;
                        u32 t9 = mSkillScrollbar.mItemArray.mLength;
                        mSkillScrollbar.mItemArray.mLength = t9 + 1u;
                        mSkillScrollbar.mItemArray.mpArray[t9] = static_cast<MtObject*>(&mSkillDispList[Index]);
                    }
                }
            }
        }
    }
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

__attribute__((weak)) void uGUIArisenCard::updateAbilityDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIArisenCard::updateAbilityDisp")
    /* stub */
}

void uGUIArisenCard::updateAbilityHide(uGUIBase::cScrollListItemBase* pDispItem) {
    pDispItem->mpInstPointerTarget->setExecute(false);
    pDispItem->mpInstPointerTarget->setVisible(false);
}

__attribute__((weak)) void uGUIArisenCard::updateHistoryDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIArisenCard::updateHistoryDisp")
    /* stub */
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

__attribute__((weak)) void uGUIArisenCard::updateHistoryPawnDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIArisenCard::updateHistoryPawnDisp")
    /* stub */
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

__attribute__((weak)) void uGUIArisenCard::updateEquipCursor() {
    DDON_STUB("uGUIArisenCard::updateEquipCursor")
    /* stub */
}

__attribute__((weak)) void uGUIArisenCard::initRentalReview(cGUIInstNull* pNull, u32 Idx, f32 PosY, const cCharacterData::stCardPawnTotalValue& PawnValue) {
    DDON_STUB("uGUIArisenCard::initRentalReview")
    /* stub */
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
    if (mEditData.m_Title.m_unUid == Uid) {
        if (IsInit) {
            if (IsSave) {
                mIsUpdateEditData = true;
                mEditData.m_Title.m_unUid = Uid;
                mEditData.m_Title.m_unIndex = Index;
                cGUIObjMessage* t0 = mpAchieveName;
                if (t0 != nullptr) {
                    if (Uid != 0) {
                        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(Uid), 0u, false);
                    } else {
                        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 77u), 0u, false);
                    }
                }
            } else {
                mEditData.m_Title.m_unUid = Uid;
                mEditData.m_Title.m_unIndex = Index;
                cGUIObjMessage* t0 = mpAchieveName;
                if (t0 != nullptr) {
                    if (Uid != 0) {
                        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(Uid), 0u, false);
                    } else {
                        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 77u), 0u, false);
                    }
                }
            }
        }
    } else {
        if (IsSave) {
            mIsUpdateEditData = true;
            mEditData.m_Title.m_unUid = Uid;
            mEditData.m_Title.m_unIndex = Index;
            cGUIObjMessage* t0 = mpAchieveName;
            if (t0 != nullptr) {
                if (Uid != 0) {
                    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(Uid), 0u, false);
                } else {
                    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 77u), 0u, false);
                }
            }
        } else {
            if (IsInit) {
                mEditData.m_Title.m_unUid = Uid;
                mEditData.m_Title.m_unIndex = Index;
                cGUIObjMessage* t0 = mpAchieveName;
                if (t0 != nullptr) {
                    if (Uid != 0) {
                        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(Uid), 0u, false);
                    } else {
                        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 77u), 0u, false);
                    }
                }
            } else {
                cGUIObjMessage* t0 = mpAchieveName;
                if (t0 != nullptr) {
                    if (Uid != 0) {
                        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getAchievementName(Uid), 0u, false);
                    } else {
                        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 77u), 0u, false);
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIArisenCard::initCardEdit(const cCharacterData::stCardArisenInfo* pEditInfo) {
    DDON_STUB("uGUIArisenCard::initCardEdit")
    /* stub */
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

__attribute__((weak)) void uGUIArisenCard::updateSkillDetail() {
    DDON_STUB("uGUIArisenCard::updateSkillDetail")
    /* stub */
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

void uGUIArisenCard::startSubMenu() {
    // Approximate from the ELF
    f32 j0;
    f32 j1;
    if (mpSubMenu != nullptr) {
        mpSubMenu->mEndType = 0;
        mpSubMenu->end();
    }
    mpSubMenu = nullptr;
    uGUIPopCmd01* t0 = createPopCmd01(false);
    if ((mpSubMenu = t0) == nullptr) {
        return;
    }
    if (mpSubMenuNull != nullptr) {
        f32 t1 = mpSubMenuNull->mPosition.y;
        j0 = t1;
        j1 = mpSubMenuNull->mPosition.x;
    } else {
        j0 = 450.0f;
        j1 = 120.0f;
    }
    t0->mPos.x = j1;
    t0->mPos.y = j0;
    t0->mPos.z = 0.0f;
    t0->mPos.pad_ = 0.0f;
    if (mIsPlayer) {
        bool t2 = sQuestManagerExt::getInstance()->isEnableMenu_MatchingProf();
        uGUIPopCmd01* t3 = mpSubMenu;
        MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 68u);
        if (t2) {
            t3->_addItem(static_cast<uGUIBase*>(this), t4, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIArisenCard::startEditProfile), static_cast<MtObject*>(this), uGUIPopBase::MODE_DEFAULT, -1);
        } else {
            t3->_addItem(static_cast<uGUIBase*>(this), t4, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIArisenCard::startEditProfile), static_cast<MtObject*>(this), uGUIPopBase::MODE_DISABLE, 227);
        }
        uGUIPopCmd01* t8 = mpSubMenu;
        t8->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 69u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIArisenCard::startEditBG), static_cast<MtObject*>(this), uGUIPopBase::MODE_DEFAULT, -1);
        uGUIPopCmd01* t9 = mpSubMenu;
        t9->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 70u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIArisenCard::startEditPose), static_cast<MtObject*>(this), uGUIPopBase::MODE_DEFAULT, -1);
        uGUIPopCmd01* t10 = mpSubMenu;
        t10->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 71u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIArisenCard::startEditTitle), static_cast<MtObject*>(this), uGUIPopBase::MODE_DEFAULT, -1);
    } else {
        uGUIPopCmd01* t5 = mpSubMenu;
        t5->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 68u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIArisenCard::startEditPawnProfile), static_cast<MtObject*>(this), uGUIPopBase::MODE_DEFAULT, -1);
        uGUIPopCmd01* t6 = mpSubMenu;
        t6->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 69u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIArisenCard::startEditBG), static_cast<MtObject*>(this), uGUIPopBase::MODE_DEFAULT, -1);
        uGUIPopCmd01* t7 = mpSubMenu;
        t7->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 70u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIArisenCard::startEditPose), static_cast<MtObject*>(this), uGUIPopBase::MODE_DEFAULT, -1);
    }
    if (mpItemDetail == nullptr) {
        return;
    }
    mpItemDetail->mIsDraw = false;
}

void uGUIArisenCard::reactiveWindowCallBack() {
    if (mNowPage != 0) {
        return;
    }
    if (!mIsMoveInitFunc) {
        updateEquipCursor();
    }
}

MtObject* uGUIArisenCard::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard(false);
}

const MtDTI& uGUIArisenCard::cScrollHistoryDispList::getDTI() const {
    return uGUIArisenCard::cScrollHistoryDispList::DTI;
}

MtObject* uGUIArisenCard::cScrollHistoryDispList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollHistoryDispList;
}

const MtDTI& uGUIArisenCard::cScrollDispSkillList::getDTI() const {
    return uGUIArisenCard::cScrollDispSkillList::DTI;
}

MtObject* uGUIArisenCard::cScrollDispSkillList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollDispSkillList;
}

const MtDTI& uGUIArisenCard::cScrollDispAbilityList::getDTI() const {
    return uGUIArisenCard::cScrollDispAbilityList::DTI;
}

MtObject* uGUIArisenCard::cScrollDispAbilityList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollDispAbilityList;
}

const MtDTI& uGUIArisenCard::cScrollSkillList::getDTI() const {
    return uGUIArisenCard::cScrollSkillList::DTI;
}

MtObject* uGUIArisenCard::cScrollSkillList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollSkillList;
}

const MtDTI& uGUIArisenCard::cScrollAbilityList::getDTI() const {
    return uGUIArisenCard::cScrollAbilityList::DTI;
}

MtObject* uGUIArisenCard::cScrollAbilityList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollAbilityList;
}

const MtDTI& uGUIArisenCard::cScrollHistoryInfoList::getDTI() const {
    return uGUIArisenCard::cScrollHistoryInfoList::DTI;
}

MtObject* uGUIArisenCard::cScrollHistoryInfoList::MyDTI::newInstance() const {
    return new (16u) uGUIArisenCard::cScrollHistoryInfoList;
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

