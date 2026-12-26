// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMapMini.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/uCamera.h"
#include "uGUIBase.h"
#include "uGUIMap.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIMapMini::getDTI() const {
    return uGUIMapMini::DTI;
}

void* uGUIMapMini::operator new(size_t sz, u32 align) {
    return uGUIMapMini::getAllocator()->memAlloc(sz, align, uGUIMapMini::DTI.getID());
}

uGUIMapMini::uGUIMapMini() {
    mpCtrlSize = nullptr;
    mpCtrlStart = nullptr;
    mCtrlType = CTRLTYPE_MINI;
    mpInstBtnGuideBottom = nullptr;
    for (u32 i = 0; i < 6; i++) {
        memset(&mTblGuideTop[i], 0, sizeof(mTblGuideTop[i]));
    }
    memset(&mTblGuideBottom[0], 0, sizeof(mTblGuideBottom[0]));
    mGuideType = GUIDE_NONE;
    mGuideTypeOld = GUIDE_NONE;
    mScaleLock = static_cast<sGUIExt*>(sGUI::getInstance())->getMapModeMini() == 1;
    orBaseF(BASEF_HUD);
    clrBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIMapMini"), 0u, false);
}

uGUIMapMini::~uGUIMapMini() {
}

bool uGUIMapMini::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MINIMAP_GUI"), 129u, 1458870644l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIMapMini::setup() {
    DDON_STUB("uGUIMapMini::setup")
    /* stub */
}

void uGUIMapMini::kill() {
    this->uGUIMap::kill();
}

void uGUIMapMini::draw(cDraw* pDraw) {
    mIsDrawMap = false;
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isPhotoMode()) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu() != nullptr) {
            if (mCtrlType == CTRLTYPE_MINI) {
                return;
            }
        }
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF & sGUIExt::SPUIF_DOGMAORB) {
        return;
    }
    uGUIMap::draw(pDraw);
}

void uGUIMapMini::updateInit() {
    if (mpCtrlSize != nullptr) {
        mpCtrlSize->setFocus(true);
    }
    if (mpCtrlZoom != nullptr) {
        mpCtrlZoom->setFocus(true);
    }
    if (mpCtrlMarkerIdx != nullptr) {
        mpCtrlMarkerIdx->setFocus(true);
    }
    if (mpCtrlMarker != nullptr) {
        mpCtrlMarker->setFocus(true);
    }
    if (mpCtrlStart != nullptr) {
        mpCtrlStart->setFocus(true);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMapMini::updateWait);
}

void uGUIMapMini::updateWait() {
    cStorageData& t0 = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData();
    if (mpCtrlSize != nullptr) {
        mpCtrlSize->setFocus(t0.mOptionSys.mActPltType == 0);
    }
    moveUpdate();
    updateDisp();
    updateBtnGuide();
}

__attribute__((weak)) void uGUIMapMini::moveInput() {
    DDON_STUB("uGUIMapMini::moveInput")
    /* stub */
}

void uGUIMapMini::moveEvent() {
    // Approximate from the ELF
    switch (getInputEvent() - 66u) {
        case 0:
        {
            evSetFreeMarker();
            break;
        }
        case 1:
        {
            evChangeFreeMarker();
            break;
        }
        case 2:
        {
            evDirectLink();
            break;
        }
        case 3:
        {
            if (sGame::getInstance()->mCharData.mCharData.mOption.mIsMiniMapAutoScale) {
                if (mScaleLock) {
                    mScaleLock = false;
                } else {
                    mScaleLock = true;
                }
            } else {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->getMapModeMini() == 1) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setMapModeMini(0u);
                    clearUpdFrm();
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setMapModeMini(1u);
                    clearUpdFrm();
                }
                mSkipUpdateDisp = true;
            }
            break;
        }
        case 5:
        {
            bool t0 = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isStayPlPos();
            static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mIsStayPlPos = !t0;
            if (t0 == true) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 16u);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 15u);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

u32 uGUIMapMini::evCtrlSizeMove(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMapMini::evCtrlStart(cControl::Message* msg) {
    u8 t0 = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType;
    u32 free = evCtrlDirectLink(msg);
    if (t0 != 1) {
        if (free == 2) {
            if (mPointerCursor.mFocusMarkerId != 0xFFFFFFFFu) {
                if ((mPointerCursor.mFocusMarkerId < mMarker.mLength) && (static_cast<sGUIExt*>(sGUI::getInstance())->getMapModeMini() == 1)) {
                    return 1;
                }
            }
            setInputEvent(71u);
            return 0;
        }
    }
    return 1;
}

__attribute__((weak)) void uGUIMapMini::updateBtnGuide() {
    DDON_STUB("uGUIMapMini::updateBtnGuide")
    /* stub */
}

__attribute__((weak)) void uGUIMapMini::updateDisp() {
    DDON_STUB("uGUIMapMini::updateDisp")
    /* stub */
}

void uGUIMapMini::execPosition() {
    this->uGUIMap::execPosition();
    if (mpInstMask == nullptr) {
        return;
    }
    if (mpInstPosition == nullptr) {
        return;
    }
    mpInstPosition->setPositionY(-6.0f + static_cast<float>(mpInstMask->mSize.h));
}

__attribute__((weak)) void uGUIMapMini::execFooter() {
    DDON_STUB("uGUIMapMini::execFooter")
    /* stub */
}

inline uGUIMapMini::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMapMini::MyDTI uGUIMapMini::DTI("uGUIMapMini", &::uGUIMap::DTI, 15008ul, 0u, 0u);

MtObject* uGUIMapMini::MyDTI::newInstance() const {
    return new (16u) uGUIMapMini;
}

