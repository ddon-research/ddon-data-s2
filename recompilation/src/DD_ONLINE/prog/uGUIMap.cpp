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

namespace {
static const MtColor DIFFERENT_FLOOR_COLOR(0x80ffffff);
}

MtObject* uGUIMap::MyDTI::newInstance() const {
    return new (16u) uGUIMap;
}

void* uGUIMap::operator new(size_t sz, u32 align) {
    return uGUIMap::getAllocator()->memAlloc(sz, align, uGUIMap::DTI.getID());
}

MtObject* uGUIMap::cLandId::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cLandId;
}

MtObject* uGUIMap::cMarker::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cMarker;
}

MtObject* uGUIMap::cPointerCursor::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cPointerCursor;
}

MtObject* uGUIMap::cMarkerUpdInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cMarkerUpdInfo;
}

MtObject* uGUIMap::cMarkerLandInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cMarkerLandInfo;
}

MtObject* uGUIMap::cQuestMarkerData::MyDTI::newInstance() const {
    return new (16u) uGUIMap::cQuestMarkerData;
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

__attribute__((weak)) void uGUIMap::setupCommon() {
    DDON_STUB("uGUIMap::setupCommon")
    /* stub */
}

u32 uGUIMap::evCtrlEnd(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMap::evCtrlChgAlpha(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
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

u32 uGUIMap::evCtrlMapTypeMove(cControl::Message* msg) {
    if (msg != nullptr) {
        mCtrlTabType = static_cast<u32>(msg->current);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
        setInputEvent(71u);
    }
    return 0;
}

u32 uGUIMap::evCtrlSubmenu(cControl::Message* msg) {
    if (msg != nullptr) {
        setInputEvent(72u);
    }
    return 0;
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

void uGUIMap::changeSubMenuDispState() {
    u32 landNum = sGame::getInstance()->getLandNum();
    u32 enableLandNum = 0;
    for (u32 i = 0; i < landNum; i++) {
        u32 landId = sGame::getInstance()->getLandIdFromIdx(i);
        if (sGame::getInstance()->isEnteredLand(landId)) {
            enableLandNum++;
        }
    }
    mIsEnableLandSubMenu = (enableLandNum >= 2) && static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isFieldMap();
    cGUIUtility::setVisible(mpInstBtnMenu, mIsEnableLandSubMenu);
    cGUIUtility::setVisible(mpInstMsgLand, mIsEnableLandSubMenu);
    if (mpCtrlSubMenu != nullptr) {
        if (!mIsEnableLandSubMenu) {
            mpCtrlSubMenu->orCtrlF(8);
        } else {
            mpCtrlSubMenu->clrCtrlF(8);
        }
        if (mIsEnableLandSubMenu) {
            mpCtrlSubMenu->clrCtrlF(16);
        } else {
            mpCtrlSubMenu->orCtrlF(16);
        }
    }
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

void uGUIMap::setupMarker() {
    mMarker.deleteAll(true);
    for (u32 i = 0; i < MARKER_MAX; i++) {
        if (i == MARKER_PLAYER) {
            createMarker(cMarker::TYPE_PLAYER, -1);
        } else if (i < MARKER_PARTY_END) {
            createMarker(cMarker::TYPE_PARTY, i - MARKER_PARTY_START);
        } else if (i < MARKER_SUBPARTY_END) {
            createMarker(cMarker::TYPE_SUBPARTY, -1);
        } else if (i < MARKER_ENEMY_END) {
            createMarker(cMarker::TYPE_ENEMY, -1);
        } else if (i < MARKER_OM_END) {
            createMarker(cMarker::TYPE_OM, -1);
        } else if (i < MARKER_NPCCLASS_END) {
            createMarker(cMarker::TYPE_NPCCLASS, -1);
        } else if (i < MARKER_LM_END) {
            createMarker(cMarker::TYPE_LM, -1);
        } else if (i < MARKER_LMLOBBY_END) {
            createMarker(cMarker::TYPE_LMLOBBY, i - MARKER_LMLOBBY_START);
        } else if (i < MARKER_QUESTINFO_END) {
            createMarker(cMarker::TYPE_QUESTINFO, -1);
        } else if (i < MARKER_SIGNAL_END) {
            createMarker(cMarker::TYPE_SIGNAL, -1);
        } else if (i < MARKER_USER_END) {
            createMarker(cMarker::TYPE_USER, i - MARKER_USER_START);
        } else if (i < MARKER_DEBUG_END) {
            createMarker(cMarker::TYPE_DEBUG, -1);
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

u32 uGUIMap::evCtrlZoomMove(cControl::Message* msg) {
    if (mpCtrlZoom != nullptr) {
        if (mpCtrlZoom->isDiifPos()) {
            s32 sItemNum = mpCtrlZoom->getItemNum() - 1;
            if (sItemNum != 0) {
                f32 fRate = static_cast<f32>(mpCtrlZoom->getCurrentPos()) / static_cast<f32>(sItemNum) + 1.0f;
                if (fRate > 2.0f) {
                    fRate = 2.0f;
                }
                if (fRate < 1.0f) {
                    fRate = 1.0f;
                }
                mZoomRateWork = fRate;
                mZoomRateCount = 2;
                static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setMapZoomRate(mZoomRateWork);
                clearPrimTexture(true);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(12);
            }
        }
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

void uGUIMap::execBaseElement() {
    if (mpInstNullBase == nullptr) {
        return;
    }
    if (mpInstNull_map == nullptr) {
        return;
    }
    if (mpInstMask == nullptr) {
        return;
    }
    if (mpInstNull_ofst == nullptr) {
        return;
    }
    if (mpObjField == nullptr) {
        return;
    }
    
    MtFloat2 size(static_cast<f32>(mpInstMask->getSize().w), static_cast<f32>(mpInstMask->getSize().h));
    mpObjField->setSize(size);
    if (mpObjBack != nullptr) {
        mpObjBack->setSize(size);
    }
    if (mpObjBackCollision != nullptr) {
        mpObjBackCollision->setSize(size);
    }
    
    nGUI::ALIGNMENT alignment = static_cast<nGUI::ALIGNMENT>(getInstNull()->getAlignment());
    MtVector2 vPosNull = getAlignmentPosition(alignment);
    
    mpInstNull_ofst->setPositionX(
        (vPosNull.x / mpInstNullBase->getScaleX())
        + (static_cast<f32>(sRender::getInstance()->mScreenSize.w) * -0.5f / mpInstNullBase->getScaleX())
        + static_cast<cGUIInstNull*>(mpInstNull_map)->getPosition().x
        + mpInstMask->getPosition().x
        + (mpObjField->getSize().x * 0.5f)
        + mpInstNullBase->getPositionX());
    
    mpInstNull_ofst->setPositionY(
        (vPosNull.y / getInstNull()->getScaleY())
        + (static_cast<f32>(sRender::getInstance()->mScreenSize.h) * -0.5f / getInstNull()->getScaleY())
        + static_cast<cGUIInstNull*>(mpInstNull_map)->getPosition().y
        + mpInstMask->getPosition().y
        + (mpObjField->getSize().y * 0.5f)
        + getInstNull()->getPositionY());
    
    mpInstNull_ofst->setRotationZ(-mRot * (180.0f / 3.14159265f));
}

__attribute__((weak)) void uGUIMap::execPrimInstance() {
    DDON_STUB("uGUIMap::execPrimInstance")
    /* stub */
}

__attribute__((weak)) void uGUIMap::execMarker() {
    DDON_STUB("uGUIMap::execMarker")
    /* stub */
}

void uGUIMap::execPointerCursor() {
    if (mPointerCursor.mpInstPointer == nullptr || mPointerCursor.mpInstPointer->getDTI() != cGUIInstAnimation::DTI) {
        return;
    }
    if (mPointerCursor.mpInstFocusQuest == nullptr || mPointerCursor.mpInstFocusQuest->getDTI() != cGUIInstNull::DTI) {
        return;
    }
    if (mPointerCursor.mpObjMsgFocusQstNull == nullptr || mPointerCursor.mpObjMsgFocusQstTitle == nullptr || mPointerCursor.mpObjMsgFocusQstBtn == nullptr || mpInstMask == nullptr) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isFollowPlPos() && !static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isStayPlPos()) {
        MtVector2 fPosMapCenter(mpInstMask->getPosition().x + mpInstMask->getSize().w * 0.5f, mpInstMask->getPosition().y + mpInstMask->getSize().h * 0.5f);
        mPointerCursor.mPos = fPosMapCenter;
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setPos2CenterMenuOfsReq(MtVector2(0.0f, 0.0f));
    }
    mPointerCursor.mMove = MtVector2(0.0f, 0.0f);
    if (mPointerCursor.mIsVisible) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.setAnmTypeReq(sGUIExt::cMousePointer::ANMTYPE_HIDE, 1);
    }
    mPointerCursor.mIsVisible = false;
    mPointerCursor.mpInstFocusQuest->setVisible(false);
    if (mpSubMenu != nullptr) {
        return;
    }
    if (mOpenSubMenu) {
        mOpenSubMenu = false;
        mLandIdParam.deleteAll(true);
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isCtrlMap()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setFollowPlPos(false);
        s32 mapType = cPointerCursor::MENU_MAP;
        if (getDTI() == uGUIMapMini::DTI) {
            mapType = cPointerCursor::MINI_MAP;
        }
        if (isEnableControlExecution()) {
            mPointerCursor.execPadCursorCtrl(mapType, mRot, getScaleForDefaultResolution(1.0f));
        } else {
            mPointerCursor.movingDispMapPos(mRot, MtVector2(0.0f, 0.0f));
        }
        mPointerCursor.mpInstPointer->setVisible(mPointerCursor.mIsVisible);
        if (mPointerCursor.mIsVisible) {
            static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.setAnmTypeReq(sGUIExt::cMousePointer::ANMTYPE_HIDE, 1);
        }
        updateFocusMarker();
        updateDelFreeMarker();
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setFollowPlPos(mCtrlType != CTRLTYPE_AREAMASTER);
        mPointerCursor.mpInstPointer->setVisible(false);
    }
    static_cast<cGUIInstAnimation*>(mPointerCursor.mpInstPointer)->setPositionX(mPointerCursor.mPos.x);
    static_cast<cGUIInstAnimation*>(mPointerCursor.mpInstPointer)->setPositionY(mPointerCursor.mPos.y);
    if (mpInstStayPlPos != nullptr) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isStayPlPos()) {
            mpInstStayPlPos->setVisible(true);
            mpInstStayPlPos->setPositionX(mpInstMask->getSize().w * -0.5f);
            mpInstStayPlPos->setPositionY(mpInstMask->getSize().h * 0.5f);
        } else {
            mpInstStayPlPos->setVisible(false);
        }
    }
}

void uGUIMap::updateWait() {
    moveUpdate();
    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
    updateDisp();
}

void uGUIMap::moveUpdate() {
    cGUIFloorManager* pfloorMng = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorManager();
    mNowGroupNo = pfloorMng ? pfloorMng->getHitFloorGroupNo() : cGUIFloorManager::DISABLE_GROUP;
    
    if (mZoomRateCount != 0) {
        mZoomRateCount--;
        if (mZoomRateCount == 0) {
            mZoomRate = mZoomRateWork;
            clearPrimTexture(true);
        }
    }
    
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getFocusMap() != this) {
        if (!mSetDefaultTexture) {
            for (u32 i = 0; i != 16; i++) {
                if (mTblPrim[i].mpObjTex == nullptr) {
                    continue;
                }
                setPrimAlpha(i, 0);
                mTblPrim[i].mpObjTex->setReferenceTexture(nullptr);
                mSetDefaultTexture = true;
            }
        }
        setDraw(false);
    } else {
        setDraw(true);
        mSetDefaultTexture = false;
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setMapZoomRate(mZoomRateWork);
        changeSubMenuDispState();
        if (mpInstMask != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setMapWindowSize(
                MtFloat2(static_cast<f32>(mpInstMask->getSize().w),
                         static_cast<f32>(mpInstMask->getSize().h)));
        }
        if (mpInstNull_map != nullptr) {
            cGUIInstNull* pNull = static_cast<cGUIInstNull*>(mpInstNull_map);
            static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setMapWindowPos(
                MtFloat2(pNull->getPositionX(), pNull->getPositionY()));
        }
    }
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

void uGUIMap::moveEvent() {
    switch (getInputEvent()) {
        case 66:
            evSetFreeMarker();
            break;
        case 67:
            evChangeFreeMarker();
            break;
        case 68:
            evDirectLink();
            break;
        case 69:
            evEnd();
            break;
        case 70:
            evChgAlpha();
            break;
        case 71:
            evMapTypeMove();
            break;
        case 72:
            evSubMenu();
            break;
    }
}

void uGUIMap::evSetFreeMarker() {
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    if (pContext == nullptr || !pContext->isSync(false)) {
        return;
    }
    MtVector3 vPos(0.0f);
    getPointerRealPos(vPos);
    u32 idx = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getEditFreeMarkerIdx();
    cContextInterface::setPosFreeMarker(pContext, vPos, idx);
    s32 sStageNo = 0;
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isFieldMap()) {
        sStageNo = getStageNoFromLandType(mLandType);
    } else {
        sStageNo = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage();
        if (sStageNo == 0) {
            if (static_cast<aStage*>(sArea::getInstance()->getArea(2)) != nullptr) {
                sStageNo = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo();
            }
        }
    }
    cContextInterface::setStageNoFreeMarker(pContext, sStageNo, idx);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isFieldMap()) {
        cContextInterface::setGroupNoFreeMarker(pContext, -1, idx);
    } else {
        cContextInterface::setGroupNoFreeMarker(pContext, mNowGroupNo, idx);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.reqSendReservFreeMarkerIdx(idx);
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.reqSendFreeMarker();
    mDelCntFreeMarker = 0.0f;
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(18);
}

void uGUIMap::evChangeFreeMarker() {
    MtString str;
    str.format("%d", static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mEditFreeMarkerIdx + 1);
    setObjectMessage(mpObjMsgMarkerNumber, str.ptr(), 0u, false);
}

void uGUIMap::evDirectLink() {
    if (mPointerCursor.mFocusMarkerId == static_cast<u32>(-1) || mPointerCursor.mFocusMarkerId >= mMarker.length()) {
        return;
    }
    uGUIMap::cMarker* pMarker = mMarker.at(mPointerCursor.mFocusMarkerId);
    if (pMarker == nullptr) {
        return;
    }
    if (pMarker->mSdlId == 0) {
        return;
    }
    uGUIBase* pGUIMenu = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(&uGUIQuestList::DTI);
    if (pGUIMenu != nullptr) {
        static_cast<uGUIQuestList*>(pGUIMenu)->setScheduleId(pMarker->mSdlId, sQuestManagerExt::getInstance()->getActiveQuestDispType() == 1);
        pGUIMenu->setEndType(0);
    }
}

void uGUIMap::evSubMenu() {
    if (mpSubMenu != nullptr) {
        mpSubMenu->exitGUI();
    }
    mpSubMenu = nullptr;
    mLandIdParam.deleteAll(true);
    mpSubMenu = createPopCmd01(false);
    if (mpSubMenu == nullptr) {
        return;
    }
    MtVector2 pos = cGUIUtility::getScreenPos(mpInstNullSubmenu);
    u32 landNum = sGame::getInstance()->getLandNum();
    if (landNum == 0) {
        return;
    }
    u32 enableLandNum = 0;
    for (u32 i = 0; i < landNum; i++) {
        u32 landId = sGame::getInstance()->getLandIdFromIdx(i);
        cLandId* pId = new (16u) cLandId(landId);
        mLandIdParam.add(pId);
        if (sGame::getInstance()->isEnteredLand(landId)) {
            u32 fieldAreaId = sMarker::getInstance()->getDispFieldAreaIdFromLandId(landId);
            mpSubMenu->addItem(this, sMarker::getInstance()->getFieldAreaName(fieldAreaId), &uGUIMap::submenuCallBack, pId, uGUIPopBase::MODE_DEFAULT, -1);
            if (static_cast<u32>(mLandType) == landId) {
                mpSubMenu->setReserveCursorIndex(static_cast<s32>(enableLandNum));
            }
            enableLandNum++;
        }
    }
    s32 addNum = static_cast<s32>(enableLandNum) - 2;
    pos.y -= static_cast<f32>(addNum * mOffsetSubmenu);
    MtVector3 menuPos(pos.x, pos.y, 0.0f);
    mpSubMenu->setPosReserve(menuPos);
    mOpenSubMenu = true;
}

void uGUIMap::evEnd() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMap::updateExit);
}

void uGUIMap::clearUpdFrm() {
    mUpdFrmQstInfo = 0.0f;
    mUpdFrmLMInfo = 0.0f;
    mUpdFrmPatchInfo = 0.0f;
    mUpdFrmNpcClsInfo = 0.0f;
    mUpdFrmEMInfo = 0.0f;
    mUpdFrmOMInfo = 0.0f;
}

__attribute__((weak)) bool uGUIMap::isMouseOverMenuMap() {
    DDON_STUB("uGUIMap::isMouseOverMenuMap")
    return {};
}

void uGUIMap::getPointerRealPos(MtVector3& pos) {
    MtVector2 vPos2CenterMenuOfsReq = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getPos2CenterMenuOfsReq();
    MtVector3 vPos = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getPosCenter() +
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getRealPos(vPos2CenterMenuOfsReq, 1.0f, mRot) +
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getRealPos(mPointerCursor.mMove, mZoomRate, mRot);
    pos = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isFieldMap() ? sWorldOffset::getInstance()->getRealPos(vPos) : vPos;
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

s32 uGUIMap::getLandTypeFromStageNo(s32 stageNo) {
    return static_cast<s32>(sGame::getInstance()->getLandIdFromStage(stageNo));
}

void uGUIMap::createMarker(u32 uType, s32 sId) {
    if (mMarker.length() >= MARKER_MAX) {
        return;
    }
    uGUIMap::cMarker* pMarker = new (16u) cMarker();
    if (pMarker == nullptr) {
        return;
    }
    pMarker->mType = uType;
    pMarker->mId = sId;
    switch (uType) {
    case cMarker::TYPE_PLAYER:
    case cMarker::TYPE_PARTY:
        pMarker->mFlg |= cMarker::FLG_DISPWFIELD | cMarker::FLG_DISPTGT;
        pMarker->setUseF(cMarker::USEF_INST_T | cMarker::USEF_INST_C | cMarker::USEF_INST_B);
        break;
    case cMarker::TYPE_SUBPARTY:
        pMarker->setUseF(cMarker::USEF_INST_C);
        break;
    case cMarker::TYPE_ENEMY:
        pMarker->setUseF(cMarker::USEF_INST_C | cMarker::USEF_INST_B);
        break;
    case cMarker::TYPE_OM:
        pMarker->setUseF(cMarker::USEF_INST_T | cMarker::USEF_INST_C);
        break;
    case cMarker::TYPE_NPCCLASS:
        pMarker->setUseF(cMarker::USEF_INST_C | cMarker::USEF_INST_N);
        break;
    case cMarker::TYPE_LM:
        pMarker->mFlg |= cMarker::FLG_DISPWFIELD;
        pMarker->setUseF(cMarker::USEF_INST_C | cMarker::USEF_INST_N);
        break;
    case cMarker::TYPE_LMLOBBY:
        pMarker->mFlg |= cMarker::FLG_DISPTGT;
        pMarker->setUseF(cMarker::USEF_INST_N);
        break;
    case cMarker::TYPE_QUESTINFO:
        pMarker->mFlg |= cMarker::FLG_SNAPPC | cMarker::FLG_DISPTGT;
        pMarker->setUseF(cMarker::USEF_INST_B | cMarker::USEF_INST_Q);
        break;
    case cMarker::TYPE_SIGNAL:
        pMarker->setUseF(cMarker::USEF_INST_T);
        break;
    case cMarker::TYPE_USER:
        pMarker->mFlg |= cMarker::FLG_DISPWFIELD | cMarker::FLG_DISPTGT;
        pMarker->setUseF(cMarker::USEF_INST_C | cMarker::USEF_INST_B);
        break;
    case cMarker::TYPE_DEBUG:
        pMarker->mFlg |= cMarker::FLG_DISPWFIELD | cMarker::FLG_DISPTGT;
        pMarker->setUseF(cMarker::USEF_INST_T | cMarker::USEF_INST_C | cMarker::USEF_INST_B | cMarker::USEF_INST_Q | cMarker::USEF_INST_N);
        break;
    default:
        break;
    }
    u32 tblPrio[cMarker::TYPE_MAX] = {
        cMarker::PRIO_PL, cMarker::PRIO_PT, cMarker::PRIO_SUBPT,
        cMarker::PRIO_EM, cMarker::PRIO_OM, cMarker::PRIO_NPCCLASS,
        cMarker::PRIO_LM, cMarker::PRIO_LMLOBBY, cMarker::PRIO_QST,
        cMarker::PRIO_SIGNAL, cMarker::PRIO_USERMARKER, cMarker::PRIO_NONE,
    };
    if (uType != cMarker::TYPE_USER) {
        pMarker->mPrio = tblPrio[uType];
    } else {
        pMarker->mPrio = tblPrio[uType] + sId;
    }
    mMarker.add(pMarker);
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

void uGUIMap::updateNpcAttendMarkerInfo(uGUIMap::stAttendInfo* info, u32& dispMax) {
    for (u32 i = 0; i < sNpcManager::getInstance()->mRefArray.mLength; i++) {
        if ((static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mMapType != 0 && !static_cast<sAreaExt*>(sArea::getInstance())->isField()) || mCtrlType == 2) {
            break;
        }
        uNpc* pNpc = sNpcManager::getInstance()->getUnit<uNpc>(i);
        if (pNpc != nullptr) {
            if (pNpc->isDispMiniMap()) {
                info->mNpcIdx[dispMax] = i;
                dispMax++;
                if (dispMax >= 4) {
                    break;
                }
            }
        }
    }
}

void uGUIMap::updateEmMarkerInfo() {
    if (!isUpdateMarkerInfoOnField()) {
        mUpdCntEMInfo = 0;
        mUpdFrmEMInfo = 20.0f;
        memset(mTblEMInfo, 0, sizeof(mTblEMInfo));
        return;
    }
    mUpdFrmEMInfo -= sMain::getInstance()->getDeltaTime();
    if (mUpdFrmEMInfo > 0.0f) {
        return;
    }
    mUpdFrmEMInfo = 20.0f;
    mUpdCntEMInfo = 0;
    memset(mTblEMInfo, 0, sizeof(mTblEMInfo));
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isLoadingFloor()) {
        return;
    }
    stChkWork chkWork;
    for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
        uDDOModel* pModel = sEnemyManager::getInstance()->getUnit<uDDOModel>(i);
        if (pModel == nullptr || !pModel->isEnable()) {
            continue;
        }
        if (!pModel->isEnemy() && !pModel->isHumanEnemy()) {
            continue;
        }
        uCharacter* pEnemy = static_cast<uCharacter*>(pModel);
        if (pEnemy->isDead()) {
            continue;
        }
        if (pModel->isEnemy()) {
            if (static_cast<uEnemy*>(pEnemy)->getEnemyMode() == nEnemy::ENEMY_MODE_NPC) {
                continue;
            }
        }
        MtVector3 v3PosEm = pEnemy->getWorldPos();
        MtVector2 vDist = calcDistFromCenter(v3PosEm);
        if (vDist.length() > mDistMarkerInfo) {
            continue;
        }
        s32 groupNo = cGUIFloorManager::DISABLE_GROUP;
        if (!isBelongDisplayFloor(v3PosEm, groupNo, false)) {
            continue;
        }
        if (!isBelongDisplayGroup(mNowGroupNo, groupNo)) {
            continue;
        }
        cMarkerUpdInfo info;
        info.mEnable = true;
        info.mIdx = i;
        info.mGroupNo = pModel->getLayoutId().mGroup;
        info.mQuestId = pModel->getQuestId();
        info.mDist = vDist;
        info.mpUnit = pModel;
        registerMarkerInfo(mTblEMInfo, &info, chkWork, mUpdCntEMInfo, EMMARKERDISP_MAX, true);
    }
}

void uGUIMap::updateOmMarkerInfo() {
    if (!isUpdateMarkerInfoOnField()) {
        mUpdCntOMInfo = 0;
        mUpdFrmOMInfo = 24.0f;
        memset(mTblOMInfo, 0, sizeof(mTblOMInfo));
        return;
    }
    mUpdFrmOMInfo -= sMain::getInstance()->getDeltaTime();
    if (!(mUpdFrmOMInfo > 0.0f)) {
        mUpdFrmOMInfo = 24.0f;
        mUpdCntOMInfo = 0;
        memset(mTblOMInfo, 0, sizeof(mTblOMInfo));
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isLoadingFloor()) {
            stChkWork chkWork;
            for (u32 i = 0; i < sOmManager::getInstance()->mRefOmCtrlArray.length(); i++) {
                registerOM(i, OM_CTRL_REFERENCE, chkWork);
            }
            u32 length = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMarkerSaveArrayLength();
            for (u32 i = 0; i < length; i++) {
                registerOM(i, OM_SAVE_REFERENCE, chkWork);
            }
        }
    }
}

void uGUIMap::updatepPatchInfo() {
    if (!isUpdateMarkerInfoOnField()) {
        mUpdFrmPatchInfo = 28.0f;
        memset(mTblPrimMask, 0, sizeof(mTblPrimMask));
        return;
    }
    mUpdFrmPatchInfo -= sMain::getInstance()->getDeltaTime();
    if (mUpdFrmPatchInfo > 0.0f) {
        return;
    }
    mUpdFrmPatchInfo = 28.0f;
    mUpdCntPatchInfo = 0;
    memset(mTblPrimMask, 0, sizeof(mTblPrimMask));
    for (u32 i = 0; i < sOmManager::getInstance()->mRefOmCtrlArray.length(); i++) {
        u32 uIcon = sOmManager::getInstance()->getOmMapIcon(i);
        if (uIcon != 39) {
            continue;
        }
        MtVector3 pos(0.0f);
        MtVector3 rot(0.0f);
        MtVector3 scale(0.0f);
        sOmManager::getInstance()->getOmMapErase(i, pos, rot, scale);
        MtVector3 v3PosOm(pos);
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isFieldMap()) {
            s32 groupNo = cGUIFloorManager::DISABLE_GROUP;
            if (!isBelongDisplayFloor(v3PosOm, groupNo, false)) {
                v3PosOm.y += scale.y;
                if (!isBelongDisplayFloor(v3PosOm, groupNo, false)) {
                    continue;
                }
            }
        }
        if (mUpdCntPatchInfo < PRIM_MASK_MAX) {
            mTblPrimMask[mUpdCntPatchInfo].mIdx = i;
            mTblPrimMask[mUpdCntPatchInfo].mPos = pos;
            mTblPrimMask[mUpdCntPatchInfo].mScale = scale * 0.06f;
            mTblPrimMask[mUpdCntPatchInfo].mRot = -rot;
            mTblPrimMask[mUpdCntPatchInfo].mIsEnable = true;
            mUpdCntPatchInfo++;
        }
    }
}

void uGUIMap::updateNpcClassMarkerInfo() {
    if (!isUpdateMarkerInfoOnField()) {
        mUpdCntNpcClsInfo = 0;
        mUpdFrmNpcClsInfo = 26.0f;
        memset(mTblNpcClsInfo, 0, sizeof(mTblNpcClsInfo));
        return;
    }
    mUpdFrmNpcClsInfo -= sMain::getInstance()->getDeltaTime();
    if (mUpdFrmNpcClsInfo > 0.0f) {
        return;
    }
    mUpdFrmNpcClsInfo = 26.0f;
    mUpdCntNpcClsInfo = 0;
    memset(mTblNpcClsInfo, 0, sizeof(mTblNpcClsInfo));
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isLoadingFloor()) {
        return;
    }
    stChkWork chkWork;
    for (u32 i = 0; i < sControlManager::getInstance()->getUnitNum(); i++) {
        uControl* pCtrl = sControlManager::getInstance()->getUnitDirect(i);
        if (pCtrl == nullptr || !pCtrl->isEnable()) {
            continue;
        }
        if (!pCtrl->isNpc()) {
            continue;
        }
        uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl->cast(uControlNpc::DTI));
        if (pCtrlNpc == nullptr) {
            continue;
        }
        MT_CTSTR pClassName = pCtrlNpc->getClassName();
        if (pClassName[0] == '\0') {
            continue;
        }
        MtVector3 v3PosNpcClass = pCtrlNpc->mContextInterface.getNetPos();
        MtVector2 vDist = calcDistFromCenter(v3PosNpcClass);
        if (vDist.length() > mDistMarkerInfo) {
            continue;
        }
        s32 groupNo = cGUIFloorManager::DISABLE_GROUP;
        if (!isBelongDisplayFloor(v3PosNpcClass, groupNo, false)) {
            continue;
        }
        if (!isBelongDisplayGroup(mNowGroupNo, groupNo)) {
            continue;
        }
        cMarkerUpdInfo info;
        info.mEnable = true;
        info.mIdx = i;
        info.mDist = vDist;
        registerMarkerInfo(mTblNpcClsInfo, &info, chkWork, mUpdCntNpcClsInfo, NPCCLASSMARKERDISP_MAX, true);
    }
}

