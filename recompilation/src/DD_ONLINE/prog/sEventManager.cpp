// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "sEventManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cAIUserProcess.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEfcHandle.h"
#include "cFSMUnit.h"
#include "cNetBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nStage.h"
#include "../../XFramework/rAIFSM.h"
#include "rArchiveListArray.h"
#include "rCameraParamList.h"
#include "rEffectProvider.h"
#include "rEventParam.h"
#include "../../XFramework/rModel.h"
#include "rNpcConstItem.h"
#include "../../XFramework/rScheduler.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "../../XFramework/rVibration.h"
#include "rWeaponResTable.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/sVibration.h"
#include "sVibrationExt.h"
#include "sWeatherManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "uDDOActorModelPl.h"
#include "uDDOModel.h"
#include "uGUIEventSkip.h"
#include "uGUISystemMsg.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uMovie.h"
#include "uPlayer.h"
#include "../../XFramework/uScheduler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sEventManager* sEventManager::mpInstance;

inline sEventManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEventManager::MyDTI sEventManager::DTI("sEventManager", &::cSystem::DTI, 1456ul, 0u, 0u);

inline sEventManager::cNpcId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEventManager::cNpcId::MyDTI sEventManager::cNpcId::DTI("sEventManager::cNpcId", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sEventManager::MyDTI::newInstance() const {
    return new (16u) sEventManager;
}

void* sEventManager::operator new(size_t sz, u32 align) {
    return sEventManager::getAllocator()->memAlloc(sz, align, sEventManager::DTI.getID());
}

MtObject* sEventManager::cNpcId::MyDTI::newInstance() const {
    return new (16u) sEventManager::cNpcId;
}

void* sEventManager::cNpcId::operator new(size_t sz, u32 align) {
    return sEventManager::cNpcId::getAllocator()->memAlloc(sz, align, sEventManager::cNpcId::DTI.getID());
}

void sEventManager::cNpcId::operator delete(void* p_addr) {
    sEventManager::cNpcId::getAllocator()->memFree(p_addr);
}

sEventManager::sEventManager() {
    sEventManager::mpInstance = this;
    mRno = 0;
    mEventPlay = false;
    mEndFrame = 0;
    mOldFrame = 0;
    mEventNo = -1;
    mpOldParam = nullptr;
    mpParam = nullptr;
    mprEventParam = nullptr;
    mMovieRate = 0.0f;
    mMovieTime = 0;
    mpuMovie = nullptr;
    mpFsmBgmStqr = nullptr;
    for (u32 i = 0; i < SDL_FSM_SUB_NUM; i++) {
        mpSchdlFSMSub[i] = nullptr;
    }
    mpSchdlFSM = nullptr;
    mpSchdlLight = nullptr;
    mpScheduler = nullptr;
    mReqEventNo = -1;
    mLastPlayEventNo = -1;
    memset(&mReqEventParam, 0, sizeof(mReqEventParam));
    for (u32 i = 0; i < 8; i++) {
        mpContext[i] = nullptr;
    }
    mIsContentsInterrupt = false;
    mIsSendBit = false;
    mIsContinuation = false;
    mCancelBit = 0;
    mFinishBit = 0;
    mMovieState = 0;
    mReadyBit = 0;
    mMovieSyncTimer = 0.0f;
    mEventStreamReadyTimer = 0.0f;
    mFsmNpcList.setAutoDelete(true);
    for (s32 i = 0; i < 32; i++) {
        resetEfcHandle(i);
    }
    resetEfcOm();
    mCastNum = 0;
    for (u32 i = 0; i < 8; i++) {
        mprEfcPvdEx[i] = nullptr;
    }
    memset(&mReserveEventParam, 0, sizeof(mReserveEventParam));
    mReserveEventParam.mEventId = -1;
}

void sEventManager::resetEfcHandle(s32 index) {
    if (static_cast<unsigned int>(index) <= 31) {
        mEvtEPV[index].mEfcId = 0;
        mEvtEPV[index].mpEfcParent = nullptr;
        mEvtEPV[index].mpEfcHandle = nullptr;
    }
}

sEventManager::~sEventManager() {
    mpInstance = nullptr;
    if (mprEventParam != nullptr) {
        mprEventParam->release();
        mprEventParam = nullptr;
    }
    if (mprSndReq != nullptr) {
        mprSndReq->release();
        mprSndReq = nullptr;
    }
    if (mprVib != nullptr) {
        mprVib->release();
        mprVib = nullptr;
    }
    releaseEventEpvEx();
    releaseEventCamera();
    if (mpGUIEventSkip != nullptr) {
        mpGUIEventSkip->kill();
        mpGUIEventSkip = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    mFsmNpcList.deleteAll(true);
    mFsmNpcList.clear(true);
}

void sEventManager::releaseEventEpvEx() {
    if (mprEfcPvdEx[0] != nullptr) {
        mprEfcPvdEx[0]->cResource::release();
        mprEfcPvdEx[0] = nullptr;
    }
    if (mprEfcPvdEx[1] == nullptr) {
        return;
    }
    mprEfcPvdEx[1]->cResource::release();
    mprEfcPvdEx[1] = nullptr;
}

void sEventManager::releaseEventCamera() {
    if (mprCamPrm == nullptr) {
        return;
    }
    mprCamPrm->release();
    mprCamPrm = nullptr;
}

void sEventManager::createProperty(MtPropertyList& s) {
}

MtUI* sEventManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sEventManager::move() {
    if (sMain::getInstance()->mSkip == 0) {
        if (sMain::getInstance()->mPause) {
            return;
        }
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return;
    } else {
        if (mpScheduler != nullptr) {
            if (!mpScheduler->isEnable()) {
                mpScheduler = nullptr;
                this->mRno0 = 5;
            }
        }
        if (mpSchdlLight != nullptr) {
            if (!mpSchdlLight->isEnable()) {
                mpSchdlLight = nullptr;
            }
        }
        if (mpAdjustTarget != nullptr) {
            if (!mpAdjustTarget->isEnable()) {
                mpAdjustTarget = nullptr;
            }
        }
        if (mpSchdlFSMSub[0] != nullptr) {
            if ((mpSchdlFSMSub[0]->::cUnit::mBeFlag - 1u) > 1u) {
                mpSchdlFSMSub[0] = nullptr;
            }
        }
        if (mpSchdlFSMSub[1] != nullptr) {
            if ((mpSchdlFSMSub[1]->::cUnit::mBeFlag - 1u) > 1u) {
                mpSchdlFSMSub[1] = nullptr;
            }
        }
        if (mpSchdlFSMSub[2] != nullptr) {
            if ((mpSchdlFSMSub[2]->::cUnit::mBeFlag - 1u) > 1u) {
                mpSchdlFSMSub[2] = nullptr;
            }
        }
        for (unsigned int i6_2 = 0;;) {
            cEfcHandle* v7_1 = mEvtEPV[i6_2].mpEfcHandle;
            if (v7_1 == nullptr) {
                goto region_77c643;
            } else {
                if (mEvtEPV[i6_2].mpEfcParent != nullptr) {
                    if (!mEvtEPV[i6_2].mpEfcParent->isEnable()) {
                        mEvtEPV[i6_2].mpEfcParent = nullptr;
                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(v7_1, 2u);
                        goto region_77c63a;
                    }
                }
            }
            if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(v7_1)) {
                goto region_77c643;
            } else {
                mEvtEPV[i6_2].mpEfcHandle->mpOwner = nullptr;
            }
            region_77c63a:;
            mEvtEPV[i6_2].mpEfcHandle = nullptr;
            region_77c643:;
            if (i6_2 != 31) {
                i6_2 = i6_2 + 1u;
            } else {
                break;
            }
        }
        switch (static_cast<unsigned char>(this->mRno)) {
            case 0:
            {
                if (mpGUIEventSkip == nullptr) {
                    goto region_77c69b;
                } else {
                    mpGUIEventSkip->kill();
                    mpGUIEventSkip = nullptr;
                    goto region_77c69b;
                }
                break;
            }
            case 1:
            {
                if (mpGUIEventSkip == nullptr) {
                    goto region_77c708;
                } else {
                    mpGUIEventSkip->kill();
                    mpGUIEventSkip = nullptr;
                    goto region_77c708;
                }
                break;
            }
            case 2:
            {
                move_r0_sync();
                goto region_77c8ef;
            }
            case 3:
            {
                move_r0_play();
                goto region_77c8ef;
            }
            case 4:
            {
                move_r0_cancel();
                goto region_77c8ef;
            }
            case 5:
            {
                move_r0_final();
                goto region_77c8ef;
            }
            case 6:
            {
                move_r0_init_fsm();
                goto region_77c8ef;
            }
            case 7:
            {
                if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEventPlay()) {
                    goto region_77c8ef;
                } else {
                    if (!checkCancelButton()) {
                        goto region_77c8ef;
                    } else {
                        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mbFsmCancel = true;
                        goto region_77c8ef;
                    }
                }
                break;
            }
            case 8:
            {
                move_r0_jump();
                goto region_77c8ef;
            }
            case 9:
            {
                if (mpGUIEventSkip != nullptr) {
                    mpGUIEventSkip->kill();
                    mpGUIEventSkip = nullptr;
                }
                break;
            }
            default:
            {
                goto region_77c8ef;
            }
        }
        if (mpGUIDialog != nullptr) {
            mpGUIDialog->kill();
            mpGUIDialog = nullptr;
        }
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 320)) == 0) {
            if (sArea::getInstance()->mpArea[2]->cArea::isInit()) {
                mLastPlayEventNo = mReqEventNo;
                static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestEventPlay(&mReqEventParam);
                this->mRno0 = 0;
            }
        }
        goto region_77c8ef;
        region_77c708:;
        if (mpGUIDialog != nullptr) {
            mpGUIDialog->kill();
            mpGUIDialog = nullptr;
        }
        u32 t0;
        t0 = this->mRno;
        this->mRno1 = (t0 + 256u) >> 8;
        if (((t0 + 256u) & 65024u) > 511u) {
            if (loadResource()) {
                this->mRno = (this->mRno & 0xFF000000u) | 2u;
                mEventStreamReadyTimer = 0.0f;
                mMovieRate = 0.0f;
                mMovieTime = 0;
                mpuMovie = nullptr;
            } else {
                this->mRno = (this->mRno & 0xFFFF0000u) | 5u;
            }
        }
        goto region_77c8ef;
        region_77c69b:;
        if (mpGUIDialog != nullptr) {
            mpGUIDialog->kill();
            mpGUIDialog = nullptr;
        }
        if (mReserveEventParam.mEventId > -1) {
            reserveEventExec();
        }
        region_77c8ef:;
        if (mIsSendBit) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                sGame::getInstance()->getNetBase()->sendNetGameEasy(nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_EVENT, 0u);
                mIsSendBit = false;
            }
        }
        return;
    }
}

