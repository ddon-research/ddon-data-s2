// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "sEventManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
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
#include "nStage.h"
#include "../../XFramework/rAIFSM.h"
#include "rArchiveListArray.h"
#include "rCameraParamList.h"
#include "rEffectProvider.h"
#include "rEventParam.h"
#include "../../XFramework/rGUIMessage.h"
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
#include "../../XFramework/uModel.h"
#include "../../XFramework/uMovie.h"
#include "uPlayer.h"
#include "../../XFramework/uScheduler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sEventManager::getDTI() const {
    return sEventManager::DTI;
}

void* sEventManager::operator new(size_t sz, u32 align) {
    return sEventManager::getAllocator()->memAlloc(sz, align, sEventManager::DTI.getID());
}

sEventManager::sEventManager() {
    DDON_STUB("sEventManager::sEventManager")
    /* stub */
}

__attribute__((noinline)) sEventManager::~sEventManager() {
    DDON_STUB("sEventManager::~sEventManager")
    /* stub */
}

__attribute__((weak)) void sEventManager::move() {
    DDON_STUB("sEventManager::move")
    /* stub */
}

void sEventManager::reset() {
    clear();
    mLastPlayEventNo = -1;
    mIsSendBit = false;
    mFinishBit = 0;
    mReadyBit = 0;
    mCancelBit = 0;
}

__attribute__((weak)) void sEventManager::clear() {
    DDON_STUB("sEventManager::clear")
    /* stub */
}

__attribute__((weak)) void sEventManager::createProperty(MtPropertyList& s) {
}

MtUI* sEventManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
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