__attribute__((weak)) void uGUIMap::updateQuestMarkerInfo() {
    DDON_STUB("uGUIMap::updateQuestMarkerInfo")
    /* stub */
}

void uGUIMap::updateLandMarkerInfo() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isFieldMap()) {
        mUpdCntLMInfo = 0;
        mUpdFrmLMInfo = 16.0f;
        memset(mTblLMInfo, 0, sizeof(mTblLMInfo));
        return;
    }
    
    mUpdFrmLMInfo -= sMain::getInstance()->getDeltaTime();
    if (mUpdFrmLMInfo > 0.0f) {
        return;
    }
    mUpdFrmLMInfo = 16.0f;
    
    mUpdCntLMInfo = 0;
    memset(mTblLMInfo, 0, sizeof(mTblLMInfo));
    
    stChkWork chkWork;
    u32 dataIdx = 0;
    sGUIExt::cMap::cMapGrid* pGrid = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getGrid(dataIdx);
    while (pGrid != nullptr) {
        rFieldMapData* pFmd = pGrid->mpFmd;
        if (pFmd != nullptr) {
            u32 dataNum = pFmd->getDataNum();
            for (u32 i = 0; i < dataNum; i++) {
                rFieldMapData::Data* pData = pFmd->getData(i);
                if (pData == nullptr) {
                    continue;
                }
                if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapType() == sGUIExt::cMap::MAPTYPE_WFIELD) {
                    if (!pData->mDispWideMap) {
                        continue;
                    }
                }
                if (pData->mQuestId != 0) {
                    if (!sQuestManagerExt::getInstance()->isClearedQuest(nQuest::QUEST_ID(pData->mQuestId))) {
                        continue;
                    }
                }
                MtVector3 v3PosLM = sWorldOffset::getInstance()->getOffsetPos(pData->mWorldPos);
                MtVector2 vDist = calcDistFromCenter(v3PosLM);
                if (vDist.length() > mDistMarkerInfo) {
                    continue;
                }
                cMarkerLandInfo info;
                info.mWorldPos = pData->mWorldPos;
                info.mDist = vDist;
                info.mType = pData->mType;
                info.mSpotMessId = pData->mSpotMessId;
                info.mMessId = pData->mMessId;
                registerMarkerInfo(mTblLMInfo, &info, chkWork, mUpdCntLMInfo, 26, true);
            }
        }
        pGrid = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getGrid(++dataIdx);
    }
}

