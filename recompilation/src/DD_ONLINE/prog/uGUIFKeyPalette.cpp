// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIFKeyPalette.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cAcquirementData.h"
#include "cCharacterData.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cHumanActId.h"
#include "cKeyCustom.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "uDDOModel.h"
#include "../../XFramework/uGUI.h"
#include "uGUIActionPalette.h"
#include "uGUIBase.h"
#include "uGUIGameMenu.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const nKeyCustom::KB_CUSTOM tblTrgChkKb[12] = {
    static_cast<const nKeyCustom::KB_CUSTOM>(68),
    static_cast<const nKeyCustom::KB_CUSTOM>(69),
    static_cast<const nKeyCustom::KB_CUSTOM>(70),
    static_cast<const nKeyCustom::KB_CUSTOM>(71),
    static_cast<const nKeyCustom::KB_CUSTOM>(72),
    static_cast<const nKeyCustom::KB_CUSTOM>(73),
    static_cast<const nKeyCustom::KB_CUSTOM>(74),
    static_cast<const nKeyCustom::KB_CUSTOM>(75),
    static_cast<const nKeyCustom::KB_CUSTOM>(76),
    static_cast<const nKeyCustom::KB_CUSTOM>(77),
    static_cast<const nKeyCustom::KB_CUSTOM>(78),
    static_cast<const nKeyCustom::KB_CUSTOM>(79),
};

static const u32 tblSCCKey[8] = {
    4,
    7,
    5,
    6,
    0,
    3,
    1,
    2,
};

inline uGUIFKeyPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIFKeyPalette::MyDTI uGUIFKeyPalette::DTI("uGUIFKeyPalette", &::uGUIBase::DTI, 10144ul, 0u, 0u);

MtObject* uGUIFKeyPalette::MyDTI::newInstance() const {
    return new (16u) uGUIFKeyPalette;
}

void* uGUIFKeyPalette::operator new(size_t sz, u32 align) {
    return uGUIFKeyPalette::getAllocator()->memAlloc(sz, align, uGUIFKeyPalette::DTI.getID());
}

uGUIFKeyPalette::uGUIFKeyPalette() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mpObjMsgSCMTitleBackC = nullptr;
    mpObjMsgSCMTitleBackR = nullptr;
    mpObjMsgSCMTitleBackL = nullptr;
    mpObjMsgSCMTitle = nullptr;
    mpInstSCMTitle = nullptr;
    mpInst_Null_listall = nullptr;
    mpInst_msg_command = nullptr;
    mpInst_msg_commu = nullptr;
    mpInstNullSCC = nullptr;
    mpInstNullSCM = nullptr;
    mpInstNullGuide = nullptr;
    mpInstNullSCCRoot = nullptr;
    mpInstNullSCMRoot = nullptr;
    mpInstNullGuideRoot = nullptr;
    mIsUpdateKeyGuideSCC = false;
    mIsEditSCCGuide = false;
    mIsUpdateKeyGuideSCM = false;
    mKeyGuideDefaultPosRight = 0.0f;
    mScaleFocus = 0.0f;
    mKeyGuideDefaultPosLeft = 0.0f;
    mPosYTargetSCC = 0.0f;
    mScaleDefault = 0.0f;
    mPosYInitSCC = 0.0f;
    mMoveYSCCEdit = 0.0f;
    mEditMode = 0;
    mPrioGroup = 0;
    mpOBJ_msg_header_m_setkey = nullptr;
    mpOBJ_msg_commu_m_btn10 = nullptr;
    mpOBJ_msg_commu_m_btn00 = nullptr;
    mBaseF = mBaseF | 32u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIFKeyPalette"), 0u, false);
}

uGUIFKeyPalette::~uGUIFKeyPalette() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIFKeyPalette::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_FKEYPALETTE_GUI"), 129u, 1474876603l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_BUTTON_GUIDE_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_SHORTCUT_SETTING_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_BUTTON_GUIDE_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_SHORTCUT_SETTING_GMD", 1u);
        }
    }
    return false;
}

__attribute__((weak)) void uGUIFKeyPalette::setup() {
    DDON_STUB("uGUIFKeyPalette::setup")
    /* stub */
}