void sEventManager::move_r0_sync() {
    enum {
        R1_MOVIE_SYNC = 0,
        R1_STREAM_WAIT = 1,
        R1_READY_WAIT = 2,
        R1_START = 3,
    };
    if (mpGUIEventSkip != nullptr) {
        mpGUIEventSkip->kill();
        mpGUIEventSkip = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    switch (mRno1) {
    case R1_MOVIE_SYNC:
        mpuMovie = nullptr;
        if (!movieSync()) {
            uMovie* pMovie;
            s32 index = mpScheduler->getUnitIndex(uMovie::DTI, "Movie");
            if (index >= 0) {
                pMovie = static_cast<uMovie*>(mpScheduler->getUnit(index));
                if (pMovie != nullptr && pMovie->mStatus == uMovie::EMPTY) {
                    mMovieSyncTimer += sMain::getInstance()->getDeltaTime();
                    if (mMovieSyncTimer > sMain::getInstance()->getFps() * 3.0f) {
                        mRno0 = 5;
                        mRno1 = 0;
                    }
                }
            }
            break;
        }
        for (u32 i = 0; i < mpScheduler->getUnitNum(); i++) {
            cUnit* punit = mpScheduler->getUnit(i);
            if (punit != nullptr) {
                uModel* pmod = static_cast<uModel*>(punit->cast(uModel::DTI));
                if (pmod != nullptr && pmod->getModel() != nullptr) {
                    if (!pmod->getModel()->isUsage()) {
                        return;
                    }
                }
            }
        }
        mRno1 = R1_STREAM_WAIT;
        break;
    case R1_STREAM_WAIT:
        if (!static_cast<sSoundExt*>(sSound::getInstance())->isEventStreamReady()) {
            bool isSkip = false;
            mEventStreamReadyTimer += sMain::getInstance()->getDeltaTime();
            if (mEventStreamReadyTimer >= sMain::getInstance()->getFps() * 15.0f) {
                isSkip = true;
            }
            if (!isSkip) {
                break;
            }
        }
        setSyncReadyEvent();
        mRno1 = R1_READY_WAIT;
        break;
    case R1_READY_WAIT:
        if (isSyncReadyEventAll()) {
            clearSyncFinishEvent();
            mRno1 = R1_START;
        }
        break;
    case R1_START:
        sGame::getInstance()->fadeIn(0.0f, mpParam->mStartFadeType);
        if (mpuMovie != nullptr && mpuMovie->isEnable()) {
            mpuMovie->play();
        }
        mpScheduler->setPause(false);
        if (mpSchdlLight != nullptr) {
            mpSchdlLight->setPause(false);
        }
        if (mpGUIEventSkip != nullptr) {
            mpGUIEventSkip->kill();
            mpGUIEventSkip = nullptr;
        }
        mpGUIEventSkip = new (16) uGUIEventSkip(uGUIEventSkip::EVENT_SKIP_MODE);
        if (mpGUIEventSkip != nullptr) {
            sUnit::getInstance()->addBottom(LINE_18, mpGUIEventSkip, sUnitExt::GPT_UI_SUB);
        }
        mRno0 = 3;
        mRno1 = 0;
        break;
    }
}

void sEventManager::move_r0_play() {
    if (mpScheduler == nullptr) {
        mRno0 = R0_FINAL;
        mRno1 = 0;
        return;
    }
    u32 frameNow = mpScheduler->getFrame();
    if (checkCancelButton()) {
        mRno0 = R0_CANCEL;
        mRno1 = 0;
        return;
    }
    bool movie_end = false;
    if (mpuMovie != nullptr && mpuMovie->isEnable()) {
        u32 t0 = mpuMovie->getStatus();
        if (t0 != uMovie::PLAYING && mMovieState == uMovie::PLAYING) {
            movie_end = true;
        }
        mMovieState = t0;
    }
    if (static_cast<s32>(frameNow) >= mEndFrame || movie_end || mOldFrame > frameNow) {
        if (mpScheduler != nullptr) {
            mpScheduler->setPause(true);
        }
        if (mpSchdlLight != nullptr) {
            mpSchdlLight->setPause(true);
        }
        sGame::getInstance()->fadeOut(0.0f, mpParam->mEndFadeType);
        mRno0 = R0_FINAL;
        mRno1 = 0;
    }
    mOldFrame = frameNow;
}

void sEventManager::move_r0_cancel() {
    if (mpGUIEventSkip != nullptr) {
        mpGUIEventSkip->kill();
        mpGUIEventSkip = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    u32 v9_0;
    if (((this->mRno >> 8) & 255u) != 2) {
        if (((this->mRno >> 8) & 255u) == 1) {
            if (!sGame::getInstance()->isFadeEnd()) {
                return;
            } else {
                if (mpScheduler != nullptr) {
                    mpScheduler->setPause(true);
                }
                if (mpSchdlLight != nullptr) {
                    mpSchdlLight->setPause(true);
                }
                if (mpSchdlFSM != nullptr) {
                    mpSchdlFSM->setPause(true);
                }
                if (mpSchdlFSMSub[0] != nullptr) {
                    mpSchdlFSMSub[0]->uScheduler::setPause(true);
                }
                if (mpSchdlFSMSub[1] != nullptr) {
                    mpSchdlFSMSub[1]->uScheduler::setPause(true);
                }
                if (mpSchdlFSMSub[2] != nullptr) {
                    mpSchdlFSMSub[2]->uScheduler::setPause(true);
                }
                this->mRno1 = (this->mRno + 256u) >> 8;
                return;
            }
        } else {
            if (((this->mRno >> 8) & 255u) != 0) {
                return;
            } else {
                if (mpParam != nullptr) {
                    if (mpParam->mType != 2) {
                        sGame::getInstance()->fadeOut(10.0f, mpParam->mEndFadeType);
                    }
                }
                u32 v8_0 = this->mRno;
                v9_0 = (v8_0 & 0xFFFF00FFu) | ((v8_0 + 256u) & 0xFF00u);
            }
        }
    } else {
        v9_0 = (this->mRno & 0xFFFF0000u) | 5u;
    }
    this->mRno = v9_0;
}

void sEventManager::move_r0_final() {
    if (mpGUIEventSkip != nullptr) {
        mpGUIEventSkip->kill();
        mpGUIEventSkip = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    mpuMovie = nullptr;
    if (mpScheduler != nullptr) {
        mpScheduler->kill();
        mpScheduler = nullptr;
    }
    if (mpSchdlLight != nullptr) {
        mpSchdlLight->kill();
        mpSchdlLight = nullptr;
    }
    if (mpSchdlFSM != nullptr) {
        mpSchdlFSM->kill();
        mpSchdlFSM = nullptr;
    }
    for (s32 i = 0; i < 3; i++) {
        if (mpSchdlFSMSub[i] != nullptr) {
            mpSchdlFSMSub[i]->kill();
            mpSchdlFSMSub[i] = nullptr;
        }
    }
    if (mpFsmBgmStqr != nullptr) {
        mpFsmBgmStqr->release();
        mpFsmBgmStqr = nullptr;
    }
    for (s32 i = 0; i < 32; i++) {
        if (mEvtEPV[i].mpEfcHandle != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mEvtEPV[i].mpEfcHandle, 2);
            mEvtEPV[i].mpEfcHandle = nullptr;
        }
        resetEfcHandle(i);
    }
    for (s32 i = 0; i < 16; i++) {
        if (mEvtEPVOM[i].mprEfcPvd != nullptr) {
            mEvtEPVOM[i].mprEfcPvd->release();
            mEvtEPVOM[i].mprEfcPvd = nullptr;
        }
    }
    resetEfcOm();
    sTalkManager::getInstance()->killAllNpcMessage();
    mReqEventNo = -1;
    mReadyBit = 0;
    mCancelBit = 0;
    setSyncFinishEvent();
    mRno0 = 0;
    mRno1 = 0;
    mRno2 = 0;
    mpOldParam = mpParam;
    mpParam = nullptr;
    mMovieSyncTimer = 0.0f;
    mEventStreamReadyTimer = 0.0f;
}

void sEventManager::move_r0_init_fsm() {
    if (mpGUIEventSkip != nullptr) {
        mpGUIEventSkip->kill();
        mpGUIEventSkip = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
        u32 t0 = this->mRno;
        this->mRno1 = (t0 + 256u) >> 8;
        if (((t0 + 256u) & 65024u) > 511u) {
            if (loadResourceFSM()) {
                if (mpGUIEventSkip != nullptr) {
                    mpGUIEventSkip->kill();
                    mpGUIEventSkip = nullptr;
                    uGUIEventSkip* t1 = new (16u) uGUIEventSkip(uGUIEventSkip::EVENT_SKIP_MODE);
                    if ((mpGUIEventSkip = t1) != nullptr) {
                        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                    }
                    this->mRno = (this->mRno & 0xFF000000u) | 7u;
                } else {
                    uGUIEventSkip* t1 = new (16u) uGUIEventSkip(uGUIEventSkip::EVENT_SKIP_MODE);
                    if ((mpGUIEventSkip = t1) != nullptr) {
                        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                    }
                    this->mRno = (this->mRno & 0xFF000000u) | 7u;
                }
            } else {
                this->mRno0 = 5;
                this->mRno1 = 0;
            }
        }
    } else {
        u32 t0 = this->mRno;
        this->mRno1 = (t0 + 256u) >> 8;
        if (((t0 + 256u) & 65024u) > 511u) {
            if (loadResourceFSM()) {
                if (mpGUIEventSkip != nullptr) {
                    mpGUIEventSkip->kill();
                    mpGUIEventSkip = nullptr;
                    uGUIEventSkip* t1 = new (16u) uGUIEventSkip(uGUIEventSkip::EVENT_SKIP_MODE);
                    if ((mpGUIEventSkip = t1) != nullptr) {
                        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                    }
                    this->mRno = (this->mRno & 0xFF000000u) | 7u;
                } else {
                    uGUIEventSkip* t1 = new (16u) uGUIEventSkip(uGUIEventSkip::EVENT_SKIP_MODE);
                    if ((mpGUIEventSkip = t1) != nullptr) {
                        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                    }
                    this->mRno = (this->mRno & 0xFF000000u) | 7u;
                }
            } else {
                this->mRno0 = 5;
                this->mRno1 = 0;
            }
        }
    }
}

void sEventManager::move_r0_jump() {
    if (mpGUIEventSkip != nullptr) {
        mpGUIEventSkip->kill();
        mpGUIEventSkip = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    if (((this->mRno >> 8) & 255u) == 1) {
        if (sGame::getInstance()->mStageNo == 150) {
            static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestEventPlay(&mReqEventParam);
            this->mRno1 = (this->mRno + 256u) >> 8;
        }
    } else {
        if (((this->mRno >> 8) & 255u) == 0) {
            if (sGame::getInstance()->mStageNo != 150) {
                static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestStageJump(150, 0u, mReqEventParam.mStartFadeType, false);
            }
            this->mRno = (this->mRno & 0xFFFF00FFu) | ((this->mRno + 256u) & 0xFF00u);
        }
    }
}

void sEventManager::reset() {
    clear();
    mLastPlayEventNo = -1;
    mIsSendBit = false;
    mFinishBit = 0;
    mReadyBit = 0;
    mCancelBit = 0;
}

void sEventManager::clear() {
    mpuMovie = nullptr;
    if (mpScheduler != nullptr) {
        mpScheduler->kill();
        mpScheduler = nullptr;
    }
    if (mpSchdlLight != nullptr) {
        mpSchdlLight->kill();
        mpSchdlLight = nullptr;
    }
    if (mpSchdlFSM != nullptr) {
        mpSchdlFSM->kill();
        mpSchdlFSM = nullptr;
    }
    for (s32 i = 0; i < 3; i++) {
        if (mpSchdlFSMSub[i] != nullptr) {
            mpSchdlFSMSub[i]->kill();
            mpSchdlFSMSub[i] = nullptr;
        }
    }
    if (mpFsmBgmStqr != nullptr) {
        mpFsmBgmStqr->release();
        mpFsmBgmStqr = nullptr;
    }
    if (mprEventParam != nullptr) {
        cEventParam* param = mprEventParam->getData(mLastPlayEventNo);
        if (param != nullptr && !param->isMovie() && mReqEventParam.mStartStage == -1) {
            mLastPlayEventNo = -1;
        }
    }
    if (mpGUIEventSkip != nullptr) {
        mpGUIEventSkip->kill();
        mpGUIEventSkip = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    for (s32 i = 0; i < 32; i++) {
        if (mEvtEPV[i].mpEfcHandle != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mEvtEPV[i].mpEfcHandle, 2);
            mEvtEPV[i].mpEfcHandle = nullptr;
        }
        resetEfcHandle(i);
    }
    for (s32 i = 0; i < 16; i++) {
        if (mEvtEPVOM[i].mprEfcPvd != nullptr) {
            mEvtEPVOM[i].mprEfcPvd->release();
            mEvtEPVOM[i].mprEfcPvd = nullptr;
        }
    }
    resetEfcOm();
    releaseEventSoundRequest();
    releaseEventEpvEx();
    mpParam = mpOldParam = nullptr;
    if (mReqEventNo >= 0) {
        if (sGame::getInstance()->mGuardData.mReqStageNo == 150) {
            return;
        }
        if (mRno0 == 9) {
            return;
        }
    }
    setEventPlay(false);
    mReqEventNo = -1;
    memset(&mReqEventParam, 0, sizeof(mReqEventParam));
    if (isReserveEvent()) {
        return;
    }
    mReadyBit = 0;
    mCancelBit = 0;
    mIsContentsInterrupt = false;
    mRno = 0;
}

void sEventManager::releaseEventSoundRequest() {
    if (mprSndReq == nullptr) {
        return;
    }
    mprSndReq->release();
    mprSndReq = nullptr;
}

void sEventManager::loadCmnResource() {
    if (mprEventParam != nullptr) {
        mprEventParam->release();
        mprEventParam = nullptr;
    }
    mprEventParam = static_cast<rEventParam*>(sArchiveManager::getInstance()->createRes(rEventParam::DTI, "event\\event_list", 1u, false));
    if (mprVib != nullptr) {
        mprVib->release();
        mprVib = nullptr;
        rVibration* pVib = static_cast<rVibration*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_EVENT_VIB", 1u, false));
        if (pVib != nullptr) {
            mprVib = pVib;
        }
    } else {
        rVibration* pVib = static_cast<rVibration*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_EVENT_VIB", 1u, false));
        if (pVib != nullptr) {
            mprVib = pVib;
        }
    }
}

void sEventManager::releaseCmnResource() {
    if (mprEventParam != nullptr) {
        mprEventParam->release();
        mprEventParam = nullptr;
    }
    if (mprVib == nullptr) {
        return;
    }
    mprVib->release();
    mprVib = nullptr;
}

void sEventManager::getEventStage(s32 eventID, s32& stage, s32& no) {
    if (mprEventParam == nullptr) {
        return;
    }
    if (eventID > -1) {
        if (eventID < static_cast<int>(mprEventParam->getDataNum())) {
            cEventParam* param = mprEventParam->getData(static_cast<u32>(eventID));
            if (param != nullptr) {
                stage = param->mStage;
                no = param->mEvNo;
            }
        }
    }
}

s32 sEventManager::getEventID(s32 stage, s32 no) {
    unsigned int v3_10;
    if (mprEventParam == nullptr) {
        v3_10 = 0xFFFFFFFF;
    } else {
        if (mprEventParam->getDataNum() == 0) {
            v3_10 = 0xFFFFFFFF;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cEventParam* t0 = mprEventParam->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mStage == static_cast<unsigned short>(stage)) {
                        if (t0->mEvNo == static_cast<unsigned short>(no)) {
                            v3_10 = i0_3;
                            return static_cast<s32>(v3_10);
                        }
                    }
                }
                if ((i0_3 + 1u) < mprEventParam->getDataNum()) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_10 = 0xFFFFFFFF;
        }
    }
    return static_cast<s32>(v3_10);
}

void sEventManager::reserveEventExec() {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return;
    }
    
    aStage* t1 = static_cast<aStage*>(sArea::getInstance()->getArea(2));
    if (!t1->isInit() || t1->isRequestJump()) {
        return;
    }
    
    if (mprEventParam == nullptr) {
        return;
    }
    s32 eventId = mReserveEventParam.mEventId;
    if (eventId < 0) {
        return;
    }
    
    s32 evNo = -1;
    s32 stageNo = -1;
    if (static_cast<s32>(mprEventParam->getDataNum()) > eventId) {
        cEventParam* t2 = mprEventParam->getData(static_cast<u32>(eventId));
        if (t2 != nullptr) {
            stageNo = t2->mStage;
            evNo = t2->mEvNo;
        }
    }
    
    if (mRno0 != 0) {
        if (mprEventParam == nullptr) {
            return;
        }
        s32 t3 = mEventNo;
        if (t3 >= 0 && static_cast<s32>(mprEventParam->getDataNum()) > t3) {
            mprEventParam->getData(static_cast<u32>(t3));
        }
        return;
    }
    
    if (mReqEventNo >= 0) {
        if (mprEventParam != nullptr && static_cast<s32>(mprEventParam->getDataNum()) > eventId) {
            mprEventParam->getData(static_cast<u32>(eventId));
        }
    } else if (sGame::getInstance()->getStageNo() == stageNo) {
        bool ret = requestEvent(stageNo, evNo, mReserveEventParam.mStartStage, mReserveEventParam.mStartPosNo);
        if (!ret) {
            return;
        }
    }
    mReserveEventParam.mEventId = -1;
}