MtVector3 uGUIMap::getNearPlayerPosCalc(const nMarker::cMarkerInfo* pMarker) {
    MtVector3 vPos(MtVector3::Zero);
    f32 fDistLast = -1.0f;
    u32 uLen = pMarker->getPosList().length();
    for (u32 j = 0; j < uLen; j++) {
        f32 fDist = (sWorldOffset::getInstance()->getRealPos(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getPosCenter()) - *pMarker->getPosList()[j]).length();
        if (fDistLast < 0.0f || fDistLast > fDist) {
            fDistLast = fDist;
            vPos = *pMarker->getPosList()[j];
        }
    }
    return vPos;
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

void uGUIMap::execPrimitiveMask(MtFloat2 wh, MtFloat4 rect) {
    for (u32 i = 0; i < 20; i++) {
        bool enable = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapType() != sGUIExt::cMap::MAPTYPE_TGTSTG && mTblPrimMask[i].mIsEnable;
        if (enable && mpObjPrimMaskPoly[i]) {
            mpObjPrimMaskPoly[i]->setVisible(true);
            MtVector3 inPos = sWorldOffset::getInstance()->getOffsetPos(mTblPrimMask[i].mPos);
            MtVector4 outPos = getObjMarkerPos(inPos, mRot, 0.0f, 0.0f, wh, rect);
            mpObjPrimMaskPoly[i]->setSize(MtFloat2(mTblPrimMask[i].mScale.x * mZoomRate, mTblPrimMask[i].mScale.z * mZoomRate));
            mpObjPrimMaskPoly[i]->setRotationZ(mTblPrimMask[i].mRot.y * 57.2957764f);
            mpObjPrimMaskPoly[i]->setPosition(outPos);
        } else if (mpObjPrimMaskPoly[i]) {
            mpObjPrimMaskPoly[i]->setVisible(false);
        }
    }
}

void uGUIMap::cPointerCursor::execPadCursorCtrl(s32 type, f32 rot, f32 scale) {
    const u8 act_plt_type = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType;
    if (act_plt_type != 0) {
        execMouseCursorCtrl(type, rot, scale);
        return;
    }
    f32 fAddX = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoRx();
    f32 fAddY = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoRy();
    cCharacterData* pData = sGame::getInstance()->getCharData();
    if (pData->getOptionData().mIsMapHRev) {
        fAddX = -fAddX;
    }
    if (pData->getOptionData().mIsMapVRev) {
        fAddY = -fAddY;
    }
    if (fabsf(fAddX) < 0.2f) {
        fAddX = 0.0f;
    }
    if (fabsf(fAddY) < 0.2f) {
        fAddY = 0.0f;
    }
    if (type == 1 && static_cast<sInputManager*>(sInputManager::getInstance())->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_UI_MAP_CURSOR_SPEEDUP, 0) != 0) {
        fAddX *= 2.0f;
        fAddY *= 2.0f;
    }
    if (type == 0 && static_cast<sInputManager*>(sInputManager::getInstance())->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_UI_MINIMAP, 0) == 0) {
        fAddX = 0.0f;
        fAddY = 0.0f;
    }
    fAddX *= sMain::getInstance()->getDeltaTime();
    fAddY *= sMain::getInstance()->getDeltaTime();
    bool mouseAct = true;
    if (type != 0) {
        mouseAct = false;
    }
    if (fAddX == 0.0f && fAddY == 0.0f) {
        execMouseCursorCtrl(type, rot, scale);
        return;
    }
    mPos += MtVector2(fAddX * mSpd, -(fAddY * mSpd));
    MtVector2 vMoveClamp = fitingCursorInFrame();
    movingDispMapPos(rot, vMoveClamp);
    if (mouseAct) {
        f32 minX = sRender::getInstance()->getScreenSize().w + static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowPos().x * scale - static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mMapWndwSize.x * scale;
        f32 minY = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowPos().y * scale;
        f32 maxX = minX + static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mMapWndwSize.x * scale;
        sMouse::TYPE MouseType = static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType();
        sMouse::getInstance()->setPosition(MtPoint(maxX + mPos.x * scale, minY + mPos.y * scale), sMouse::TYPE_DEFAULT);
    } else {
        MtFloat2 winPos;
        winPos.x = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowPos().x * scale;
        winPos.y = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowPos().y * scale;
        MtFloat2 cusorPos;
        cusorPos.x = mPos.x * scale;
        cusorPos.y = mPos.y * scale;
        sMouse::getInstance()->setPosition(MtPoint(cusorPos.x + winPos.x, cusorPos.y + winPos.y), sMouse::TYPE_DEFAULT);
    }
    mIsVisible = true;
}