void uGUIFKeyPalette::setupKeyGuide(uGUIFKeyPalette::stKeyGuide& guide, u32 inst_id, bool isLeft) {
    cGUIInstance* t0 = getInstance(inst_id, false);
    guide.mpInstAnim = static_cast<cGUIInstAnimation*>(t0);
    guide.mpObjMsgKey00 = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 3u));
    if (isLeft) {
        guide.mpObjMsgKey01 = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 10u));
        guide.mpObjMsgAction = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 7u));
        guide.mpObjTexPlus = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 9u));
        guide.mpObjTexSealRight = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 11u));
        guide.mpObjTexSealCenter = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 12u));
        guide.mpObjTexSealLeft = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 13u));
    } else {
        guide.mpObjMsgKey01 = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 11u));
        guide.mpObjMsgAction = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 7u));
        guide.mpObjTexPlus = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 9u));
        guide.mpObjTexSealRight = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 12u));
        guide.mpObjTexSealCenter = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 13u));
        guide.mpObjTexSealLeft = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(guide.mpInstAnim), 14u));
    }
    guide.mIsLeft = isLeft;
}

void uGUIFKeyPalette::setSCMEditMode(u32 uMode) {
    mEditMode = uMode;
    if (uMode != 2) {
        if (uMode == 1) {
            replacePriority(11u);
            setFlowAndInit(16u, false);
            if (mpInstNullSCCRoot != nullptr) {
                mpInstNullSCCRoot->setAlignment(9u);
                unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
                if ((t1 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
                mPosYTargetSCC = mPosYInitSCC;
            } else {
                unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
                if ((t1 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
                mPosYTargetSCC = mPosYInitSCC;
            }
        } else {
            if (uMode == 0) {
                replacePriority(7u);
                setFlowAndInit(3u, false);
                if (mpInstNullSCCRoot != nullptr) {
                    mpInstNullSCCRoot->setAlignment(9u);
                    unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
                    if ((t1 & 18439u) == 18434) {
                        callbackChangeVisibleTrueToFalse();
                    }
                    mPosYTargetSCC = mPosYInitSCC;
                } else {
                    unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
                    if ((t1 & 18439u) == 18434) {
                        callbackChangeVisibleTrueToFalse();
                    }
                    mPosYTargetSCC = mPosYInitSCC;
                }
            }
        }
    } else {
        replacePriority(11u);
        setFlowAndInit(17u, false);
        if (mpInstNullSCCRoot != nullptr) {
            mpInstNullSCCRoot->setAlignment(8u);
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            mPosYTargetSCC = mPosYInitSCC + mMoveYSCCEdit;
            mIsEditSCCGuide = false;
        } else {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            mPosYTargetSCC = mPosYInitSCC + mMoveYSCCEdit;
            mIsEditSCCGuide = false;
        }
    }
}

void uGUIFKeyPalette::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIFKeyPalette::updateWait);
}

void uGUIFKeyPalette::kill() {
    this->uGUIBase::kill();
}

void uGUIFKeyPalette::move() {
    if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 0) {
        return;
    }
    this->uGUIBase::move();
    mSCMBtn[0].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[1].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[2].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[3].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[4].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[5].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[6].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[7].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[8].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[9].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[10].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mSCMBtn[11].mIcon.uGUIBase::cReferenceUIIconItem::update();
}

void uGUIFKeyPalette::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

void uGUIFKeyPalette::adjustScale() {
    const f32 scale = getScaleForDefaultResolution(1.0f);
    cGUIInstNull* t0 = mpInstNullGuideRoot;
    if (t0 != nullptr) {
        t0->setScaleX(scale);
        t0->setScaleY(scale);
        t0->setScaleZ(scale);
        cGUIInstNull* t1 = mpInstNullSCMRoot;
        if (t1 != nullptr) {
            t1->setScaleX(scale);
            t1->setScaleY(scale);
            t1->setScaleZ(scale);
            cGUIInstNull* t2 = mpInstNullSCCRoot;
            if (t2 != nullptr) {
                t2->setScaleX(scale);
                t2->setScaleY(scale);
                t2->setScaleZ(scale);
            }
        } else {
            cGUIInstNull* t2 = mpInstNullSCCRoot;
            if (t2 != nullptr) {
                t2->setScaleX(scale);
                t2->setScaleY(scale);
                t2->setScaleZ(scale);
            }
        }
    } else {
        cGUIInstNull* t1 = mpInstNullSCMRoot;
        if (t1 != nullptr) {
            t1->setScaleX(scale);
            t1->setScaleY(scale);
            t1->setScaleZ(scale);
            cGUIInstNull* t2 = mpInstNullSCCRoot;
            if (t2 != nullptr) {
                t2->setScaleX(scale);
                t2->setScaleY(scale);
                t2->setScaleZ(scale);
            }
        } else {
            cGUIInstNull* t2 = mpInstNullSCCRoot;
            if (t2 != nullptr) {
                t2->setScaleX(scale);
                t2->setScaleY(scale);
                t2->setScaleZ(scale);
            }
        }
    }
}

bool uGUIFKeyPalette::isForceSamplerLinear(cGUIObject* pObj) const {
    if (!this->uGUIBase::isForceSamplerLinear(pObj)) {
        if (mpInstNullGuideRoot != nullptr) {
            if (mpInstNullGuideRoot->mScale.x > 1.0f) {
                return true;
            }
        }
        return false;
    } else {
        return true;
    }
}

void uGUIFKeyPalette::updateWait() {
    updateDisp();
}

void uGUIFKeyPalette::updateDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getRno0() != sGUIExt::cSCM::RNO0_WATCH || static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
        setDraw(false);
        return;
    }
    if (mEditMode == 0) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isMenuUIF(sGUIExt::MENUIF_DEAD | sGUIExt::MENUIF_RESULT | sGUIExt::MENUIF_PHOTO)) {
            if (mPrioGroup != sGUIExt::PRIOGRP_HIGH) {
                replacePriority(sGUIExt::PRIOGRP_HIGH);
            }
        } else {
            if (mPrioGroup != sGUIExt::PRIOGRP_HUD) {
                replacePriority(sGUIExt::PRIOGRP_HUD);
            }
        }
    }
    u32 uDispType = sGUIExt::cSCM::DISPTYPEFKEYPLT_SCC;
    if (mEditMode == 1) {
        uDispType = sGUIExt::cSCM::DISPTYPEFKEYPLT_SCM;
    } else if (mEditMode == 2) {
        if (sInputManager::getInstance()->getCustomKeyTrigger(nKeyCustom::KEY_CUSTOM_UI_SC_COMMU, 0)) {
            mIsEditSCCGuide = !mIsEditSCCGuide;
            mPosYTargetSCC = mIsEditSCCGuide ? mPosYInitSCC : mPosYInitSCC + mMoveYSCCEdit;
        }
    } else {
        uDispType = static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mDispTypeFKeyPlt;
    }
    if (uDispType == sGUIExt::cSCM::DISPTYPEFKEYPLT_SCM) {
        updateDispSCM();
    } else {
        updateDispSCC();
    }
    bool bDraw = false;
    if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType != 0) {
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->isEnableMenuUI() || static_cast<sGUIExt*>(sGUI::getInstance())->isMenuUIF(sGUIExt::MENUIF_SCM) || static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mModeEdit != 0) {
            bDraw = true;
        } else if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mDispTypeFKeyPlt == sGUIExt::cSCM::DISPTYPEFKEYPLT_SCC && static_cast<sGUIExt*>(sGUI::getInstance())->isMenuUIF(sGUIExt::MENUIF_DEAD | sGUIExt::MENUIF_RESULT | sGUIExt::MENUIF_PHOTO)) {
            bDraw = !static_cast<sGUIExt*>(sGUI::getInstance())->isMenuUIF(sGUIExt::MENUIF_MAP_L);
        }
    }
    setDraw(bDraw);
}