bool sEventManager::loadResource() {
    if (mpParam == nullptr) {
        return false;
    }
    MT_CHAR filepath[1024];
    snprintf(filepath, sizeof(filepath), "%s", mpParam->getFileName());
    rScheduler* pScheduler = static_cast<rScheduler*>(sArchiveManager::getInstance()->createRes(rScheduler::DTI, filepath, 1, false));
    if (pScheduler == nullptr) {
        return false;
    }
    if (!pScheduler->isUsage() || pScheduler->isFailed()) {
        pScheduler->release();
        return false;
    }
    mpScheduler = new (16u) uScheduler;
    if (mpScheduler == nullptr) {
        return false;
    }
    mpScheduler->setData(pScheduler);
    mpScheduler->setLoop(false);
    mpScheduler->setPause(true);
    mEndFrame = mpScheduler->getFrameMax() - 1;
    mOldFrame = 0;
    mpScheduler->setFrame(0);
    pScheduler->release();
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_SCHEDULER), mpScheduler, sUnitExt::GPT_SCHEDULER);
    mpScheduler->move();
    mpScheduler->setFrame(0);
    if (mpParam->isMovie()) {
        return true;
    }
    updateCasting();
    u32 light_no = 1;
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        if (!mpParam->isFlag(cEventParam::FLAG_LIGHT1)) {
            u32 hour = sWeatherManager::getInstance()->getWeatherTimeHour();
            if (hour >= 4 && hour <= 6) {
                light_no = 1;
            } else if (hour >= 7 && hour <= 16) {
                light_no = 2;
            } else if (hour >= 17 && hour <= 19) {
                light_no = 3;
            } else {
                light_no = 4;
            }
        }
    }
    u32 mode = 129;
    snprintf(filepath, sizeof(filepath), "%s_light%d", mpParam->getFileName(), light_no);
    pScheduler = static_cast<rScheduler*>(sArchiveManager::getInstance()->createRes(rScheduler::DTI, filepath, mode, false));
    if (pScheduler != nullptr && pScheduler->isUsage()) {
        mpSchdlLight = new (16u) uScheduler;
        if (mpSchdlLight != nullptr) {
            mpSchdlLight->setData(pScheduler);
            mpSchdlLight->setLoop(false);
            mpSchdlLight->setPause(true);
            mpSchdlLight->setFrame(0);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_SCHEDULER), mpSchdlLight, sUnitExt::GPT_SCHEDULER);
        }
        pScheduler->release();
    }
    return true;
}

