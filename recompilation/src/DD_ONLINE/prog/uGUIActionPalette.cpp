// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIActionPalette.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtString.h"
#include "cAction.h"
#include "cCharacterData.h"
#include "cComponentManager.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cHumanAction.h"
#include "../../XFramework/cResource.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "cpJob02.h"
#include "cpJob09.h"
#include "cpKeyCommand.h"
#include "cpOcdCtrl.h"
#include "cpOmComponent.h"
#include "cpStateManager.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "nGUIActionPalette.h"
#include "nGUIItem.h"
#include "nHumanMsg.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uGUIGameMenu.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIActionPalette::getDTI() const {
    return uGUIActionPalette::DTI;
}

void* uGUIActionPalette::operator new(size_t sz, u32 align) {
    return uGUIActionPalette::getAllocator()->memAlloc(sz, align, uGUIActionPalette::DTI.getID());
}

__attribute__((noinline)) uGUIActionPalette::~uGUIActionPalette() {
    // Approximate from the ELF
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIActionPalette::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ACTIONPALETTE_GUI"), 129u, 1471586799l))) != nullptr) {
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

__attribute__((weak)) void uGUIActionPalette::setup() {
    DDON_STUB("uGUIActionPalette::setup")
    /* stub */
}

void uGUIActionPalette::kill() {
    this->uGUIBase::kill();
}

__attribute__((weak)) void uGUIActionPalette::move() {
    DDON_STUB("uGUIActionPalette::move")
    /* stub */
}

void uGUIActionPalette::draw(cDraw* pDraw) {
    if (!mIsVisible) {
        return;
    }
    if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType != 1) {
        this->uGUIBase::draw(pDraw);
    }
}

void uGUIActionPalette::adjustScale() {
    // Approximate from the ELF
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

bool uGUIActionPalette::isForceSamplerLinear(cGUIObject* pObj) const {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIActionPalette::setSCMEditMode(u32 uMode) {
    DDON_STUB("uGUIActionPalette::setSCMEditMode")
    /* stub */
}

__attribute__((weak)) MT_CTSTR uGUIActionPalette::getMsgSCC(const sGUIExt::cSCM::stSCCEditData* pEditData, cCharacterData* pData) {
    DDON_STUB("uGUIActionPalette::getMsgSCC")
    return {};
}

__attribute__((weak)) void uGUIActionPalette::updateInit() {
    DDON_STUB("uGUIActionPalette::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateWaitGuide() {
    DDON_STUB("uGUIActionPalette::updateWaitGuide")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateWaitSCM() {
    DDON_STUB("uGUIActionPalette::updateWaitSCM")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateWaitSCC() {
    DDON_STUB("uGUIActionPalette::updateWaitSCC")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateWaitSCMEdit() {
    DDON_STUB("uGUIActionPalette::updateWaitSCMEdit")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateWaitSCCEdit() {
    DDON_STUB("uGUIActionPalette::updateWaitSCCEdit")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateGuideToSCM() {
    DDON_STUB("uGUIActionPalette::updateGuideToSCM")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateDispGuide() {
    DDON_STUB("uGUIActionPalette::updateDispGuide")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateDispSCM() {
    DDON_STUB("uGUIActionPalette::updateDispSCM")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateDispSCC() {
    DDON_STUB("uGUIActionPalette::updateDispSCC")
    /* stub */
}

__attribute__((weak)) u32 uGUIActionPalette::getBtnIdFromPadBtn(sPadExt::PAD_BTN_TYPE btn, u32 uBitSkip) {
    DDON_STUB("uGUIActionPalette::getBtnIdFromPadBtn")
    return {};
}

void uGUIActionPalette::setSeal(u32 index, bool isSeal) {
    switch (index) {
    case 0:
    case 2: {
        uGUIActionPalette::stGuideBtn& guide = mGuideBtn[index];
        const bool isRU = index == 0;
        uGUIActionPalette::stSeal& seal = isRU ? mSealRU : mSealRL;
        if (isSeal) {
            const f32 width = guide.mpObjMsg != nullptr ? guide.mpObjMsg->getMessageWidth() : 0.0f;
            if (seal.mpObjTexCenter != nullptr) {
                const f32 t2 = seal.mpObjTexCenter->getSize().y;
                MtFloat2 t1;
                t1.x = width;
                t1.y = t2;
                seal.mpObjTexCenter->setSize(t1);
            }
            if (seal.mpObjTexLeft != nullptr) {
                seal.mpObjTexLeft->setPositionX(-width);
            }
            setObjectMessage(guide.mpObjBtn, "S", 0, false);
            if (seal.mpObjTexRight != nullptr) {
                seal.mpObjTexRight->setVisible(true);
            }
        } else {
            setObjectMessage(guide.mpObjBtn, cGUIUtility::getIconRCFromBtn(isRU ? sPadExt::UI_RU : sPadExt::UI_RL, false), 0, false);
            if (seal.mpObjTexRight != nullptr) {
                seal.mpObjTexRight->setVisible(false);
            }
        }
        break;
    }
    }
}

__attribute__((weak)) void uGUIActionPalette::setupKeyIcon() {
    DDON_STUB("uGUIActionPalette::setupKeyIcon")
    /* stub */
}

inline uGUIActionPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIActionPalette::MyDTI uGUIActionPalette::DTI("uGUIActionPalette", &::uGUIBase::DTI, 10432ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIActionPalette::MyDTI::newInstance() const {
    return new (16u) uGUIActionPalette;
}