__attribute__((weak)) void uGUIFKeyPalette::updateDispSCM() {
    DDON_STUB("uGUIFKeyPalette::updateDispSCM")
    /* stub */
}

__attribute__((weak)) void uGUIFKeyPalette::updateDispSCC() {
    DDON_STUB("uGUIFKeyPalette::updateDispSCC")
    /* stub */
}

__attribute__((weak)) void uGUIFKeyPalette::updateKeyGuide() {
    DDON_STUB("uGUIFKeyPalette::updateKeyGuide")
    /* stub */
}

void uGUIFKeyPalette::clearKeyGuideMsg(uGUIFKeyPalette::stKeyGuide& guide) {
    setObjectMessage(static_cast<cGUIObject*>(guide.mpObjMsgKey00), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(guide.mpObjMsgKey01), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(guide.mpObjMsgAction), "", 0u, false);
    if (guide.mpObjTexPlus != nullptr) {
        guide.mpObjTexPlus->setVisible(false);
    }
    setInstanceVisible(static_cast<cGUIInstance*>(guide.mpInstAnim), false);
}

u32 uGUIFKeyPalette::getMsgIdxNormalSkill(const uHuman* pPlayer, u32 uMsgIdx) {
    if (pPlayer == nullptr) {
        return uMsgIdx;
    }
    switch (pPlayer->getJob()) {
    case nHuman::JOB_ID_01:
        if (uMsgIdx == 2 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
            return 3;
        }
        break;
    case nHuman::JOB_ID_02:
        switch (uMsgIdx) {
        case 2:
            if (pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
                return 3;
            }
            break;
        case 12:
            if (pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
                return 13;
            }
            break;
        }
        break;
    case nHuman::JOB_ID_04:
        switch (uMsgIdx) {
        case 1:
            if (pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_01) > 0) {
                return 2;
            }
            break;
        case 3:
            if (pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
                return 4;
            }
            break;
        }
        break;
    case nHuman::JOB_ID_05:
        switch (uMsgIdx) {
        case 2:
            if (pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_01) > 0) {
                return 3;
            }
            break;
        case 8:
            if (pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_03) > 0) {
                return 9;
            }
            break;
        }
        break;
    case nHuman::JOB_ID_07:
        if (uMsgIdx == 2 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
            return 3;
        }
        break;
    case nHuman::JOB_ID_09: {
        u32 lv = pPlayer->getNormalSkillLv(cHumanActId::getNormalSkillId(nHuman::ACT_JOB_09_SP_ALCHEMY_START, nHuman::JOB_ID_09));
        if (uMsgIdx == 4 && lv > 0) {
            return 5;
        }
        if (uMsgIdx == 10 && lv > 0) {
            return 11;
        }
        break;
    }
    case nHuman::JOB_ID_10:
        if (uMsgIdx == 4 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
            return 5;
        }
        break;
    default:
        break;
    }
    return uMsgIdx;
}

