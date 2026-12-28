// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uCharacterEdit.h"
#include "Protocol/PacketData/Character.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cCharacterData.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cDelegate.h"
#include "cEditChargeInfoUpdator.h"
#include "cEditParam.h"
#include "cEfcHandle.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "../../XFramework/cResource.h"
#include "cStageEpvCtrl.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "nCharacterData.h"
#include "nCharacterEdit.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "rCharacterEditCameraParam.h"
#include "rCharacterEditPresetPalette.h"
#include "rCharacterEditTexturePalette.h"
#include "rEditStageParam.h"
#include "rEffectProvider.h"
#include "rEquipPreset.h"
#include "rEquipPresetPalette.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rMotionList.h"
#include "rMotionParam.h"
#include "../../XFramework/rScheduler.h"
#include "rSndPitchLimit.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundReverb.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "rWeatherEffectParam.h"
#include "rWeatherInfo.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sDialogBase.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sKeyboard.h"
#include "sLightExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sMouse.h"
#include "sMouseExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "sWeatherManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEditSaveLoadFlow.h"
#include "../../XFramework/uFreeCamera.h"
#include "uGUIBase.h"
#include "uGUICharaEditPartsWrap.h"
#include "uGUICharacterEdit.h"
#include "uGUICharacterEditPopCard.h"
#include "uGUIGPShop.h"
#include "uGUIJobSelect.h"
#include "uGUISystemMsg.h"
#include "uGUIsMenuBase.h"
#include "uMockUpModel.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uScheduler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 reqPLTbl[7] = {
    3,
    13,
    23,
    33,
    53,
    63,
    73,
};

static const u32 reqPawnTbl[3] = {
    1,
    15,
    30,
};

static const stJobEquipData equip_tbl[10] = {
    {62, 73, 986, 997, 520, 546, 598, 572, 1012, 516, 0},
    {98, 0, 983, 997, 638, 664, 497, 687, 514, 516, 0},
    {72, 0, 983, 997, 638, 664, 497, 687, 514, 516, 0},
    {80, 0, 499, 999, 455, 460, 811, 792, 1011, 516, 0},
    {87, 91, 986, 997, 841, 867, 919, 894, 1012, 516, 0},
    {105, 0, 499, 999, 455, 460, 811, 792, 1017, 516, 0},
    {119, 0, 986, 997, 520, 546, 598, 572, 1012, 516, 0},
    {112, 0, 499, 999, 455, 460, 811, 792, 1011, 516, 0},
    {126, 0, 986, 997, 841, 867, 919, 894, 1012, 516, 0},
    {0, 0, 983, 997, 638, 664, 497, 687, 514, 516, 0},
};

alignas(4) unsigned char uCharacterEditBase_ActListMale_bytes[24] __asm__("_ZN18uCharacterEditBase11ActListMaleE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00};

alignas(4) unsigned char uCharacterEditBase_ActListFemale_bytes[24] __asm__("_ZN18uCharacterEditBase13ActListFemaleE") = {0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00};

MtObject* cEditParamList::MyDTI::newInstance() const {
    return new (16u) cEditParamList;
}

MtObject* uCharacterEditBase::MyDTI::newInstance() const {
    return nullptr;
}

uCharacterEditBase::uCharacterEditBase() {
    mActNo = 0;
    mActNoMax = 0;
    mNeedTimeIdx = 0u;
    mOldTimeIdx = 0u;
    mOldStageIdx = 0;
    mTimeIdx = 0u;
    mStageIdx = 0;
    mNeedStageIdx = 0;
    mProc = 0u;
    mFrameTimer = 0;
    mCameraLength = 10000.0f;
    mBodyPreset = -1;
    mNeedBodyPreset = -1;
    mIsCoordinateOriginal = false;
    mIsNeedCoordinateOriginal = false;
    mCoordinateTagID = 0u;
    mNeedCoordinateTagID = 0u;
    mIsEquipHead = true;
    mIsNeedEquipHead = true;
    mIsComplete = false;
    mFaceAnimeNo = 101;
    mCamRimitY = 40.0f;
    mJobNo = nHuman::JOB_ID_NONE;
    mpEffectHandle = nullptr;
    mDisableCameraMove = false;
    mIsEnd = false;
    mExit = EXIT_TYPE_NONE;
    mArcTicketEditCommon = sArchiveManager::INVALID_TICKET;
    mArcTicketStage = sArchiveManager::INVALID_TICKET;
    mWait = 0.0f;
    mStageType = 0u;
    mpModel = nullptr;
    mpCamera = nullptr;
    mpEditStageParam = nullptr;
    mpEffectProv = nullptr;
    mpWeatherStage = nullptr;
    mpWeatherParam = nullptr;
    mpGmdDialog = nullptr;
    mpSndPitchLimit = nullptr;
    mpEditRes = new (16u) rCharacterEdit();
    mpSndReqEdit = nullptr;
    mpCharacterEdit = nullptr;
    mpOmListSchl = nullptr;
    mpLightSchl = nullptr;
    mpFilterSchl = nullptr;
    mpModelSchl = nullptr;
    mMode = MODE_LOAD_ARC;
    mCamPosNear = MtVector3(0.0f, 100.0f, 200.0f);
    mCamPosFar = MtVector3(0.0f, 100.0f, 500.0f);
    mCamPosRate = 0.4f;
    mCamRotX = 0.0f;
    mCamRotY = 0.0f;
    mConThisId = 0u;
    mVoiceReqNoOld = 0;
    mVoiceReqNo = 0;
    mpActTable = ActListMale;
    mIsProcInit = true;
    mRno3 = 0;
}

uCharacterEditBase::~uCharacterEditBase() {
    this->uCharacterEditBase::release();
}

bool uCharacterEditBase::moveLoadArc() {
    mDisableCameraMove = true;
    switch (mProc) {
        case 0:
        {
            TICKET t0 = sArchiveManager::getInstance()->IssueTicket();
            mArcTicketEditCommon = t0;
            sArchiveManager* t1 = sArchiveManager::getInstance();
            t1->addTagEx(t0, rArchiveListArray::convTagId("character_edit_select"));
            sArchiveManager::getInstance()->attestationTicket(mArcTicketEditCommon);
            mProc = 1;
            return false;
        }
        case 1:
        {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicketEditCommon)) {
                mProc = 2;
                return false;
            } else {
                return false;
            }
            break;
        }
        case 2:
        {
            if ((mpEditStageParam = static_cast<rEditStageParam*>(sArchiveManager::getInstance()->createRes("character_edit_select", "RES_ID_STG_PARAM", 1u, false))) != nullptr) {
                applyStageType();
                mpEditStageParam->getStageList(mStageType, mStageList);
                mArcTicketStage = sArchiveManager::getInstance()->IssueTicket();
                ARC_TAGID t2 = mpEditStageParam->getStageArcTagId(mStageType, static_cast<u32>(mStageIdx));
                sArchiveManager::getInstance()->addTagEx(mArcTicketStage, t2);
                sArchiveManager::getInstance()->attestationTicket(mArcTicketStage);
                mProc = 3;
                return false;
            } else {
                mProc = 3;
                return false;
            }
            break;
        }
        case 3:
        {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicketStage)) {
                mProc = 4;
                return false;
            } else {
                return false;
            }
            break;
        }
        case 4:
        {
            return sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicketStage);
        }
        default:
        {
            return false;
        }
    }
}

__attribute__((weak)) void uCharacterEditBase::moveLoadUnit() {
    DDON_STUB("uCharacterEditBase::moveLoadUnit")
    /* stub */
}

void uCharacterEdit::callbackSetupVoice() {
    if (mProc == MOVE_MAIN_LOOP_EDIT && mpGUIEdit->getProc() == uGUICharacterEdit::PR_SUB) {
        s32 vpos = mpGUIEdit->getVPos(0);
        if (vpos == nCharacterEdit::CATE_VOICE || vpos == nCharacterEdit::CATE_PERSONAL) {
            if (mIsVoiceCallReq) {
                switch (mEdit) {
                case nGUIExt::CHARA_EDIT_PLAYER:
                case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER: {
                    rSoundRequest* pVoiceRes = mpCharacterEdit->getVoiceRes();
                    if (pVoiceRes != nullptr) {
                        mConThisId = static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pVoiceRes, reqPLTbl[mVoiceReqNo], reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
                        sSound::getInstance()->setSePitchRel(pVoiceRes, reqPLTbl[mVoiceReqNo], mConThisId, getEditParam()->mVoicePitch / 2, true);
                    }
                    mVoiceReqNoOld = mVoiceReqNo;
                    mVoiceReqNo++;
                    if (mVoiceReqNo >= sizeof(reqPLTbl) / sizeof(reqPLTbl[0])) {
                        mVoiceReqNo = 0;
                    }
                    break;
                }
                case nGUIExt::CHARA_EDIT_PAWN:
                case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN: {
                    rSoundStreamRequest* pVoiceStreamRes = mpCharacterEdit->getVoiceStreamRes();
                    if (pVoiceStreamRes != nullptr) {
                        mConThisId = static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pVoiceStreamRes, reqPawnTbl[mVoiceReqNo], reinterpret_cast<uintptr>(this), nullptr, nullptr);
                        sSound::getInstance()->setStreamPitchRel(pVoiceStreamRes, reqPawnTbl[mVoiceReqNo], mConThisId, getEditParam()->mVoicePitch / 2, true);
                    }
                    mVoiceReqNoOld = mVoiceReqNo;
                    mVoiceReqNo++;
                    if (mVoiceReqNo >= sizeof(reqPawnTbl) / sizeof(reqPawnTbl[0])) {
                        mVoiceReqNo = 0;
                    }
                    break;
                }
                default:
                    break;
                }
                mIsVoiceCallReq = false;
            }
        }
    }
}

__attribute__((weak)) void uCharacterEditBase::setScrScheduler(s32 scr_idx, s32 time_idx) {
    DDON_STUB("uCharacterEditBase::setScrScheduler")
    /* stub */
}

u32 uCharacterEditBase::getStageListNum() {
    if (mpEditStageParam != nullptr) {
        return mpEditStageParam->getStageListNum(mStageType);
    } else {
        return 0;
    }
}

u32 uCharacterEditBase::getStageListNo(u32 idx) {
    if (mpEditStageParam != nullptr) {
        return static_cast<u32>(mpEditStageParam->getStageListNo(mStageType, idx));
    } else {
        return 0;
    }
}

bool uCharacterEditBase::isStageChangeTime(u32 idx) const {
    if ((mStageList.mpArray[idx] != nullptr) && static_cast<rEditStageParam::Info*>(mStageList.mpArray[idx])->isChangeTime()) {
        return true;
    }
    return false;
}

void uCharacterEditBase::setAction(u32 ActNo, bool init) {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    mpModel->getActMgrPtr()->setAction(ActNo, false, init, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

void uCharacterEditBase::setFaceAnime(s32 idx, bool force) {
    if (mpModel == nullptr) {
        return;
    }
    bool isSameIdx = mpModel->getMotionNo(MOT_BLEND1) == idx;
    bool isMotionEnd = mpModel->isMotionEnd(MOT_BLEND1);
    if (isSameIdx && !force && !isMotionEnd) {
        return;
    }
    mpModel->setMotionEx(MOT_BLEND1, idx, -1.0f, 0.0f, 1.0f, 4);
}

void uCharacterEditBase::setup() {
    this->cUnit::setup();
    static_cast<sUnitExt*>(sUnit::getInstance())->mIsUseCommandCache = false;
    sUnit::getInstance()->mbDrawCommandCacheEnableUpdate = false;
    sResource::getInstance()->mForceVramMemory = true;
    sRender::getInstance()->setRenderDetailControl(false);
}

void uCharacterEditBase::move() {
    mIsComplete = true;
    switch (mMode) {
        case MODE_LOAD_ARC:
        {
            if (moveLoadArc()) {
                mMode = MODE_LOAD_UNIT;
                mProc = 0;
                if (mpModel != nullptr) {
                    mpModel->requestCommandCacheReset();
                }
            } else {
                if (mpModel != nullptr) {
                    mpModel->requestCommandCacheReset();
                }
            }
            break;
        }
        case MODE_LOAD_UNIT:
        {
            moveLoadUnit();
            if (mpModel != nullptr) {
                mpModel->requestCommandCacheReset();
            }
            break;
        }
        case MODE_MAIN:
        {
            moveMain();
            if (mpModel != nullptr) {
                mpModel->requestCommandCacheReset();
            }
            break;
        }
        case MODE_END:
        {
            moveEnd();
            if (mpModel != nullptr) {
                mpModel->requestCommandCacheReset();
            }
            break;
        }
        default:
        {
            if (mpModel != nullptr) {
                mpModel->requestCommandCacheReset();
            }
            break;
        }
    }
}

void uCharacterEditBase::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
    release();
    static_cast<sUnitExt*>(sUnit::getInstance())->mIsUseCommandCache = true;
    sUnit::getInstance()->mbDrawCommandCacheEnableUpdate = true;
    sResource::getInstance()->mForceVramMemory = false;
}

void uCharacterEditBase::updatePtr() {
    if (mpCamera != nullptr) {
        if (!mpCamera->isEnable()) {
            mpCamera = nullptr;
        }
    }
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpModelSchl != nullptr) {
        if (!mpModelSchl->isEnable()) {
            mpModelSchl = nullptr;
        }
    }
    if (mpFilterSchl != nullptr) {
        if (!mpFilterSchl->isEnable()) {
            mpFilterSchl = nullptr;
        }
    }
    if (mpLightSchl != nullptr) {
        if (!mpLightSchl->isEnable()) {
            mpLightSchl = nullptr;
        }
    }
    if (mpEffectHandle != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEffectHandle)) {
            mpEffectHandle->mpOwner = nullptr;
            mpEffectHandle = nullptr;
        }
    }
    mStageEpvCtrl.updatePtr();
}

void uCharacterEditBase::release() {
    if (mArcTicketEditCommon != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mArcTicketEditCommon);
        mArcTicketEditCommon = sArchiveManager::INVALID_TICKET;
    }
    if (mArcTicketStage != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mArcTicketStage);
        mArcTicketStage = sArchiveManager::INVALID_TICKET;
    }
    if (mpEditStageParam != nullptr) {
        mpEditStageParam->release();
        mpEditStageParam = nullptr;
    }
    if (mpEditRes != nullptr) {
        mpEditRes->release();
        mpEditRes = nullptr;
    }
    if (mpWeatherParam != nullptr) {
        mpWeatherParam->release();
        mpWeatherParam = nullptr;
    }
    if (mpWeatherStage != nullptr) {
        mpWeatherStage->release();
        mpWeatherStage = nullptr;
    }
    if (mpEffectProv != nullptr) {
        mpEffectProv->release();
        mpEffectProv = nullptr;
    }
    if (mpSndReqEdit != nullptr) {
        mpSndReqEdit->release();
        mpSndReqEdit = nullptr;
    }
    if (mpSndPitchLimit != nullptr) {
        mpSndPitchLimit->release();
        mpSndPitchLimit = nullptr;
    }
    if (mpGmdDialog != nullptr) {
        mpGmdDialog->release();
        mpGmdDialog = nullptr;
    }
    releaseScrScheduler();
    if (mpModel != nullptr) {
        mpModel->kill();
        mpModel = nullptr;
    }
    if (mpCamera != nullptr) {
        mpCamera->kill();
        mpCamera = nullptr;
    }
    if (sSound::getInstance() != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->stopAllStream();
        static_cast<sSoundExt*>(sSound::getInstance())->stopAllSe();
    }
    if (sWeatherManager::getInstance() != nullptr) {
        sWeatherManager::getInstance()->releaseEnvMapTexture();
    }
    if (sArea::getInstance() != nullptr && !static_cast<sAreaExt*>(sArea::getInstance())->isStage() && sLightExt::getInstance() != nullptr) {
        sLightExt::getInstance()->stageFinal();
    }
    if (sWeatherManager::getInstance() != nullptr) {
        sWeatherManager::getInstance()->endQuestWeather();
        sWeatherManager::getInstance()->clearWeatherStageUnit();
        sWeatherManager::getInstance()->releaseWeatherStageInfo();
        sWeatherManager::getInstance()->releaseWeatherParamInfoTbl();
    }
    if (sWorldOffset::getInstance() != nullptr) {
        sWorldOffset::getInstance()->clear();
    }
    if (sLightExt::getInstance() != nullptr) {
        sLightExt::getInstance()->mbIsEditRoom = false;
        sLightExt::getInstance()->setTargetModel(nullptr);
    }
    if (sRender::getInstance() != nullptr) {
        sRender::getInstance()->setRenderDetailControl(true);
    }
}

bool uCharacterEditBase::isMale() {
    if (mpModel != nullptr) {
        return mpModel->mpCharacterEdit->mpResource->mpEditParam->mBodyType == 0;
    } else {
        return true;
    }
}

MtObject* uCharacterEdit::MyDTI::newInstance() const {
    return new (16u) uCharacterEdit;
}