void sEventManager::setSyncReadyEvent() {
    s32 t0 = sGame::getInstance()->getSelfMemberIndex();
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->clrNotifySync(mFinishBit, t0);
        if (t0 == sGame::getInstance()->getSelfMemberIndex()) {
            mIsSendBit = true;
            s32 t1 = sGame::getInstance()->getSelfMemberIndex();
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mReadyBit, t1);
                if (mpParam != nullptr) {
                    if ((mpParam->mFlag & 8) == 0) {
                        if (t1 == sGame::getInstance()->getSelfMemberIndex()) {
                            mIsSendBit = true;
                        }
                    }
                } else {
                    if (t1 == sGame::getInstance()->getSelfMemberIndex()) {
                        mIsSendBit = true;
                    }
                }
            }
        } else {
            s32 t1 = sGame::getInstance()->getSelfMemberIndex();
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mReadyBit, t1);
                if (mpParam != nullptr) {
                    if ((mpParam->mFlag & 8) == 0) {
                        if (t1 == sGame::getInstance()->getSelfMemberIndex()) {
                            mIsSendBit = true;
                        }
                    }
                } else {
                    if (t1 == sGame::getInstance()->getSelfMemberIndex()) {
                        mIsSendBit = true;
                    }
                }
            }
        }
    } else {
        s32 t1 = sGame::getInstance()->getSelfMemberIndex();
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mReadyBit, t1);
            if (mpParam != nullptr) {
                if ((mpParam->mFlag & 8) == 0) {
                    if (t1 == sGame::getInstance()->getSelfMemberIndex()) {
                        mIsSendBit = true;
                    }
                }
            } else {
                if (t1 == sGame::getInstance()->getSelfMemberIndex()) {
                    mIsSendBit = true;
                }
            }
        }
    }
}

bool sEventManager::isSyncReadyEventAll() {
    return isSyncEventAll(SYNC_FLAG_READY);
}

void sEventManager::clearSyncFinishEvent() {
    mFinishBit = 0;
}

