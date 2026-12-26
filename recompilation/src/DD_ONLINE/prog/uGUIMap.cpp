// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIMap.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cGUIFloorManager.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjTextureRef.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMarker.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rFieldMapData.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rMapSpotData.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "sMarker.h"
#include "../../XFramework/sMouse.h"
#include "sMouseExt.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "sUnitManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIMapMini.h"
#include "uGUIPopCmd01.h"
#include "uGUIQuestList.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace {
u32 MASK_OBJ_ID[20] = {
    2,
    13,
    16,
    17,
    18,
    19,
    20,
    21,
    22,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    10,
    11,
    12,
    15,
};
}

const MtDTI& uGUIMap::getDTI() const {
    return uGUIMap::DTI;
}

void* uGUIMap::operator new(size_t sz, u32 align) {
    return uGUIMap::getAllocator()->memAlloc(sz, align, uGUIMap::DTI.getID());
}

uGUIMap::uGUIMap() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mpGUIMsgGuide = nullptr;
    mpInstNull_map = nullptr;
    mpInstBack = nullptr;
    mpInstMask = nullptr;
    mpInstNull_ofst = nullptr;
    mpInstPrim_org = nullptr;
    mpInstmarker_org = nullptr;
    mpInstcompass = nullptr;
    mpInstZoomSlider = nullptr;
    mpInstPosition = nullptr;
    mpInstFooter = nullptr;
    mpInstFilter = nullptr;
    mpInstStayPlPos = nullptr;
    mpInstFieldBack = nullptr;
    mpObjField = nullptr;
    mpObjBack = nullptr;
    mpObjBackCollision = nullptr;
    mpObjZoomSlider = nullptr;
    mpObjPosX = nullptr;
    mpObjPosY = nullptr;
    mpObjfooter_base = nullptr;
    mpObjfooter_pos = nullptr;
    mpObjFooterAreaname = nullptr;
    mpObjFooterMask = nullptr;
    mpObjFooterBackL = nullptr;
    mpObjFooterBackC = nullptr;
    mpObjFooterBackR = nullptr;
    mpTexBlank = nullptr;
    for (u32 i = 0; i < PTS_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    memset(mTblPrimMask, 0, sizeof(mTblPrimMask));
    memset(mTblPrim, 0, sizeof(mTblPrim));
    mMarker.setAutoDelete(true);
    mMarker.deleteAll(true);
    mpSubMenu = nullptr;
    mpCtrlSubMenu = nullptr;
    mpCtrlMapType = nullptr;
    mpCtrl = nullptr;
    mPosMouse = MtPoint(0, 0);
    mLandIdParam.setAutoDelete(true);
    mLandIdParam.deleteAll(true);
    mOffsetSubmenu = 0;
    mVarOpenDoorBeacon = 0;
    mCtrlTabType = 0u;
    mTabNum = 0u;
    mStart = true;
    mIsNewMarkerSystem = true;
    mOpenSubMenu = false;
    mIsEnableLandSubMenu = false;
    mSetDefaultTexture = false;
    mDispFooter = false;
    mZoomRate = 1.0f;
    mZoomRateWork = 1.0f;
    mZoomRateCount = 0u;
    mRot = 0.0f;
    memset(mNameMap, 0, sizeof(mNameMap));
    mUpdCntLMInfo = 0u;
    mUpdCntPatchInfo = 0u;
    mUpdCntNpcClsInfo = 0u;
    mUpdCntQstInfo = 0u;
    mUpdCntEMInfo = 0u;
    mUpdCntOMInfo = 0u;
    mCtrlType = CTRLTYPE_MENU;
    mFloor = 0;
    mPos2CenterMapOld.x = 0.0f;
    mPos2CenterMapOld.y = 0.0f;
    mPos2CenterMap.x = 0.0f;
    mPos2CenterMap.y = 0.0f;
    mPosCenterMapMenu = MtVector3(0.0f, 0.0f, 0.0f);
    mUpdFrmEMInfo = 20.0f;
    mUpdFrmOMInfo = 24.0f;
    mUpdFrmPatchInfo = 28.0f;
    mUpdFrmNpcClsInfo = 26.0f;
    mUpdFrmQstInfo = 32.0f;
    mUpdFrmLMInfo = 16.0f;
    mSkipUpdateDisp = false;
    mQuestGuideHeight = 0;
    mChgAlphaStep = 0u;
    mMapTypeOld = 0u;
    mDistFooter = 0;
    mFuncF = FNCF_NONE;
    mDistMarkerInfo = 0.0f;
    mDelCntFreeMarker = 0.0f;
    memset(mPartyMarkerMemberIndexSave, 0, sizeof(mPartyMarkerMemberIndexSave));
    memset(mIsUsePrio, 0, sizeof(mIsUsePrio));
    mIsDrawMap = false;
    mIsOnSCM = false;
    mIsOnTab = false;
    mPreVisiblePos = false;
    memset(&mSetupInfo, 0, sizeof(mSetupInfo));
    mpCtrlZoom = nullptr;
    mpCtrlMarkerIdx = nullptr;
    mpCtrlMarker = nullptr;
    mpInstPrim_Mask = nullptr;
    mpObjMsgMarkerNumber = nullptr;
    mpInstMsgMarker = nullptr;
    mpInstNullSubmenu = nullptr;
    mpObjMsgLand = nullptr;
    mpInstMsgLand = nullptr;
    mpObjBtnMenuMouseOver = nullptr;
    mpInstBtnMenu = nullptr;
    mLandType = 1;
    mNowGroupNo = cGUIFloorManager::DISABLE_GROUP;
    for (u32 i = 0; i < 20; i++) {
        mpObjPrimMaskPoly[i] = nullptr;
    }
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIMap"), 0u, false);
}