void uGUIFKeyPalette::setKeyGuideMsg(uGUIFKeyPalette::stKeyGuide& guide, nKeyCustom::KB_CUSTOM keyCustom, MT_CTSTR pAct) {
    nGUIExt::StringKeyCustomIconTag base_icon_tag;
    nGUIExt::StringKeyCustomIconTag modifier_icon_tag;
    if (keyCustom == nKeyCustom::KEY_CUSTOM_HOLD_BOW_TO_MAIN && sInputManager::getInstance()->isKeySettingEmpty(nKeyCustom::KEY_CUSTOM_HOLD_BOW_TO_MAIN)) {
        base_icon_tag = cGUIUtility::getRawMouseIconTag(0x3000);
    } else {
        cGUIUtility::getKeyIconTag(&base_icon_tag, &modifier_icon_tag, keyCustom, true, false);
    }
    const MT_CTSTR modifier_icon_tag_ptr = modifier_icon_tag.length() != 0 ? modifier_icon_tag.ptr() : nullptr;
    setKeyGuideMsg(guide, base_icon_tag.ptr(), modifier_icon_tag_ptr, pAct);
}

void uGUIFKeyPalette::setKeyGuideSeal(uGUIFKeyPalette::stKeyGuide& guide, bool isSeal) {
    if (isSeal) {
        cGUIUtility::setPosX(guide.mpObjTexSealRight, cGUIUtility::getPosX(guide.mpObjMsgAction));
        const f32 width = cGUIUtility::getMsgWidth(guide.mpObjMsgAction);
        cGUIUtility::setSizeX(guide.mpObjTexSealCenter, width);
        const f32 pos = guide.mIsLeft ? -width : width;
        cGUIUtility::setPosX(guide.mpObjTexSealLeft, pos);
    }
    cGUIUtility::setVisible(guide.mpObjTexSealRight, isSeal);
    forceUpdateMatrix();
}

