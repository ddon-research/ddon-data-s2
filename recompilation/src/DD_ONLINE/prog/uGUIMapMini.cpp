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

inline uGUIMapMini::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMapMini::MyDTI uGUIMapMini::DTI("uGUIMapMini", &::uGUIMap::DTI, 15008ul, 0u, 0u);

MtObject* uGUIMapMini::MyDTI::newInstance() const {
    return new (16u) uGUIMapMini;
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

void uGUIMapMini::updateWait() {
    cStorageData& t0 = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData();
    if (mpCtrlSize != nullptr) {
        mpCtrlSize->setFocus(t0.mOptionSys.mActPltType == 0);
    }
    moveUpdate();
    updateDisp();
    updateBtnGuide();
}

void uGUIMapMini::updateBtnGuide() {
    bool isChangeLargeSize = false;
    u32 topDispBit = 0;
    u32 bottomDispBit = 0;
    if (mCtrlType != 2) {
        if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 1) {
            switch (static_cast<sGUIExt*>(sGUI::getInstance())->getMapModeMini()) {
                case 0:
                {
                    if (mIsOnTab) {
                        mGuideType = GUIDE_KBD_S_ON;
                        topDispBit = TOP_PTS_LOCK | TOP_PTS_SCAL;
                    } else {
                        mGuideType = GUIDE_KBD_S_OFF;
                        bottomDispBit = BOTTOM_PTS_CTRL;
                    }
                    break;
                }
                case 1:
                {
                    if (mIsOnTab) {
                        if (mPointerCursor.mFocusMarkerId != 0xFFFFFFFFu && mPointerCursor.mFocusMarkerId < mMarker.mLength) {
                            mGuideType = GUIDE_KBD_L_NO_LOCK;
                            topDispBit = TOP_PTS_SCAL | TOP_PTS_FREE | TOP_PTS_ZOOM;
                        } else {
                            mGuideType = GUIDE_KBD_L_LOCK;
                            topDispBit = TOP_PTS_LOCK | TOP_PTS_SCAL | TOP_PTS_FREE | TOP_PTS_ZOOM;
                        }
                    } else {
                        mGuideType = GUIDE_KBD_L;
                        bottomDispBit = BOTTOM_PTS_CTRL;
                        isChangeLargeSize = true;
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            switch (static_cast<sGUIExt*>(sGUI::getInstance())->getMapModeMini()) {
                case 0:
                {
                    if (mIsOnSCM) {
                        mGuideType = GUIDE_PAD_S_ON;
                        topDispBit = TOP_PTS_LOCK | TOP_PTS_SCAL;
                    } else {
                        mGuideType = GUIDE_PAD_S_OFF;
                        bottomDispBit = BOTTOM_PTS_CTRL;
                    }
                    break;
                }
                case 1:
                {
                    if (mIsOnSCM) {
                        if (mPointerCursor.mFocusMarkerId != 0xFFFFFFFFu && mPointerCursor.mFocusMarkerId < mMarker.mLength) {
                            mGuideType = GUIDE_PAD_L_ON_NO_LOCK;
                            topDispBit = TOP_PTS_SCAL | TOP_PTS_FREE | TOP_PTS_MOVE;
                        } else {
                            mGuideType = GUIDE_PAD_L_ON_LOCK;
                            topDispBit = TOP_PTS_LOCK | TOP_PTS_SCAL | TOP_PTS_FREE | TOP_PTS_MOVE;
                        }
                    } else {
                        mGuideType = GUIDE_PAD_L;
                        bottomDispBit = BOTTOM_PTS_CTRL;
                        isChangeLargeSize = true;
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
    if (isChangeLargeSize) {
        cGUIUtility::setPos(mpInstBtnGuideBottom, mBtnGuideBottomLargePos);
    } else {
        cGUIUtility::setPos(mpInstBtnGuideBottom, mBtnGuideBottomSmallPos);
    }
    if (topDispBit & TOP_PTS_SCAL) {
        cCharacterData* pData = &sGame::getInstance()->mCharData;
        if (pData->mCharData.mOption.mIsMiniMapAutoScale) {
            if (mScaleLock != 1) {
                topDispBit &= ~(TOP_PTS_SCAL | TOP_PTS_S_LOCK);
                topDispBit |= TOP_PTS_S_LOCK;
            }
        }
    }
    if (mGuideType != mGuideTypeOld) {
        mGuideTypeOld = mGuideType;
    } else {
        mBtnGuideTop.setDispBit(topDispBit);
        mBtnGuideBottom.setDispBit(bottomDispBit);
    }
    mBtnGuideTop.update();
    mBtnGuideBottom.update();
}

void uGUIMapMini::updateDisp() {
    if (mpInstMask == nullptr) {
        return;
    }
    
    setVisible(true);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getMapModeMini() == sGUIExt::cMap::MODEMINI_NDISP) {
        setVisible(false);
    }
    
    if (mSkipUpdateDisp) {
        mSkipUpdateDisp = false;
        return;
    }
    
    switch (mCtrlType) {
    case CTRLTYPE_MINI:
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mIsStayPlPos) {
            mRot = 0.0f;
            cCharacterData* pData = &sGame::getInstance()->mCharData;
            if (pData->mCharData.mOption.mIsRotMiniMap) {
                sCamera::Viewport* pViewport = sCamera::getInstance()->getViewport(sCamera::VIEWPORT_0);
                uCamera* pCam = pViewport->getCamera();
                if (pCam != nullptr) {
                    mRot = -nDDOMath::getTargetRadianY(pCam->getCameraPos(), pCam->getTargetPos());
                }
            }
        }
    
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getMapModeMini() == sGUIExt::cMap::MODEMINI_S) {
            mpInstMask->setSize(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getSizeS());
            mpInstMask->setPositionX(static_cast<f32>(-static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mSizeS.w));
            cGUIUtility::setVisible(mpInstMsgMarker, false);
        } else if (static_cast<sGUIExt*>(sGUI::getInstance())->getMapModeMini() == sGUIExt::cMap::MODEMINI_L) {
            mpInstMask->setSize(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getSizeL());
            mpInstMask->setPositionX(static_cast<f32>(-static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mSizeL.w));
            if (mCtrlType != CTRLTYPE_AREAMASTER) {
                cGUIUtility::setVisible(mpInstMsgMarker, true);
            }
        }
        break;
    case CTRLTYPE_AREAMASTER:
        mRot = 0.0f;
        mpInstMask->setSize(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getSizeS());
        mpInstMask->setPositionX(static_cast<f32>(-static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mSizeS.w));
        break;
    }
    
    cCharacterData* pData = &sGame::getInstance()->mCharData;
    if (mpInstNull_map != nullptr && mpInstNull_map->getDTI() == cGUIInstNull::DTI) {
        static_cast<cGUIInstNull*>(mpInstNull_map)->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, static_cast<f32>(pData->mCharData.mOption.mAlphaMiniMap) / 100.0f));
    }
    
    uGUIMap::updateDisp();
    
    MtSize sizeBack = mpInstMask->getSize();
    MtSize sizeFrm(sizeBack.w - 58, sizeBack.h - 58);
    MtFloat2 posOfsFrame(static_cast<f32>(sizeBack.w) * -0.5f + 1.0f, static_cast<f32>(sizeBack.h) * 0.5f - 1.0f);
    mWndwFrame.setWindowSize(uGUIBase::cAdjustableWindow::CELL_CC, sizeFrm, posOfsFrame, uGUIBase::cAdjustableWindow::CELL_CC);
}

void uGUIMapMini::moveInput() {
    mIsOnSCM = false;
    mIsOnTab = false;
    if (mCtrlType != CTRLTYPE_MINI) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getMode() == sGUIExt::cSCM::MODE_SCC) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu() != nullptr) {
        return;
    }
    if (!(static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & sGUIExt::MENUIF_DEAD)) {
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuOpenEnable(false)) {
            return;
        }
        const u32 check_flags = ~(sGUIExt::MENUIF_SCM | sGUIExt::MENUIF_MAP_L);
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & check_flags) {
            return;
        }
    }
    if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 0) {
        mIsOnSCM = sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_UI_MINIMAP, 0u) != 0;
    } else {
        if (sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_UI_MINIMAP, 0u)) {
            mIsOnTab = true;
            if (sInputManager::getInstance()->getCustomKeyTrigger(nKeyCustom::KEY_CUSTOM_UI_MINIMAP_SCALING, 0u)) {
                evSizeMove();
            }
        }
    }
    cCharacterData* pData = &sGame::getInstance()->mCharData;
    bool autoscale = pData->mCharData.mOption.mIsMiniMapAutoScale;
    if (autoscale) {
        mTblGuideTop[1].mpMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 0x48u);
    } else {
        mTblGuideTop[1].mpMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 0x31u);
    }
    if (mIsOnSCM || mIsOnTab) {
        if (mpCtrlSize != nullptr) {
            mpCtrlSize->execute();
        }
        if (mpCtrlZoom != nullptr) {
            mpCtrlZoom->execute();
        }
        if (mpCtrlStart != nullptr) {
            mpCtrlStart->execute();
        }
        zoomInput();
        lockInput();
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isCtrlMap()) {
            if (mpCtrlMarkerIdx != nullptr) {
                mpCtrlMarkerIdx->execute();
            }
            if (mpCtrlMarker != nullptr) {
                mpCtrlMarker->execute();
            }
            markerInput();
        }
        if (!autoscale) {
            return;
        }
    } else {
        if (!autoscale) {
            return;
        }
        autoscale = mScaleLock;
    }
    u32 mapsize = static_cast<u32>(autoscale);
    if (mapsize != static_cast<sGUIExt*>(sGUI::getInstance())->getMapModeMini()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setMapModeMini(mapsize);
    }
}