uGUIMap::~uGUIMap() {
    if (mCtrlType == 2) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setFocusMap(nullptr);
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUIMsgGuide != nullptr) {
        mpGUIMsgGuide->release();
        mpGUIMsgGuide = nullptr;
    }
    if (mpSubMenu != nullptr) {
        mpSubMenu->exitGUI();
    }
    mpSubMenu = nullptr;
}

bool uGUIMap::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENU_MAP_GUI"), 129u, 1458870630l))) == nullptr)) {
        return false;
    }
    if ((mpGUIMsgGuide == nullptr) && ((mpGUIMsgGuide = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MAP_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIMap::setup() {
    DDON_STUB("uGUIMap::setup")
    /* stub */
}

void uGUIMap::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIMap::draw(cDraw* pDraw) {
    mIsDrawMap = false;
    if ((mFuncF & 2u) == 0) {
        if (mpInstNull_ofst != nullptr) {
            if (static_cast<unsigned char>(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getRno0() + 252) <= 2) {
                mpInstNull_ofst->setVisible(!static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mIsTexReleaseWait);
            } else {
                mpInstNull_ofst->setVisible(false);
            }
        }
        mIsDrawMap = true;
        this->uGUIBase::draw(pDraw);
    }
}

void uGUIMap::updatePtr() {
    if (mpSubMenu != nullptr) {
        if (!mpSubMenu->isEnable()) {
            mpSubMenu = nullptr;
        }
    }
    u32 v0_0 = mUpdCntEMInfo;
    if (v0_0 != 0) {
        unsigned int i0_1 = 0;
        for (uDDOModel* * v0_3 = &mTblEMInfo[0].mpUnit;;) {
            if ((*v0_3) != nullptr) {
                if (!(*v0_3)->cUnit::isEnable()) {
                    *v0_3 = nullptr;
                }
            }
            if ((i0_1 + 1u) < v0_0) {
                i0_1 += 1u;
                v0_3 += 8;
            } else {
                break;
            }
        }
    }
}

MtSize uGUIMap::getMapTexSize() {
    MtSize result;
    result.w = 512;
    result.h = 512;
    return result;
}

__attribute__((weak)) void uGUIMap::setupCommon() {
    DDON_STUB("uGUIMap::setupCommon")
    /* stub */
}

void uGUIMap::updateDisp() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mIsWorldOfsUpd) {
        if (mSkipUpdateDisp) {
            mSkipUpdateDisp = false;
            return;
        } else {
            execBaseElement();
            execPrimInstance();
            execMarker();
            if (mpInstcompass != nullptr) {
                const MtDTI& t0 = mpInstcompass->getDTI();
                MT_CTSTR v0_1 = cGUIInstAnimation::DTI.mName;
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_1 != v0_0->mName) {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        if (mpInstMask != nullptr) {
                            mpInstcompass->setVisible(mCtrlType != 2);
                            static_cast<cGUIInstAnimation*>(mpInstcompass)->setCurrentFrame(static_cast<float>(static_cast<int>(!(0.0f > static_cast<float>(static_cast<int>(100.0f * ((mRot * -57.295776f) / 360.0f)) % 100)) ? static_cast<unsigned int>(static_cast<int>(100.0f * ((mRot * -57.295776f) / 360.0f)) % 100) : static_cast<unsigned int>((static_cast<int>(100.0f * ((mRot * -57.295776f) / 360.0f)) % 100) + 100))), true);
                        }
                        break;
                    }
                }
            }
        }
    } else {
        return;
    }
    if (mpObjZoomSlider != nullptr) {
        mpObjZoomSlider->setCurrentFrame(100.0f * (static_cast<float>(mpCtrlZoom->mCurrentPos) / static_cast<float>(mpCtrlZoom->getItemNum() - 1)), true);
    }
    execPointerCursor();
    execPosition();
    execFooter();
    execBtnGuaid();
}