void* uCharacterEdit::operator new(size_t sz, u32 align) {
    return uCharacterEdit::getAllocator()->memAlloc(sz, align, uCharacterEdit::DTI.getID());
}

uCharacterEdit::uCharacterEdit() {
    mName.clearName();
    mBodyType = nCharacterEdit::MALE;
    mpGUIGoldStonShop = nullptr;
    mpGUISystemMsg = nullptr;
    mpGUICard = nullptr;
    mpGUIJob = nullptr;
    mpGUIEdit = nullptr;
    mIsProcInit = true;
    mpCompareEditParam = nullptr;
    mRno3 = 0;
    mIsChangeStage = false;
    mIsChangeTime = false;
    mLoadingTimer = 0.0f;
    mFadeWaitTimer = 0.0f;
    mUndoMax = 0;
    mUndoNowMax = 0;
    mUndoLocal = 0;
    mEdit = nGUIExt::CHARA_EDIT_PLAYER;
    static_cast<sGUIExt*>(sGUI::getInstance())->setCharacterEditUnit(this);
    mpCharData = nullptr;
    mCharaRegistRno = REGIST_ROUTINE_SETUP;
    mGoldStoneRno = GOLD_STONE_ROUTINE_SETUP;
    mSalonChargeFlag = 0u;
    mSalonPrice = 5u;
    mpEditData = nullptr;
    mpGmdDialog = nullptr;
    mIsVoiceCallReq = false;
    mSlotNo = 0;
    mOldLoginWaitNum = 0u;
    mpEquipPresetPalette = nullptr;
    mpSaveLoadFlow = nullptr;
    mShareRange = nNet::PAWN_SHARE_RANGE_INVALID;
    for (u32 i = 0; i < 17; i++) {
        mCategporyParamListArray.elems[i].setAutoDelete(true);
    }
    mIsRegistedParamList = false;
    mEditLoadRno = EDIT_LOAD_ARC_INIT;
    mArcTicketEdit = sArchiveManager::INVALID_TICKET;
    for (u32 i = 0; i < 6; i++) {
        mInitWarnCount[i] = 0u;
    }
    mIsOnceOfflineDialog = false;
    mIsDefaultUseWindowActive = true;
    mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_INIT;
    mLoginWaitTimer = sMain::getInstance()->getFps() * 5.0f;
    mPaletteNums.fill(0);
    for (u32 i = 0; i < 8; i++) {
        mPaletteParams.elems[i].setAutoDelete(true);
    }
}

uCharacterEdit::~uCharacterEdit() {
    mpCharData = nullptr;
    mpEditData = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->setCharacterEditUnit(nullptr);
    sGame::getInstance()->setIsPlayerEditNow(false);
}

void uCharacterEdit::createProperty(MtPropertyList& s) {
}

MtUI* uCharacterEdit::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uCharacterEdit::updatePtr() {
    this->uCharacterEditBase::updatePtr();
    if (mpGUIEdit != nullptr) {
        if (!mpGUIEdit->isEnable()) {
            mpGUIEdit = nullptr;
        }
    }
    if (mpGUIJob != nullptr) {
        if (!mpGUIJob->isEnable()) {
            mpGUIJob = nullptr;
        }
    }
    if (mpGUICard != nullptr) {
        if (!mpGUICard->isEnable()) {
            mpGUICard = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIGoldStonShop != nullptr) {
        if (!mpGUIGoldStonShop->isEnable()) {
            mpGUIGoldStonShop = nullptr;
        }
    }
    if (mpSaveLoadFlow != nullptr) {
        if (!mpSaveLoadFlow->isEnable()) {
            mpSaveLoadFlow = nullptr;
        }
    }
}

void uCharacterEdit::release() {
    if (mpGUIEdit != nullptr) {
        mpGUIEdit->mEndType = 0;
        mpGUIEdit->end();
    }
    mpGUIEdit = nullptr;
    if (mpGUIJob != nullptr) {
        mpGUIJob->mEndType = 0;
        mpGUIJob->end();
    }
    mpGUIJob = nullptr;
    if (mpGUICard != nullptr) {
        mpGUICard->mEndType = 0;
        mpGUICard->end();
    }
    mpGUICard = nullptr;
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
    }
    mpGUISystemMsg = nullptr;
    if (mpGUIGoldStonShop != nullptr) {
        mpGUIGoldStonShop->mEndType = 0;
        mpGUIGoldStonShop->end();
    }
    mpGUIGoldStonShop = nullptr;
    if (mpCompareEditParam != nullptr) {
        delete mpCompareEditParam;
        mpCompareEditParam = nullptr;
    }
    if (mpSaveLoadFlow != nullptr) {
        mpSaveLoadFlow->kill();
        mpSaveLoadFlow = nullptr;
    }
    if (mpEquipPresetPalette != nullptr) {
        mpEquipPresetPalette->release();
        mpEquipPresetPalette = nullptr;
    }
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicketEdit != t0) {
        sArchiveManager::getInstance()->returnTicket(mArcTicketEdit);
        mArcTicketEdit = t0;
    }
    this->uCharacterEditBase::release();
}

void uCharacterEdit::setup() {
    this->cUnit::setup();
    static_cast<sUnitExt*>(sUnit::getInstance())->mIsUseCommandCache = false;
    sUnit::getInstance()->mbDrawCommandCacheEnableUpdate = false;
    sResource::getInstance()->mForceVramMemory = true;
    sRender::getInstance()->setRenderDetailControl(false);
    if (mEdit == nGUIExt::CHARA_EDIT_PLAYER) {
        sCamera::getInstance()->mBGColor.rgba = MtColor::White.rgba;
        sGame::getInstance()->fadeOut(0.0f, 1u);
    }
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_9;
    u32 v2_0;
    for (;;) {
        if (mCategporyParamListArray.elems[i].mLength != 0) {
            v1_0 = mCategporyParamListArray.elems[i].mLength;
            i1_9 = 0;
            for (;;) {
                if (mCategporyParamListArray.elems[i].mpArray[i1_9] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mCategporyParamListArray.elems[i].mpArray[i1_9];
                    v2_0 = mCategporyParamListArray.elems[i].mLength;
                }
                if ((i1_9 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_9 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCategporyParamListArray.elems[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCategporyParamListArray.elems[i].mpArray));
        }
        mCategporyParamListArray.elems[i].mpArray = nullptr;
        mCategporyParamListArray.elems[i].mBufsiz = 0;
        mCategporyParamListArray.elems[i].mLength = 0;
        if ((i + 1u) != 17) {
            i = i + 1u;
        } else {
            break;
        }
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->reqChatNActive(true, true);
    mIsDefaultUseWindowActive = static_cast<sGUIExt*>(sGUI::getInstance())->isUseWindowActive();
    static_cast<sGUIExt*>(sGUI::getInstance())->mIsUseWindowActive = true;
}

void uCharacterEdit::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
    release();
    static_cast<sUnitExt*>(sUnit::getInstance())->mIsUseCommandCache = true;
    sUnit::getInstance()->mbDrawCommandCacheEnableUpdate = true;
    sResource::getInstance()->mForceVramMemory = false;
    static_cast<sGUIExt*>(sGUI::getInstance())->setChatForbid(false);
    if (sChat::getInstance()->checkChatOk()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setChatAlpha(1.0f);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->mIsUseWindowActive = mIsDefaultUseWindowActive;
}

bool uCharacterEdit::moveLoadArc() {
    bool t0 = this->uCharacterEditBase::moveLoadArc();
    if (mEditLoadRno != EDIT_LOAD_ARC_END) {
        if (mEditLoadRno == EDIT_LOAD_ARC_WAIT) {
            if (t0) {
                if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicketEdit)) {
                    mEditLoadRno = EDIT_LOAD_ARC_END;
                }
            }
        } else {
            if (mEditLoadRno == EDIT_LOAD_ARC_INIT) {
                TICKET t1 = sArchiveManager::getInstance()->IssueTicket();
                mArcTicketEdit = t1;
                sArchiveManager* t2 = sArchiveManager::getInstance();
                t2->addTagEx(t1, rArchiveListArray::convTagId("character_edit"));
                sArchiveManager::getInstance()->attestationTicket(mArcTicketEdit);
                mEditLoadRno = EDIT_LOAD_ARC_WAIT;
                if (mEdit != nGUIExt::CHARA_EDIT_PLAYER) {
                    sFlag::getInstance()->setFlag(6u, 12u, true, true, false);
                }
                return false;
            }
        }
        if (mEdit != nGUIExt::CHARA_EDIT_PLAYER) {
            sFlag::getInstance()->setFlag(6u, 12u, true, true, false);
        }
        return false;
    } else {
        return true;
    }
}

void uCharacterEdit::moveLoadUnit() {
    if (mProc == 0) {
        if (cGUIUtility::isSalon(mEdit)) {
            if (mpCompareEditParam != nullptr) {
                delete mpCompareEditParam;
                mpCompareEditParam = nullptr;
            }
            mpCompareEditParam = new (16u) cEditParam;
        }
        switch (mEdit) {
        case nGUIExt::CHARA_EDIT_PLAYER: {
            rEquipPresetPalette* pRes = static_cast<rEquipPresetPalette*>(sArchiveManager::getInstance()->createRes("character_edit", "RES_ID_PL_EQUIPPRESETPALETTE_EPP", 1, false));
            if (pRes != nullptr) {
                setEquipPresetPalette(pRes);
                pRes->release();
            }
            break;
        }
        case nGUIExt::CHARA_EDIT_PAWN: {
            rEquipPresetPalette* pRes = static_cast<rEquipPresetPalette*>(sArchiveManager::getInstance()->createRes("character_edit", "RES_ID_PW_EQUIPPRESETPALETTE_EPP", 1, false));
            if (pRes != nullptr) {
                setEquipPresetPalette(pRes);
                pRes->release();
            }
            break;
        }
        case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER:
        case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN: {
            rEquipPresetPalette* pRes = static_cast<rEquipPresetPalette*>(sArchiveManager::getInstance()->createRes("character_edit", "RES_ID_SALON_EQUIPPRESETPALETTE_EPP", 1, false));
            if (pRes != nullptr) {
                setEquipPresetPalette(pRes);
                pRes->release();
            }
            break;
        }
        default:
            break;
        }
        loadPaletteNum();
        initEdit(true);
    }
    uCharacterEditBase::moveLoadUnit();
}

void uCharacterEdit::loadPaletteNum() {
    MtString palette_name;
    palette_name.format("RES_ID_%s_HAIR_EDT_MOD_PAL", "PL");
    applyPaletteNum<rCharacterEditModelPalette>(nCharacterEdit::PALETTE_HAIR, palette_name);
    palette_name.format("RES_ID_%s_BEARD_EDT_MOD_PAL", "PL");
    applyPaletteNum<rCharacterEditModelPalette>(nCharacterEdit::PALETTE_BEARD, palette_name);
    applyPaletteNum<rCharacterEditTexturePalette>(nCharacterEdit::PALETTE_EYEBROW, "RES_ID_EYEBROW_EDT_TEX_PAL");
    palette_name.format("RES_ID_%s_MAKEUP_EDT_TEX_PAL", "PL");
    applyPaletteNum<rCharacterEditTexturePalette>(nCharacterEdit::PALETTE_MAKE, palette_name);
    palette_name.format("RES_ID_%s_SCAR_EDT_TEX_PAL", "PL");
    applyPaletteNum<rCharacterEditTexturePalette>(nCharacterEdit::PALETTE_SCAR, palette_name);
    applyPaletteNum<rCharacterEditPresetPalette>(nCharacterEdit::PALETTE_EYE, "RES_ID_PRESET_EYE_EDT_PSET_PAL");
    applyPaletteNum<rCharacterEditPresetPalette>(nCharacterEdit::PALETTE_NOSE, "RES_ID_PRESET_NOSE_EDT_PSET_PAL");
    applyPaletteNum<rCharacterEditPresetPalette>(nCharacterEdit::PALETTE_MOUSE, "RES_ID_PRESET_MOUTH_EDT_PSET_PAL");
}

void uCharacterEdit::initEdit(bool isAction) {
    cEditParam* pEditParam = getEditParam();
    if (pEditParam == nullptr) {
        return;
    }
    switch (mEdit) {
        case nGUIExt::CHARA_EDIT_PLAYER:
    case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER:
        pEditParam->mUnitType = cEditParam::UNIT_TYPE_PL;
        pEditParam->mFlag = cEditParam::FLAG_ARISEN_SCAR;
        break;
    case nGUIExt::CHARA_EDIT_PAWN:
        pEditParam->mFlag &= ~cEditParam::FLAG_PAWN_SCAR;
        pEditParam->mUnitType = cEditParam::UNIT_TYPE_PAWN;
        break;
    case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN:
        pEditParam->mFlag &= ~cEditParam::FLAG_PAWN_SCAR;
        pEditParam->mUnitType = cEditParam::UNIT_TYPE_PAWN;
        break;
    default:
        pEditParam->mFlag &= ~cEditParam::FLAG_PAWN_SCAR;
        pEditParam->mUnitType = cEditParam::UNIT_TYPE_PAWN;
        break;
    }
    if (cGUIUtility::isSalon(mEdit)) {
        if (mPalorParam.mpEditParam != nullptr) {
            copyEditParam(mPalorParam.mpEditParam);
            setModel(isAction);
        }
    } else {
        mNeedBodyPreset = getDefaultPresetNo();
        changeBodyPreset();
        changeDefaultVoice();
    }
}

void uCharacterEdit::moveMain() {
    if (isOffline()) {
        if (sGame::getInstance()->isPlayerEditNow() && !mIsOnceOfflineDialog) {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                if (!sDialogBase::getInstance()->mIsReqReturnLauncher && !sDialogBase::getInstance()->mIsReqReturnTitle) {
                    mIsOnceOfflineDialog = true;
                    sDialogBase::getInstance()->request(nDialog::MSG_NO_NET_ERR_SUPPLEMENTARY_EXPLANATION, nDialog::DLOG_TYPE_OK, nDialog::DLOG_ATTR_NETWORK_ERROR, nDialog::DLOG_PRIO_HIGH, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
                }
            }
        }
    }
    
    mStageEpvCtrl.move();
    
    switch (mProc) {
        case MOVE_MAIN_INIT:
            switch (mEdit) {
                case nGUIExt::CHARA_EDIT_PLAYER:
                    setProc(MOVE_MAIN_SETUP);
                    break;
                case nGUIExt::CHARA_EDIT_PAWN:
                    setProc(MOVE_MAIN_CHAGE_INFO_INIT);
                    break;
                case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER:
                case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN:
                    setProc(MOVE_MAIN_CHAGE_INFO_INIT);
                    break;
                default:
                    break;
            }
            break;
    
        case MOVE_MAIN_CHAGE_INFO_INIT:
            mEditChargeInfoUpdator.init();
            setProc(MOVE_MAIN_CHAGE_INFO_MOVE);
            break;
    
        case MOVE_MAIN_CHAGE_INFO_MOVE:
            mEditChargeInfoUpdator.move();
            if (mEditChargeInfoUpdator.isEnd()) {
                setProc(MOVE_MAIN_CHAGE_INFO_FINAL);
            }
            break;
    
        case MOVE_MAIN_CHAGE_INFO_FINAL: {
            cEditChargeInfoUpdator::RESULT_TYPE result = mEditChargeInfoUpdator.getResultType();
            switch (result) {
                case cEditChargeInfoUpdator::RESULT_OK:
                    setProc(MOVE_MAIN_EDIT_PRICE_REQ);
                    break;
                case cEditChargeInfoUpdator::RESULT_ERROR:
                    setProc(MOVE_MAIN_ERROR);
                    break;
                default:
                    setProc(MOVE_MAIN_ERROR);
                    break;
            }
            mEditChargeInfoUpdator.final();
            break;
        }
    
        case MOVE_MAIN_EDIT_PRICE_REQ:
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEditSalonInfoReq();
            setProc(MOVE_MAIN_EDIT_PRICE_WAIT);
    
        case MOVE_MAIN_EDIT_PRICE_WAIT: {
            sNetworkExt::NET_STAT status = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GP_EDIT_GET_GP_PRICE_REQ);
            switch (status) {
                case sNetworkExt::NET_STAT_SUCCESS: {
                    const cEditSalonInfo& info = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEditSalonParam();
                    mSalonPrice = info.mEditPrice;
                    setProc(MOVE_MAIN_SETUP);
                    break;
                }
                case sNetworkExt::NET_STAT_ERROR:
                    setProc(MOVE_MAIN_EDIT_PRICE_ERROR);
                    break;
                case sNetworkExt::NET_STAT_CANCEL:
                    setProc(MOVE_MAIN_EDIT_PRICE_REQ);
                    break;
                default:
                    break;
            }
            break;
        }
    
        case MOVE_MAIN_EDIT_PRICE_ERROR:
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                setProc(MOVE_MAIN_ERROR);
            }
            break;
    
        case MOVE_MAIN_SETUP:
            sGame::getInstance()->setIsPlayerEditNow(true);
            setProc(MOVE_MAIN_SET_MODEL);
            break;
    
        case MOVE_MAIN_SET_MODEL:
            setModel(true);
            if (mEdit == nGUIExt::CHARA_EDIT_PLAYER) {
                sEffectExt::EfcParam param;
                param.mpParent = mpModel;
                mpEffectHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpEffectProv, 0, 0, param, mpModel);
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSndReqEdit, 100u, reinterpret_cast<uintptr>(this), 0u, nullptr, nullptr);
            }
            mFrameTimer = 0;
            mProc = MOVE_MAIN_WAIT;
            mDisableCameraMove = true;
            break;
    
        case MOVE_MAIN_WAIT:
            if (mFrameTimer >= 6) {
                if (mEdit == nGUIExt::CHARA_EDIT_PLAYER) {
                    sGame::getInstance()->fadeIn(1.0f, 1);
                } else {
                    sGame::getInstance()->fadeIn(1.0f, 0);
                }
                mProc = MOVE_MAIN_START_EFFECT;
            }
            mFrameTimer++;
            break;
    
        case MOVE_MAIN_START_EFFECT:
            if (mpEffectHandle == nullptr) {
                mProc = MOVE_MAIN_INIT_EDIT_FIRST;
            }
            mDisableCameraMove = true;
            break;
    
        case MOVE_MAIN_INIT_EDIT_FIRST:
            initEditCommon();
            registerRedoUndo(nCharacterEdit::EDIT_TYPE_REDOUNDO_INIT);
            mProc = MOVE_MAIN_LOOP_EDIT;
            break;
    
        case MOVE_MAIN_INIT_EDIT:
            initEditCommon();
            mProc = MOVE_MAIN_LOOP_EDIT;
            break;
    
        case MOVE_MAIN_LOOP_EDIT:
            if (mpGUIEdit != nullptr) {
                mDisableCameraMove = !mpGUIEdit->isFlowAnimEnd();
            }
            changeSCR();
            changeCoordinate(false);
            managedFaceAnime();
            updateGpUI();
            if (mpGUIEdit != nullptr) {
                if (mpGUIEdit->mResult == uGUIBase::RESULT_EXIT) {
                    switch (mpGUIEdit->getExitType()) {
                        case uGUIsMenuBase::EXIT_TYPE_OK:
                            static_cast<sCameraExt*>(sCamera::getInstance())->gcfOff(sCameraExt::GCF_NO_CTRL_EDIT);
                            if (cGUIUtility::isSalon(mEdit)) {
                                mProc = MOVE_MAIN_CAMERA_MOVE2;
                                mDisableCameraMove = true;
                            } else {
                                mProc = MOVE_MAIN_CAMERA_MOVE1;
                            }
                            mName.setFirstName(mpGUIEdit->getFirstName());
                            mName.setLastName(mpGUIEdit->getLastName());
                            if (mpCamera != nullptr) {
                                mpCamera->setResetMode();
                            }
                            mpGUIEdit->saveEquipIcon();
                            mpGUIEdit->saveStageIcon();
                            break;
                        case uGUIsMenuBase::EXIT_TYPE_CANCEL:
                            mProc = MOVE_MAIN_END_INIT_FADE;
                            mExit = EXIT_TYPE_CANCEL;
                            sCamera::getInstance()->setBGColor(MtColor::Black);
                            break;
                        default:
                            break;
                    }
                }
            }
            break;
    
        case MOVE_MAIN_CAMERA_MOVE1:
            if (mpCamera != nullptr && mpCamera->mMode == uCharacterEditCameraBase::MODE_DEFAULT) {
                mProc = MOVE_MAIN_INIT_JOB;
            }
            break;
    
        case MOVE_MAIN_INIT_JOB:
            mJobNo = nHuman::JOB_ID_NONE;
            createGUI(CREATE_GUI_JOB);
            if (mpGUIJob != nullptr) {
                mpGUIJob->setMove(true);
            }
            mProc = MOVE_MAIN_LOOP_JOB;
            break;
    
        case MOVE_MAIN_LOOP_JOB:
            mDisableCameraMove = false;
            changeSCR();
            changeEquip();
            managedFaceAnime();
            if (mpGUIJob->mResult == uGUIBase::RESULT_EXIT) {
                switch (mpGUIJob->getExitType()) {
                    case uGUIsMenuBase::EXIT_TYPE_OK:
                        if (mpCamera != nullptr) {
                            mpCamera->setResetMode();
                        }
                        mWait = 0.0f;
                        switch (mEdit) {
                            case nGUIExt::CHARA_EDIT_PLAYER:
                            case nGUIExt::CHARA_EDIT_PAWN:
                                setProc(MOVE_MAIN_ARISEN_CARD);
                                break;
                            default:
                                setProc(MOVE_MAIN_CAMERA_MOVE2);
                                break;
                        }
                        mDisableCameraMove = true;
                        break;
                    case uGUIsMenuBase::EXIT_TYPE_CANCEL:
                        mProc = MOVE_MAIN_INIT_EDIT;
                        break;
                    default:
                        break;
                }
            }
            break;
    
        case MOVE_MAIN_ARISEN_CARD:
            if (isProcInit()) {
                createGUI(CREATE_GUI_ARISEN_CARD);
            }
            if (mpGUICard != nullptr && mpGUICard->mResult == uGUIBase::RESULT_EXIT) {
                switch (mpGUICard->getExitType()) {
                    case uGUIsMenuBase::EXIT_TYPE_OK:
                        setShareRange(mpGUICard->getShareRange());
                        setProc(MOVE_MAIN_CAMERA_MOVE2);
                        break;
                    case uGUIsMenuBase::EXIT_TYPE_CANCEL:
                        setProc(MOVE_MAIN_INIT_JOB);
                        break;
                    default:
                        setProc(MOVE_MAIN_INIT_JOB);
                        break;
                }
                if (mpGUICard != nullptr) {
                    mpGUICard->exitGUI();
                }
                mpGUICard = nullptr;
            }
            break;
    
        case MOVE_MAIN_CAMERA_MOVE2:
            if (mpCamera != nullptr && mpCamera->mMode == uCharacterEditCameraBase::MODE_DEFAULT) {
                mWait += sMain::getInstance()->getDeltaTime();
                if (mWait >= sMain::getInstance()->getFps() * 0.5f) {
                    setProc(MOVE_MAIN_CHAR_REGIST_SETUP);
                    switch (mEdit) {
                        case nGUIExt::CHARA_EDIT_PLAYER:
                        case nGUIExt::CHARA_EDIT_PAWN:
                            setProc(MOVE_MAIN_CHAR_REGIST_SETUP);
                            break;
                        case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER:
                        case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN:
                            setProc(MOVE_MAIN_GOLD_STONE_SETUP);
                            break;
                        default:
                            break;
                    }
                }
            }
            break;
    
        case MOVE_MAIN_GOLD_STONE_SETUP:
            setUpGoldStone();
            setProc(MOVE_MAIN_GOLD_STONE);
            break;
    
        case MOVE_MAIN_GOLD_STONE: {
            GOLD_STONE_RESULT result = checkGoldStone();
            switch (result) {
                case GOLD_STONE_RESULT_SUCCESS:
                    setProc(MOVE_MAIN_CHAR_REGIST_SETUP);
                    break;
                case GOLD_STONE_RESULT_FAILED:
                case GOLD_STONE_RESULT_CANCEL:
                    setProc(MOVE_MAIN_INIT_EDIT);
                    break;
                case GOLD_STONE_RESULT_ERROR:
                    setProc(MOVE_MAIN_ERROR);
                    break;
                default:
                    break;
            }
            break;
        }
    
        case MOVE_MAIN_CHAR_REGIST_SETUP:
            setUpCharaRegist();
            setProc(MOVE_MAIN_CHAR_REGIST);
            break;
    
        case MOVE_MAIN_CHAR_REGIST: {
            CHARA_REGIST_RESULT result = REGIST_RESULT_NONE;
            switch (mEdit) {
                case nGUIExt::CHARA_EDIT_PLAYER:
                    result = charaRegistPlayer();
                    break;
                case nGUIExt::CHARA_EDIT_PAWN:
                case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER:
                case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN:
                    result = charaRegistInGame();
                    break;
                default:
                    break;
            }
            switch (result) {
                case REGIST_RESULT_SUCCESS:
                    setProc(MOVE_MAIN_END_SUCCESS_EFFECT_INIT);
                    mExit = EXIT_TYPE_SUCCESS;
                    break;
                case REGIST_RESULT_FAILED:
                case REGIST_RESULT_CANCEL:
                    setProc(MOVE_MAIN_INIT_EDIT);
                    break;
                case REGIST_RESULT_ERROR:
                    setProc(MOVE_MAIN_ERROR);
                    break;
                default:
                    break;
            }
            break;
        }
    
        case MOVE_MAIN_END_SUCCESS_EFFECT_INIT:
            if (mEdit == nGUIExt::CHARA_EDIT_PLAYER) {
                sEffectExt::EfcParam param;
                param.mpParent = mpModel;
                mpEffectHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpEffectProv, 0, 1, param, mpModel);
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSndReqEdit, 110u, reinterpret_cast<uintptr>(this), 0u, nullptr, nullptr);
            }
            mProc = MOVE_MAIN_END_SUCCESS_EFFECT;
            break;
    
        case MOVE_MAIN_END_SUCCESS_EFFECT:
            mDisableCameraMove = true;
            if (mpEffectHandle == nullptr) {
                setProc(MOVE_MAIN_END_INIT_FADE);
            }
            break;
    
        case MOVE_MAIN_END_INIT_FADE:
            mDisableCameraMove = true;
            sGame::getInstance()->fadeOut(30.0f, 0);
            mProc = MOVE_MAIN_END_FADE_LOOP;
            break;
    
        case MOVE_MAIN_END_FADE_LOOP:
            mDisableCameraMove = true;
            if (sGame::getInstance()->isFadeEnd()) {
                releaseScrScheduler();
                mStageEpvCtrl.releaseEpvCtrl();
                sCamera::getInstance()->setBGColor(MtColor(0xff000000u));
                mProc = MOVE_MAIN_END;
            }
            break;
    
        case MOVE_MAIN_END:
            reqChatActive();
            mIsEnd = true;
            break;
    
        case MOVE_MAIN_ERROR:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                break;
            }
    
        case MOVE_MAIN_CANCEL:
            mProc = MOVE_MAIN_END_INIT_FADE;
            mExit = EXIT_TYPE_CANCEL;
            break;
    }
}