bool sEventManager::checkCancelButton() {
    if (!mIsContentsInterrupt) {
        switch ((this->mRno >> 16) & 255u) {
            case 0:
            {
                if (!static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
                    if ((sInputManager::mpInstance)->sInputManager::getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_START, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u) == 0) {
                        if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_CANCEL, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u) == 0) {
                            if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_MOUSE_CANCEL, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
                                if (mpGUIDialog != nullptr) {
                                    mpGUIDialog->kill();
                                    mpGUIDialog = nullptr;
                                    uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
                                    if ((mpGUIDialog = t0) != nullptr) {
                                        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_NOSTOP);
                                        uGUISystemMsg* t1 = mpGUIDialog;
                                        t1->mMode = 2;
                                        if (mpParam != nullptr) {
                                            if ((mpParam->mFlag & 8) == 0) {
                                                s32 t2 = sGame::getInstance()->getPlayerMemberNum(true);
                                                uGUISystemMsg* t3 = mpGUIDialog;
                                                if (t2 > 1) {
                                                    t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 144u), -1);
                                                    uGUISystemMsg* t4 = mpGUIDialog;
                                                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                    uGUISystemMsg* t5 = mpGUIDialog;
                                                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                    mpGUIDialog->setDefaultChoicePos(1, -1);
                                                    mpGUIDialog->setCancelChoicePos(1, -1);
                                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                                } else {
                                                    t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                                    uGUISystemMsg* t4 = mpGUIDialog;
                                                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                    uGUISystemMsg* t5 = mpGUIDialog;
                                                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                    mpGUIDialog->setDefaultChoicePos(1, -1);
                                                    mpGUIDialog->setCancelChoicePos(1, -1);
                                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                                }
                                            } else {
                                                t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                                uGUISystemMsg* t4 = mpGUIDialog;
                                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                uGUISystemMsg* t5 = mpGUIDialog;
                                                t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                mpGUIDialog->setDefaultChoicePos(1, -1);
                                                mpGUIDialog->setCancelChoicePos(1, -1);
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            }
                                        } else {
                                            t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                            uGUISystemMsg* t4 = mpGUIDialog;
                                            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            uGUISystemMsg* t5 = mpGUIDialog;
                                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            mpGUIDialog->setDefaultChoicePos(1, -1);
                                            mpGUIDialog->setCancelChoicePos(1, -1);
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                        }
                                    } else {
                                        sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                    }
                                } else {
                                    uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
                                    if ((mpGUIDialog = t0) != nullptr) {
                                        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_NOSTOP);
                                        uGUISystemMsg* t1 = mpGUIDialog;
                                        t1->mMode = 2;
                                        if (mpParam != nullptr) {
                                            if ((mpParam->mFlag & 8) == 0) {
                                                s32 t2 = sGame::getInstance()->getPlayerMemberNum(true);
                                                uGUISystemMsg* t3 = mpGUIDialog;
                                                if (t2 > 1) {
                                                    t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 144u), -1);
                                                    uGUISystemMsg* t4 = mpGUIDialog;
                                                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                    uGUISystemMsg* t5 = mpGUIDialog;
                                                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                    mpGUIDialog->setDefaultChoicePos(1, -1);
                                                    mpGUIDialog->setCancelChoicePos(1, -1);
                                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                                } else {
                                                    t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                                    uGUISystemMsg* t4 = mpGUIDialog;
                                                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                    uGUISystemMsg* t5 = mpGUIDialog;
                                                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                    mpGUIDialog->setDefaultChoicePos(1, -1);
                                                    mpGUIDialog->setCancelChoicePos(1, -1);
                                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                                }
                                            } else {
                                                t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                                uGUISystemMsg* t4 = mpGUIDialog;
                                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                uGUISystemMsg* t5 = mpGUIDialog;
                                                t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                mpGUIDialog->setDefaultChoicePos(1, -1);
                                                mpGUIDialog->setCancelChoicePos(1, -1);
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            }
                                        } else {
                                            t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                            uGUISystemMsg* t4 = mpGUIDialog;
                                            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            uGUISystemMsg* t5 = mpGUIDialog;
                                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            mpGUIDialog->setDefaultChoicePos(1, -1);
                                            mpGUIDialog->setCancelChoicePos(1, -1);
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                        }
                                    } else {
                                        sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                    }
                                }
                                this->mRno2 = 1;
                                return false;
                            } else {
                                return false;
                            }
                        } else {
                            if (mpGUIDialog != nullptr) {
                                mpGUIDialog->kill();
                                mpGUIDialog = nullptr;
                                uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
                                if ((mpGUIDialog = t0) != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_NOSTOP);
                                    uGUISystemMsg* t1 = mpGUIDialog;
                                    t1->mMode = 2;
                                    if (mpParam != nullptr) {
                                        if ((mpParam->mFlag & 8) == 0) {
                                            s32 t2 = sGame::getInstance()->getPlayerMemberNum(true);
                                            uGUISystemMsg* t3 = mpGUIDialog;
                                            if (t2 > 1) {
                                                t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 144u), -1);
                                                uGUISystemMsg* t4 = mpGUIDialog;
                                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                uGUISystemMsg* t5 = mpGUIDialog;
                                                t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                mpGUIDialog->setDefaultChoicePos(1, -1);
                                                mpGUIDialog->setCancelChoicePos(1, -1);
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            } else {
                                                t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                                uGUISystemMsg* t4 = mpGUIDialog;
                                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                uGUISystemMsg* t5 = mpGUIDialog;
                                                t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                mpGUIDialog->setDefaultChoicePos(1, -1);
                                                mpGUIDialog->setCancelChoicePos(1, -1);
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            }
                                        } else {
                                            t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                            uGUISystemMsg* t4 = mpGUIDialog;
                                            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            uGUISystemMsg* t5 = mpGUIDialog;
                                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            mpGUIDialog->setDefaultChoicePos(1, -1);
                                            mpGUIDialog->setCancelChoicePos(1, -1);
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                        }
                                    } else {
                                        t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                        uGUISystemMsg* t4 = mpGUIDialog;
                                        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                        uGUISystemMsg* t5 = mpGUIDialog;
                                        t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                        mpGUIDialog->setDefaultChoicePos(1, -1);
                                        mpGUIDialog->setCancelChoicePos(1, -1);
                                        sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                    }
                                } else {
                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                }
                            } else {
                                uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
                                if ((mpGUIDialog = t0) != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_NOSTOP);
                                    uGUISystemMsg* t1 = mpGUIDialog;
                                    t1->mMode = 2;
                                    if (mpParam != nullptr) {
                                        if ((mpParam->mFlag & 8) == 0) {
                                            s32 t2 = sGame::getInstance()->getPlayerMemberNum(true);
                                            uGUISystemMsg* t3 = mpGUIDialog;
                                            if (t2 > 1) {
                                                t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 144u), -1);
                                                uGUISystemMsg* t4 = mpGUIDialog;
                                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                uGUISystemMsg* t5 = mpGUIDialog;
                                                t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                mpGUIDialog->setDefaultChoicePos(1, -1);
                                                mpGUIDialog->setCancelChoicePos(1, -1);
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            } else {
                                                t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                                uGUISystemMsg* t4 = mpGUIDialog;
                                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                uGUISystemMsg* t5 = mpGUIDialog;
                                                t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                                mpGUIDialog->setDefaultChoicePos(1, -1);
                                                mpGUIDialog->setCancelChoicePos(1, -1);
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            }
                                        } else {
                                            t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                            uGUISystemMsg* t4 = mpGUIDialog;
                                            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            uGUISystemMsg* t5 = mpGUIDialog;
                                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            mpGUIDialog->setDefaultChoicePos(1, -1);
                                            mpGUIDialog->setCancelChoicePos(1, -1);
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                        }
                                    } else {
                                        t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                        uGUISystemMsg* t4 = mpGUIDialog;
                                        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                        uGUISystemMsg* t5 = mpGUIDialog;
                                        t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                        mpGUIDialog->setDefaultChoicePos(1, -1);
                                        mpGUIDialog->setCancelChoicePos(1, -1);
                                        sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                    }
                                } else {
                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                }
                            }
                            this->mRno2 = 1;
                            return false;
                        }
                    } else {
                        if (mpGUIDialog != nullptr) {
                            mpGUIDialog->kill();
                            mpGUIDialog = nullptr;
                            uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
                            if ((mpGUIDialog = t0) != nullptr) {
                                sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_NOSTOP);
                                uGUISystemMsg* t1 = mpGUIDialog;
                                t1->mMode = 2;
                                if (mpParam != nullptr) {
                                    if ((mpParam->mFlag & 8) == 0) {
                                        s32 t2 = sGame::getInstance()->getPlayerMemberNum(true);
                                        uGUISystemMsg* t3 = mpGUIDialog;
                                        if (t2 > 1) {
                                            t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 144u), -1);
                                            uGUISystemMsg* t4 = mpGUIDialog;
                                            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            uGUISystemMsg* t5 = mpGUIDialog;
                                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            mpGUIDialog->setDefaultChoicePos(1, -1);
                                            mpGUIDialog->setCancelChoicePos(1, -1);
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                        } else {
                                            t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                            uGUISystemMsg* t4 = mpGUIDialog;
                                            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            uGUISystemMsg* t5 = mpGUIDialog;
                                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            mpGUIDialog->setDefaultChoicePos(1, -1);
                                            mpGUIDialog->setCancelChoicePos(1, -1);
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                        }
                                    } else {
                                        t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                        uGUISystemMsg* t4 = mpGUIDialog;
                                        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                        uGUISystemMsg* t5 = mpGUIDialog;
                                        t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                        mpGUIDialog->setDefaultChoicePos(1, -1);
                                        mpGUIDialog->setCancelChoicePos(1, -1);
                                        sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                    }
                                } else {
                                    t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                    uGUISystemMsg* t4 = mpGUIDialog;
                                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t5 = mpGUIDialog;
                                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpGUIDialog->setDefaultChoicePos(1, -1);
                                    mpGUIDialog->setCancelChoicePos(1, -1);
                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                }
                            } else {
                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                            }
                        } else {
                            uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
                            if ((mpGUIDialog = t0) != nullptr) {
                                sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_NOSTOP);
                                uGUISystemMsg* t1 = mpGUIDialog;
                                t1->mMode = 2;
                                if (mpParam != nullptr) {
                                    if ((mpParam->mFlag & 8) == 0) {
                                        s32 t2 = sGame::getInstance()->getPlayerMemberNum(true);
                                        uGUISystemMsg* t3 = mpGUIDialog;
                                        if (t2 > 1) {
                                            t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 144u), -1);
                                            uGUISystemMsg* t4 = mpGUIDialog;
                                            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            uGUISystemMsg* t5 = mpGUIDialog;
                                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            mpGUIDialog->setDefaultChoicePos(1, -1);
                                            mpGUIDialog->setCancelChoicePos(1, -1);
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                        } else {
                                            t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                            uGUISystemMsg* t4 = mpGUIDialog;
                                            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            uGUISystemMsg* t5 = mpGUIDialog;
                                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                            mpGUIDialog->setDefaultChoicePos(1, -1);
                                            mpGUIDialog->setCancelChoicePos(1, -1);
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                        }
                                    } else {
                                        t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                        uGUISystemMsg* t4 = mpGUIDialog;
                                        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                        uGUISystemMsg* t5 = mpGUIDialog;
                                        t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                        mpGUIDialog->setDefaultChoicePos(1, -1);
                                        mpGUIDialog->setCancelChoicePos(1, -1);
                                        sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                    }
                                } else {
                                    t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372u), -1);
                                    uGUISystemMsg* t4 = mpGUIDialog;
                                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t5 = mpGUIDialog;
                                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpGUIDialog->setDefaultChoicePos(1, -1);
                                    mpGUIDialog->setCancelChoicePos(1, -1);
                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                }
                            } else {
                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                            }
                        }
                        this->mRno2 = 1;
                        return false;
                    }
                } else {
                    return false;
                }
                break;
            }
            case 1:
            {
                if (mpGUIDialog != nullptr) {
                    if (mpGUIDialog->mResult == uGUIBase::RESULT_EXIT) {
                        if (mpGUIDialog->getChoicePos(-1) != 0) {
                            this->mRno = this->mRno & 0xFF00FFFFu;
                            if (mpGUIDialog != nullptr) {
                                mpGUIDialog->kill();
                                mpGUIDialog = nullptr;
                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                return false;
                            } else {
                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                return false;
                            }
                        } else {
                            this->mRno = (this->mRno & 0xFF00FFFFu) | 0x20000u;
                            s32 t6 = sGame::getInstance()->getSelfMemberIndex();
                            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mCancelBit, t6);
                                if (mpParam != nullptr) {
                                    if ((mpParam->mFlag & 8) == 0) {
                                        if (t6 == sGame::getInstance()->getSelfMemberIndex()) {
                                            mIsSendBit = true;
                                            if (mpGUIDialog != nullptr) {
                                                mpGUIDialog->kill();
                                                mpGUIDialog = nullptr;
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                                return false;
                                            } else {
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                                return false;
                                            }
                                        } else {
                                            if (mpGUIDialog != nullptr) {
                                                mpGUIDialog->kill();
                                                mpGUIDialog = nullptr;
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                                return false;
                                            } else {
                                                sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                                return false;
                                            }
                                        }
                                    } else {
                                        if (mpGUIDialog != nullptr) {
                                            mpGUIDialog->kill();
                                            mpGUIDialog = nullptr;
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            return false;
                                        } else {
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            return false;
                                        }
                                    }
                                } else {
                                    if (t6 == sGame::getInstance()->getSelfMemberIndex()) {
                                        mIsSendBit = true;
                                        if (mpGUIDialog != nullptr) {
                                            mpGUIDialog->kill();
                                            mpGUIDialog = nullptr;
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            return false;
                                        } else {
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            return false;
                                        }
                                    } else {
                                        if (mpGUIDialog != nullptr) {
                                            mpGUIDialog->kill();
                                            mpGUIDialog = nullptr;
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            return false;
                                        } else {
                                            sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                            return false;
                                        }
                                    }
                                }
                            } else {
                                if (mpGUIDialog != nullptr) {
                                    mpGUIDialog->kill();
                                    mpGUIDialog = nullptr;
                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                    return false;
                                } else {
                                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                                    return false;
                                }
                            }
                        }
                    } else {
                        sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                        return false;
                    }
                } else {
                    this->mRno = this->mRno & 0xFF00FFFFu;
                    sFlag::getInstance()->setFlag(6u, 11u, true, true, false);
                    return false;
                }
                break;
            }
            case 2:
            {
                if (isSyncEventAll(SYNC_FLAG_CANCEL)) {
                    this->mRno2 = 3;
                    return false;
                } else {
                    return false;
                }
                break;
            }
            case 3:
            {
                return true;
            }
            default:
            {
                return false;
            }
        }
    } else {
        return true;
    }
}