s32 sEventManager::getEventID(s32 stage, s32 no) {
    // Approximate from the ELF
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

void sEventManager::reqPlay(s32 no) {
    // Approximate from the ELF
    if (no > -1) {
        if (mprEventParam != nullptr) {
            cEventParam* param = mprEventParam->getData(static_cast<u32>(no));
            if (param != nullptr) {
                u16 t0 = param->mType;
                if (t0 == 1) {
                    this->mRno = (this->mRno & 0xFFFFFF00u) | 1u;
                    mReqEventNo = -1;
                    mEventNo = no;
                    mpParam = param;
                    this->mRno = 1;
                } else {
                    if (static_cast<unsigned char>(this->mRno) == 0) {
                        this->mRno = static_cast<unsigned int>(static_cast<unsigned long>((t0 == 2) ? 6 : 1) | static_cast<unsigned long>(this->mRno & 0xFFFFFF00u));
                        mReqEventNo = -1;
                        mEventNo = no;
                        mpParam = param;
                        this->mRno = static_cast<unsigned char>((t0 == 2) ? 6 : 1);
                    } else {
                        this->mRno = static_cast<unsigned char>(this->mRno);
                    }
                }
            }
        }
    }
}

void sEventManager::getEventStage(s32 eventID, s32& stage, s32& no) {
    // Approximate from the ELF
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

__attribute__((weak)) bool sEventManager::loadResource() {
    DDON_STUB("sEventManager::loadResource")
    return {};
}

__attribute__((weak)) bool sEventManager::loadResourceFSM() {
    DDON_STUB("sEventManager::loadResourceFSM")
    return {};
}

__attribute__((weak)) bool sEventManager::reserveEvent(s32 stageNo, s32 evNo, s32 startStage, s32 startPosNo) {
    DDON_STUB("sEventManager::reserveEvent")
    return {};
}

__attribute__((weak)) void sEventManager::reserveEventExec() {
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

__attribute__((weak)) bool sEventManager::requestEvent(s32 stageNo, s32 evNo, s32 startStage, s32 startPosNo) {
    DDON_STUB("sEventManager::requestEvent")
    return {};
}

__attribute__((weak)) bool sEventManager::requestEventJumpStage(s32 stageNo, s32 evNo, s32 jumpStartPosNo) {
    DDON_STUB("sEventManager::requestEventJumpStage")
    return {};
}

__attribute__((weak)) bool sEventManager::finishEvent() {
    DDON_STUB("sEventManager::finishEvent")
    return {};
}

cEventParam* sEventManager::getEventParam(s32 event_id) {
    // Approximate from the ELF
    if (event_id > -1) {
        if (mprEventParam != nullptr) {
            if (static_cast<unsigned int>(event_id) < mprEventParam->getDataNum()) {
                return mprEventParam->getData(static_cast<u32>(event_id));
            }
        }
    }
    return nullptr;
}

__attribute__((weak)) bool sEventManager::isSyncEventAll(sEventManager::SYNC_FLAG type) {
    DDON_STUB("sEventManager::isSyncEventAll")
    return {};
}

void sEventManager::setSyncReadyEvent() {
    // Approximate from the ELF
    s32 t0 = sGame::getInstance()->getSelfMemberIndex();
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->isLogin()) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->clrNotifySync(mFinishBit, t0);
        if (t0 == sGame::getInstance()->getSelfMemberIndex()) {
            mIsSendBit = true;
            s32 t1 = sGame::getInstance()->getSelfMemberIndex();
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->isLogin()) {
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
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->isLogin()) {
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
        if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->isLogin()) {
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

bool sEventManager::isSyncFinishEventAll() {
    // Approximate from the ELF
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 152)) != 0) {
        return false;
    } else {
        return isSyncEventAll(SYNC_FLAG_FINISH);
    }
}

void sEventManager::clearSyncFinishEvent() {
    mFinishBit = 0;
}

__attribute__((weak)) void sEventManager::setTagIdHaveOM(uControl* pCtrl, const u32 npcId) {
    DDON_STUB("sEventManager::setTagIdHaveOM")
    /* stub */
}

__attribute__((weak)) void sEventManager::addFsmNpcId(u32 npcId) {
    DDON_STUB("sEventManager::addFsmNpcId")
    /* stub */
}

__attribute__((weak)) void sEventManager::updateCasting() {
    DDON_STUB("sEventManager::updateCasting")
    /* stub */
}

__attribute__((weak)) void sEventManager::move_r0_sync() {
    DDON_STUB("sEventManager::move_r0_sync")
    /* stub */
}

__attribute__((weak)) void sEventManager::move_r0_play() {
    DDON_STUB("sEventManager::move_r0_play")
    /* stub */
}

__attribute__((weak)) void sEventManager::move_r0_cancel() {
    DDON_STUB("sEventManager::move_r0_cancel")
    /* stub */
}

__attribute__((weak)) void sEventManager::move_r0_final() {
    DDON_STUB("sEventManager::move_r0_final")
    /* stub */
}

__attribute__((weak)) void sEventManager::move_r0_init_fsm() {
    DDON_STUB("sEventManager::move_r0_init_fsm")
    /* stub */
}

__attribute__((weak)) void sEventManager::move_r0_jump() {
    DDON_STUB("sEventManager::move_r0_jump")
    /* stub */
}

__attribute__((weak)) bool sEventManager::checkCancelButton() {
    DDON_STUB("sEventManager::checkCancelButton")
    return {};
}

void sEventManager::setEfcHandle(u32 id, cEfcHandle* pHandle, uDDOModel* pModel) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

void sEventManager::resetEfcHandle(s32 index) {
    if (static_cast<unsigned int>(index) <= 31) {
        mEvtEPV[index].mEfcId = 0;
        mEvtEPV[index].mpEfcParent = nullptr;
        mEvtEPV[index].mpEfcHandle = nullptr;
    }
}

cEfcHandle* sEventManager::getEfcHandle(s32 index) {
    if (static_cast<unsigned int>(index) <= 31) {
        return mEvtEPV[index].mpEfcHandle;
    } else {
        return nullptr;
    }
}

__attribute__((weak)) rEffectProvider* sEventManager::getEfcOm(u32 id) {
    DDON_STUB("sEventManager::getEfcOm")
    return nullptr;
}

__attribute__((weak)) void sEventManager::setEventSoundRequest(u32 eventId) {
    DDON_STUB("sEventManager::setEventSoundRequest")
    /* stub */
}

void sEventManager::releaseEventSoundRequest() {
    if (mprSndReq == nullptr) {
        return;
    }
    mprSndReq->release();
    mprSndReq = nullptr;
}

void sEventManager::callEventSe(u32 se, uCoord* pModel, s32 jointNo) {
    // Approximate from the ELF
    if (mprSndReq == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mprSndReq, se, reinterpret_cast<uintptr>(pModel), pModel, jointNo, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void sEventManager::callEventSe(u32 se, MtVector3& pos) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sEventManager::setEventEpvEx() {
    DDON_STUB("sEventManager::setEventEpvEx")
    /* stub */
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

__attribute__((weak)) void sEventManager::setEventCamera(u32 eventId) {
    DDON_STUB("sEventManager::setEventCamera")
    /* stub */
}

void sEventManager::releaseEventCamera() {
    if (mprCamPrm == nullptr) {
        return;
    }
    mprCamPrm->release();
    mprCamPrm = nullptr;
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

sEventManager* sEventManager::mpInstance;

inline sEventManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEventManager::MyDTI sEventManager::DTI("sEventManager", &::cSystem::DTI, 1456ul, 0u, 0u);

__attribute__((weak)) MtObject* sEventManager::MyDTI::newInstance() const {
    DDON_STUB("sEventManager::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sEventManager::cNpcId::getDTI() const {
    return sEventManager::cNpcId::DTI;
}

void* sEventManager::cNpcId::operator new(size_t sz, u32 align) {
    return sEventManager::cNpcId::getAllocator()->memAlloc(sz, align, sEventManager::cNpcId::DTI.getID());
}

__attribute__((weak)) void sEventManager::cNpcId::operator delete(void* p_addr) {
    sEventManager::cNpcId::getAllocator()->memFree(p_addr);
}

void sEventManager::cNpcId::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNpcId", &mNpcId, 0u, 0u);
}

MtUI* sEventManager::cNpcId::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

inline sEventManager::cNpcId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEventManager::cNpcId::MyDTI sEventManager::cNpcId::DTI("sEventManager::cNpcId", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sEventManager::cNpcId::MyDTI::newInstance() const {
    return new (16u) sEventManager::cNpcId;
}

template MtTypedArray<sEventManager::cNpcId>::~MtTypedArray();