void uCharacterEdit::setModel(bool isAction) {
    if (getEditParam() != nullptr) {
        switch (mEdit) {
        case nGUIExt::CHARA_EDIT_PLAYER:
        case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER:
            getEditParam()->mFlag = cEditParam::FLAG_ARISEN_SCAR;
            break;
        case nGUIExt::CHARA_EDIT_PAWN:
        case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN:
            getEditParam()->mFlag = cEditParam::FLAG_PAWN_SCAR;
            break;
        default:
            break;
        }
    }
    if (mpModel == nullptr) {
        return;
    }
    mpModel->updateBodyReq();
    cResource* pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("character_edit_select"), rArchiveListArray::convSearchId("RES_ID_CHARACTER_EDIT_LMT"), 1, false);
    if (pRes != nullptr) {
        mpModel->setMotionList(static_cast<rMotionList*>(pRes), 0);
        pRes->release();
    }
    pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("character_edit_select"), rArchiveListArray::convSearchId("RES_ID_CHARACTER_EDIT_MOTPARAM"), 1, false);
    if (pRes != nullptr) {
        mpModel->setMotionParam(static_cast<rMotionParam*>(pRes));
        pRes->release();
    }
    if (mpModel != nullptr && mpModel->mpCharacterEdit != nullptr && mpModel->mpCharacterEdit->getResource() != nullptr && mpModel->mpCharacterEdit->getResource()->mpEditParam != nullptr) {
        if (isMale()) {
            mBodyType = nCharacterEdit::MALE;
        } else {
            mBodyType = nCharacterEdit::FEMALE;
        }
        if (isAction) {
            changeActionTbl();
        }
        if (mpCamera != nullptr) {
            mpCamera->mWaitFrame++;
        }
    }
}

void uCharacterEdit::initEditCommon() {
    if (mpGUIEdit != nullptr) {
        mpGUIEdit->mEndType = 0;
        mpGUIEdit->end();
    }
    mpGUIEdit = nullptr;
    mpGUIEdit = new (16u) uGUICharacterEdit;
    if (mpGUIEdit != nullptr) {
        mpGUIEdit->setMove(false);
        mpGUIEdit->setEdit(mEdit);
        mpGUIEdit->setCharacterEditUnit(this);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIEdit, sUnitExt::GPT_UI_SUB);
    }
    if (mpGUIEdit != nullptr) {
        mpGUIEdit->reboot();
        mpGUIEdit->setFirstName(mName.mFirstName);
        mpGUIEdit->setLastName(mName.mLastName);
        mpGUIEdit->setLeftTopUserName(mName.mFirstName, mName.mLastName);
    }
    if (mpCamera != nullptr) {
        mpCamera->mCameraRiviseSpeed = 0.25f;
    }
    mExit = EXIT_TYPE_NONE;
}

void uCharacterEdit::registerRedoUndo(nCharacterEdit::EDIT_TYPE type) {
    if (mUndoList[mUndoLocal].mpEditParam != nullptr) {
        mUndoList[mUndoLocal].mpEditParam->copy(getEditParam(), false);
        mUndoList[mUndoLocal].mNeedBodyPreset = mNeedBodyPreset;
        mUndoList[mUndoLocal].mEdit = type;
        mUndoList[mUndoLocal].mBodyType = mBodyType;
        if (mpGUIEdit != nullptr) {
            if (type == nCharacterEdit::EDIT_TYPE_REDOUNDO_INIT) {
                mpGUIEdit->resetVoiceIdx();
            }
            mpGUIEdit->registUndoRedo(mUndoList[mUndoLocal]);
        }
    }
    if (mUndoNowMax < mUndoMax) {
        mUndoNowMax++;
        mUndoMax = mUndoNowMax;
    } else if (mUndoMax < 8) {
        mUndoMax++;
        mUndoNowMax = mUndoMax;
    }
    mUndoLocal = (mUndoLocal + 1) % mUndoList.size();
}

void uCharacterEdit::changeSCR() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpEditStageParam == nullptr) {
        return;
    }
    if (mStageList.length() == 0) {
        return;
    }
    
    switch (mRno3) {
        case MOVE_R3_MOVE:
            if (mStageIdx != mNeedStageIdx % static_cast<s32>(mStageList.length())) {
                mOldStageIdx = mStageIdx;
                mStageIdx = mNeedStageIdx % mStageList.length();
                sGame::getInstance()->fadeOut(15.0f, 0);
                mIsChangeStage = true;
                notifyChangeScr_On();
            }
            if (mTimeIdx != mNeedTimeIdx % 2) {
                mOldTimeIdx = mTimeIdx;
                mTimeIdx = mNeedTimeIdx % 2;
                sGame::getInstance()->fadeOut(15.0f, 0);
                mIsChangeTime = true;
                notifyChangeScr_On();
            }
            if (mIsChangeStage) {
                mRno3 = MOVE_R3_WAIT_FADEOUT;
            } else if (mIsChangeTime) {
                mRno3 = MOVE_R3_TIME;
            }
            break;
    
        case MOVE_R3_WAIT_FADEOUT:
            if (sGame::getInstance()->isFadeEnd()) {
                releaseScrScheduler();
                mRno3 = MOVE_R3_LOAD;
            }
            break;
    
        case MOVE_R3_LOAD: {
            if (mArcTicketStage != sArchiveManager::INVALID_TICKET) {
                sArchiveManager::getInstance()->returnTicket(mArcTicketStage);
                mArcTicketStage = sArchiveManager::INVALID_TICKET;
            }
            mArcTicketStage = sArchiveManager::getInstance()->IssueTicket();
            ARC_TAGID arc_tag_id = mpEditStageParam->getStageArcTagId(mStageType, mStageIdx);
            sArchiveManager::getInstance()->addTagEx(mArcTicketStage, arc_tag_id);
            sArchiveManager::getInstance()->attestationTicket(mArcTicketStage);
            mLoadingTimer = sMain::getInstance()->getFps();
            mRno3 = MOVE_R3_WAIT;
            break;
        }
    
        case MOVE_R3_WAIT:
            mLoadingTimer -= sMain::getInstance()->getDeltaTime();
            if (mLoadingTimer < 0.0f) {
                sFlag::getInstance()->setFlagOn_Status(12);
            }
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicketStage)) {
                mRno3 = MOVE_R3_CHANGE;
            }
            break;
    
        case MOVE_R3_CHANGE:
            setScrScheduler(mStageIdx, mTimeIdx);
            mRno3 = MOVE_R3_WORLD_OFFSET;
            break;
    
        case MOVE_R3_WORLD_OFFSET:
            if (mpModelSchl != nullptr) {
                u32 num = 0;
                for (u32 i = 0; i < mpModelSchl->getUnitNum(); i++) {
                    cUnit* punit = mpModelSchl->getUnit(i);
                    if (punit != nullptr && punit->isEnable()) {
                        num++;
                    }
                }
                if (num != mpModelSchl->getUnitNum()) {
                    break;
                }
                rEditStageParam::Info* p_info = static_cast<rEditStageParam::Info*>(mStageList[mStageIdx]);
                if (p_info != nullptr && p_info->isWorldOffset()) {
                    sWorldOffset::getInstance()->InitEdit(p_info->mPlPos);
                }
            }
            mRno3 = MOVE_R3_SCR_END;
            break;
    
        case MOVE_R3_SCR_END:
            if (mpCamera != nullptr) {
                mpCamera->reset();
            }
            mRno3 = MOVE_R3_END;
            break;
    
        case MOVE_R3_TIME:
            if (sGame::getInstance()->isFadeEnd()) {
                rEditStageParam::Info* p_info = static_cast<rEditStageParam::Info*>(mStageList[mStageIdx]);
                if (p_info != nullptr) {
                    cCustomWeatherParam& param = sWeatherManager::getInstance()->questWeather();
                    param.mCustomFlag.set(CUSTOM_WEATHER_FLAG_TIME);
                    param.setCustomTimeHour(p_info->getHour(mTimeIdx));
                    param.setCustomTimeMinite(p_info->getMinite(mTimeIdx));
                }
                mFadeWaitTimer = sMain::getInstance()->getFps();
                mRno3 = MOVE_R3_TIME_END;
            }
            break;
    
        case MOVE_R3_TIME_END:
            if (mFadeWaitTimer > 0.0f) {
                mFadeWaitTimer -= sMain::getInstance()->getDeltaTime();
            } else {
                mRno3 = MOVE_R3_END;
            }
            break;
    
        case MOVE_R3_END:
            sGame::getInstance()->fadeIn(15.0f, 0);
            mIsChangeStage = mIsChangeTime = false;
            notifyChangeScr_Off();
            mRno3 = MOVE_R3_MOVE;
            break;
    }
}