bool sEventManager::loadResourceFSM() {
    if (mpParam == nullptr) {
        return false;
    }
    MT_CHAR filepath[1024];
    snprintf(filepath, sizeof(filepath), "%s", mpParam->getFileName());
    bool ret = static_cast<aStage*>(sArea::getInstance()->getArea(2))->addFSMEventFromName(filepath);
    if (mpParam->isFlag(cEventParam::FLAG_NO_FSM_SDL)) {
        return ret;
    }
    if (sWeatherManager::getInstance()->getWeatherPhase() == sWeatherManager::WEATHER_PHASE_DAY) {
        snprintf(filepath, sizeof(filepath), "event\\st%04d\\ev%03d\\sdl\\st%04dev%03d_day", mpParam->mStage, mpParam->mEvNo, mpParam->mStage, mpParam->mEvNo);
    } else {
        snprintf(filepath, sizeof(filepath), "event\\st%04d\\ev%03d\\sdl\\st%04dev%03d_night", mpParam->mStage, mpParam->mEvNo, mpParam->mStage, mpParam->mEvNo);
    }
    rScheduler* pScheduler = static_cast<rScheduler*>(sArchiveManager::getInstance()->createRes(rScheduler::DTI, filepath, 1, false));
    if (pScheduler != nullptr) {
        mpSchdlFSM = new (16) uScheduler();
        if (mpSchdlFSM != nullptr) {
            mpSchdlFSM->setData(pScheduler);
            mpSchdlFSM->setLoop(false);
            mpSchdlFSM->setPause(false);
            mEndFrame = mpSchdlFSM->getFrameMax() - 1;
            mOldFrame = 0;
            mpSchdlFSM->setFrame(0);
            sUnit::getInstance()->addBottom(LINE_1, mpSchdlFSM, sUnitExt::GPT_SCHEDULER);
            mpSchdlFSM->move();
            mpSchdlFSM->setFrame(0);
        }
        pScheduler->release();
    }
    for (s32 i = 0; i < SDL_FSM_SUB_NUM; i++) {
        snprintf(filepath, sizeof(filepath), "event\\st%04d\\ev%03d\\sdl\\st%04dev%03d_fsm%02d", mpParam->mStage, mpParam->mEvNo, mpParam->mStage, mpParam->mEvNo, i);
        rScheduler* pScheduler = static_cast<rScheduler*>(sArchiveManager::getInstance()->createRes(rScheduler::DTI, filepath, 0x80, false));
        if (pScheduler != nullptr) {
            mpSchdlFSMSub[i] = new (16) uScheduler();
            if (mpSchdlFSMSub[i] != nullptr) {
                mpSchdlFSMSub[i]->setData(pScheduler);
                mpSchdlFSMSub[i]->setLoop(false);
                mpSchdlFSMSub[i]->setPause(true);
                mpSchdlFSMSub[i]->setFrame(0);
                sUnit::getInstance()->addBottom(LINE_1, mpSchdlFSMSub[i], sUnitExt::GPT_SCHEDULER);
            }
            pScheduler->release();
        }
    }
    snprintf(filepath, sizeof(filepath), "sound\\stream\\bgm\\bgm_ingamedemo\\bgm_st%04d_ev%03d", mpParam->mStage, mpParam->mEvNo);
    rSoundStreamRequest* pStqr = static_cast<rSoundStreamRequest*>(sArchiveManager::getInstance()->createRes(rSoundStreamRequest::DTI, filepath, 0x80, false));
    mpFsmBgmStqr = pStqr;
    return ret;
}

void sEventManager::reqPlay(s32 no) {
    if (no >= 0) {
        if (mprEventParam != nullptr) {
            cEventParam* param = mprEventParam->getData(static_cast<u32>(no));
            if (param != nullptr) {
                if (param->mType == cEventParam::TYPE_MOVIE) {
                    mRno0 = R0_INIT;
                    mReqEventNo = -1;
                    mEventNo = no;
                    mpParam = param;
                } else if (mRno0 == R0_IDLE) {
                    mRno0 = param->isFsm() ? R0_INIT_FSM : R0_INIT;
                    mReqEventNo = -1;
                    mEventNo = no;
                    mpParam = param;
                }
                mRno = mRno0;
            }
        }
    }
}

void sEventManager::updateCasting() {
    u32 i;
    mCastNum = 0;
    memset(mCastTbl, 0, sizeof(mCastTbl));
    if (mpScheduler == nullptr) {
        return;
    }
    static u32 mask[32];
    memset(mask, 0, sizeof(mask));
    u32 unum = mpScheduler->getUnitNum();
    for (u32 ucnt = 0; ucnt < unum; ucnt++) {
        cUnit* pu = mpScheduler->getUnit(ucnt);
        if (pu != nullptr) {
            if (pu->isKindOf(uDDOActorModelPl::DTI)) {
                uDDOActorModelPl* pua = static_cast<uDDOActorModelPl*>(pu);
                u32 type = pua->getUnitType();
                u32 no = pua->getUnitNo();
                if (type == 0 && no < 8) {
                    mask[no] = 1;
                }
                if (type == 2 && no < 2) {
                    mask[no + 8] = 1;
                }
            }
        }
    }
    memset(mpContext, 0, sizeof(mpContext));
    u32 ctxNum = 0;
    u32 maskInedx = 1;
    for (i = 0; i < 8; i++) {
        const cContextInstHm* pCtx = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pCtx != nullptr && pCtx->isSync(true)) {
            bool isMySelf = sGame::getInstance()->isMySelfCharacterId(cContextInterface::getPlCharacterId(pCtx));
            if (isMySelf) {
                if (mask[0] == 0) {
                    mpContext[ctxNum] = pCtx;
                    ctxNum++;
                }
                break;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        const cContextInstHm* pCtx = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pCtx != nullptr && pCtx->isSync(true)) {
            bool isMySelf = sGame::getInstance()->isMySelfCharacterId(cContextInterface::getPlCharacterId(pCtx));
            if (!isMySelf) {
                if (cContextInterface::getHumanType(pCtx) == cContextInstHm::HM_TYPE_PLAYER) {
                    if (ctxNum < 8) {
                        if (mask[maskInedx] == 0) {
                            mpContext[ctxNum] = pCtx;
                            ctxNum++;
                        }
                    }
                    maskInedx++;
                }
            }
        }
    }
    maskInedx = 8;
    for (i = 0; i < 8; i++) {
        const cContextInstHm* pCtx = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pCtx != nullptr && pCtx->isSync(true)) {
            if (cContextInterface::getHumanType(pCtx) == cContextInstHm::HM_TYPE_PAWN && ctxNum < 8) {
                if (mask[maskInedx] == 0) {
                    mpContext[ctxNum] = pCtx;
                    ctxNum++;
                }
                maskInedx++;
            }
        }
    }
}