void uGUIMap::changeLandType() {
    u32 t0 = sMarker::getInstance()->getDispFieldAreaIdFromLandId(static_cast<u32>(mLandType));
    MT_CTSTR t1 = sMarker::getInstance()->getFieldAreaName(t0);
    if (mpObjMsgLand != nullptr) {
        setObjectMessage(static_cast<cGUIObject*>(mpObjMsgLand), t1, 0u, false);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mPos2CenterMenuOfsReq.x = 0.0f;
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mPos2CenterMenuOfsReq.y = 0.0f;
    mUpdFrmQstInfo = 0.0f;
    mUpdFrmLMInfo = 0.0f;
    mUpdFrmPatchInfo = 0.0f;
    mUpdFrmNpcClsInfo = 0.0f;
    mUpdFrmEMInfo = 0.0f;
    mUpdFrmOMInfo = 0.0f;
}

bool uGUIMap::calcMapPos(MtVector2& out_center_pos, MtVector2& out_disp_pos, bool bForceGet, bool bAreaMaster) {
    f32 t0 = mZoomRate;
    if (0.0f >= t0) {
        return false;
    } else {
        if (0.0f >= (t0 * 10.0f)) {
            return false;
        } else {
            f32 t1 = mPointerCursor.mMove.x;
            if (!bAreaMaster) {
                f32 t2 = mPointerCursor.mMove.y;
                f32 t3 = mPos2CenterMap.x;
                f32 t4 = mPos2CenterMap.y;
                if (!bForceGet) {
                    if (__builtin_sqrtf((((t3 + (t1 / t0)) - mPos2CenterMapOld.x) * ((t3 + (t1 / t0)) - mPos2CenterMapOld.x)) + (((t4 + (t2 / t0)) - mPos2CenterMapOld.y) * ((t4 + (t2 / t0)) - mPos2CenterMapOld.y))) >= (t0 * 10.0f)) {
                        out_center_pos.x = t3 + (t1 / t0);
                        out_center_pos.y = t4 + (t2 / t0);
                        out_disp_pos.x = (t3 + (t1 / t0)) / (t0 * 10.0f);
                        out_disp_pos.y = (t4 + (t2 / t0)) / (t0 * 10.0f);
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    out_center_pos.x = t3 + (t1 / t0);
                    out_center_pos.y = t4 + (t2 / t0);
                    out_disp_pos.x = (t3 + (t1 / t0)) / (t0 * 10.0f);
                    out_disp_pos.y = (t4 + (t2 / t0)) / (t0 * 10.0f);
                    return true;
                }
            } else {
                f32 t3 = mPos2CenterMap.x;
                f32 t4 = mPos2CenterMap.y;
                if (!bForceGet) {
                    if (__builtin_sqrtf((((t3 + (t1 / t0)) - mPos2CenterMapOld.x) * ((t3 + (t1 / t0)) - mPos2CenterMapOld.x)) + (((t4 + (-16.5f / t0)) - mPos2CenterMapOld.y) * ((t4 + (-16.5f / t0)) - mPos2CenterMapOld.y))) >= (t0 * 10.0f)) {
                        out_center_pos.x = t3 + (t1 / t0);
                        out_center_pos.y = t4 + (-16.5f / t0);
                        out_disp_pos.x = (t3 + (t1 / t0)) / (t0 * 10.0f);
                        out_disp_pos.y = (t4 + (-16.5f / t0)) / (t0 * 10.0f);
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    out_center_pos.x = t3 + (t1 / t0);
                    out_center_pos.y = t4 + (-16.5f / t0);
                    out_disp_pos.x = (t3 + (t1 / t0)) / (t0 * 10.0f);
                    out_disp_pos.y = (t4 + (-16.5f / t0)) / (t0 * 10.0f);
                    return true;
                }
            }
        }
    }
}

void uGUIMap::clearUpdFrm() {
    mUpdFrmQstInfo = 0.0f;
    mUpdFrmLMInfo = 0.0f;
    mUpdFrmPatchInfo = 0.0f;
    mUpdFrmNpcClsInfo = 0.0f;
    mUpdFrmEMInfo = 0.0f;
    mUpdFrmOMInfo = 0.0f;
}

__attribute__((weak)) void uGUIMap::getPointerRealPos(MtVector3& pos) {
    DDON_STUB("uGUIMap::getPointerRealPos")
    /* stub */
}

void uGUIMap::updateInit() {
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(true);
    }
    if (mpCtrlMapType != nullptr) {
        mpCtrlMapType->setFocus(true);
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
    if (mpCtrlSubMenu != nullptr) {
        mpCtrlSubMenu->setFocus(true);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMap::updateWait);
}

void uGUIMap::updateWait() {
    moveUpdate();
    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
    updateDisp();
}

void uGUIMap::updateExit() {
    end();
}

void uGUIMap::moveInput() {
    if (mpSubMenu != nullptr) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mMode == 2) {
        return;
    }
    mCloseBtn.execute();
    if (mpCtrl != nullptr) {
        mpCtrl->execute();
    }
    if (mpCtrlMapType != nullptr) {
        mpCtrlMapType->execute();
    }
    if (mpCtrlSubMenu != nullptr) {
        mpCtrlSubMenu->execute();
    }
    if (mpCtrlZoom != nullptr) {
        mpCtrlZoom->execute();
    }
    if (mpCtrlMarkerIdx != nullptr) {
        mpCtrlMarkerIdx->execute();
    }
    if (mpCtrlMarker != nullptr) {
        mpCtrlMarker->execute();
    }
    zoomInput();
    markerInput();
}

u32 uGUIMap::evCtrlEnd(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMap::evCtrlChgAlpha(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIMap::evCtrlMapTypeMove(cControl::Message* msg) {
    if (msg != nullptr) {
        mCtrlTabType = static_cast<u32>(msg->current);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
        setInputEvent(71u);
    }
    return 0;
}

u32 uGUIMap::evCtrlChangeFreeMarker(cControl::Message* msg) {
    if (mpCtrlMarkerIdx != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setEditFreeMarkerIdx(mpCtrlMarkerIdx->getCurrentPos());
        setInputEvent(67);
        return 0;
    }
    return 1;
}

u32 uGUIMap::evCtrlSubmenu(cControl::Message* msg) {
    if (msg != nullptr) {
        setInputEvent(72u);
    }
    return 0;
}

void uGUIMap::evEnd() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMap::updateExit);
}

__attribute__((weak)) void uGUIMap::evSubMenu() {
    DDON_STUB("uGUIMap::evSubMenu")
    /* stub */
}

void uGUIMap::setupMarker() {
    // Approximate from the ELF
    if (mMarker.mLength != 0) {
        u32 v0_0 = mMarker.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMarker.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMarker.mpArray[i0_3];
                v1_0 = mMarker.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMarker.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarker.mpArray));
    }
    mMarker.mpArray = nullptr;
    mMarker.mBufsiz = 0;
    mMarker.mLength = 0;
    for (unsigned int i3_3 = 0;;) {
        if (i3_3 != 0) {
            if (i3_3 <= 8u) {
                createMarker(1u, static_cast<s32>(i3_3 - 1u));
            } else {
                if (i3_3 <= 12u) {
                    createMarker(2u, -1);
                } else {
                    if (i3_3 <= 28u) {
                        createMarker(3u, -1);
                    } else {
                        if (i3_3 <= 44u) {
                            createMarker(4u, -1);
                        } else {
                            if (i3_3 <= 60u) {
                                createMarker(5u, -1);
                            } else {
                                if (i3_3 <= 86u) {
                                    createMarker(6u, -1);
                                } else {
                                    if (i3_3 <= 94u) {
                                        createMarker(7u, static_cast<s32>(i3_3 - 87u));
                                    } else {
                                        if (i3_3 <= 126u) {
                                            createMarker(8u, -1);
                                        } else {
                                            if (i3_3 <= 134u) {
                                                createMarker(9u, -1);
                                            } else {
                                                if (i3_3 <= 140u) {
                                                    createMarker(10u, static_cast<s32>(i3_3 - 135u));
                                                } else {
                                                    if (i3_3 <= 141u) {
                                                        createMarker(11u, -1);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((i3_3 + 1u) != 143) {
                i3_3 += 1u;
            } else {
                break;
            }
        } else {
            createMarker(0u, -1);
            i3_3 += 1u;
        }
    }
}

__attribute__((weak)) void uGUIMap::createMarker(u32 uType, s32 sId) {
    DDON_STUB("uGUIMap::createMarker")
    /* stub */
}

__attribute__((weak)) void uGUIMap::execBaseElement() {
    DDON_STUB("uGUIMap::execBaseElement")
    /* stub */
}

__attribute__((weak)) void uGUIMap::execPrimInstance() {
    DDON_STUB("uGUIMap::execPrimInstance")
    /* stub */
}

__attribute__((weak)) void uGUIMap::execMarker() {
    DDON_STUB("uGUIMap::execMarker")
    /* stub */
}

__attribute__((weak)) void uGUIMap::execPrimitiveMask(MtFloat2 wh, MtFloat4 rect) {
    DDON_STUB("uGUIMap::execPrimitiveMask")
    /* stub */
}

__attribute__((weak)) void uGUIMap::execPointerCursor() {
    DDON_STUB("uGUIMap::execPointerCursor")
    /* stub */
}

void uGUIMap::execPosition() {
    updateDispMapPos(false);
}

void uGUIMap::execFooter() {
    if (mpInstMask != nullptr) {
        if (mpInstFooter != nullptr) {
            const MtDTI& t0 = mpInstFooter->getDTI();
            MT_CTSTR v0_1 = cGUIInstAnimation::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 == v0_0->mName) {
                    updateDispAreaName();
                    return;
                } else {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void uGUIMap::execBtnGuaid() {
    if (mIsEnableLandSubMenu) {
        mBtnGuide.setDispBit(63u);
    } else {
        mBtnGuide.setDispBit(31u);
    }
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
}

void uGUIMap::updateNpcAttendMarkerInfo(uGUIMap::stAttendInfo* info, u32& dispMax) {
    // Approximate from the ELF
    if (sNpcManager::getInstance()->mRefArray.mLength != 0) {
        unsigned int i0_8 = 0;
        const MtDTI* v1_0;
        MT_CTSTR v1_1;
        MtObject* v1_3;
        for (;;) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mMapType != 0) {
                if (!static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                    break;
                } else {
                    if (mCtrlType == 2) {
                        break;
                    } else {
                        if (sNpcManager::getInstance()->mRefArray.mLength != 0) {
                            if (i0_8 >= sNpcManager::getInstance()->mRefArray.mLength) {
                                goto region_b71fd0;
                            } else {
                                v1_3 = sNpcManager::getInstance()->mRefArray.getBuffer()[static_cast<int>(i0_8)];
                                if (v1_3 != nullptr) {
                                    const MtDTI& t1 = v1_3->getDTI();
                                    v1_1 = uNpc::DTI.mName;
                                    if (v1_1 != t1.mName) {
                                        v1_0 = &t1;
                                    } else {
                                        if (static_cast<uNpc*>(v1_3)->isDispMiniMap()) {
                                            info->mNpcIdx[dispMax] = static_cast<int>(i0_8);
                                            dispMax = (dispMax) + 1u;
                                            if ((dispMax) > 3u) {
                                                break;
                                            } else {
                                                goto region_b71fd0;
                                            }
                                        } else {
                                            goto region_b71fd0;
                                        }
                                    }
                                } else {
                                    goto region_b71fd0;
                                }
                            }
                        } else {
                            goto region_b71fd0;
                        }
                    }
                }
            } else {
                if (mCtrlType == 2) {
                    break;
                } else {
                    if (sNpcManager::getInstance()->mRefArray.mLength != 0) {
                        if (i0_8 >= sNpcManager::getInstance()->mRefArray.mLength) {
                            goto region_b71fd0;
                        } else {
                            v1_3 = sNpcManager::getInstance()->mRefArray.getBuffer()[static_cast<int>(i0_8)];
                            if (v1_3 != nullptr) {
                                const MtDTI& t1 = v1_3->getDTI();
                                v1_1 = uNpc::DTI.mName;
                                if (v1_1 != t1.mName) {
                                    v1_0 = &t1;
                                } else {
                                    if (static_cast<uNpc*>(v1_3)->isDispMiniMap()) {
                                        info->mNpcIdx[dispMax] = static_cast<int>(i0_8);
                                        dispMax = (dispMax) + 1u;
                                        if ((dispMax) > 3u) {
                                            break;
                                        } else {
                                            goto region_b71fd0;
                                        }
                                    } else {
                                        goto region_b71fd0;
                                    }
                                }
                            } else {
                                goto region_b71fd0;
                            }
                        }
                    } else {
                        goto region_b71fd0;
                    }
                }
            }
            for (;;) {
                if (v1_0->mpParent == nullptr) {
                    break;
                } else {
                    if (v1_1 != v1_0->mpParent->mName) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        if (v1_3 != nullptr) {
                            if (static_cast<uNpc*>(v1_3)->isDispMiniMap()) {
                                info->mNpcIdx[dispMax] = static_cast<int>(i0_8);
                                dispMax = (dispMax) + 1u;
                                if ((dispMax) > 3u) {
                                    goto loop_b71f20_end;
                                }
                            }
                        }
                        break;
                    }
                }
            }
            region_b71fd0:;
            if ((i0_8 + 1u) < sNpcManager::getInstance()->mRefArray.mLength) {
                i0_8 += 1u;
            } else {
                break;
            }
        }
        loop_b71f20_end:;
    }
}

__attribute__((weak)) void uGUIMap::updateEmMarkerInfo() {
    DDON_STUB("uGUIMap::updateEmMarkerInfo")
    /* stub */
}

__attribute__((weak)) void uGUIMap::updateOmMarkerInfo() {
    DDON_STUB("uGUIMap::updateOmMarkerInfo")
    /* stub */
}

__attribute__((weak)) void uGUIMap::registerOM(u32 index, uGUIMap::OM_REFERENCE_TYPE type, uGUIMap::stChkWork& checkWork) {
    DDON_STUB("uGUIMap::registerOM")
    /* stub */
}

__attribute__((weak)) void uGUIMap::updatepPatchInfo() {
    DDON_STUB("uGUIMap::updatepPatchInfo")
    /* stub */
}

__attribute__((weak)) void uGUIMap::updateNpcClassMarkerInfo() {
    DDON_STUB("uGUIMap::updateNpcClassMarkerInfo")
    /* stub */
}

__attribute__((weak)) void uGUIMap::updateQuestMarkerInfo() {
    DDON_STUB("uGUIMap::updateQuestMarkerInfo")
    /* stub */
}

__attribute__((weak)) void uGUIMap::updateLandMarkerInfo() {
    DDON_STUB("uGUIMap::updateLandMarkerInfo")
    /* stub */
}

__attribute__((weak)) void uGUIMap::zoomInput() {
    DDON_STUB("uGUIMap::zoomInput")
    /* stub */
}

void uGUIMap::markerInput() {
    if (isEnableControlExecution()) {
        if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_MAP_FREEMARKER, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u) == 0) {
            return;
        } else {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isMouseMode()) {
                const MtDTI& t0 = getDTI();
                MT_CTSTR v0_1 = uGUIMapMini::DTI.mName;
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_1 == v0_0->mName) {
                        setInputEvent(66u);
                        return;
                    } else {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
                if (!isMouseOverMenuMap()) {
                    return;
                }
            }
        }
    } else {
        return;
    }
    setInputEvent(66u);
}

__attribute__((weak)) u32 uGUIMap::evCtrlZoomMove(cControl::Message* msg) {
    DDON_STUB("uGUIMap::evCtrlZoomMove")
    return {};
}

__attribute__((weak)) void uGUIMap::updateDispMapPos(bool bForce) {
    DDON_STUB("uGUIMap::updateDispMapPos")
    /* stub */
}

void uGUIMap::updateDispAreaName() {
    if (mpObjFooterAreaname != nullptr && sArea::getInstance()->getArea(2u) != nullptr) {
        MT_CTSTR pMsgStageName = "";
    
        if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
            if (sGame::getInstance()->getArea(nullptr) != 0) {
                pMsgStageName = static_cast<sGUIExt*>(sGUI::getInstance())->getAreaNameFromId(sGame::getInstance()->getArea(nullptr));
            }
        } else {
            pMsgStageName = static_cast<sGUIExt*>(sGUI::getInstance())->getStageName(static_cast<aStage*>(sArea::getInstance()->getArea(2u))->getStageMsgId());
        }
    
        if (strcmp(pMsgStageName, mNameMap) != 0) {
            setObjectMessage(mpObjFooterAreaname, pMsgStageName, 0u, false);
            memset(mNameMap, 0, sizeof(mNameMap));
            snprintf(mNameMap, sizeof(mNameMap) - 1, pMsgStageName);
        }
    
        if (mpObjFooterBackC != nullptr) {
            mpObjFooterAreaname->setPositionX(mpObjFooterBackC->mSize.x * 0.5f + 58.0f);
        }
    }
}

void uGUIMap::setPrimAlpha(u32 uIdx, u32 uAlpha) {
    if (uIdx < 16) {
        if (mTblPrim[uIdx].mpObjTex != nullptr) {
            uAlpha = (uAlpha < 255) ? uAlpha : 255;
            mTblPrim[uIdx].mpObjTex->setColor(MtColor(255, 255, 255, uAlpha), 0);
            mTblPrim[uIdx].mpObjTex->setColor(MtColor(255, 255, 255, uAlpha), 1);
            mTblPrim[uIdx].mpObjTex->setColor(MtColor(255, 255, 255, uAlpha), 2);
            mTblPrim[uIdx].mpObjTex->setColor(MtColor(255, 255, 255, uAlpha), 3);
        }
    }
}

__attribute__((weak)) void uGUIMap::moveUpdate() {
    DDON_STUB("uGUIMap::moveUpdate")
    /* stub */
}

__attribute__((weak)) void uGUIMap::moveEvent() {
    DDON_STUB("uGUIMap::moveEvent")
    /* stub */
}

u32 uGUIMap::evCtrlDirectLink(cControl::Message* msg) {
    if (mPointerCursor.mFocusMarkerId != 0xffffffff && mPointerCursor.mFocusMarkerId < mMarker.length()) {
        if (!sQuestManagerExt::getInstance()->isEnableMenu_Option()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 227), 1, nullptr, nullptr, 0, 0, true);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(20);
            return 1;
        }
        cMarker* pMarker = mMarker.at(mPointerCursor.mFocusMarkerId);
        if (pMarker != nullptr) {
            if (pMarker->mSdlId != 0 && !static_cast<sGUIExt*>(sGUI::getInstance())->isMenuUIF(sGUIExt::MENUIF_DEAD)) {
                bool bDirectLinkOk = !(mFuncF & FNCF_MENUDISABLE) && sQuestManagerExt::getInstance()->isOrderQuest(nQuest::SCHEDULE_ID(pMarker->mSdlId));
                if (bDirectLinkOk) {
                    bool isContents = nQuest::isContents(sQuestManagerExt::getInstance()->getQuestType(nQuest::SCHEDULE_ID(pMarker->mSdlId)));
                    if (!isContents) {
                        setInputEvent(INPUTEVENT_DIRECT_LINK);
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(4);
                        return 0;
                    }
                }
            }
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(20);
        return 1;
    }
    return 2;
}

__attribute__((weak)) void uGUIMap::evSetFreeMarker() {
    DDON_STUB("uGUIMap::evSetFreeMarker")
    /* stub */
}

void uGUIMap::evChangeFreeMarker() {
    MtString str;
    str.format("%d", static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mEditFreeMarkerIdx + 1);
    setObjectMessage(mpObjMsgMarkerNumber, str.ptr(), 0u, false);
}

__attribute__((weak)) void uGUIMap::evDirectLink() {
    DDON_STUB("uGUIMap::evDirectLink")
    /* stub */
}

s32 uGUIMap::getLandTypeFromStageNo(s32 stageNo) {
    return static_cast<s32>(sGame::getInstance()->getLandIdFromStage(stageNo));
}

void uGUIMap::updatePrimInstance(rTexture* pTex, f32 fPosX, f32 fPosY, f32 fObjSize, f32 fTexSize, bool bLoading) {
    bool bVisible = true;
    bool bReplace = true;
    bool bAlphaZero = false;
    u32 uPrimIdx = 16;
    if (pTex == nullptr) {
        bAlphaZero = true;
        if (!bLoading) {
            bReplace = false;
            if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mUseAlpha && !static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isFieldMap() && static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mGridType != 1) {
                pTex = mpTexBlank;
                bAlphaZero = false;
                bReplace = true;
            }
        }
    }
    u32 uBlankIdx = 16;
    for (u32 i = 0; i < 16; i++) {
        if (mTblPrim[i].mpTex == nullptr && uBlankIdx == 16) {
            uBlankIdx = i;
        }
        if (!mTblPrim[i].mIsEnableTex && mTblPrim[i].mpTex == pTex) {
            if (pTex != nullptr) {
                bReplace = false;
            }
            uPrimIdx = i;
            break;
        }
    }
    if (uPrimIdx == 16) {
        uPrimIdx = uBlankIdx;
        if (uPrimIdx == 16) {
            return;
        }
    }
    if (mTblPrim[uPrimIdx].mpObjTex == nullptr) {
        return;
    }
    if (bReplace) {
        mTblPrim[uPrimIdx].mpObjTex->setReferenceTexture(pTex);
        mTblPrim[uPrimIdx].mpObjTex->setSize(MtFloat2(fObjSize, fObjSize));
        mTblPrim[uPrimIdx].mpObjTex->setTextureRect(MtFloat4(0.0f, 0.0f, fTexSize, fTexSize));
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mGridType == 1) {
            static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setReloadForce(true);
        }
    }
    setPrimTexture(uPrimIdx, pTex);
    u32 uAlpha = bAlphaZero ? 0 : mTblPrim[uPrimIdx].mpObjTex->getColor(0).a + 64;
    _updatePrimInstance(uPrimIdx, bVisible, fPosX, fPosY, uAlpha);
}

__attribute__((weak)) void uGUIMap::updateFocusMarker() {
    DDON_STUB("uGUIMap::updateFocusMarker")
    /* stub */
}

__attribute__((weak)) void uGUIMap::updateDelFreeMarker() {
    DDON_STUB("uGUIMap::updateDelFreeMarker")
    /* stub */
}

__attribute__((weak)) bool uGUIMap::isMouseOverMenuMap() {
    DDON_STUB("uGUIMap::isMouseOverMenuMap")
    return {};
}

bool uGUIMap::isQuestDispClamp(nQuest::SCHEDULE_ID ScheduleId) {
    if (sQuestManagerExt::getInstance()->isActiveQuest(ScheduleId, nullptr, -1)) {
        return true;
    }
    if (sQuestManagerExt::getInstance()->getQuestType(ScheduleId) == nQuest::QUEST_TYPE_MAIN) {
        return true;
    }
    if (sQuestManagerExt::getInstance()->getQuestType(ScheduleId) == nQuest::QUEST_TYPE_CYCLE_01 ||
        sQuestManagerExt::getInstance()->getQuestType(ScheduleId) == nQuest::QUEST_TYPE_CYCLE_04 ||
        sQuestManagerExt::getInstance()->getQuestType(ScheduleId) == nQuest::QUEST_TYPE_END_CONTENTS) {
        return sQuestManagerExt::getInstance()->isOrderQuest(ScheduleId);
    }
    return false;
}

__attribute__((weak)) bool uGUIMap::registerMarkerInfo(uGUIMap::cMarkerLandInfo* Tbl, uGUIMap::cMarkerLandInfo* regi, uGUIMap::stChkWork& chkWork, u32& registNum, u32 registMax, bool isReplace) {
    DDON_STUB("uGUIMap::registerMarkerInfo")
    return {};
}

__attribute__((weak)) MtVector3 uGUIMap::getNearPlayerPosCalc(const nMarker::cMarkerInfo* pMarker) {
    DDON_STUB("uGUIMap::getNearPlayerPosCalc")
    __builtin_unreachable();
}

u32 uGUIMap::submenuCallBack(MtObject* pDummy, MtObject* pUnit) {
    if (pUnit != nullptr) {
        cLandId* pId = static_cast<cLandId*>(pUnit);
        u32 t0 = pId->mLandId;
        mLandType = static_cast<s32>(t0);
        u32 t1 = sMarker::getInstance()->getDispFieldAreaIdFromLandId(t0);
        MT_CTSTR t2 = sMarker::getInstance()->getFieldAreaName(t1);
        if (mpObjMsgLand != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(mpObjMsgLand), t2, 0u, false);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mPos2CenterMenuOfsReq.x = 0.0f;
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mPos2CenterMenuOfsReq.y = 0.0f;
        mUpdFrmQstInfo = 0.0f;
        mUpdFrmLMInfo = 0.0f;
        mUpdFrmPatchInfo = 0.0f;
        mUpdFrmNpcClsInfo = 0.0f;
        mUpdFrmEMInfo = 0.0f;
        mUpdFrmOMInfo = 0.0f;
    }
    return 0;
}

__attribute__((weak)) void uGUIMap::changeSubMenuDispState() {
    DDON_STUB("uGUIMap::changeSubMenuDispState")
    /* stub */
}

MtObject* uGUIMap::MyDTI::newInstance() const {
    return new (16u) uGUIMap;
}

const MtDTI& uGUIMap::cLandId::getDTI() const {
    return uGUIMap::cLandId::DTI;
}

MtObject* uGUIMap::cLandId::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cLandId;
}

const MtDTI& uGUIMap::cMarker::getDTI() const {
    return uGUIMap::cMarker::DTI;
}

uGUIMap::cMarker::~cMarker() {
}

__attribute__((weak)) void uGUIMap::cMarker::setMarkerPos(f32 fZoomRate, f32 fRot, MtFloat2 wh, MtFloat4 rect) {
    DDON_STUB("uGUIMap::cMarker::setMarkerPos")
    /* stub */
}

__attribute__((weak)) MtObject* uGUIMap::cMarker::MyDTI::newInstance() const {
    DDON_STUB("uGUIMap::cMarker::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIMap::cMarkerUpdInfo::getDTI() const {
    return uGUIMap::cMarkerUpdInfo::DTI;
}

uGUIMap::cMarkerUpdInfo::~cMarkerUpdInfo() {
}

MtObject* uGUIMap::cMarkerUpdInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cMarkerUpdInfo;
}

const MtDTI& uGUIMap::cMarkerLandInfo::getDTI() const {
    return uGUIMap::cMarkerLandInfo::DTI;
}

uGUIMap::cMarkerLandInfo::~cMarkerLandInfo() {
}

MtObject* uGUIMap::cMarkerLandInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cMarkerLandInfo;
}

const MtDTI& uGUIMap::cPointerCursor::getDTI() const {
    return uGUIMap::cPointerCursor::DTI;
}

uGUIMap::cPointerCursor::~cPointerCursor() {
}

__attribute__((weak)) void uGUIMap::cPointerCursor::execPadCursorCtrl(s32 type, f32 rot, f32 scale) {
    DDON_STUB("uGUIMap::cPointerCursor::execPadCursorCtrl")
    /* stub */
}

__attribute__((weak)) void uGUIMap::cPointerCursor::execMouseCursorCtrl(s32 type, f32 rot, f32 scale) {
    DDON_STUB("uGUIMap::cPointerCursor::execMouseCursorCtrl")
    /* stub */
}

MtObject* uGUIMap::cPointerCursor::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cPointerCursor;
}

const MtDTI& uGUIMap::cQuestMarkerData::getDTI() const {
    return uGUIMap::cQuestMarkerData::DTI;
}

MtObject* uGUIMap::cQuestMarkerData::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cQuestMarkerData;
}

