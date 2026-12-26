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

const MtDTI& uGUIFKeyPalette::getDTI() const {
    return uGUIFKeyPalette::DTI;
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

void uGUIFKeyPalette::updateWait() {
    updateDisp();
}

__attribute__((weak)) void uGUIFKeyPalette::updateDisp() {
    DDON_STUB("uGUIFKeyPalette::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIFKeyPalette::updateDispSCM() {
    DDON_STUB("uGUIFKeyPalette::updateDispSCM")
    /* stub */
}

__attribute__((weak)) void uGUIFKeyPalette::updateDispSCC() {
    DDON_STUB("uGUIFKeyPalette::updateDispSCC")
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

__attribute__((weak)) void uGUIFKeyPalette::setKeyGuideMsg(uGUIFKeyPalette::stKeyGuide& guide, nKeyCustom::KB_CUSTOM keyCustom, MT_CTSTR pAct) {
    DDON_STUB("uGUIFKeyPalette::setKeyGuideMsg")
    /* stub */
}

__attribute__((weak)) void uGUIFKeyPalette::setKeyGuideMsg(uGUIFKeyPalette::stKeyGuide& guide, MT_CTSTR pKey00, MT_CTSTR pKey01, MT_CTSTR pAct) {
    DDON_STUB("uGUIFKeyPalette::setKeyGuideMsg")
    /* stub */
}

__attribute__((weak)) void uGUIFKeyPalette::setKeyGuideSeal(uGUIFKeyPalette::stKeyGuide& guide, bool isSeal) {
    DDON_STUB("uGUIFKeyPalette::setKeyGuideSeal")
    /* stub */
}

__attribute__((weak)) u32 uGUIFKeyPalette::getMsgIdxNormalSkill(const uHuman* pPlayer, u32 uMsgIdx) {
    DDON_STUB("uGUIFKeyPalette::getMsgIdxNormalSkill")
    return {};
}

void uGUIFKeyPalette::replacePriority(u32 uPrioGrp) {
    mPrioGroup = uPrioGrp;
    this->uGUIBase::replacePriority(uPrioGrp);
}

__attribute__((weak)) void uGUIFKeyPalette::updateButtonIconSCC() {
    DDON_STUB("uGUIFKeyPalette::updateButtonIconSCC")
    /* stub */
}

inline uGUIFKeyPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIFKeyPalette::MyDTI uGUIFKeyPalette::DTI("uGUIFKeyPalette", &::uGUIBase::DTI, 10144ul, 0u, 0u);

MtObject* uGUIFKeyPalette::MyDTI::newInstance() const {
    return new (16u) uGUIFKeyPalette;
}