bool sEventManager::isSyncEventAll(sEventManager::SYNC_FLAG type) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return true;
    }
    if (!sGame::getInstance()->isParty()) {
        return true;
    }
    if (mIsContentsInterrupt) {
        return true;
    }
    cEventParam* param = mpParam;
    if ((mRno0 == 0) & (type == SYNC_FLAG_FINISH)) {
        param = mpOldParam;
    }
    if (param != nullptr && (param->mFlag & cEventParam::FLAG_NO_PARTY) != 0) {
        return true;
    }
    bool ret = false;
    s32 ready = 0;
    for (u32 i = 0; i < 8; i++) {
        if (sGame::getInstance()->isParty(i) && !sGame::getInstance()->isPawn(i)) {
            ready += isSyncEvent(type, i);
        }
        if (ready == sGame::getInstance()->getPlayerMemberNum(true)) {
            ret = true;
            break;
        }
    }
    return ret;
}

bool sEventManager::reserveEvent(s32 stageNo, s32 evNo, s32 startStage, s32 startPosNo) {
    if (isReserveEvent()) {
        return false;
    }
    if (mRno0 != 0) {
        s32 reqStgNo = -1;
        s32 reqEvNo = -1;
        getEventStage(mEventNo, reqStgNo, reqEvNo);
        return false;
    }
    if (isRequestEvent()) {
        s32 reqStgNo = -1;
        s32 reqEvNo = -1;
        getEventStage(mReqEventNo, reqStgNo, reqEvNo);
        return false;
    }
    s32 eventNo = getEventID(stageNo, evNo);
    if (eventNo < 0) {
        return false;
    }
    cEventParam* param = mprEventParam->getData(eventNo);
    if (param == nullptr) {
        return false;
    }
    mReserveEventParam.mEventId = eventNo;
    mReserveEventParam.mType = param->mType;
    mReserveEventParam.mStartStage = startStage;
    mReserveEventParam.mStartPosNo = startPosNo;
    mReserveEventParam.mStartFadeType = param->mStartFadeType;
    mReserveEventParam.mEndFadeType = param->mEndFadeType;
    return true;
}

bool sEventManager::requestEvent(s32 stageNo, s32 evNo, s32 startStage, s32 startPosNo) {
    unsigned int i0_9;
    if (mprEventParam != nullptr) {
        if (this->mRno0 != 0) {
            s32 t0 = mEventNo;
            if (t0 > -1) {
                if (t0 < static_cast<int>(mprEventParam->getDataNum())) {
                    mprEventParam->getData(static_cast<u32>(t0));
                }
            }
            return false;
        } else {
            s32 t1 = mReqEventNo;
            if (t1 > -1) {
                if (t1 < static_cast<int>(mprEventParam->getDataNum())) {
                    mprEventParam->getData(static_cast<u32>(t1));
                }
                return false;
            } else {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
                    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isRequestJump()) {
                        reserveEvent(stageNo, evNo, startStage, startPosNo);
                        return true;
                    }
                }
                if (mprEventParam != nullptr) {
                    if (mprEventParam->getDataNum() == 0) {
                        mReqEventNo = -1;
                        return false;
                    } else {
                        i0_9 = 0;
                    }
                } else {
                    mReqEventNo = -1;
                    return false;
                }
            }
        }
    } else {
        return false;
    }
    for (;;) {
        cEventParam* t2 = mprEventParam->getData(i0_9);
        if (t2 != nullptr) {
            if (t2->mStage == static_cast<unsigned short>(stageNo)) {
                if (t2->mEvNo == static_cast<unsigned short>(evNo)) {
                    break;
                }
            }
        }
        if ((i0_9 + 1u) >= mprEventParam->getDataNum()) {
            mReqEventNo = -1;
            return false;
        } else {
            i0_9 += 1u;
        }
    }
    mReqEventNo = static_cast<s32>(i0_9);
    if (static_cast<int>(i0_9) > -1) {
        mLastPlayEventNo = mReqEventNo;
        mEventPlay = true;
        cEventParam* t3 = mprEventParam->getData(i0_9);
        mReqEventParam.mEventId = static_cast<s16>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 272));
        u16 t4 = t3->mType;
        mReqEventParam.mType = t4;
        mReqEventParam.mStartStage = static_cast<s16>(static_cast<unsigned short>(startStage));
        mReqEventParam.mStartPosNo = static_cast<s16>(static_cast<unsigned short>(startPosNo));
        mReqEventParam.mStartFadeType = t3->mStartFadeType;
        mReqEventParam.mEndFadeType = t3->mEndFadeType;
        if (t4 == 1) {
            if (startStage <= -1) {
                mReqEventParam.mStartStage = static_cast<s16>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(sGame::getInstance()) + 28));
            }
            if (startPosNo <= -1) {
                mReqEventParam.mStartPosNo = 0;
            }
            if (sGame::getInstance()->mStageNo == 150) {
                static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestEventPlay(&mReqEventParam);
            } else {
                this->mRno0 = 8;
                this->mRno1 = 0;
            }
        } else {
            if (sGame::getInstance()->mStageNo == startStage) {
                mReqEventParam.mStartStage = -1;
            }
            static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestEventPlay(&mReqEventParam);
            sTalkManager::getInstance()->forceInterrupt();
        }
        return true;
    } else {
        return false;
    }
}

bool sEventManager::requestEventJumpStage(s32 stageNo, s32 evNo, s32 jumpStartPosNo) {
    if (mprEventParam == nullptr) {
        return false;
    }
    if (mRno0 != 0) {
        s32 reqStgNo = -1;
        s32 reqEvNo = -1;
        getEventStage(mEventNo, reqStgNo, reqEvNo);
        return false;
    }
    if (isRequestEvent()) {
        s32 reqStgNo = -1;
        s32 reqEvNo = -1;
        getEventStage(mReqEventNo, reqStgNo, reqEvNo);
        return false;
    }
    mReqEventNo = getEventID(stageNo, evNo);
    if (mReqEventNo < 0) {
        return false;
    }
    mLastPlayEventNo = mReqEventNo;
    mEventPlay = true;
    cEventParam* param = mprEventParam->getData(mReqEventNo);
    mReqEventParam.mEventId = mReqEventNo;
    mReqEventParam.mType = param->mType;
    mReqEventParam.mStartStage = -1;
    mReqEventParam.mStartPosNo = -1;
    mReqEventParam.mStartFadeType = param->mStartFadeType;
    mReqEventParam.mEndFadeType = param->mEndFadeType;
    sTalkManager::getInstance()->forceInterrupt();
    mRno0 = 9;
    mRno1 = 0;
    static_cast<aStage*>(sArea::getInstance()->getArea(2))->requestStageJump(stageNo, jumpStartPosNo, 0, false);
    return true;
}

bool sEventManager::finishEvent() {
    if (isPlaying()) {
        mRno = 5;
        return true;
    }
    return false;
}

cEventParam* sEventManager::getEventParam(s32 event_id) {
    if (event_id > -1) {
        if (mprEventParam != nullptr) {
            if (static_cast<unsigned int>(event_id) < mprEventParam->getDataNum()) {
                return mprEventParam->getData(static_cast<u32>(event_id));
            }
        }
    }
    return nullptr;
}

bool sEventManager::isSyncFinishEventAll() {
    if (this->mRno0 != 0) {
        return false;
    } else {
        return isSyncEventAll(SYNC_FLAG_FINISH);
    }
}

void sEventManager::setEventSoundRequest(u32 eventId) {
    s32 stage = -1, no = -1;
    getEventStage(static_cast<s32>(eventId), stage, no);
    MT_CHAR tag[64];
    snprintf(tag, sizeof(tag), "st%04dev%03d", stage, no);
    rSoundRequest* pSndReq = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(tag, "RES_ID_EVENT_SE", 1u, false));
    if (mprSndReq == pSndReq) {
        return;
    }
    if (mprSndReq != nullptr) {
        mprSndReq->release();
        mprSndReq = nullptr;
    }
    mprSndReq = pSndReq;
    if (mprSndReq != nullptr) {
        mprSndReq->addRef();
    }
    if (pSndReq != nullptr) {
        pSndReq->release();
    }
}

