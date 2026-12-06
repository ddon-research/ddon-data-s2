// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cFSMOrder.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEfcHandle.h"
#include "cFSMBase.h"
#include "cFSMCore.h"
#include "cFSMOrderParam.h"
#include "cFSMRelate.h"
#include "cScenario.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpFsmItem.h"
#include "nDDOUtility.h"
#include "nEnemyID.h"
#include "nFsm.h"
#include "nLayout.h"
#include "rEffectProvider.h"
#include "rStageInfo.h"
#include "rStartPos.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSoundManager.h"
#include "sUnitManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cFSMOrder::getDTI() const {
    return cFSMOrder::DTI;
}

void* cFSMOrder::operator new(size_t sz, u32 align) {
    return cFSMOrder::getAllocator()->memAlloc(sz, align, cFSMOrder::DTI.getID());
}

void cFSMOrder::callbackUpdate() {
    this->cFSMBase::callbackUpdate();
    mIsSceAreaHit = false;
    mIsSceAreaHitOld = false;
}

u32 cFSMOrder::stateUpdateJumpArea(MtObject* pParam, MtObject* pCaller) {
    // Approximate from the ELF
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamJumpArea::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
        cFSMOrderParamJumpArea* pParamJumpArea = static_cast<cFSMOrderParamJumpArea*>(pParam);
        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestStageJump(static_cast<s32>(pParamJumpArea->mJumpStageNo), pParamJumpArea->mJumpStagePosNo, 0u, false);
    }
    return 0;
}

u32 cFSMOrder::stateUpdateJumpPosition(MtObject* pParam, MtObject* pCaller) {
    mRno = 0;
    mIsEndJumpPos = false;
    stateJumpPosition(pParam, pCaller);
    return 0;
}

__attribute__((weak)) u32 cFSMOrder::stateJumpPosition(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateJumpPosition")
    return {};
}

u32 cFSMOrder::stateUpdatePlayBGM(MtObject* pParam, MtObject* pCaller) {
    // Approximate from the ELF
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamBGMRequest::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    cFSMOrderParamBGMRequest* pParamBgmReq = static_cast<cFSMOrderParamBGMRequest*>(pParam);
    if ((pParamBgmReq->mBgmRequestType | 4u) == 7) {
        if (pParamBgmReq->mBgmRequestType == 3) {
            sQuestManagerExt::getInstance()->requestOverWriteBgm(1, static_cast<s32>(pParamBgmReq->mBgmRequestNo), 1);
        } else {
            sQuestManagerExt::getInstance()->requestOverWriteBgmFix(1, static_cast<s32>(pParamBgmReq->mBgmRequestNo));
        }
    } else {
        if (pParamBgmReq->mBgmRequestType == 6) {
            sSoundManager::getInstance()->startFsmReq(sEventManager::getInstance()->getFsmBgmStqr(), pParamBgmReq->mBgmRequestNo);
        } else {
            sSoundManager::getInstance()->startFsmReq(pParamBgmReq->mBgmRequestType, pParamBgmReq->mBgmRequestNo);
        }
    }
    sFlag::getInstance()->setFlag(4u, 4u, true, true, false);
    return 0;
}

u32 cFSMOrder::stateUpdateStopBGM(MtObject* pParam, MtObject* pCaller) {
    // Approximate from the ELF
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamBGMStop::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    sSoundManager::getInstance()->endFsmReq(sEventManager::getInstance()->mIsContinuation);
    sFlag::getInstance()->setFlag(4u, 4u, true, true, false);
    return 0;
}

u32 cFSMOrder::stateUpdatePlayStageBGM(MtObject* pParam, MtObject* pCaller) {
    static_cast<aStage*>(sArea::getInstance()->mpArea[2])->callNormalStageBGM();
    return 0;
}