void uGUIFKeyPalette::setKeyGuideMsg(uGUIFKeyPalette::stKeyGuide& guide, MT_CTSTR pKey00, MT_CTSTR pKey01, MT_CTSTR pAct) {
    bool isPlus = false;
    setObjectMessage(guide.mpObjMsgKey00, pKey00, 0, false);
    if (pKey01 != nullptr) {
        setObjectMessage(guide.mpObjMsgKey01, pKey01, 0, false);
        isPlus = true;
    }
    if (pAct != nullptr) {
        setObjectMessage(guide.mpObjMsgAction, pAct, 0, false);
    }
    if (isPlus) {
        const f32 base_pos = cGUIUtility::getPosX(guide.mpObjMsgKey01);
        const f32 msg_width = cGUIUtility::getMsgWidth(guide.mpObjMsgKey01);
        if (guide.mIsLeft) {
            cGUIUtility::setPosX(guide.mpObjMsgAction, base_pos - msg_width);
        } else {
            cGUIUtility::setPosX(guide.mpObjMsgAction, base_pos + msg_width);
        }
        cGUIUtility::setVisible(guide.mpObjTexPlus, true);
    } else {
        if (guide.mIsLeft) {
            cGUIUtility::setPosX(guide.mpObjMsgAction, mKeyGuideDefaultPosLeft);
        } else {
            cGUIUtility::setPosX(guide.mpObjMsgAction, mKeyGuideDefaultPosRight);
        }
    }
    setInstanceVisible(guide.mpInstAnim, true);
}

void uGUIFKeyPalette::updateButtonIconSCC() {
    for (u32 i = 0; i < 8; ++i) {
        const nKeyCustom::KB_CUSTOM key_custom = static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getSCCKB(tblSCCKey[i]);
        nGUIExt::StringKeyCustomIconTag icon_tag;
        cGUIUtility::getKeyIconTag(icon_tag, key_custom, cGUIUtility::ICON_TAG_OUT_TYPE_ALL, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
        stSCCBtn& scc_btn = mSCCBtn[i];
        cGUIUtility::setMessage(scc_btn.mpOBJ_msg_command_m_btn, icon_tag.ptr());
    }
    nGUIExt::StringKeyCustomIconTag icon_tag_page_l;
    cGUIUtility::getKeyIconTag(icon_tag_page_l, nKeyCustom::KEY_CUSTOM_UI_MSC9, cGUIUtility::ICON_TAG_OUT_TYPE_ALL, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
    nGUIExt::StringKeyCustomIconTag icon_tag_page_r;
    cGUIUtility::getKeyIconTag(icon_tag_page_r, nKeyCustom::KEY_CUSTOM_UI_MSC10, cGUIUtility::ICON_TAG_OUT_TYPE_ALL, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
    cGUIUtility::setMessage(mpOBJ_msg_commu_m_btn00, icon_tag_page_l.ptr());
    cGUIUtility::setMessage(mpOBJ_msg_commu_m_btn10, icon_tag_page_r.ptr());
    nGUIExt::StringKeyCustomIconTag icon_tag_regist_commu;
    cGUIUtility::getKeyIconTag(icon_tag_regist_commu, nKeyCustom::KEY_CUSTOM_UI_SC_COMMU, cGUIUtility::ICON_TAG_OUT_TYPE_ALL, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
    cGUIUtility::setMessage(mpOBJ_msg_header_m_setkey, icon_tag_regist_commu.ptr());
}

const MtDTI& uGUIFKeyPalette::getDTI() const {
    return uGUIFKeyPalette::DTI;
}

void uGUIFKeyPalette::replacePriority(u32 uPrioGrp) {
    mPrioGroup = uPrioGrp;
    this->uGUIBase::replacePriority(uPrioGrp);
}