void uCharacterEdit::changeCoordinate(bool force) {
    if (mProc != 13) {
        return;
    }
    if (mpGUIEdit == nullptr) {
        return;
    }
    if (mpModel == nullptr || mpModel->mpEquip == nullptr) {
        return;
    }
    if (!force && mIsCoordinateOriginal == mIsNeedCoordinateOriginal && mCoordinateTagID == mNeedCoordinateTagID && mIsEquipHead == mIsNeedEquipHead) {
        return;
    }
    mCoordinateTagID = mNeedCoordinateTagID;
    mIsEquipHead = mIsNeedEquipHead;
    mIsCoordinateOriginal = mIsNeedCoordinateOriginal;
    u32 option = 0;
    if (!mIsEquipHead) {
        option |= 1;
    }
    if (mIsCoordinateOriginal) {
        if (mEdit == nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN) {
            mpModel->changeEquipFromCharaData(mPalorParam.mEquipData, option);
        } else if (mEdit == nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER) {
            const cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
            mpModel->changeEquipFromContext(pContext, option);
        }
    } else {
        mpModel->resetEquipReqAll();
        if (mCoordinateTagID == 0) {
            option |= 2;
            mpModel->mpEquip->setEquipPreset(nullptr, option);
        } else {
            u32 searchId = rArchiveListArray::convSearchId("RES_ID_EQUIP_PRESET");
            rEquipPreset* pEquipRes = static_cast<rEquipPreset*>(sArchiveManager::getInstance()->createRes(mCoordinateTagID, searchId, 1, false));
            mpModel->mpEquip->setEquipPreset(pEquipRes, option);
            if (pEquipRes != nullptr) {
                pEquipRes->release();
            }
        }
    }
}

void uCharacterEdit::managedFaceAnime() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpCamera == nullptr) {
        return;
    }
    if (!mpModel->isMotionEnd(MOT_BLEND1)) {
        return;
    }
    f32 len = (mpCamera->getTargetPos() - mpCamera->getCameraPos()).length();
    const f32 MIN_LENGTH = 100.0f;
    if (len < MIN_LENGTH && mCameraLength < MIN_LENGTH) {
        if (mpModel->getMotionNo(MOT_BLEND1) != MOT_FACE_MABATAKI) {
            setFaceAnime(MOT_FACE_MABATAKI, false);
        }
    } else {
        setFaceAnime(0xffff, false);
    }
    mCameraLength = len;
}

void uCharacterEdit::changeEquip() {
    if (mProc != MOVE_MAIN_LOOP_JOB) {
        if (mpModel != nullptr && mpModel->mpEquip != nullptr) {
            mpModel->mpEquip->setEquipPreset(nullptr, 0);
        }
        return;
    }
    if (mpGUIJob == nullptr) {
        return;
    }
    if (mJobNo == mpGUIJob->getSelectJob()) {
        return;
    }
    mJobNo = mpGUIJob->getSelectJob();
    MtString path("obj\\pl\\pl000000\\edit\\preset\\equip\\");
    MtString addPath;
    addPath.format("job%02d", mJobNo);
    path += addPath;
    rEquipPreset* pEquipRes = static_cast<rEquipPreset*>(sArchiveManager::getInstance()->createRes(rEquipPreset::DTI, path, 1, false));
    if (mpModel != nullptr && mpModel->mpEquip != nullptr) {
        mpModel->mpEquip->setEquipPreset(pEquipRes, 0);
    }
    if (pEquipRes != nullptr) {
        pEquipRes->release();
    }
}

uCharacterEdit::GOLD_STONE_RESULT uCharacterEdit::checkGoldStone() {
    switch (mGoldStoneRno) {
        case GOLD_STONE_ROUTINE_SETUP:
        {
            u32 t0 = checkDiffEditParam(mPalorParam.mpEditParam, false);
            mSalonChargeFlag = t0;
            if ((t0 & 1u) != 0) {
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->mEndType = 0;
                    mpGUISystemMsg->end();
                    mpGUISystemMsg = nullptr;
                    if (mpGmdDialog != nullptr) {
                        MT_CTSTR t1 = mpGmdDialog->getMessage(14u);
                        MT_CTSTR t2 = mpGmdDialog->getMessage(3u);
                        uGUISystemMsg* t3 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t1, 1, t2, mpGmdDialog->getMessage(6u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        if ((mpGUISystemMsg = t3) != nullptr) {
                            t3->setMsgAnalyzeWorkText(0u, static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3672)), -1);
                            mGoldStoneRno = GOLD_STONE_ROUTINE_DIALOG_WAIT;
                            if (mpGUISystemMsg != nullptr) {
                                if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                                    s32 t4 = mpGUISystemMsg->getChoicePos(-1);
                                    if (t4 == 1) {
                                        mGoldStoneRno = GOLD_STONE_ROUTINE_END;
                                        if (mpGUISystemMsg != nullptr) {
                                            mpGUISystemMsg->mEndType = 0;
                                            mpGUISystemMsg->end();
                                            mpGUISystemMsg = nullptr;
                                            return GOLD_STONE_RESULT_CANCEL;
                                        } else {
                                            mpGUISystemMsg = nullptr;
                                            return GOLD_STONE_RESULT_CANCEL;
                                        }
                                    } else {
                                        if (t4 == 0) {
                                            mGoldStoneRno = GOLD_STONE_ROUTINE_CHECK;
                                            if (mpGUISystemMsg != nullptr) {
                                                mpGUISystemMsg->mEndType = 0;
                                                mpGUISystemMsg->end();
                                                mpGUISystemMsg = nullptr;
                                                return GOLD_STONE_RESULT_NONE;
                                            } else {
                                                mpGUISystemMsg = nullptr;
                                                return GOLD_STONE_RESULT_NONE;
                                            }
                                        } else {
                                            if (mpGUISystemMsg != nullptr) {
                                                mpGUISystemMsg->mEndType = 0;
                                                mpGUISystemMsg->end();
                                                mpGUISystemMsg = nullptr;
                                                return GOLD_STONE_RESULT_ERROR;
                                            } else {
                                                mpGUISystemMsg = nullptr;
                                                return GOLD_STONE_RESULT_ERROR;
                                            }
                                        }
                                    }
                                } else {
                                    return GOLD_STONE_RESULT_NONE;
                                }
                            } else {
                                return GOLD_STONE_RESULT_NONE;
                            }
                        } else {
                            return GOLD_STONE_RESULT_ERROR;
                        }
                    } else {
                        return GOLD_STONE_RESULT_ERROR;
                    }
                } else {
                    mpGUISystemMsg = nullptr;
                    if (mpGmdDialog != nullptr) {
                        MT_CTSTR t1 = mpGmdDialog->getMessage(14u);
                        MT_CTSTR t2 = mpGmdDialog->getMessage(3u);
                        uGUISystemMsg* t3 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t1, 1, t2, mpGmdDialog->getMessage(6u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        if ((mpGUISystemMsg = t3) != nullptr) {
                            t3->setMsgAnalyzeWorkText(0u, static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3672)), -1);
                            mGoldStoneRno = GOLD_STONE_ROUTINE_DIALOG_WAIT;
                            if (mpGUISystemMsg != nullptr) {
                                if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                                    s32 t4 = mpGUISystemMsg->getChoicePos(-1);
                                    if (t4 == 1) {
                                        mGoldStoneRno = GOLD_STONE_ROUTINE_END;
                                        if (mpGUISystemMsg != nullptr) {
                                            mpGUISystemMsg->mEndType = 0;
                                            mpGUISystemMsg->end();
                                            mpGUISystemMsg = nullptr;
                                            return GOLD_STONE_RESULT_CANCEL;
                                        } else {
                                            mpGUISystemMsg = nullptr;
                                            return GOLD_STONE_RESULT_CANCEL;
                                        }
                                    } else {
                                        if (t4 == 0) {
                                            mGoldStoneRno = GOLD_STONE_ROUTINE_CHECK;
                                            if (mpGUISystemMsg != nullptr) {
                                                mpGUISystemMsg->mEndType = 0;
                                                mpGUISystemMsg->end();
                                                mpGUISystemMsg = nullptr;
                                                return GOLD_STONE_RESULT_NONE;
                                            } else {
                                                mpGUISystemMsg = nullptr;
                                                return GOLD_STONE_RESULT_NONE;
                                            }
                                        } else {
                                            if (mpGUISystemMsg != nullptr) {
                                                mpGUISystemMsg->mEndType = 0;
                                                mpGUISystemMsg->end();
                                                mpGUISystemMsg = nullptr;
                                                return GOLD_STONE_RESULT_ERROR;
                                            } else {
                                                mpGUISystemMsg = nullptr;
                                                return GOLD_STONE_RESULT_ERROR;
                                            }
                                        }
                                    }
                                } else {
                                    return GOLD_STONE_RESULT_NONE;
                                }
                            } else {
                                return GOLD_STONE_RESULT_NONE;
                            }
                        } else {
                            return GOLD_STONE_RESULT_ERROR;
                        }
                    } else {
                        return GOLD_STONE_RESULT_ERROR;
                    }
                }
            } else {
                mGoldStoneRno = GOLD_STONE_ROUTINE_END;
                return GOLD_STONE_RESULT_SUCCESS;
            }
            break;
        }
        case GOLD_STONE_ROUTINE_DIALOG_WAIT:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                    s32 t4 = mpGUISystemMsg->getChoicePos(-1);
                    if (t4 == 1) {
                        mGoldStoneRno = GOLD_STONE_ROUTINE_END;
                        if (mpGUISystemMsg != nullptr) {
                            mpGUISystemMsg->mEndType = 0;
                            mpGUISystemMsg->end();
                            mpGUISystemMsg = nullptr;
                            return GOLD_STONE_RESULT_CANCEL;
                        } else {
                            mpGUISystemMsg = nullptr;
                            return GOLD_STONE_RESULT_CANCEL;
                        }
                    } else {
                        if (t4 == 0) {
                            mGoldStoneRno = GOLD_STONE_ROUTINE_CHECK;
                            if (mpGUISystemMsg != nullptr) {
                                mpGUISystemMsg->mEndType = 0;
                                mpGUISystemMsg->end();
                                mpGUISystemMsg = nullptr;
                                return GOLD_STONE_RESULT_NONE;
                            } else {
                                mpGUISystemMsg = nullptr;
                                return GOLD_STONE_RESULT_NONE;
                            }
                        } else {
                            if (mpGUISystemMsg != nullptr) {
                                mpGUISystemMsg->mEndType = 0;
                                mpGUISystemMsg->end();
                                mpGUISystemMsg = nullptr;
                                return GOLD_STONE_RESULT_ERROR;
                            } else {
                                mpGUISystemMsg = nullptr;
                                return GOLD_STONE_RESULT_ERROR;
                            }
                        }
                    }
                } else {
                    return GOLD_STONE_RESULT_NONE;
                }
            } else {
                return GOLD_STONE_RESULT_NONE;
            }
            break;
        }
        case GOLD_STONE_ROUTINE_CHECK:
        {
            u64 t5 = sItemManager::getInstance()->getGp();
            if (t5 < mSalonPrice) {
                mGoldStoneRno = GOLD_STONE_ROUTINE_SHORTAGE;
                return GOLD_STONE_RESULT_NONE;
            } else {
                mGoldStoneRno = GOLD_STONE_ROUTINE_END;
                return GOLD_STONE_RESULT_SUCCESS;
            }
            break;
        }
        case GOLD_STONE_ROUTINE_SHORTAGE:
        {
            if (mpGmdDialog != nullptr) {
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->mEndType = 0;
                    mpGUISystemMsg->end();
                    mpGUISystemMsg = nullptr;
                    MT_CTSTR t6 = mpGmdDialog->getMessage(15u);
                    MT_CTSTR t7 = mpGmdDialog->getMessage(7u);
                    MT_CTSTR t8 = mpGmdDialog->getMessage(5u);
                    MT_CTSTR thirdMsg = mpGmdDialog->getMessage(8u);
                    uGUISystemMsg* t9 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_ROW_BUTTON, t6, 5, t7, t8, thirdMsg, static_cast<MT_CTSTR>(nullptr), false);
                    if ((mpGUISystemMsg = t9) != nullptr) {
                        t9->setCancelChoicePos(1, -1);
                        mGoldStoneRno = GOLD_STONE_ROUTINE_SHORTAGE_WAIT;
                        return GOLD_STONE_RESULT_NONE;
                    } else {
                        return GOLD_STONE_RESULT_ERROR;
                    }
                } else {
                    mpGUISystemMsg = nullptr;
                    MT_CTSTR t6 = mpGmdDialog->getMessage(15u);
                    MT_CTSTR t7 = mpGmdDialog->getMessage(7u);
                    MT_CTSTR t8 = mpGmdDialog->getMessage(5u);
                    MT_CTSTR thirdMsg = mpGmdDialog->getMessage(8u);
                    uGUISystemMsg* t9 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_ROW_BUTTON, t6, 5, t7, t8, thirdMsg, static_cast<MT_CTSTR>(nullptr), false);
                    if ((mpGUISystemMsg = t9) != nullptr) {
                        t9->setCancelChoicePos(1, -1);
                        mGoldStoneRno = GOLD_STONE_ROUTINE_SHORTAGE_WAIT;
                        return GOLD_STONE_RESULT_NONE;
                    } else {
                        return GOLD_STONE_RESULT_ERROR;
                    }
                }
            } else {
                return GOLD_STONE_RESULT_ERROR;
            }
            break;
        }
        case GOLD_STONE_ROUTINE_SHORTAGE_WAIT:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                    s32 t10 = mpGUISystemMsg->getChoicePos(-1);
                    if (t10 != 2) {
                        if (t10 == 1) {
                            mGoldStoneRno = GOLD_STONE_ROUTINE_END;
                            if (mpGUISystemMsg != nullptr) {
                                mpGUISystemMsg->mEndType = 0;
                                mpGUISystemMsg->end();
                                mpGUISystemMsg = nullptr;
                                return GOLD_STONE_RESULT_CANCEL;
                            } else {
                                mpGUISystemMsg = nullptr;
                                return GOLD_STONE_RESULT_CANCEL;
                            }
                        } else {
                            if (t10 == 0) {
                                mGoldStoneRno = GOLD_STONE_ROUTINE_SHOP_INIT;
                                if (mpGUISystemMsg != nullptr) {
                                    mpGUISystemMsg->mEndType = 0;
                                    mpGUISystemMsg->end();
                                    mpGUISystemMsg = nullptr;
                                    return GOLD_STONE_RESULT_NONE;
                                } else {
                                    mpGUISystemMsg = nullptr;
                                    return GOLD_STONE_RESULT_NONE;
                                }
                            } else {
                                if (mpGUISystemMsg != nullptr) {
                                    mpGUISystemMsg->mEndType = 0;
                                    mpGUISystemMsg->end();
                                    mpGUISystemMsg = nullptr;
                                    return GOLD_STONE_RESULT_ERROR;
                                } else {
                                    mpGUISystemMsg = nullptr;
                                    return GOLD_STONE_RESULT_ERROR;
                                }
                            }
                        }
                    } else {
                        mGoldStoneRno = GOLD_STONE_ROUTINE_EDIT_SAVE_SETUP;
                        if (mpGUISystemMsg != nullptr) {
                            mpGUISystemMsg->mEndType = 0;
                            mpGUISystemMsg->end();
                            mpGUISystemMsg = nullptr;
                            return GOLD_STONE_RESULT_NONE;
                        } else {
                            mpGUISystemMsg = nullptr;
                            return GOLD_STONE_RESULT_NONE;
                        }
                    }
                } else {
                    return GOLD_STONE_RESULT_NONE;
                }
            } else {
                return GOLD_STONE_RESULT_NONE;
            }
            break;
        }
        case GOLD_STONE_ROUTINE_SHOP_INIT:
        {
            if (mpGUIGoldStonShop != nullptr) {
                mpGUIGoldStonShop->mEndType = 0;
                mpGUIGoldStonShop->end();
                mpGUIGoldStonShop = nullptr;
                uGUIGPShop* t11 = new (16u) uGUIGPShop;
                if ((mpGUIGoldStonShop = t11) != nullptr) {
                    sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t11), sUnitExt::GPT_UI_SUB);
                    mpGUIGoldStonShop->setStartType(uGUIGPShop::SHOPMENU_CHARGE);
                    mGoldStoneRno = GOLD_STONE_ROUTINE_SHOP_WAIT;
                    return GOLD_STONE_RESULT_NONE;
                } else {
                    mGoldStoneRno = GOLD_STONE_ROUTINE_SHOP_WAIT;
                    return GOLD_STONE_RESULT_ERROR;
                }
            } else {
                mpGUIGoldStonShop = nullptr;
                uGUIGPShop* t11 = new (16u) uGUIGPShop;
                if ((mpGUIGoldStonShop = t11) != nullptr) {
                    sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t11), sUnitExt::GPT_UI_SUB);
                    mpGUIGoldStonShop->setStartType(uGUIGPShop::SHOPMENU_CHARGE);
                    mGoldStoneRno = GOLD_STONE_ROUTINE_SHOP_WAIT;
                    return GOLD_STONE_RESULT_NONE;
                } else {
                    mGoldStoneRno = GOLD_STONE_ROUTINE_SHOP_WAIT;
                    return GOLD_STONE_RESULT_ERROR;
                }
            }
            break;
        }
        case GOLD_STONE_ROUTINE_SHOP_WAIT:
        {
            if (mpGUIGoldStonShop != nullptr) {
                if (mpGUIGoldStonShop->mResult == uGUIBase::RESULT_EXIT) {
                    mpGUIGoldStonShop->mEndType = 0;
                    mpGUIGoldStonShop->end();
                    mpGUIGoldStonShop = nullptr;
                    mGoldStoneRno = GOLD_STONE_ROUTINE_SETUP;
                    return GOLD_STONE_RESULT_NONE;
                } else {
                    return GOLD_STONE_RESULT_NONE;
                }
            } else {
                mGoldStoneRno = GOLD_STONE_ROUTINE_END;
                return GOLD_STONE_RESULT_CANCEL;
            }
            break;
        }
        case GOLD_STONE_ROUTINE_EDIT_SAVE_SETUP:
        {
            mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_INIT;
            mGoldStoneRno = GOLD_STONE_ROUTINE_EDIT_SAVE_MOVE;
            return GOLD_STONE_RESULT_NONE;
        }
        case GOLD_STONE_ROUTINE_EDIT_SAVE_MOVE:
        {
            if (checkGoldStoneSaveMove()) {
                mGoldStoneRno = GOLD_STONE_ROUTINE_END;
                return GOLD_STONE_RESULT_CANCEL;
            } else {
                return GOLD_STONE_RESULT_NONE;
            }
            break;
        }
        default:
        {
            return GOLD_STONE_RESULT_NONE;
        }
    }
}