inline uGUIMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMap::MyDTI uGUIMap::DTI("uGUIMap", &::uGUIBase::DTI, 14192ul, 0u, 0u);

inline uGUIMap::cLandId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMap::cLandId::MyDTI uGUIMap::cLandId::DTI("uGUIMap::cLandId", &::MtObject::DTI, 16ul, 0u, 0u);

inline uGUIMap::cMarker::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMap::cMarker::MyDTI uGUIMap::cMarker::DTI("uGUIMap::cMarker", &::MtObject::DTI, 496ul, 0u, 0u);

inline uGUIMap::cPointerCursor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMap::cPointerCursor::MyDTI uGUIMap::cPointerCursor::DTI("uGUIMap::cPointerCursor", &::MtObject::DTI, 280ul, 0u, 0u);

inline uGUIMap::cMarkerUpdInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMap::cMarkerUpdInfo::MyDTI uGUIMap::cMarkerUpdInfo::DTI("uGUIMap::cMarkerUpdInfo", &::MtObject::DTI, 64ul, 0u, 0u);

inline uGUIMap::cMarkerLandInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMap::cMarkerLandInfo::MyDTI uGUIMap::cMarkerLandInfo::DTI("uGUIMap::cMarkerLandInfo", &::MtObject::DTI, 64ul, 0u, 0u);

inline uGUIMap::cQuestMarkerData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMap::cQuestMarkerData::MyDTI uGUIMap::cQuestMarkerData::DTI("uGUIMap::cQuestMarkerData", &::MtObject::DTI, 40ul, 0u, 0u);

template MtTypedArray<uGUIMap::cLandId>::~MtTypedArray();

template MtTypedArray<uGUIMap::cMarker>::~MtTypedArray();