void sEventManager::callEventSe(u32 se, uCoord* pModel, s32 jointNo) {
    if (mprSndReq == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mprSndReq, se, reinterpret_cast<uintptr>(pModel), pModel, jointNo, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void sEventManager::callEventSe(u32 se, MtVector3& pos) {
    if (mprSndReq == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mprSndReq, se, reinterpret_cast<uintptr>(sEventManager::getInstance()), pos, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void sEventManager::reqEventVib(u32 vib) {
    if (mprVib == nullptr) {
        return;
    }
    static_cast<sVibrationExt*>(sVibration::getInstance())->reqVibration(vib, 255u, mprVib);
}

void sEventManager::setTagIdHaveOM(uControl* pCtrl, const u32 npcId) {
    if (pCtrl == nullptr) {
        return;
    }
    if (mpParam == nullptr) {
        return;
    }
    MT_CHAR path[64];
    snprintf(path, sizeof(path), "event\\st%04d\\ev%03d\\fsm\\n%04d", mpParam->mStage, mpParam->mEvNo, npcId);
    rAIFSM* pFsm = static_cast<rAIFSM*>(sResource::getInstance()->create(rAIFSM::DTI, path, 0x80));
    if (pFsm == nullptr) {
        return;
    }
    cAIFSMCluster* pClus = pFsm->getRootCluster();
    if (pClus != nullptr) {
        for (u32 node = 0; node < pClus->getNodeNum(); node++) {
            cAIFSMNode* pNode = pClus->getNode(node);
            if (pNode == nullptr) {
                continue;
            }
            for (u32 proc = 0; proc < pNode->getProcessNum(); proc++) {
                cAIFSMNodeProcess* pNodeProc = pNode->getProcess(proc);
                if (pNodeProc == nullptr) {
                    continue;
                }
                cAICopiableParameter* pParam = pNodeProc->getParameter();
                if (pParam->isKindOf(cFSMUnit::cParamSetHaveThing::DTI)) {
                    cFSMUnit::cParamSetHaveThing* pItemParam = static_cast<cFSMUnit::cParamSetHaveThing*>(pParam);
                    if (pItemParam != nullptr) {
                        cNpcConstItem* pConstItem = sNpcManager::getInstance()->getNpcConstItem(pItemParam->mHaveThing);
                        if (pConstItem != nullptr) {
                            cWeaponResTable* pWepResData = sGame::getInstance()->getWepResData(pConstItem->getMTag(), 0);
                            if (pWepResData != nullptr) {
                                pCtrl->addArcTag(rArchiveListArray::convTagId(pWepResData->getArcTag()));
                            }
                        }
                    }
                }
            }
        }
    }
    pFsm->release();
}

void sEventManager::callStartSubSdl(u32 sdl, bool isLoop) {
    if (sdl <= 2u) {
        if (mpSchdlFSMSub[sdl] != nullptr) {
            mpSchdlFSMSub[sdl]->mLoop = isLoop;
            mpSchdlFSMSub[sdl]->uScheduler::setPause(false);
        }
    }
}

void sEventManager::killSubSdl(u32 sdl) {
    if (sdl <= 2u) {
        if (mpSchdlFSMSub[sdl] != nullptr) {
            mpSchdlFSMSub[sdl]->kill();
            mpSchdlFSMSub[sdl] = nullptr;
        }
    }
}

u32 sEventManager::getEfcPvdIndex(u32 type) {
    static u32 EfcIdxTbl[2] = {
        1,
        3,
    };
    u32 i = 0;
    unsigned int* p2 = EfcIdxTbl;
    do {
        if ((*p2) == type) {
            return i;
        }
        i += 1u;
        p2 += static_cast<int>(1);
    } while (i <= 1u);
    return 0;
}

void sEventManager::setEventEpvEx() {
    MtStringEx<64> name;
    name.format("RES_ID_EVT_EPV");
    rEffectProvider* pEvtEPV = static_cast<rEffectProvider*>(sArchiveManager::getInstance()->createRes("effect_event", &name.mStr[0], 1u, false));
    if (pEvtEPV != nullptr) {
        mprEfcPvdEx[0] = pEvtEPV;
        name.format("RES_ID_EVT_EPV%d", 2);
        cResource* t1 = sArchiveManager::getInstance()->createRes("effect_event", &name.mStr[0], 1u, false);
        if (t1 != nullptr) {
            mprEfcPvdEx[1] = static_cast<rEffectProvider*>(t1);
        }
    } else {
        name.format("RES_ID_EVT_EPV%d", 2);
        cResource* t1 = sArchiveManager::getInstance()->createRes("effect_event", &name.mStr[0], 1u, false);
        if (t1 != nullptr) {
            mprEfcPvdEx[1] = static_cast<rEffectProvider*>(t1);
        }
    }
}

void sEventManager::setEventCamera(u32 eventId) {
    s32 stage = -1;
    s32 no = -1;
    getEventStage(eventId, stage, no);
    MT_CHAR tag[64];
    snprintf(tag, sizeof(tag), "st%04dev%03d", stage, no);
    rCameraParamList* pCamPrm = static_cast<rCameraParamList*>(sArchiveManager::getInstance()->createRes(tag, "RES_ID_CAMERA", 1u, false));
    if (mprCamPrm == pCamPrm) {
        return;
    }
    if (mprCamPrm != nullptr) {
        mprCamPrm->release();
        mprCamPrm = nullptr;
    }
    if ((mprCamPrm = pCamPrm) == nullptr) {
        return;
    }
    pCamPrm->addRef();
    pCamPrm->release();
}

void sEventManager::requestEventCamera(u32 no, const uDDOModel* pObj) {
    if (mprCamPrm == nullptr) {
        return;
    }
    sCamera* t0 = sCamera::getInstance();
    const cCamExParam* t1 = mprCamPrm->getParam(no);
    static_cast<sCameraExt*>(t0)->requestExGameCamera(t1, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pObj, false);
}

const cCamExParam* sEventManager::getEventCameraParam(u32 no) const {
    if (mprCamPrm != nullptr) {
        return mprCamPrm->getParam(no);
    } else {
        return nullptr;
    }
}

void sEventManager::setEfcHandle(u32 id, cEfcHandle* pHandle, uDDOModel* pModel) {
    EvtEPV* p0 = &mEvtEPV[0];
    int i1 = 0;
    if (id != 0) {
        do {
            if (p0->mEfcId == 0) {
                if (i1 > -1) {
                    mEvtEPV[i1].mEfcId = id;
                    mEvtEPV[i1].mpEfcHandle = pHandle;
                    mEvtEPV[i1].mpEfcParent = pModel;
                }
                return;
            }
            p0 += static_cast<int>(1);
            i1 += 1;
        } while (i1 <= 31);
    }
}

s32 sEventManager::getEfcHandleIndex(u32 id) {
    s32 i = 0;
    EvtEPV* p2 = &mEvtEPV[0];
    do {
        if (p2->mEfcId == id) {
            return i;
        }
        i += 1;
        p2 += static_cast<int>(1);
    } while ((i + 0) <= 31);
    return -1;
}

cEfcHandle* sEventManager::getEfcHandle(s32 index) {
    if (static_cast<unsigned int>(index) <= 31) {
        return mEvtEPV[index].mpEfcHandle;
    } else {
        return nullptr;
    }
}

rEffectProvider* sEventManager::getEfcOm(u32 id) {
    if (id == 0) {
        return nullptr;
    }
    for (s32 i = 0; i < 16; i++) {
        if (mEvtEPVOM[i].mOmId == id) {
            return mEvtEPVOM[i].mprEfcPvd;
        }
    }
    for (s32 i = 0; i < 16; i++) {
        if (mEvtEPVOM[i].mOmId == 0) {
            MT_CHAR path[1024];
            snprintf(path, sizeof(path), "effect\\epv\\om\\p_om%06d", id);
            rEffectProvider* pRes = static_cast<rEffectProvider*>(sResource::getInstance()->create(rEffectProvider::DTI, path, 1));
            if (pRes != nullptr) {
                mEvtEPVOM[i].mOmId = id;
                mEvtEPVOM[i].mprEfcPvd = pRes;
                pRes->addRef();
                pRes->release();
                return mEvtEPVOM[i].mprEfcPvd;
            }
        }
    }
    return nullptr;
}

const MtDTI& sEventManager::getDTI() const {
    return sEventManager::DTI;
}

MtUI* sEventManager::cNpcId::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void sEventManager::cNpcId::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNpcId", &mNpcId, 0u, 0u);
}

const MtDTI& sEventManager::cNpcId::getDTI() const {
    return sEventManager::cNpcId::DTI;
}

__attribute__((weak)) void sEventManager::addFsmNpcId(u32 npcId) {
    DDON_STUB("sEventManager::addFsmNpcId")
    /* stub */
}

template MtTypedArray<sEventManager::cNpcId>::~MtTypedArray();