void uGUIMap::updateFocusMarker() {
    if (mPointerCursor.mFocusMarkerId == static_cast<u32>(-1) || mPointerCursor.mFocusMarkerId >= mMarker.length()) {
        return;
    }
    cMarker* pMarker = mMarker.at(mPointerCursor.mFocusMarkerId);
    if (pMarker == nullptr) {
        return;
    }
    
    mPointerCursor.mpInstFocusQuest->setVisible(true);
    static_cast<cGUIInstNull*>(mPointerCursor.mpInstFocusQuest)->setPosition(MtVector4(mPointerCursor.mPosFocusInfo.x, mPointerCursor.mPosFocusInfo.y, 0.0f, 0.0f));
    
    if (pMarker->mSdlId == 0) {
        return;
    }
    
    bool bDirectLinkOk = false;
    if ((mFuncF & FNCF_MENUDISABLE) == 0) {
        bDirectLinkOk = sQuestManagerExt::getInstance()->isOrderQuest(nQuest::SCHEDULE_ID(pMarker->mSdlId));
        if (bDirectLinkOk) {
            bool isContents = nQuest::isContents(sQuestManagerExt::getInstance()->getQuestType(nQuest::SCHEDULE_ID(pMarker->mSdlId)));
            if (isContents) {
                bDirectLinkOk = false;
            }
        }
    }
    
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isMenuUIF(sGUIExt::MENUIF_DEAD)) {
        bDirectLinkOk = false;
    }
    
    nGUIExt::StringKeyCustomIconTag pMsgBtnIcon;
    if (bDirectLinkOk) {
        const nKeyCustom::KB_CUSTOM key_custom = (getDTI() == uGUIMapMini::DTI) ? nKeyCustom::KEY_CUSTOM_UI_START : nKeyCustom::KEY_CUSTOM_UI_DECIDE;
        cGUIUtility::getIconTag(pMsgBtnIcon, key_custom, cGUIUtility::ICON_TAG_OUT_TYPE_ALL, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
    }
    
    setObjectMessage(mPointerCursor.mpObjMsgFocusQstBtn, pMsgBtnIcon, 0, false);
    
    MtString str;
    if (sQuestManagerExt::getInstance()->getQuestBaseLevel(nQuest::SCHEDULE_ID(pMarker->mSdlId)) == 0) {
        str.format(sQuestManagerExt::getInstance()->getQuestName(sQuestManagerExt::getInstance()->getQuestId(nQuest::SCHEDULE_ID(pMarker->mSdlId))));
    } else {
        str.format(
            "%s%d %s",
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21),
            sQuestManagerExt::getInstance()->getQuestBaseLevel(nQuest::SCHEDULE_ID(pMarker->mSdlId)),
            sQuestManagerExt::getInstance()->getQuestName(sQuestManagerExt::getInstance()->getQuestId(nQuest::SCHEDULE_ID(pMarker->mSdlId)))
        );
    }
    
    setObjectMessage(mPointerCursor.mpObjMsgFocusQstTitle, str, 0, false);
    
    MtSize sizeBtn(static_cast<s32>(mPointerCursor.mpObjMsgFocusQstBtn->mMsgWidth), mQuestGuideHeight);
    MtSize sizeMsg(static_cast<s32>(mPointerCursor.mpObjMsgFocusQstTitle->mMsgWidth), mQuestGuideHeight);
    s32 sWndwW = sizeBtn.w + sizeMsg.w + 8;
    s32 sPosX = (sizeBtn.w - sizeMsg.w - 8) / 2;
    mPointerCursor.mpObjMsgFocusQstNull->setPositionX(static_cast<f32>(sPosX));
    mPointerCursor.mWindow.setWindowSize(uGUIBase::cAdjustableWindow::CELL_CC, MtSize(sWndwW, sizeBtn.h), MtFloat2::Zero, uGUIBase::cAdjustableWindow::CELL_CC);
}