uCharacterEdit::CHARA_REGIST_RESULT uCharacterEdit::charaRegistPlayer() {
    CHARA_REGIST_RESULT result = REGIST_RESULT_NONE;
    if (mCharaRegistRno != REGIST_ROUTINE_SETUP && mCharaRegistRno < REGIST_ROUTINE_ERROR_DIALOG) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            mCharaRegistRno = REGIST_ROUTINE_ERROR_DIALOG;
        }
    }
    switch (mCharaRegistRno) {
    case REGIST_ROUTINE_SETUP: {
        cEditParam* pEditParam = getEditParam();
        if (pEditParam == nullptr) {
            result = REGIST_RESULT_ERROR;
            break;
        }
        if (mpCharData == nullptr) {
            result = REGIST_RESULT_ERROR;
            break;
        }
        mpCharData->setSex(pEditParam->mBodyType);
        pEditParam->isEditValid();
        pEditParam->copyToCharacterData(&mpCharData->getCharacterEdit());
        mpCharData->setCurrentJob(getJob());
        mpCharData->setName(mName);
        if (!isSalon()) {
            mpCharData->setShaRangePlCard(getShareRange());
        }
        setJobEquip(mpCharData->getEquip(), mpCharData->mCharData.mCurrentJob);
        sGame::getInstance()->getCharData()->copyData(*mpCharData);
        static_cast<sNetworkExt*>(sNetwork::getInstance())->setSlot(getSlotNo());
        mCharaRegistRno = REGIST_ROUTINE_REQ_SV;
        break;
    }
    case REGIST_ROUTINE_REQ_SV: {
        sGame::getInstance()->setIsPlayerEditNow(false);
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->createCharacter(sGame::getInstance()->getCharData());
        mCharaRegistRno = REGIST_ROUTINE_WAIT_SV;
        break;
    }
    case REGIST_ROUTINE_WAIT_SV: {
        sNetworkExt::NET_STAT status = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getStatus(cNetLoginServer::COM_CREATE_CHAR);
        switch (status) {
        case sNetworkExt::NET_STAT_SUCCESS:
            mCharaRegistRno = REGIST_ROUTINE_CREATE_WAIT_REQ_SV;
            mLoginWaitTimer = sMain::getInstance()->getFps() * 5.0f;
            break;
        case sNetworkExt::NET_STAT_ERROR:
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->isLogin() &&
                !static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->reqErrorDialog(cNetLoginServer::COM_CREATE_CHAR, nError::ERROR_CODE_CHARACTER_DATA_CREATE_FAILED);
            }
            mCharaRegistRno = REGIST_ROUTINE_ERROR_DIALOG;
            break;
        case sNetworkExt::NET_STAT_CANCEL:
            mCharaRegistRno = REGIST_ROUTINE_END;
            result = REGIST_RESULT_CANCEL;
            break;
        default:
            break;
        }
        break;
    }
    case REGIST_ROUTINE_CREATE_WAIT_REQ_SV: {
        static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
        mOldLoginWaitNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getLoginWaitNum();
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->isWaitCreateCharacter()) {
            mLoginWaitTimer -= sMain::getInstance()->mDeltaTime;
            if (mLoginWaitTimer > 0.0f) {
                break;
            }
            MT_CTSTR str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x163);
            static_cast<sGUIExt*>(sGUI::getInstance())->createSystemMsg(str);
            static_cast<sGUIExt*>(sGUI::getInstance())->setSystemMsgSkipType(1);
            static_cast<sGUIExt*>(sGUI::getInstance())->setSystemMsgMAWText(0, mOldLoginWaitNum, -1);
            mLoginWaitTimer = sMain::getInstance()->getFps() * 3.0f;
            mCharaRegistRno = REGIST_ROUTINE_CREATE_WAIT_WAIT_SV;
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getStatus(cNetLoginServer::COM_CREATE_CHAR) == sNetworkExt::NET_STAT_ERROR) {
                mCharaRegistRno = REGIST_ROUTINE_ERROR_DIALOG;
            } else {
                mCharaRegistRno = REGIST_ROUTINE_END;
                result = REGIST_RESULT_SUCCESS;
            }
        }
        break;
    }
    case REGIST_ROUTINE_CREATE_WAIT_WAIT_SV: {
        static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
        if (mLoginWaitTimer > 0.0f) {
            mLoginWaitTimer -= sMain::getInstance()->mDeltaTime;
        }
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->isWaitCreateCharacter() || mLoginWaitTimer > 0.0f) {
            if (mOldLoginWaitNum != static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getLoginWaitNum()) {
                MT_CTSTR str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x163);
                mOldLoginWaitNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getLoginWaitNum();
                static_cast<sGUIExt*>(sGUI::getInstance())->setSystemMsgMAWText(0, mOldLoginWaitNum, -1);
                static_cast<sGUIExt*>(sGUI::getInstance())->setSystemMsgRealText(str, -1);
            } else if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->isCreateCharacterTimeOut()) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->reqSpecialError(
                    nError::ERROR_CODE_CLIENT_REQ_TIMEOUT, 13, true, false);
                mCharaRegistRno = REGIST_ROUTINE_ERROR_DIALOG;
            }
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getStatus(cNetLoginServer::COM_CREATE_CHAR) == sNetworkExt::NET_STAT_ERROR) {
                mCharaRegistRno = REGIST_ROUTINE_ERROR_DIALOG;
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->deleteSystemMsg();
                mCharaRegistRno = REGIST_ROUTINE_END_ANNOUNCE_REQ;
            }
        }
        break;
    }
    case REGIST_ROUTINE_END_ANNOUNCE_REQ: {
        MT_CTSTR str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x164);
        static_cast<sGUIExt*>(sGUI::getInstance())->createSystemMsg(str);
        mCharaRegistRno = REGIST_ROUTINE_END_ANNOUNCE_WAIT;
        break;
    }
    case REGIST_ROUTINE_END_ANNOUNCE_WAIT: {
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->isSystemMsg()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->deleteSystemMsg();
            mCharaRegistRno = REGIST_ROUTINE_END;
            result = REGIST_RESULT_SUCCESS;
        }
        break;
    }
    case REGIST_ROUTINE_ERROR_DIALOG: {
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            sGame::getInstance()->setIsPlayerEditNow(true);
            mCharaRegistRno = REGIST_ROUTINE_END;
            result = REGIST_RESULT_FAILED;
        }
        break;
    }
    default:
        break;
    }
    return result;
}

uCharacterEdit::CHARA_REGIST_RESULT uCharacterEdit::charaRegistInGame() {
    // Approximate from the ELF
    switch (mCharaRegistRno) {
        case REGIST_ROUTINE_SETUP:
        {
            if (mpEditRes != nullptr) {
                if (mpEditRes->mpEditParam != nullptr) {
                    if (mpEditData != nullptr) {
                        mpEditRes->mpEditParam->copyToCharacterData(&mpEditData->mCharacterEdit);
                        cCharacterData::stPawnData* t0 = mpEditData;
                        t0->mCharacterEdit.mName.clearName();
                        snprintf(&t0->mCharacterEdit.mName.mFirstName[0], 13ul, "%s", &mName.mFirstName[0]);
                        snprintf(&t0->mCharacterEdit.mName.mLastName[0], 9ul, "%s", &mName.mLastName[0]);
                        cCharacterData::stPawnData* t1 = mpEditData;
                        t1->mCharacterEdit.mSex = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3648);
                        unsigned char t2 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 176);
                        t1->mCurrentJob = t2;
                        if (static_cast<unsigned int>(mEdit - 3) > 1) {
                            t1->mShareRange = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 624);
                            sItemManager::getInstance()->setJobEquip(t1->mEquipData, t2);
                            if (mEdit != nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN) {
                                if (mEdit == nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER) {
                                    mCharaRegistRno = REGIST_ROUTINE_PLAYER_SALON_REQ_SV;
                                    return REGIST_RESULT_NONE;
                                } else {
                                    if (mEdit == nGUIExt::CHARA_EDIT_PAWN) {
                                        mCharaRegistRno = REGIST_ROUTINE_REQ_SV;
                                        return REGIST_RESULT_NONE;
                                    } else {
                                        return REGIST_RESULT_ERROR;
                                    }
                                }
                            } else {
                                mCharaRegistRno = REGIST_ROUTINE_PAWN_SALON_REQ_SV;
                                return REGIST_RESULT_NONE;
                            }
                        } else {
                            sItemManager::getInstance()->setJobEquip(t1->mEquipData, t2);
                            if (mEdit != nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN) {
                                if (mEdit == nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER) {
                                    mCharaRegistRno = REGIST_ROUTINE_PLAYER_SALON_REQ_SV;
                                    return REGIST_RESULT_NONE;
                                } else {
                                    if (mEdit == nGUIExt::CHARA_EDIT_PAWN) {
                                        mCharaRegistRno = REGIST_ROUTINE_REQ_SV;
                                        return REGIST_RESULT_NONE;
                                    } else {
                                        return REGIST_RESULT_ERROR;
                                    }
                                }
                            } else {
                                mCharaRegistRno = REGIST_ROUTINE_PAWN_SALON_REQ_SV;
                                return REGIST_RESULT_NONE;
                            }
                        }
                    } else {
                        return REGIST_RESULT_ERROR;
                    }
                } else {
                    return REGIST_RESULT_ERROR;
                }
            } else {
                return REGIST_RESULT_ERROR;
            }
            break;
        }
        case REGIST_ROUTINE_REQ_SV:
        {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->createMyPawn(getSlotNo(), mpEditData);
            mCharaRegistRno = REGIST_ROUTINE_WAIT_SV;
            return REGIST_RESULT_NONE;
        }
        case REGIST_ROUTINE_WAIT_SV:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[58] != sNetworkExt::NET_STAT_ERROR) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[58] == sNetworkExt::NET_STAT_CANCEL) {
                    mCharaRegistRno = REGIST_ROUTINE_END;
                    return REGIST_RESULT_CANCEL;
                } else {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[58] == sNetworkExt::NET_STAT_SUCCESS) {
                        mCharaRegistRno = REGIST_ROUTINE_END;
                        return REGIST_RESULT_SUCCESS;
                    } else {
                        return REGIST_RESULT_NONE;
                    }
                }
            } else {
                mCharaRegistRno = REGIST_ROUTINE_ERROR_DIALOG;
                return REGIST_RESULT_NONE;
            }
            break;
        }
        case REGIST_ROUTINE_PLAYER_SALON_REQ_SV:
        {
            if ((mSalonChargeFlag & 0x40000000u) == 0) {
                if ((((mSalonChargeFlag & 1u) == 0) ? (getSalonChargeFlag() & 2u) : static_cast<unsigned int>(((mSalonChargeFlag & 3u) == 3) ? 3 : 1)) != 0) {
                    if (mpEditRes != nullptr) {
                        if (mpEditRes->mpEditParam != nullptr) {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateCharacterEditInfo(static_cast<unsigned char>(((mSalonChargeFlag & 1u) == 0) ? (getSalonChargeFlag() & 2u) : static_cast<unsigned int>(((mSalonChargeFlag & 3u) == 3) ? 3 : 1)), mpEditData->mCharacterEdit, *mpEditRes->mpEditParam);
                            mCharaRegistRno = REGIST_ROUTINE_PLAYER_SALON_WAIT_SV;
                            return REGIST_RESULT_NONE;
                        } else {
                            return REGIST_RESULT_ERROR;
                        }
                    } else {
                        return REGIST_RESULT_ERROR;
                    }
                } else {
                    mCharaRegistRno = REGIST_ROUTINE_END;
                    return REGIST_RESULT_SUCCESS;
                }
            } else {
                mCharaRegistRno = REGIST_ROUTINE_END;
                return REGIST_RESULT_SUCCESS;
            }
            break;
        }
        case REGIST_ROUTINE_PLAYER_SALON_WAIT_SV:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[477] != sNetworkExt::NET_STAT_ERROR) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[477] == sNetworkExt::NET_STAT_CANCEL) {
                    mCharaRegistRno = REGIST_ROUTINE_END;
                    return REGIST_RESULT_CANCEL;
                } else {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[477] == sNetworkExt::NET_STAT_SUCCESS) {
                        mCharaRegistRno = REGIST_ROUTINE_END;
                        return REGIST_RESULT_SUCCESS;
                    } else {
                        return REGIST_RESULT_NONE;
                    }
                }
            } else {
                mCharaRegistRno = REGIST_ROUTINE_ERROR_DIALOG;
                return REGIST_RESULT_NONE;
            }
            break;
        }
        case REGIST_ROUTINE_PAWN_SALON_REQ_SV:
        {
            if ((mSalonChargeFlag & 0x40000000u) == 0) {
                if ((((mSalonChargeFlag & 1u) == 0) ? (getSalonChargeFlag() & 2u) : static_cast<unsigned int>(((mSalonChargeFlag & 3u) == 3) ? 3 : 1)) != 0) {
                    if (mpEditRes != nullptr) {
                        if (mpEditRes->mpEditParam != nullptr) {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updatePawnEditInfo(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 5120), static_cast<unsigned char>(((mSalonChargeFlag & 1u) == 0) ? (getSalonChargeFlag() & 2u) : static_cast<unsigned int>(((mSalonChargeFlag & 3u) == 3) ? 3 : 1)), mpEditData->mCharacterEdit, *mpEditRes->mpEditParam);
                            mCharaRegistRno = REGIST_ROUTINE_PAWN_SALON_WAIT_SV;
                            return REGIST_RESULT_NONE;
                        } else {
                            return REGIST_RESULT_ERROR;
                        }
                    } else {
                        return REGIST_RESULT_ERROR;
                    }
                } else {
                    mCharaRegistRno = REGIST_ROUTINE_END;
                    return REGIST_RESULT_SUCCESS;
                }
            } else {
                mCharaRegistRno = REGIST_ROUTINE_END;
                return REGIST_RESULT_SUCCESS;
            }
            break;
        }
        case REGIST_ROUTINE_PAWN_SALON_WAIT_SV:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[478] != sNetworkExt::NET_STAT_ERROR) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[478] == sNetworkExt::NET_STAT_CANCEL) {
                    mCharaRegistRno = REGIST_ROUTINE_END;
                    return REGIST_RESULT_CANCEL;
                } else {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[478] == sNetworkExt::NET_STAT_SUCCESS) {
                        mCharaRegistRno = REGIST_ROUTINE_END;
                        return REGIST_RESULT_SUCCESS;
                    } else {
                        return REGIST_RESULT_NONE;
                    }
                }
            } else {
                mCharaRegistRno = REGIST_ROUTINE_ERROR_DIALOG;
                return REGIST_RESULT_NONE;
            }
            break;
        }
        case REGIST_ROUTINE_ERROR_DIALOG:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                mCharaRegistRno = REGIST_ROUTINE_END;
                return REGIST_RESULT_FAILED;
            } else {
                return REGIST_RESULT_NONE;
            }
            break;
        }
        default:
        {
            return REGIST_RESULT_NONE;
        }
    }
}