u32 cFSMOrder::stateUpdateCamera(MtObject* pParam, MtObject* pCaller) {
    // Approximate from the ELF
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamCamera::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    mRno = 0;
    cFSMOrderParamCamera* pParamCamera = static_cast<cFSMOrderParamCamera*>(pParam);
    if (pParamCamera->mActType == 2) {
        if (pParamCamera->mCamRes != 0) {
            if (sEventManager::getInstance() != nullptr) {
                sEventManager::getInstance()->requestEventCamera(static_cast<u32>(pParamCamera->mCamId), static_cast<const uDDOModel*>(nullptr));
            }
        } else {
            if (sArea::getInstance()->mpArea[2] != nullptr) {
                static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestCameraEvt(static_cast<u32>(pParamCamera->mCamId), static_cast<const uDDOModel*>(nullptr));
            }
        }
    } else {
        if (pParamCamera->mActType == 1) {
            if (mpCamCtrl != nullptr) {
                mpCamCtrl->end();
            }
        }
    }
    return 0;
}

__attribute__((weak)) u32 cFSMOrder::stateCamera(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateCamera")
    return {};
}

__attribute__((weak)) u32 cFSMOrder::stateUpdateSetLayout(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateUpdateSetLayout")
    return {};
}

__attribute__((weak)) u32 cFSMOrder::stateCheckLayout(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateCheckLayout")
    return {};
}

u32 cFSMOrder::stateUpdateCallSchdlEv(MtObject* pParam, MtObject* pCaller) {
    // Approximate from the ELF
    mRno = 0;
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamCallEvent::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    if (mRno == 1) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
            mRno = 2;
        }
    } else {
        if (mRno == 0) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 672)) == 0) {
                if (sEventManager::getInstance()->requestEvent(static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 8)), static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 12)), -1, -1)) {
                    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
                        mRno = mRno + 1u;
                    }
                }
            }
        }
    }
    return 0;
}

u32 cFSMOrder::stateCallSchdlEv(MtObject* pParam, MtObject* pCaller) {
    // Approximate from the ELF
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamCallEvent::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    if (mRno == 1) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
            mRno = 2;
        }
    } else {
        if (mRno == 0) {
            if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
                cFSMOrderParamCallEvent* pParamCallEvent = static_cast<cFSMOrderParamCallEvent*>(pParam);
                if (sEventManager::getInstance()->requestEvent(pParamCallEvent->mStageNo, pParamCallEvent->mEventNo, -1, -1)) {
                    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
                        mRno = mRno + 1u;
                    }
                }
            }
        }
    }
    return 0;
}

u32 cFSMOrder::stateUpdateCallFsmEv(MtObject* pParam, MtObject* pCaller) {
    mRno = 0;
    stateCallFsmEv(pParam, pCaller);
    return 0;
}

__attribute__((weak)) u32 cFSMOrder::stateCallFsmEv(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateCallFsmEv")
    return {};
}

__attribute__((weak)) u32 cFSMOrder::stateUpdateSetAreaHit(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateUpdateSetAreaHit")
    return {};
}