void uGUIMap::updateDelFreeMarker() {
    if (isEnableControlExecution()) {
        if (sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_UI_MAP_FREEMARKER, 0)) {
            cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
            if (pContext != nullptr && pContext->isSync(false)) {
                mDelCntFreeMarker += sMain::getInstance()->getDeltaTime();
                if (mDelCntFreeMarker >= 30.0f) {
                    u32 idx = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getEditFreeMarkerIdx();
                    cContextInterface::setPosFreeMarker(pContext, MtVector3(0.0f, 0.0f, 0.0f), idx);
                    cContextInterface::setStageNoFreeMarker(pContext, 0, idx);
                    cContextInterface::setGroupNoFreeMarker(pContext, -1, idx);
                    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.reqSendReservFreeMarkerIdx(idx);
                    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.reqSendFreeMarker();
                }
                return;
            }
        }
    }
    mDelCntFreeMarker = 0.0f;
}

void uGUIMap::execPosition() {
    updateDispMapPos(false);
}

__attribute__((weak)) void uGUIMap::updateDispMapPos(bool bForce) {
    DDON_STUB("uGUIMap::updateDispMapPos")
    /* stub */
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

void uGUIMap::execBtnGuaid() {
    if (mIsEnableLandSubMenu) {
        mBtnGuide.setDispBit(63u);
    } else {
        mBtnGuide.setDispBit(31u);
    }
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
}

bool uGUIMap::registerMarkerInfo(uGUIMap::cMarkerLandInfo* Tbl, uGUIMap::cMarkerLandInfo* regi, uGUIMap::stChkWork& chkWork, u32& registNum, u32 registMax, bool isReplace) {
    f32 length = regi->mDist.length();
    
    if (registNum < registMax) {
        Tbl[registNum] = *regi;
        if (length > chkWork.mDist) {
            chkWork.mIdx = registNum;
            chkWork.mDist = length;
        }
        registNum++;
        return true;
    }
    
    if (isReplace) {
        if (chkWork.mDist > length) {
            Tbl[chkWork.mIdx] = *regi;
            chkWork.mDist = length;
            for (u32 j = 0; j < registMax; j++) {
                length = Tbl[j].mDist.length();
                if (length > chkWork.mDist) {
                    chkWork.mIdx = j;
                    chkWork.mDist = length;
                }
            }
            return true;
        }
    }
    
    return false;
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

__attribute__((weak)) void uGUIMap::registerOM(u32 index, uGUIMap::OM_REFERENCE_TYPE type, uGUIMap::stChkWork& checkWork) {
    DDON_STUB("uGUIMap::registerOM")
    /* stub */
}

uGUIMap::cMarker::~cMarker() {
}

void uGUIMap::cMarker::setMarkerPos(f32 fZoomRate, f32 fRot, MtFloat2 wh, MtFloat4 rect) {
    if (!mpInstNull) {
        return;
    }
    
    MtVector2 vPosMapPM = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapPos(mPos + mPosOfs, fZoomRate, fRot, false);
    vPosMapPM.x -= rect.x + wh.x * 0.5f;
    vPosMapPM.y -= rect.y + wh.y * 0.5f;
    vPosMapPM -= static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mPos2CenterMenuOfs * fZoomRate;
    vPosMapPM += nDDOMath::calcRotateVec2(mPos2Ofs, fRot);
    
    if (mDispClamp > -99999.0f && wh.x != 0.0f && wh.y != 0.0f) {
        MtVector2 vPosMapPMRotation = (fRot == 0.0f) ? vPosMapPM : nDDOMath::calcRotateVec2(vPosMapPM, -fRot);
    
        if (vPosMapPMRotation.x != 0.0f || vPosMapPMRotation.y != 0.0f) {
            f32 fLLimitScr = wh.x * -0.5f;
            f32 fRLimitScr = wh.x * 0.5f;
            f32 fTLimitScr = wh.y * -0.5f;
            f32 fBLimitScr = wh.y * 0.5f;
            f32 fLLimitChk = fLLimitScr + mDispClamp;
            f32 fRLimitChk = fRLimitScr - mDispClamp;
            f32 fTLimitChk = fTLimitScr + mDispClamp;
            f32 fBLimitChk = fBLimitScr - mDispClamp;
            MtVector2 vPosMapPMRotationBase;
            vPosMapPMRotationBase = vPosMapPMRotation;
    
            if (fLLimitChk > vPosMapPMRotationBase.x) {
                vPosMapPMRotation.x = fLLimitScr + mDispClampInside;
            } else if (vPosMapPMRotationBase.x > fRLimitChk) {
                vPosMapPMRotation.x = fRLimitScr - mDispClampInside;
            }
    
            bool bClamped = false;
            f32 fRate;
            if (vPosMapPMRotation.x != vPosMapPMRotationBase.x) {
                fRate = vPosMapPMRotation.x / vPosMapPMRotationBase.x;
                vPosMapPMRotation.y = fRate * vPosMapPMRotationBase.y;
                fTLimitChk = fTLimitScr + mDispClampInside;
                fBLimitChk = fBLimitScr - mDispClampInside;
                bClamped = true;
            }
            vPosMapPMRotationBase = vPosMapPMRotation;
    
            if (fTLimitChk > vPosMapPMRotationBase.y) {
                vPosMapPMRotation.y = fTLimitScr + mDispClampInside;
            } else if (vPosMapPMRotationBase.y > fBLimitChk) {
                vPosMapPMRotation.y = fBLimitScr - mDispClampInside;
            }
    
            if (vPosMapPMRotation.y != vPosMapPMRotationBase.y) {
                fRate = vPosMapPMRotation.y / vPosMapPMRotationBase.y;
                vPosMapPMRotation.x = fRate * vPosMapPMRotationBase.x;
                bClamped = true;
            }
    
            f32 fLen = vPosMapPMRotation.length();
            vPosMapPM = nDDOMath::calcRotateVec2(vPosMapPMRotation, fRot);
            vPosMapPM = vPosMapPM.normalize();
            vPosMapPM *= fLen;
    
            if (bClamped && mType != TYPE_SIGNAL) {
                f32 fRotToCenter = nDDOMath::getAngleFromVector(MtVector3(vPosMapPM.x, 0.0f, vPosMapPM.y));
                mRotU = fRotToCenter * -57.2957764f;
                mFixFrameU = FIXUF_BALLOON;
                if (mFlg & FLG_NONE_BOTTOM) {
                    clrDispF(DISPF_INST_B);
                } else {
                    orDispF(DISPF_INST_B);
                }
            }
        }
    }
    
    if (mpInstName && mpObjName && mpObjName->isVisible()) {
        MtVector2 vPosName = nDDOMath::calcRotateVec2(MtVector2(0.0f, 24.0f), fRot);
        mpInstName->setPosition(MtVector4(vPosName.x, vPosName.y, 0.0f, 0.0f));
    }
    
    mpInstNull->setPosition(MtVector4(vPosMapPM.x, vPosMapPM.y, 0.0f, 0.0f));
}

uGUIMap::cPointerCursor::~cPointerCursor() {
}

void uGUIMap::cPointerCursor::execMouseCursorCtrl(s32 type, f32 rot, f32 scale) {
    MtRect rect;
    MtPoint nowPos = mPosMouse;
    mPosMouse = sMouse::getInstance()->getPosition(static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType());
    nowPos -= mPosMouse;
    bool isDrag = false;
    if (type == MINI_MAP) {
        f32 minX = sRender::getInstance()->getScreenSize().w + static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowPos().x * scale - static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowSize().x * scale;
        f32 minY = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowPos().y * scale;
        f32 maxX = minX + static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowSize().x * scale;
        sMouse::TYPE MouseType = static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType();
        MtPoint posMouse = sMouse::getInstance()->getPosition(MouseType);
        mPos.x = (posMouse.x - maxX) / scale;
        mPos.y = (posMouse.y - minY) / scale;
        mIsVisible = true;
    } else {
        mIsVisible = false;
        sMouse::TYPE MouseType = static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType();
        MtPoint posMouse = sMouse::getInstance()->getPosition(MouseType);
        MtFloat2 winPos = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowPos();
        winPos.x *= scale;
        winPos.y *= scale;
        MtFloat2 winSize = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapWindowSize();
        winSize.x *= scale;
        winSize.y *= scale;
        f32 pmX = posMouse.x;
        if (pmX != 0.0f) { pmX /= scale; }
        f32 wpX = winPos.x;
        if (wpX != 0.0f) { wpX /= scale; }
        f32 pmY = posMouse.y;
        if (pmY != 0.0f) { pmY /= scale; }
        f32 wpY = winPos.y;
        if (wpY != 0.0f) { wpY /= scale; }
        MtFloat2 Pointer(pmX - wpX, pmY - wpY);
        f32 minX = winPos.x - winSize.x * 0.5f;
        f32 minY = winPos.y - winSize.y * 0.5f + 10.0f;
        f32 maxX = minX + winSize.x + 1.0f;
        f32 maxY = minY + winSize.y + 20.0f + 1.0f;
        if (static_cast<sMouseExt*>(sMouse::getInstance())->getOn(MouseType) & sMouseExt::BUTTON_EX_L) {
            if (posMouse.x >= static_cast<s32>(minX) && posMouse.x <= static_cast<s32>(maxX) && posMouse.y >= static_cast<s32>(minY) && posMouse.y <= static_cast<s32>(maxY)) {
                if (static_cast<sMouseExt*>(sMouse::getInstance())->getTrigger(MouseType) & sMouseExt::BUTTON_EX_L) {
                    isDrag = true;
                    mIsVisible = true;
                }
            }
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isDragMap()) {
                mPos.x = Pointer.x;
                mPos.y = Pointer.y;
                mIsVisible = true;
            }
        } else if (posMouse.x >= static_cast<s32>(minX) && posMouse.x <= static_cast<s32>(maxX) && posMouse.y >= static_cast<s32>(minY) && posMouse.y <= static_cast<s32>(maxY)) {
            mPos.x = Pointer.x;
            mPos.y = Pointer.y;
            mIsVisible = true;
        }
    }
    MtVector2 vMoveClamp = fitingCursorInFrame();
    if (type == MENU_MAP) {
        vMoveClamp.x = 0.0f;
        vMoveClamp.y = 0.0f;
    }
    if (static_cast<sMouseExt*>(sMouse::getInstance())->getOn(static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType()) & sMouseExt::BUTTON_EX_L) {
        if (type == MENU_MAP) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isDragMap()) {
                vMoveClamp.x = nowPos.x;
                vMoveClamp.y = nowPos.y;
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setDragMap(true);
            vMoveClamp.x = nowPos.x;
            vMoveClamp.y = nowPos.y;
        }
    } else if (static_cast<sMouseExt*>(sMouse::getInstance())->getRelease(static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType()) & sMouseExt::BUTTON_EX_L) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setDragMap(false);
        vMoveClamp.x = 0.0f;
        vMoveClamp.y = 0.0f;
    } else if (type == MINI_MAP) {
        if (vMoveClamp.x > 13.0f) { vMoveClamp.x = 13.0f; } else if (vMoveClamp.x < -13.0f) { vMoveClamp.x = -13.0f; }
        if (vMoveClamp.y > 13.0f) { vMoveClamp.y = 13.0f; } else if (vMoveClamp.y < -13.0f) { vMoveClamp.y = -13.0f; }
    }
    if (isDrag) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setDragMap(true);
    }
    if (type == MINI_MAP) {
        cGUIUtility::setSequenceId(static_cast<cGUIInstAnimation*>(mpInstPointer), (static_cast<sMouseExt*>(sMouse::getInstance())->getOn(static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType()) & sMouseExt::BUTTON_EX_L) ? 4 : 1, false);
    } else {
        cGUIUtility::setSequenceId(static_cast<cGUIInstAnimation*>(mpInstPointer), static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isDragMap() ? 4 : 1, false);
    }
    movingDispMapPos(rot, vMoveClamp);
}

uGUIMap::cMarkerUpdInfo::~cMarkerUpdInfo() {
}

uGUIMap::cMarkerLandInfo::~cMarkerLandInfo() {
}

const MtDTI& uGUIMap::cMarkerUpdInfo::getDTI() const {
    return uGUIMap::cMarkerUpdInfo::DTI;
}

const MtDTI& uGUIMap::cMarkerLandInfo::getDTI() const {
    return uGUIMap::cMarkerLandInfo::DTI;
}

const MtDTI& uGUIMap::cPointerCursor::getDTI() const {
    return uGUIMap::cPointerCursor::DTI;
}

const MtDTI& uGUIMap::getDTI() const {
    return uGUIMap::DTI;
}

const MtDTI& uGUIMap::cMarker::getDTI() const {
    return uGUIMap::cMarker::DTI;
}

const MtDTI& uGUIMap::cLandId::getDTI() const {
    return uGUIMap::cLandId::DTI;
}

const MtDTI& uGUIMap::cQuestMarkerData::getDTI() const {
    return uGUIMap::cQuestMarkerData::DTI;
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

template MtTypedArray<uGUIMap::cMarker>::~MtTypedArray();

template MtTypedArray<uGUIMap::cLandId>::~MtTypedArray();