void uCharacterEdit::moveEnd() {
}

cEditParam* uCharacterEdit::getEditParam() {
    if (mpEditRes != nullptr) {
        return mpEditRes->mpEditParam;
    } else {
        return nullptr;
    }
}

void uCharacterEdit::setJobEquip(nCharacterData::stEquipData& Data, u8 job) {
    u32 jobIndex = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(job));
    Data.setEquip(static_cast<u8>(1), equip_tbl[jobIndex].wepMain, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(2), equip_tbl[jobIndex].wepSub, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(5), equip_tbl[jobIndex].wearBody, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(8), equip_tbl[jobIndex].wearLeg, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(3), equip_tbl[jobIndex].protectHelm, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(4), equip_tbl[jobIndex].protectBody, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(6), equip_tbl[jobIndex].protectArm, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(7), equip_tbl[jobIndex].protectLeg, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(9), equip_tbl[jobIndex].accesory, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(10), equip_tbl[jobIndex].jewelry1, static_cast<u8>(0));
    Data.setEquip(static_cast<u8>(11), equip_tbl[jobIndex].jewelry2, static_cast<u8>(0));
}

u32 uCharacterEdit::checkDiffEditParam(cEditParam* pEditParam, bool isChangeReq) {
    if (mpGUIEdit == nullptr || pEditParam == nullptr) {
        return 4;
    }
    cEditParam* pSrcParam = mpCompareEditParam;
    if (pSrcParam == nullptr) {
        return 4;
    }
    if (pSrcParam == pEditParam) {
        return 4;
    }
    u32 resultFlag = nCharacterEdit::EDIT_UPDATE_FLAG_NONE;
    for (u32 i = 0; i < nCharacterEdit::EDIT_TYPE_MAX; i++) {
        nCharacterEdit::EDIT_TYPE type = static_cast<nCharacterEdit::EDIT_TYPE>(i);
        if (getEditValueParameter(type, pSrcParam) != nullptr) {
            cEditValue* p1 = getEditValueParameter(type, pSrcParam);
            cEditValue* p2 = getEditValueParameter(type, pEditParam);
            if (p1 != nullptr && p2 != nullptr) {
                if (isChangeEditValue(p1, p2)) {
                    if (isChangeReq) {
                        applyChangeReq(type);
                    }
                    resultFlag |= getChageNeed(type);
                }
            }
        } else {
            MtProperty data1 = getPropertyEditParameter(type, pSrcParam);
            if (getEditParameter(type, pSrcParam) != getEditParameter(type, pEditParam)) {
                if (isChangeReq) {
                    applyChangeReq(type);
                }
                resultFlag |= getChageNeed(type);
            }
        }
    }
    return resultFlag;
}

bool uCharacterEdit::checkGoldStoneSaveMove() {
    switch (mSaveLoadRno) {
        case EDIT_SAVE_LOAD_ROUTINE_INIT:
        {
            if (mpSaveLoadFlow != nullptr) {
                mpSaveLoadFlow->kill();
                mpSaveLoadFlow = nullptr;
            }
            mpSaveLoadFlow = new (16u) uEditSaveLoadFlow;
            if (mpSaveLoadFlow == nullptr) {
                return true;
            }
            const cEditParam* pEditParam = getEditParam();
            if (pEditParam == nullptr) {
                return true;
            }
            mpSaveLoadFlow->setCharacterEdit(this);
            mpSaveLoadFlow->setGmdDialog(mpGmdDialog);
            mpSaveLoadFlow->startSaveLoad(nEditSaveLoadFlow::MODE_SAVE);
            MT_CTSTR firstName = mName.mFirstName;
            MT_CTSTR lastName = mName.mLastName;
            s32 bodyType = pEditParam->mBodyType;
            mpSaveLoadFlow->setCharaInfo(bodyType, firstName, lastName);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpSaveLoadFlow, sUnitExt::GPT_UI_SUB);
            mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_WAIT;
            break;
        }
        case EDIT_SAVE_LOAD_ROUTINE_WAIT:
        {
            if (mpSaveLoadFlow == nullptr) {
                return true;
            }
            if (!mpSaveLoadFlow->isBusy()) {
                mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_END;
            }
            break;
        }
        case EDIT_SAVE_LOAD_ROUTINE_END:
        {
            return true;
        }
        default:
        {
            break;
        }
    }
    return false;
}

void uCharacterEdit::setCharName(CHAR_NAME& name) {
    setFirstName(name.getFirstName());
    setLastName(name.getLastName());
}

void uCharacterEdit::setFirstName(MT_CTSTR str) {
    MtString tmp;
    cGUIUtility::convertEditNameString(tmp, str);
    mName.setFirstName(tmp);
}

void uCharacterEdit::setLastName(MT_CTSTR str) {
    MtString tmp;
    cGUIUtility::convertEditNameString(tmp, str);
    snprintf(mName.mLastName, sizeof(mName.mLastName), "%s", tmp.ptr());
}

void uCharacterEdit::resetRedoUndo() {
    u32 length = mUndoList.size();
    for (u32 i = 0; i < length; i++) {
        mUndoList[i].resetUndoData();
    }
    mUndoNowMax = 0;
    mUndoLocal = 0;
    registerRedoUndo(nCharacterEdit::EDIT_TYPE_REDOUNDO_INIT);
    if (mpGUIEdit != nullptr) {
        mpGUIEdit->callbackResetUndoRedo();
    }
}

void uCharacterEdit::applyRedoUndo(cUndoData& data, bool isUndo) {
    mBodyType = data.mBodyType;
    mNeedBodyPreset = data.mNeedBodyPreset;
    if (data.mEdit == nCharacterEdit::EDIT_TYPE_REDOUNDO_INIT) {
        initEdit(true);
        if (mpGUIEdit != nullptr) {
            mpGUIEdit->callbackApplyUndoRedo(data, isUndo);
        }
    } else {
        if (data.mEdit == nCharacterEdit::EDIT_TYPE_PRISET) {
            changeBodyPreset();
            if (mpGUIEdit != nullptr) {
                mpGUIEdit->callbackApplyUndoRedo(data, isUndo);
            }
        } else {
            cEditParam* t0 = data.mpEditParam;
            if (t0 != nullptr) {
                if (mpEditRes != nullptr) {
                    if (mpEditRes->mpEditParam != nullptr) {
                        mpEditRes->mpEditParam->copy(t0, true);
                        if (mpCompareEditParam != nullptr) {
                            if (cGUIUtility::isSalon(mEdit)) {
                                mpCompareEditParam->copy(t0, false);
                                searchDiffEditParam(mPalorParam.mpEditParam, true);
                            }
                        }
                    }
                }
            }
            if (mpGUIEdit != nullptr) {
                mpGUIEdit->callbackApplyUndoRedo(data, isUndo);
            }
        }
    }
}

void uCharacterEdit::changeBodyPreset() {
    mBodyPreset = mNeedBodyPreset;
    MtString path("obj\\pl\\pl000000\\edit\\preset\\body\\");
    MtString addPath;
    addPath.format("body_%04d_%02d", mBodyPreset, mBodyType);
    path += addPath;
    rCharacterEdit* pRes = static_cast<rCharacterEdit*>(sArchiveManager::getInstance()->createRes(rCharacterEdit::DTI, path, 1, false));
    if (getEditParam() != nullptr && pRes != nullptr) {
        saveTemp();
        mergeParamSlider(pRes->mpEditParam);
        if (pRes->mpEditParam != nullptr) {
            copyEditParam(pRes->mpEditParam);
        }
        loadTemp();
    }
    setModel(false);
    changeCoordinate(true);
    if (pRes != nullptr) {
        pRes->release();
    }
}

void uCharacterEdit::execUndo() {
    if (!isAbleUndo()) {
        return;
    }
    mUndoNowMax--;
    mUndoLocal--;
    if (mUndoLocal < 0) {
        mUndoLocal += mUndoList.size();
    }
    s32 idx = mUndoLocal - 1;
    if (idx < 0) {
        idx += mUndoList.size();
    }
    if (getEditParam() != nullptr) {
        applyRedoUndo(mUndoList[idx], true);
        setModel(false);
    }
    mIsVoiceCallReq = false;
}

bool uCharacterEdit::isAbleUndo() const {
    return mUndoNowMax > 1;
}

void uCharacterEdit::execRedo() {
    if (mUndoNowMax < mUndoMax) {
        mUndoNowMax = mUndoNowMax + 1;
        s32 t0 = mUndoLocal;
        mUndoLocal = t0 + ((t0 <= 6) ? 1 : (-7));
        if (mpEditRes != nullptr) {
            if (mpEditRes->mpEditParam != nullptr) {
                applyRedoUndo(mUndoList.elems[static_cast<unsigned int>((static_cast<unsigned int>(t0) <= 7) ? t0 : 0)], false);
                setModel(false);
            }
        }
        mIsVoiceCallReq = false;
    }
}

bool uCharacterEdit::isAbleRedo() const {
    return mUndoNowMax < mUndoMax;
}

void uCharacterEdit::requestVoice() {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    cEditParam* pParam = getEditParam();
    if (pParam == nullptr) {
        return;
    }
    stopVoice();
    mIsVoiceCallReq = true;
    mpCharacterEdit->updateVoice();
}