u32 cFSMOrder::stateSetAreaHit(MtObject* pParam, MtObject* pCaller) {
    // Approximate from the ELF
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamAreaHit::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    cScenario* t1 = static_cast<cFSMOrderParamAreaHit*>(pParam)->getScenario();
    if (t1 != nullptr) {
        if (t1->isEnable()) {
            mIsSceAreaHitOld = mIsSceAreaHit;
            cFSMOrderParamAreaHit* pParamAreaHit = static_cast<cFSMOrderParamAreaHit*>(pParam);
            if (pParamAreaHit->mAct != 2) {
                if (pParamAreaHit->mAct == 1) {
                    if (t1->isDetect()) {
                        mIsSceAreaHit = true;
                    } else {
                        mIsSceAreaHit = false;
                    }
                } else {
                    if (pParamAreaHit->mAct == 0) {
                        if (t1->isHit()) {
                            mIsSceAreaHit = true;
                        } else {
                            mIsSceAreaHit = false;
                        }
                    }
                }
            } else {
                if (t1->isDone()) {
                    mIsSceAreaHit = true;
                } else {
                    mIsSceAreaHit = false;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) u32 cFSMOrder::stateUpdateStartQuake(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateUpdateStartQuake")
    return {};
}

__attribute__((weak)) u32 cFSMOrder::stateUpdateStopQuake(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateUpdateStopQuake")
    return {};
}

__attribute__((weak)) u32 cFSMOrder::stateUpdateChangeBattleThink(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateUpdateChangeBattleThink")
    return {};
}

__attribute__((weak)) u32 cFSMOrder::stateUpdateSetEffect(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateUpdateSetEffect")
    return {};
}

__attribute__((weak)) u32 cFSMOrder::stateUpdateSetFade(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateUpdateSetFade")
    return {};
}

__attribute__((weak)) u32 cFSMOrder::stateUpdateSetEnemy(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateUpdateSetEnemy")
    return {};
}

__attribute__((weak)) uControlEnemy* cFSMOrder::createControlEnemy(u32 enemyId, u32 uniqueId, const MtVector3& pos, const MtVector3& angle, MT_CTSTR filePath) {
    DDON_STUB("cFSMOrder::createControlEnemy")
    return nullptr;
}

bool cFSMOrder::isCameraAnimationEnded() const {
    // Approximate from the ELF
    if (mpCamCtrl != nullptr) {
        if (!mpCamCtrl->isCameraEnded()) {
            uCameraGame* pCam = getTargetCamera();
            if (pCam != nullptr) {
                if (!pCam->isAnmEnd()) {
                    return false;
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

bool cFSMOrder::isCameraEnded() const {
    if (mpCamCtrl != nullptr) {
        return mpCamCtrl->isCameraEnded();
    } else {
        return true;
    }
}

bool cFSMOrder::isEventEnded() const {
    return !static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mbFsmEventPlay;
}

bool cFSMOrder::isSceAreaHit() const {
    return mIsSceAreaHit;
}

bool cFSMOrder::isSceAreaHitOut() const {
    if (mIsSceAreaHitOld) {
        return !mIsSceAreaHit;
    } else {
        return false;
    }
}

bool cFSMOrder::isEndJumpPos() const {
    return mIsEndJumpPos;
}

bool cFSMOrder::isCheckLayout() const {
    return mIsChkLot;
}

bool cFSMOrder::isNpcUnit(u32 npcId) const {
    // Approximate from the ELF
    uNpc* pNpc = sNpcManager::getInstance()->getNpcUnit(npcId);
    if (pNpc != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pNpc) + 16)) & 2) >> 1);
    } else {
        return false;
    }
}

u32 cFSMOrder::getNpcNum() const {
    return 10000;
}

s32 cFSMOrder::getStageNo() const {
    if (sGame::getInstance() != nullptr) {
        return sGame::getInstance()->getStageNo();
    } else {
        return -1;
    }
}

cFSMOrder::cFSMOrder() : mpCamCtrl(static_cast<nFsm::cCameraCtrl*>(nullptr)) {
    addFSMAction("GameGlobalFlagOn", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateGameGlobalFlagOn), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("GameGlobalFlagOff", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateGameGlobalFlagOff), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("ScenarioFlagOn", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateSceFlagOn), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("ScenarioFlagOff", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateSceFlagOff), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("EventFlagOff", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateEvtFlagOff), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("JumpStage", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamJumpArea::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateJumpArea), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("JumpPos", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamJumpPos::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateJumpPosition), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateJumpPosition));
    addFSMAction("BGMRequest", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamBGMRequest::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdatePlayBGM), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("StageBGMRequest", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamBGMRequest::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdatePlayStageBGM), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("BGMStop", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamBGMStop::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateStopBGM), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("Camera", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamCamera::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateCamera), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateCamera));
    addFSMAction("SetLayout", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamSetLayout::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateSetLayout), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("CheckLayout", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamCheckLayout::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateCheckLayout), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("ChangeBattleThink", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamChangeBattleThink::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateChangeBattleThink), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("CallSchedulerEvent", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamCallEvent::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateCallSchdlEv), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateCallSchdlEv));
    addFSMAction("CallFsmEvent", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamCallEvent::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateCallFsmEv), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateCallFsmEv));
    addFSMAction("SetAreaHit", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamAreaHit::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateSetAreaHit), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateSetAreaHit));
    addFSMAction("StartQuake", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamStartQuake::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateStartQuake), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("StopQuake", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamStopQuake::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateStopQuake), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetEffectVersatile", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamSetEffect::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateSetEffect), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetFade", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamSetFade::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateSetFade), static_cast<cFSMCore::PROCESS_FUNC>(0));
    mGroupID = 257;
    mLayoutID = 0;
    mAHStarter = 0;
    mIsSceAreaHit = false;
    mIsSceAreaHitOld = false;
    mIsEndJumpPos = false;
    mIsChkLot = false;
}