void uGUIMapMini::moveEvent() {
    switch (getInputEvent()) {
    case INPUTEVENT_SET_FREEMARKER:
        evSetFreeMarker();
        break;
    case INPUTEVENT_CHANGE_FREEMARKER:
        evChangeFreeMarker();
        break;
    case INPUTEVENT_DIRECT_LINK:
        evDirectLink();
        break;
    case INPUTEVENT_SIZE_MOVE:
        evSizeMove();
        break;
    case INPUTEVENT_LOCK:
        evLock();
        break;
    default:
        break;
    }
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

void uGUIMapMini::execFooter() {
    mDispFooter = false;
    if (mpInstMask == nullptr) {
        return;
    }
    if (mpInstFooter == nullptr || mpInstFooter->getDTI() != cGUIInstAnimation::DTI) {
        return;
    }
    if (mpObjFooterMask == nullptr) {
        return;
    }
    if (mpObjFooterBackL == nullptr) {
        return;
    }
    if (mpObjFooterBackC == nullptr) {
        return;
    }
    if (mpObjFooterBackR == nullptr) {
        return;
    }
    
    MtVector2 vPosBase(mpInstMask->getPosition().x, mpInstMask->getPosition().y);
    vPosBase += MtVector2(-4.0f, -4.0f);
    MtSize sizeMask = mpInstMask->getSize();
    mpObjFooterMask->setSize(MtFloat2(static_cast<f32>(sizeMask.w) + 32.0f, mpObjFooterMask->getSize().y));
    f32 fOfsY = static_cast<f32>(mpInstMask->getSize().h);
    vPosBase.y += fOfsY;
    static_cast<cGUIInstAnimation*>(mpInstFooter)->setPositionX(vPosBase.x);
    static_cast<cGUIInstAnimation*>(mpInstFooter)->setPositionY(vPosBase.y);
    mpInstFooter->setVisible(true);
    
    updateDispMapPos(false);
    
    switch (mCtrlType) {
    case CTRLTYPE_MINI:
        if (mIsOnSCM || mIsOnTab) {
            if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType != 1) {
                mDispFooter = true;
            }
            if (static_cast<cGUIInstAnimation*>(mpInstFooter)->getSequenceId() == 1) {
                static_cast<cGUIInstAnimation*>(mpInstFooter)->setSequenceId(2);
            } else if (static_cast<cGUIInstAnimation*>(mpInstFooter)->getSequenceId() != 2) {
                static_cast<cGUIInstAnimation*>(mpInstFooter)->setSequenceId(4);
            }
            mpObjFooterBackC->setSize(MtFloat2(static_cast<f32>(sizeMask.w) - 110.0f, mpObjFooterBackC->getSize().y));
            mpObjFooterBackR->setPositionX(mpObjFooterBackL->getSize().x + mpObjFooterBackC->getSize().x);
            updateDispAreaName();
        } else {
            static_cast<cGUIInstAnimation*>(mpInstFooter)->setSequenceId(1);
        }
        break;
    case CTRLTYPE_AREAMASTER:
        static_cast<cGUIInstAnimation*>(mpInstFooter)->setSequenceId(1);
        break;
    }
}

const MtDTI& uGUIMapMini::getDTI() const {
    return uGUIMapMini::DTI;
}