void uCharacterEdit::stopVoice() {
    switch (mEdit) {
    case nGUIExt::CHARA_EDIT_PLAYER:
    case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PLAYER: {
        rSoundRequest* pVoiceRes = mpCharacterEdit->getVoiceRes();
        if (pVoiceRes != nullptr) {
            if (mConThisId != 0) {
                sSound::getInstance()->stopSe(pVoiceRes, reqPLTbl[mVoiceReqNoOld], mConThisId, false);
                mConThisId = 0;
            }
        }
        break;
    }
    case nGUIExt::CHARA_EDIT_PAWN:
    case nGUIExt::CHARA_EDIT_BEAUTY_PARLOR_PAWN: {
        rSoundStreamRequest* pVoiceStreamRes = mpCharacterEdit->getVoiceStreamRes();
        if (pVoiceStreamRes != nullptr) {
            if (mConThisId != 0) {
                static_cast<sSoundExt*>(sSound::getInstance())->stopStream(pVoiceStreamRes, reqPawnTbl[mVoiceReqNoOld], mConThisId, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
                mConThisId = 0;
            }
        }
        break;
    }
    default:
        break;
    }
}

void uCharacterEdit::changeMotion(bool isActionEnd) {
    cpActionManager* v0_1;
    if (mpModel != nullptr) {
        v0_1 = mpModel->getActMgrPtr();
        if (v0_1 != nullptr) {
            if (isActionEnd) {
                if (!v0_1->isEndAction()) {
                    return;
                }
            }
        } else {
            return;
        }
    } else {
        return;
    }
    unsigned int v1_0;
    if ((mActNo + 1) < mActNoMax) {
        v1_0 = mActNo + 1;
    } else {
        v1_0 = 0;
    }
    mActNo = static_cast<s32>(v1_0);
    v0_1->setAction(static_cast<u32>(mpActTable[static_cast<int>(v1_0)]), false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

cEditValue* uCharacterEdit::getEditValueParameter(nCharacterEdit::EDIT_TYPE type, cEditParam* pParam) {
    MtProperty prop = getPropertyEditParameter(type, pParam);
    if (prop.getType() == MtProperty::TYPE_CLASS) {
        MtObject* pObj = prop.getClass();
        if (pObj != nullptr && pObj->getDTI() == cEditValue::DTI) {
            return static_cast<cEditValue*>(pObj);
        }
    }
    return nullptr;
}

void uCharacterEdit::changeTypeSex() {
    mBodyPreset = -1;
    mNeedBodyPreset = getDefaultPresetNo();
    cEditParam* pEditParam = getEditParam();
    if (pEditParam != nullptr) {
        pEditParam->mBodyType = mBodyType;
        changeDefaultVoice();
    }
    resetRedoUndo();
    changeActionTbl();
}

void uCharacterEdit::changeFaceAnime(bool increment) {
    if (mpModel == nullptr) {
        return;
    }
    if (!increment) {
        mFaceAnimeNo = MOT_FACE_MABATAKI;
    }
    if (mFaceAnimeNo >= MOT_FACE_MAX) {
        if (mpModel->isMotionEnd(MOT_BLEND1) || mpModel->getMotionNo(MOT_BLEND1) == MOT_FACE_MABATAKI) {
            mFaceAnimeNo = MOT_FACE_START;
            setFaceAnime(mFaceAnimeNo, false);
        } else {
            setFaceAnime(0xffff, false);
            mFaceAnimeNo = MOT_FACE_START;
            return;
        }
    } else {
        setFaceAnime(mFaceAnimeNo, false);
    }
    mFaceAnimeNo++;
}

void uCharacterEdit::lockCameraMove() {
    if (mpCamera == nullptr) {
        return;
    }
    mpCamera->mIsLock = true;
}

void uCharacterEdit::loadEditData(const cStorageDataEdit& strageData) {
    if (mpEditRes == nullptr) {
        return;
    }
    cEditParam* pEditParam = mpEditRes->mpEditParam;
    if (pEditParam == nullptr) {
        return;
    }
    if (getModel() == nullptr) {
        return;
    }
    cpCharacterEdit* pCpCharaEdit = findCpCharacterEdit();
    if (pCpCharaEdit == nullptr) {
        return;
    }
    if (strageData.mBodyType != pEditParam->mBodyType) {
        return;
    }
    pEditParam->copyFromStrageData(&strageData);
    pCpCharaEdit->mUpdateAllReq = true;
    if (mpCompareEditParam != nullptr) {
        if (cGUIUtility::isSalon(mEdit)) {
            mpCompareEditParam->copy(pEditParam, false);
            searchDiffEditParam(mPalorParam.mpEditParam, true);
        }
    }
    registerRedoUndo(nCharacterEdit::EDIT_TYPE_LOAD);
}

void uCharacterEdit::changeShape(nCharacterEdit::EDIT_TYPE type, f32 value, s32 ev, MtObject* pPartsPointer, bool isRegistRedoUndo) {
    if (type == nCharacterEdit::EDIT_TYPE_NONE) {
        return;
    }
    if (isInActiveEdit(type, getBodyType())) {
        return;
    }
    if (ev == nCharacterEdit::PARTS_EVENT_CANCEL) {
        if (type == nCharacterEdit::EDIT_TYPE_PRISET) {
            return;
        }
    }
    
    nCharacterEdit::PARTS_EVENT partsEvent = static_cast<nCharacterEdit::PARTS_EVENT>(ev);
    if (getEditValueParameter(type, getEditParam()) != nullptr) {
        customEditValue(type, value);
        if (partsEvent == nCharacterEdit::PARTS_EVENT_DECIDE) {
            copyCompareEditParam(getEditParam());
            if (isRegistRedoUndo) {
                registerRedoUndo(type);
            }
        }
        return;
    }
    
    bool isOverWrite = type == nCharacterEdit::EDIT_TYPE_PRISET;
    if (!setEditParameter(type, value, getEditParam()) && !isOverWrite) {
        uGUICharaEditPartsWrap::cPartsBase* pBase;
        uGUIBase::kindCast(pBase, pPartsPointer);
        if (pBase != nullptr && partsEvent == nCharacterEdit::PARTS_EVENT_DECIDE) {
            copyCompareEditParam(getEditParam());
        }
        return;
    }
    
    if (mpCharacterEdit == nullptr) {
        return;
    }
    if (partsEvent == nCharacterEdit::PARTS_EVENT_DECIDE) {
        copyCompareEditParam(getEditParam());
    }
    
    switch (type) {
        case nCharacterEdit::EDIT_TYPE_SEX:
            changeTypeSex();
            changeBodyPreset();
            return;
        case nCharacterEdit::EDIT_TYPE_PRISET:
            changeBodyPreset();
            break;
        case nCharacterEdit::EDIT_TYPE_HAIR:
            mpCharacterEdit->updateHairReq();
            break;
        case nCharacterEdit::EDIT_TYPE_BEARD:
            mpCharacterEdit->updateBeardReq();
            break;
        case nCharacterEdit::EDIT_TYPE_EYE:
            mpCharacterEdit->updateEyePresetReq();
            break;
        case nCharacterEdit::EDIT_TYPE_MOUSE:
            mpCharacterEdit->updateMouthPresetReq();
            break;
        case nCharacterEdit::EDIT_TYPE_EYEBLOW_TEX_NO:
            mpCharacterEdit->updateEyebrowReq();
            break;
        case nCharacterEdit::EDIT_TYPE_MAKEUP:
            mpCharacterEdit->updateMakeupReq();
            break;
        case nCharacterEdit::EDIT_TYPE_NOSE:
            mpCharacterEdit->updateNosePresetReq();
            break;
        case nCharacterEdit::EDIT_TYPE_SCAR:
            mpCharacterEdit->updateScarReq();
            break;
        default:
            break;
    }
    
    if (isRegistRedoUndo) {
        registerRedoUndo(type);
    }
}

MtProperty uCharacterEdit::getPropertyEditParameter(nCharacterEdit::EDIT_TYPE type, cEditParam* pParam) {
    if (pParam == nullptr) {
        return MtProperty::Null;
    }
    switch (type) {
    case nCharacterEdit::EDIT_TYPE_SEX: return MtProperty(this, "mBodyType", reinterpret_cast<s32*>(&mBodyType), 0, 0);
    case nCharacterEdit::EDIT_TYPE_BEARD: return MtProperty(this, "pParam->mBeard", &pParam->mBeard, 0, 0);
    case nCharacterEdit::EDIT_TYPE_COLOR_SKIN: return MtProperty(this, "pParam->mColorSkin", &pParam->mColorSkin, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYE_COLOR_L: return MtProperty(this, "pParam->mColorLEye", &pParam->mColorLEye, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYE_COLOR_R: return MtProperty(this, "pParam->mColorREye", &pParam->mColorREye, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYEBLOW_COLOR: return MtProperty(this, "pParam->mColorEyebrow", &pParam->mColorEyebrow, 0, 0);
    case nCharacterEdit::EDIT_TYPE_HAIR_COLOR: return MtProperty(this, "pParam->mColorHair", &pParam->mColorHair, 0, 0);
    case nCharacterEdit::EDIT_TYPE_BEARD_COLOR: return MtProperty(this, "pParam->mColorBeard", &pParam->mColorBeard, 0, 0);
    case nCharacterEdit::EDIT_TYPE_MAKEUP_COLOR: return MtProperty(this, "pParam->mColorMakeup", &pParam->mColorMakeup, 0, 0);
    case nCharacterEdit::EDIT_TYPE_HAIR: return MtProperty(this, "pParam->mHair", &pParam->mHair, 0, 0);
    case nCharacterEdit::EDIT_TYPE_MAKEUP: return MtProperty(this, "pParam->mMakeup", &pParam->mMakeup, 0, 0);
    case nCharacterEdit::EDIT_TYPE_WRINKLE: return MtProperty(this, "pParam->mWrinkle", &pParam->mWrinkle, 0, 0);
    case nCharacterEdit::EDIT_TYPE_SCAR: return MtProperty(this, "pParam->mScar", &pParam->mScar, 0, 0);
    case nCharacterEdit::EDIT_TYPE_SOKUTOUBU: return MtProperty(this, "pParam->mSokutoubu", &pParam->mSokutoubu, 0, 0);
    case nCharacterEdit::EDIT_TYPE_HITAI: return MtProperty(this, "pParam->mHitai", &pParam->mHitai, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYE: return MtProperty(this, "pParam->mEyePresetNo", &pParam->mEyePresetNo, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYE_HITOMI_SIZE: return MtProperty(this, "pParam->mHitomiookisa", &pParam->mHitomiookisa, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYE_SIZE: return MtProperty(this, "pParam->mMeookisa", &pParam->mMeookisa, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYE_ANGLE: return MtProperty(this, "pParam->mMekaiten", &pParam->mMekaiten, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYE_INTERVAL: return MtProperty(this, "pParam->mKannkaku", &pParam->mKannkaku, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYE_HEIGHT: return MtProperty(this, "pParam->mMimijyouge", &pParam->mMimijyouge, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYE_MABISASI_UPDOWN: return MtProperty(this, "pParam->mMabisasijyouge", &pParam->mMabisasijyouge, 0, 0);
    case nCharacterEdit::EDIT_TYPE_NOSE: return MtProperty(this, "pParam->mNosePresetNo", &pParam->mNosePresetNo, 0, 0);
    case nCharacterEdit::EDIT_TYPE_NOSE_POS_Y: return MtProperty(this, "pParam->mHanajyouge", &pParam->mHanajyouge, 0, 0);
    case nCharacterEdit::EDIT_TYPE_NOSE_SIZE_X: return MtProperty(this, "pParam->mHanahaba", &pParam->mHanahaba, 0, 0);
    case nCharacterEdit::EDIT_TYPE_NOSE_HEIGHT: return MtProperty(this, "pParam->mHanatakasa", &pParam->mHanatakasa, 0, 0);
    case nCharacterEdit::EDIT_TYPE_NOSE_DIR: return MtProperty(this, "pParam->mHanakakudo", &pParam->mHanakakudo, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYEBLOW_TEX_NO: return MtProperty(this, "pParam->mEyebrowTexNo", &pParam->mEyebrowTexNo, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYEBLOW_UV_OFFSET_X: return MtProperty(this, "pParam->mEyebrowUVOffsetX", &pParam->mEyebrowUVOffsetX, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYEBLOW_UV_OFFSET_Y: return MtProperty(this, "pParam->mEyebrowUVOffsetY", &pParam->mEyebrowUVOffsetY, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYEBLOW_MAYUKAITEN: return MtProperty(this, "pParam->mMayukaiten", &pParam->mMayukaiten, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYEBLOW_MIKEN_TAKASA: return MtProperty(this, "pParam->mMikentakasa", &pParam->mMikentakasa, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EYEBLOW_MIKEN_HABA: return MtProperty(this, "pParam->mMikenhaba", &pParam->mMikenhaba, 0, 0);
    case nCharacterEdit::EDIT_TYPE_MOUSE: return MtProperty(this, "pParam->mMouthPresetNo", &pParam->mMouthPresetNo, 0, 0);
    case nCharacterEdit::EDIT_TYPE_HANAKUCHI_UPDOWN: return MtProperty(this, "pParam->mHanakuchijyouge", &pParam->mHanakuchijyouge, 0, 0);
    case nCharacterEdit::EDIT_TYPE_AGO_ZENGO: return MtProperty(this, "pParam->mAgozengo", &pParam->mAgozengo, 0, 0);
    case nCharacterEdit::EDIT_TYPE_KUCHI_HABA: return MtProperty(this, "pParam->mKuchihaba", &pParam->mKuchihaba, 0, 0);
    case nCharacterEdit::EDIT_TYPE_KUCHI_ATSUSA: return MtProperty(this, "pParam->mKuchiatsusa", &pParam->mKuchiatsusa, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EAR_SIZE: return MtProperty(this, "pParam->mMimiookisa", &pParam->mMimiookisa, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EAR_DIR: return MtProperty(this, "pParam->mMimimuki", &pParam->mMimimuki, 0, 0);
    case nCharacterEdit::EDIT_TYPE_EAR_ELF: return MtProperty(this, "pParam->mElfmimi", &pParam->mElfmimi, 0, 0);
    case nCharacterEdit::EDIT_TYPE_HOBONE_UPDOWN: return MtProperty(this, "pParam->mHohobonejyouge", &pParam->mHohobonejyouge, 0, 0);
    case nCharacterEdit::EDIT_TYPE_HOBONE_VALUE: return MtProperty(this, "pParam->mHohoboneryou", &pParam->mHohoboneryou, 0, 0);
    case nCharacterEdit::EDIT_TYPE_HOHONIKU: return MtProperty(this, "pParam->mHohoniku", &pParam->mHohoniku, 0, 0);
    case nCharacterEdit::EDIT_TYPE_ERAHONE_JYOUGE: return MtProperty(this, "pParam->mErahonejyouge", &pParam->mErahonejyouge, 0, 0);
    case nCharacterEdit::EDIT_TYPE_ERAHONE_HABA: return MtProperty(this, "pParam->mErahonehaba", &pParam->mErahonehaba, 0, 0);
    case nCharacterEdit::EDIT_TYPE_AGOSAKI_JYOUGE: return MtProperty(this, "pParam->mAgosakijyouge", &pParam->mAgosakijyouge, 0, 0);
    case nCharacterEdit::EDIT_TYPE_AGOSAKI_HABA: return MtProperty(this, "pParam->mAgosakihaba", &pParam->mAgosakihaba, 0, 0);
    case nCharacterEdit::EDIT_TYPE_MOTION_FILTER: return MtProperty(this, "pParam->mMotionFilter", &pParam->mMotionFilter, 0, 0);
    case nCharacterEdit::EDIT_TYPE_HEIGHT: return MtProperty(this, "pParam->mHeight", &pParam->mHeight, 0, 0);
    case nCharacterEdit::EDIT_TYPE_HEAD_SIZE: return MtProperty(this, "pParam->mHeadSize", &pParam->mHeadSize, 0, 0);
    case nCharacterEdit::EDIT_TYPE_NECK_POS: return MtProperty(this, "pParam->mNeckOffset", &pParam->mNeckOffset, 0, 0);
    case nCharacterEdit::EDIT_TYPE_NECK_SCALE: return MtProperty(this, "pParam->mNeckScale", &pParam->mNeckScale, 0, 0);
    case nCharacterEdit::EDIT_TYPE_SHOULDER_SIZE: return MtProperty(this, "pParam->mUpperBodyScaleX", &pParam->mUpperBodyScaleX, 0, 0);
    case nCharacterEdit::EDIT_TYPE_KUBIRE: return MtProperty(this, "pParam->mBellySize", &pParam->mBellySize, 0, 0);
    case nCharacterEdit::EDIT_TYPE_CHEST: return MtProperty(this, "pParam->mTeatScale", &pParam->mTeatScale, 0, 0);
    case nCharacterEdit::EDIT_TYPE_WRIST_SIZE: return MtProperty(this, "pParam->mTekubiSize", &pParam->mTekubiSize, 0, 0);
    case nCharacterEdit::EDIT_TYPE_WEST_POS: return MtProperty(this, "pParam->mKoshiOffset", &pParam->mKoshiOffset, 0, 0);
    case nCharacterEdit::EDIT_TYPE_WEST_SIZE: return MtProperty(this, "pParam->mKoshiSize", &pParam->mKoshiSize, 0, 0);
    case nCharacterEdit::EDIT_TYPE_FOOT_SIZE: return MtProperty(this, "pParam->mAnkleOffset", &pParam->mAnkleOffset, 0, 0);
    case nCharacterEdit::EDIT_TYPE_FAT: return MtProperty(this, "pParam->mFat", &pParam->mFat, 0, 0);
    case nCharacterEdit::EDIT_TYPE_MASSLE: return MtProperty(this, "pParam->mMuscle", &pParam->mMuscle, 0, 0);
    case nCharacterEdit::EDIT_TYPE_VOICE: return MtProperty(this, "pParam->mVoice", &pParam->mVoice, 0, 0);
    case nCharacterEdit::EDIT_TYPE_VOICE_PITCH: return MtProperty(this, "pParam->mVoicePitch", &pParam->mVoicePitch, 0, 0);
    case nCharacterEdit::EDIT_TYPE_PERSONAL: return MtProperty(this, "pParam->mPersonality", &pParam->mPersonality, 0, 0);
    case nCharacterEdit::EDIT_TYPE_VOICE_FREQUENTLY: return MtProperty(this, "pParam->mSpeechFreq", &pParam->mSpeechFreq, 0, 0);
    case nCharacterEdit::EDIT_TYPE_PRISET: return MtProperty(this, "mNeedBodyPreset", &mNeedBodyPreset, 0, 0);
    default: return MtProperty::Null;
    }
}

s32 uCharacterEdit::getEditParameter(nCharacterEdit::EDIT_TYPE type, cEditParam* pParam) {
    MtProperty prop = getPropertyEditParameter(type, pParam);
    switch (prop.getType()) {
        case MtProperty::TYPE_U32:
        case MtProperty::TYPE_S32:
        case MtProperty::TYPE_F32:
            return prop.getS32();
        default:
            break;
    }
    return -10;
}

f32 uCharacterEdit::getEditValue(nCharacterEdit::EDIT_TYPE type, cEditParam* pParam) {
    cEditValue* pValue = getEditValueParameter(type, pParam);
    if (pValue != nullptr) {
        return pValue->getValue();
    }
    return static_cast<f32>(getEditParameter(type, pParam));
}

void uCharacterEdit::randamFace() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mpCharacterEdit == nullptr) {
        return;
    }
    if (mpEditRes != nullptr) {
        if (mpEditRes->mpEditParam != nullptr) {
            mpEditRes->mpEditParam->mRandomRangeFace = 0.0f;
        }
    }
    mpModel->mpCharacterEdit->randomFace();
    mpModel->mpCharacterEdit->mUpdateAllReq = true;
    if (mpEditRes != nullptr) {
        cEditParam* t0 = mpEditRes->mpEditParam;
        if (t0 != nullptr) {
            if (mpCompareEditParam != nullptr) {
                if (cGUIUtility::isSalon(mEdit)) {
                    mpCompareEditParam->copy(t0, false);
                    searchDiffEditParam(mPalorParam.mpEditParam, true);
                }
            }
        }
        registerRedoUndo(nCharacterEdit::EDIT_TYPE_REDOUNDO_RANDOM);
    } else {
        registerRedoUndo(nCharacterEdit::EDIT_TYPE_REDOUNDO_RANDOM);
    }
}

s32 uCharacterEdit::searchDiffEditParam(cEditParam* pParam, bool isChangeReq) {
    if (mpGUIEdit == nullptr || pParam == nullptr) {
        return 0;
    }
    if (pParam == mpCompareEditParam) {
        return 0;
    }
    cEditParam* pSrc = mpCompareEditParam;
    if (pSrc == nullptr) {
        return 0;
    }
    
    initCategoryParamList();
    
    s32 ret = 0;
    for (u32 i = 0; i < nCharacterEdit::EDIT_TYPE_MAX; i++) {
        nCharacterEdit::EDIT_TYPE type = static_cast<nCharacterEdit::EDIT_TYPE>(i);
        if (getEditValueParameter(type, pSrc) != nullptr) {
            cEditValue* p1 = getEditValueParameter(type, pSrc);
            cEditValue* p2 = getEditValueParameter(type, pParam);
            if (p1 != nullptr && p2 != nullptr) {
                if (isChangeEditValue(p1, p2)) {
                    if (isChangeReq) {
                        applyChangeReq(type);
                    }
                    ret++;
                }
            }
        } else {
            s32 param1 = getEditParameter(type, pSrc);
            s32 param2 = getEditParameter(type, pParam);
            if (param1 != param2) {
                if (isChangeReq) {
                    applyChangeReq(type);
                }
                ret++;
            }
        }
    }
    return ret;
}

void uCharacterEdit::updatePartsAll() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mpCharacterEdit == nullptr) {
        return;
    }
    mpModel->mpCharacterEdit->mUpdateAllReq = true;
}

void uCharacterEdit::setParlorEditParam(cEditParam* p) {
    if (p == nullptr) {
        return;
    }
    if (mPalorParam.mpEditParam == nullptr) {
        return;
    }
    mPalorParam.mpEditParam->copy(p, false);
}

nCharacterEdit::EDIT_UPDATE_FLAG uCharacterEdit::getChageNeed(nCharacterEdit::EDIT_TYPE type) const {
    static nCharacterEdit::EDIT_UPDATE_FLAG CHARGE_TYPE_TBL[72] = {
        nCharacterEdit::EDIT_UPDATE_FLAG_NONE, nCharacterEdit::EDIT_UPDATE_FLAG_NONE,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY, nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_FREE, nCharacterEdit::EDIT_UPDATE_FLAG_FREE,
        nCharacterEdit::EDIT_UPDATE_FLAG_PAY,
        nCharacterEdit::EDIT_UPDATE_FLAG_FREE, nCharacterEdit::EDIT_UPDATE_FLAG_FREE,
        nCharacterEdit::EDIT_UPDATE_FLAG_NONE, nCharacterEdit::EDIT_UPDATE_FLAG_NONE,
        nCharacterEdit::EDIT_UPDATE_FLAG_NONE, nCharacterEdit::EDIT_UPDATE_FLAG_NONE,
    };
    nCharacterEdit::EDIT_UPDATE_FLAG flag = CHARGE_TYPE_TBL[type];
    if (isInActiveEdit(type, getBodyType())) {
        flag = nCharacterEdit::EDIT_UPDATE_FLAG_NONE;
    }
    return flag;
}

MT_CTSTR uCharacterEdit::getSndPitchSearchName() const {
    if (static_cast<unsigned int>(mEdit - 1) <= 3) {
        return [](unsigned int x) -> const char* { switch (x) { case 0u: return "RES_ID_VOICE_PITCH_SPL"; case 1u: return "RES_ID_VOICE_PITCH_PAWN_SPL"; case 2u: return "RES_ID_VOICE_PITCH_SPL"; case 3u: return "RES_ID_VOICE_PITCH_PAWN_SPL"; default: return "RES_ID_VOICE_PITCH_SPL"; } }(static_cast<unsigned int>(mEdit - 1));
    } else {
        return "RES_ID_VOICE_PITCH";
    }
}

MT_CTSTR uCharacterEditBase::getSndPitchSearchName() const {
    return "RES_ID_VOICE_PITCH";
}

void uCharacterEdit::registerCategoryParamList(s32 category, s32 editType) {
    if (mIsRegistedParamList) {
        return;
    }
    cEditParamList* t0 = new (16u) cEditParamList;
    t0->mEditType = editType;
    u32 t1 = mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mLength;
    u32 t2 = mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mBufsiz;
    if (t1 < t2) {
        mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mLength = t1 + 1u;
        mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mpArray[t1] = static_cast<MtObject*>(t0);
    } else {
        void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
        memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
        memcpy(t3, static_cast<const void*>(mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mpArray), static_cast<size_t>(mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mpArray));
        mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mpArray = static_cast<MtObject* *>(t3);
        mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mBufsiz = t2 + 32u;
        u32 t4 = mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mLength;
        mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mLength = t4 + 1u;
        mCategporyParamListArray.elems[(static_cast<unsigned int>(category) <= 16) ? static_cast<unsigned int>(category) : 0u].mpArray[t4] = static_cast<MtObject*>(t0);
    }
}

void uCharacterEdit::applyStageType() {
    if (static_cast<unsigned int>(mEdit - 3) <= 1) {
        mStageType = 2;
    } else {
        if (mEdit == nGUIExt::CHARA_EDIT_PAWN) {
            mStageType = 1;
        }
    }
}

void uCharacterEdit::setCharacterData(cCharacterData* pData) {
    mpCharData = pData;
}

void uCharacterEdit::setSlotNo(s32 slotNo) {
    mSlotNo = slotNo;
}

void uCharacterEdit::setEditPawnData(cCharacterData::stPawnData* pData) {
    mpEditData = pData;
}

bool uCharacterEdit::isChargedVoiceData(u32 voiceType, u32 voiceUID) const {
    u32 length = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPawnVoiceList.mLength;
    if (length != 0) {
        MtObject* * v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPawnVoiceList.mpArray;
        for (u32 i = 0;;) {
            if (v0_4[i] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4[i]) + 8)) == voiceType) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4[i]) + 12)) == voiceUID) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_4[i]) + 16)) != 0) {
                            return true;
                        }
                    }
                }
            }
            if ((i + 1u) < length) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

void uCharacterEdit::saveStageIconInfo(const nCharacterEdit::stStageIconCash& info, u32 index) {
    mStageEquipChash.mStageIconCash.elems[(index <= 11u) ? index : 0u].mIsLeft = info.mIsLeft;
    mStageEquipChash.mIsSaved = true;
}

void uCharacterEdit::saveEquipIconInfo(nCharacterEdit::stEquipIconCash info, u32 index) {
    mStageEquipChash.mEquipIconCash[index].copy(info);
    mStageEquipChash.mIsSaved = true;
}

void uCharacterEdit::addCountInitWarn(nCharacterEdit::EDIT_WARN_TYPE category) {
    mInitWarnCount[category] = mInitWarnCount[category] + 1u;
}

bool uCharacterEdit::isRewardParts(nCharacterEdit::PALETTE palette, u32 partsID) const {
    bool isReward = false;
    s32 partsNum = getPaletteNum(palette);
    const MtTypedArray<nCharacterEdit::cPaletteParams>& palettes = mPaletteParams[palette];
    for (s32 i = 0; i < partsNum; i++) {
        nCharacterEdit::cPaletteParams* pPaletteParam = palettes[i];
        if (pPaletteParam != nullptr && pPaletteParam->mUID == partsID && (pPaletteParam->mFlag & 16) != 0) {
            isReward = true;
            break;
        }
    }
    return isReward;
}

MtObject* cUndoData::MyDTI::newInstance() const {
    return new (16u) cUndoData;
}

cUndoData::~cUndoData() {
    if (mpEditParam == nullptr) {
        return;
    }
    delete mpEditParam;
    mpEditParam = nullptr;
}

uCharacterEdit::cParlorParam::~cParlorParam() {
    if (mpEditParam == nullptr) {
        return;
    }
    delete mpEditParam;
    mpEditParam = nullptr;
}

MtObject* uCharacterEditCameraBase::MyDTI::newInstance() const {
    return new (16u) uCharacterEditCameraBase;
}

MtObject* uCharacterEditCameraBase::cLimit::MyDTI::newInstance() const {
    return new (16u) uCharacterEditCameraBase::cLimit;
}

void uCharacterEditCameraBase::cLimit::operator delete(void* p_addr) {
    uCharacterEditCameraBase::cLimit::getAllocator()->memFree(p_addr);
}

uCharacterEditCameraBase::uCharacterEditCameraBase() {
    mWaitFrame = 0;
    mLength = 200.0f;
    mRotateLS = MtVector3::Zero;
    mRotateRS = MtVector3::Zero;
    mCameraMode = CAMERA_MOVE_NONE;
    mAngle = 0.0f;
    mAngleAdd = 0.0f;
    mpOldCameraParam = nullptr;
    mpNowCameraParam = nullptr;
    mpEditUnit = nullptr;
    mpModel = nullptr;
    mZoomSpeed = 15.0f;
    mRotateSpeed = 3.8f;
    mResetMaxSpeed = 0.16f;
    mCameraRiviseSpeed = 1.0f;
    mIsLSenableRotate = true;
    mpCameraParam = nullptr;
    mMode = MODE_DEFAULT;
    mIsLock = false;
}

uCharacterEditCameraBase::~uCharacterEditCameraBase() {
    if (mpCameraParam == nullptr) {
        return;
    }
    mpCameraParam->release();
    mpCameraParam = nullptr;
}

void uCharacterEditCameraBase::createProperty(MtPropertyList& s) {
    this->uFreeCamera::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCameraParam", "resource", static_cast<void*>(&mpCameraParam), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResetMaxSpeed", &mResetMaxSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateRS", &mRotateRS, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateLS", &mRotateLS, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLength", &mLength, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResetAngle", &mResetAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoomSpeed", &mZoomSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateSpeed", &mRotateSpeed, 0u, 0u);
}

MtUI* uCharacterEditCameraBase::createUI(MtProperty& prop) {
    return this->uFreeCamera::createUI(prop);
}

void uCharacterEditCameraBase::setup() {
    cUnit::setup();
    mpCameraParam = static_cast<rCharacterEditCameraParam*>(sArchiveManager::getInstance()->createRes(rCharacterEditCameraParam::DTI, "ui\\05_edit\\camera_param", 1, false));
    mpNowCameraParam = getCameraParam("demo");
    if (mpModel != nullptr) {
        mRotateRS.y = mpModel->getAngle().y;
    }
    rotateModel();
    initCameraParam();
}

cCharacterEditCameraParam* uCharacterEditCameraBase::getCameraParam(MT_CTSTR str) {
    if (str == nullptr || mpCameraParam == nullptr) {
        return nullptr;
    }
    MT_CHAR tmpBuffer[128];
    for (u32 i = 0; i < mpCameraParam->getDataNum(); i++) {
        cGUIUtility::convSJIStoUTF8(mpCameraParam->getData(i)->mName, tmpBuffer, sizeof(tmpBuffer));
        if (strcmp(tmpBuffer, str) == 0) {
            return mpCameraParam->getData(i);
        }
    }
    return nullptr;
}

__attribute__((weak)) void uCharacterEditCameraBase::initCameraParam() {
    DDON_STUB("uCharacterEditCameraBase::initCameraParam")
    /* stub */
}

void uCharacterEditCameraBase::move() {
    this->uFreeCamera::move();
    if (mWaitFrame > 0) {
        mWaitFrame = mWaitFrame - 1;
    } else {
        updateCameraParam();
        updateCameraData();
        updateInterPos();
        if (mIsLSenableRotate) {
            if (mpModel != nullptr) {
                if (mMode == MODE_DEFAULT) {
                    MtVector3 frame56(mpModel->getAngle());
                    mpModel->setAngle(frame56.y - mRotateLS.y);
                    mIsLock = false;
                } else {
                    mIsLock = false;
                }
            } else {
                mIsLock = false;
            }
        } else {
            mIsLock = false;
        }
    }
}

void uCharacterEditCameraBase::updateCameraData() {
    if (mpNowCameraParam == nullptr) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    cCharacterEditCameraParam::cCameraParam* pParam[2] = {
        &mpNowCameraParam->mNear,
        &mpNowCameraParam->mFar,
    };
    for (u32 i = 0; i < 2; i++) {
        MtVector3 vPos;
        uModel::Joint* pJoint = mpModel->getJointFromNo(pParam[i]->mAttachJoint);
        if (pJoint == nullptr) {
            vPos = mpModel->mPos;
        } else {
            vPos = pJoint->getWorldPos();
        }
        mParamCameraPos[i] = vPos + pParam[i]->mCameraOffset;
        mParamTargetPos[i] = vPos + pParam[i]->mTargetOffset;
        mParamGlobalOffset[i] = pParam[i]->mGlobalOffset;
    }
}

__attribute__((weak)) void uCharacterEditCameraBase::updateInterPos() {
    DDON_STUB("uCharacterEditCameraBase::updateInterPos")
    /* stub */
}

__attribute__((weak)) void uCharacterEditCameraBase::moveKey() {
    DDON_STUB("uCharacterEditCameraBase::moveKey")
    /* stub */
}

void uCharacterEditCameraBase::setResetMode() {
    mMode = MODE_RESET;
    mResetAngle.x = mRotateRS.x;
    mResetAngle.y = mRotateRS.y;
    mResetAngle.z = 0.0f;
    mCameraMode = CAMERA_MOVE_R;
}

void uCharacterEditCameraBase::updateCameraParam() {
    bool force = false;
    uCharacterEdit* pEdit = nullptr;
    uGUIBase::kindCast(pEdit, mpEditUnit);
    if (pEdit != nullptr) {
        if (pEdit->getMode() == uCharacterEditBase::MODE_MAIN) {
            switch (pEdit->getProc()) {
            case uCharacterEdit::MOVE_MAIN_START_EFFECT:
                mpNowCameraParam = getCameraParam("demo");
                break;
            case uCharacterEdit::MOVE_MAIN_CAMERA_MOVE1:
            case uCharacterEdit::MOVE_MAIN_INIT_JOB:
            case uCharacterEdit::MOVE_MAIN_LOOP_JOB:
            case uCharacterEdit::MOVE_MAIN_CAMERA_MOVE2:
                if (pEdit->getProc() == uCharacterEdit::MOVE_MAIN_CAMERA_MOVE2) {
                    force = true;
                }
                mpNowCameraParam = getCameraParam("job");
                break;
            case uCharacterEdit::MOVE_MAIN_LOOP_EDIT:
                if (pEdit->mpGUIEdit != nullptr) {
                    if (pEdit->mpGUIEdit->getProc() == uGUICharacterEdit::PR_MAIN) {
                        mpNowCameraParam = getCameraParam("default");
                    } else if (pEdit->mpGUIEdit->getProc() == uGUICharacterEdit::PR_SUB) {
                        mpNowCameraParam = getCameraParam(pEdit->mpGUIEdit->getNameFromNowCategory());
                    } else if (pEdit->mpGUIEdit->mProcOld == uGUICharacterEdit::PR_SUB) {
                        mpNowCameraParam = getCameraParam(pEdit->mpGUIEdit->getNameFromNowCategory());
                    } else {
                        mpNowCameraParam = getCameraParam("default");
                    }
                }
                break;
            default:
                break;
            }
        }
    }
    if (mpNowCameraParam == nullptr) {
        mpNowCameraParam = getCameraParam("default");
    }
    if (force || mpOldCameraParam != mpNowCameraParam) {
        mpOldCameraParam = mpNowCameraParam;
        if (mpNowCameraParam != nullptr) {
            mLength = mpNowCameraParam->mDefaultLength;
        }
    }
}

bool uCharacterEditCameraBase::cLimit::load(MtDataReader& r) {
    nDDOIO::readData(r, min);
    nDDOIO::readData(r, max);
    return true;
}

MtObject* uCharacterEditCamera::MyDTI::newInstance() const {
    return new (16u) uCharacterEditCamera;
}

uCharacterEditCamera::~uCharacterEditCamera() {
}

const MtDTI& uCharacterEditBase::getDTI() const {
    return uCharacterEditBase::DTI;
}

const MtDTI& cUndoData::getDTI() const {
    return cUndoData::DTI;
}

const MtDTI& uCharacterEdit::getDTI() const {
    return uCharacterEdit::DTI;
}

uCharacterEditCameraBase* uCharacterEdit::createCamera() {
    return new (16u) uCharacterEditCamera;
}

const MtDTI& uCharacterEditCameraBase::getDTI() const {
    return uCharacterEditCameraBase::DTI;
}

const MtDTI& uCharacterEditCamera::getDTI() const {
    return uCharacterEditCamera::DTI;
}

void uCharacterEditCameraBase::cLimit::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "max", &max, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "min", &min, 0u, 0u);
}

const MtDTI& uCharacterEditCameraBase::cLimit::getDTI() const {
    return uCharacterEditCameraBase::cLimit::DTI;
}

const MtDTI& cEditParamList::getDTI() const {
    return cEditParamList::DTI;
}

inline cEditParamList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEditParamList::MyDTI cEditParamList::DTI("cEditParamList", &::MtObject::DTI, 16ul, 0u, 0u);

inline uCharacterEditBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCharacterEditBase::MyDTI uCharacterEditBase::DTI("uCharacterEditBase", &::cUnit::DTI, 624ul, 0u, 1u);

inline uCharacterEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCharacterEdit::MyDTI uCharacterEdit::DTI("uCharacterEdit", &::uCharacterEditBase::DTI, 5216ul, 0u, 0u);

inline cUndoData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cUndoData::MyDTI cUndoData::DTI("cUndoData", &::MtObject::DTI, 168ul, 0u, 0u);

inline uCharacterEditCameraBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCharacterEditCameraBase::MyDTI uCharacterEditCameraBase::DTI("uCharacterEditCameraBase", &::uFreeCamera::DTI, 768ul, 0u, 0u);

inline uCharacterEditCameraBase::cLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCharacterEditCameraBase::cLimit::MyDTI uCharacterEditCameraBase::cLimit::DTI("uCharacterEditCameraBase::cLimit", &::MtObject::DTI, 16ul, 0u, 0u);

inline uCharacterEditCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCharacterEditCamera::MyDTI uCharacterEditCamera::DTI("uCharacterEditCamera", &::uCharacterEditCameraBase::DTI, 768ul, 0u, 0u);

template MtTypedArray<cEditParamList>::~MtTypedArray();

template MtTypedArray<nCharacterEdit::cPaletteParams>::~MtTypedArray();

template <typename T>
void uCharacterEdit::applyPaletteNum(nCharacterEdit::PALETTE idx, MT_CTSTR palette_name) {
    T* pPalette;
    pPalette = static_cast<T*>(getPaletteResource(palette_name));
    const s32 num = getDataNum(pPalette);
    mPaletteNums[idx] = num;
    mPaletteParams[idx].deleteAll(true);
    for (s32 i = 0; i < num; i++) {
        nCharacterEdit::cPaletteParams* pParam = new (16u) nCharacterEdit::cPaletteParams();
        if (pParam != nullptr) {
            mPaletteParams[idx].add(pParam);
            pParam->mUID = pPalette->getData(i)->mUID;
        }
    }
    if (pPalette != nullptr) {
        pPalette->release();
    }
}

template void uCharacterEdit::applyPaletteNum<rCharacterEditTexturePalette>(nCharacterEdit::PALETTE, const char*);

template void uCharacterEdit::applyPaletteNum<rCharacterEditPresetPalette>(nCharacterEdit::PALETTE, const char*);