__attribute__((noinline)) cFSMOrder::~cFSMOrder() {
    // Approximate from the ELF
    if (mLotOnLog.mLength == 0) {
        if (mLotOnLog.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLotOnLog.mpArray));
        }
        mLotOnLog.mpArray = nullptr;
        mLotOnLog.mpArray = nullptr;
        mLotOnLog.mBufsiz = 0;
        mLotOnLog.mLength = 0;
        if (mpCamCtrl != nullptr) {
            delete mpCamCtrl;
            mpCamCtrl = nullptr;
        }
        return;
    } else {
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            sFlag::getInstance()->setFlag(11u, static_cast<u32>(static_cast<cLotLog*>(mLotOnLog.getBuffer()[static_cast<int>(i0_3)])->mLotNo), false, true, false);
            v1_0 = mLotOnLog.mLength;
            if ((i0_3 + 1u) < v1_0) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        if (v1_0 == 0) {
            if (mLotOnLog.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLotOnLog.mpArray));
            }
            mLotOnLog.mpArray = nullptr;
            mLotOnLog.mpArray = nullptr;
            mLotOnLog.mBufsiz = 0;
            mLotOnLog.mLength = 0;
            if (mpCamCtrl != nullptr) {
                delete mpCamCtrl;
                mpCamCtrl = nullptr;
            }
            return;
        } else {
            u32 v2_0 = v1_0;
            unsigned int i2_3 = 0;
            u32 v3_0;
            for (;;) {
                if (mLotOnLog.mpArray[i2_3] == nullptr) {
                    v3_0 = v2_0;
                } else {
                    delete mLotOnLog.mpArray[i2_3];
                    v3_0 = mLotOnLog.mLength;
                }
                if ((i2_3 + 1u) < v3_0) {
                    v2_0 = v3_0;
                    i2_3 += 1u;
                } else {
                    break;
                }
            }
            if (mLotOnLog.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLotOnLog.mpArray));
            }
            mLotOnLog.mpArray = nullptr;
            mLotOnLog.mpArray = nullptr;
            mLotOnLog.mBufsiz = 0;
            mLotOnLog.mLength = 0;
            if (mpCamCtrl != nullptr) {
                delete mpCamCtrl;
                mpCamCtrl = nullptr;
            }
            return;
        }
    }
}

void cFSMOrder::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpCamCtrl", reinterpret_cast<MtObject* *>(&mpCamCtrl), 0u, 0u);
    this->cFSMBase::createProperty(s);
}

void cFSMOrder::move() {
    if (!isEnable()) {
        return;
    }
    this->cFSMBase::move();
    if (mpCamCtrl == nullptr) {
        return;
    }
    if (mpCamCtrl->isEnable()) {
        mpCamCtrl->move();
    } else {
        delete mpCamCtrl;
        mpCamCtrl = nullptr;
    }
}

void cFSMOrder::createPropertyFSM(MtPropertyList& s) {
    this->cFSMBase::createPropertyFSM(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndCamAnm", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isCameraAnimationEnded), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndCamera", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isCameraEnded), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndEvent", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isEventEnded), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsAreaHit", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isSceAreaHit), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsAreaHitOut", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isSceAreaHitOut), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndJumpPos", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isEndJumpPos), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsChkLot", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isCheckLayout), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsNpcUnit", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isNpcUnit), static_cast<MT_MFUNC>(0), 163u, reinterpret_cast<MT_MFUNC>(&::cFSMOrder::getNpcNum), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "NowStageNo", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::getStageNo), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

inline cFSMOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrder::MyDTI cFSMOrder::DTI("cFSMOrder", &::cFSMBase::DTI, 240ul, 0u, 0u);

MtObject* cFSMOrder::MyDTI::newInstance() const {
    return new (16u) cFSMOrder;
}

template MtTypedArray<cFSMOrder::cLotLog>::~MtTypedArray();

