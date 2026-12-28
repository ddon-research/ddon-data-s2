// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cFSMCamEv.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cFSMCore.h"
#include "cFSMOrderParam.h"
#include "nFsm.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sSoundManager.h"
#include "sUnitManager.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uNpc.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cFSMCamEv::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMCamEv::MyDTI cFSMCamEv::DTI("cFSMCamEv", &::cFSMCore::DTI, 160ul, 0u, 0u);

MtObject* cFSMCamEv::MyDTI::newInstance() const {
    return new (16u) cFSMCamEv;
}

void* cFSMCamEv::operator new(size_t sz, u32 align) {
    return cFSMCamEv::getAllocator()->memAlloc(sz, align, cFSMCamEv::DTI.getID());
}

u32 cFSMCamEv::stateUpdateCamera(MtObject* pParam, MtObject* pCaller) {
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
    mCamRno = 0;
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

u32 cFSMCamEv::stateCamera(MtObject* pParam, MtObject* pCaller) {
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
    if (mCamRno == 0) {
        cFSMOrderParamCamera* pParamCamera = static_cast<cFSMOrderParamCamera*>(pParam);
        if (pParamCamera->mActType == 0) {
            if (sArea::getInstance()->mpArea[2] != nullptr) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isPlayEvent()) {
                    if (mpCamCtrl != nullptr) {
                        mpCamCtrl->end();
                        if (mpCamCtrl != nullptr) {
                            delete mpCamCtrl;
                            mpCamCtrl = nullptr;
                        }
                    }
                    nFsm::cCameraCtrl* t2 = new (16u) nFsm::cCameraCtrl;
                    if ((mpCamCtrl = t2) != nullptr) {
                        t2->start(pParamCamera);
                        mCamRno = mCamRno + 1u;
                    }
                }
            } else {
                if (mpCamCtrl != nullptr) {
                    mpCamCtrl->end();
                    if (mpCamCtrl != nullptr) {
                        delete mpCamCtrl;
                        mpCamCtrl = nullptr;
                    }
                }
                nFsm::cCameraCtrl* t2 = new (16u) nFsm::cCameraCtrl;
                if ((mpCamCtrl = t2) != nullptr) {
                    t2->start(pParamCamera);
                    mCamRno = mCamRno + 1u;
                }
            }
        }
    }
    return 0;
}

u32 cFSMCamEv::stateUpdateStartQuake(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamStartQuake* pParamStartQuake = static_cast<cFSMOrderParamStartQuake*>(pParam->cast(cFSMOrderParamStartQuake::DTI));
    if (pParamStartQuake == nullptr) {
        return 0;
    }
    uCamera* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
    if (pCam == nullptr) {
        return 0;
    }
    uCameraGame* pCamGame = static_cast<uCameraGame*>(pCam->cast(uCameraGame::DTI));
    if (pCamGame == nullptr) {
        return 0;
    }
    MtVector3 seismicCenterPos(MtVector3::Zero);
    switch (pParamStartQuake->mTargetType) {
    case cFSMOrderParamStartQuake::TARGET_PLAYER: {
        uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
        if (pPlayer == nullptr) {
            return 0;
        }
        seismicCenterPos = pPlayer->getWorldPos();
        break;
    }
    case cFSMOrderParamStartQuake::TARGET_WORLD: {
        seismicCenterPos = pParamStartQuake->mPos;
        break;
    }
    case cFSMOrderParamStartQuake::TARGET_NPC:
    case cFSMOrderParamStartQuake::TARGET_EM:
    case cFSMOrderParamStartQuake::TARGET_OM: {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            uCoord* pTarget = nullptr;
            const nLayout::stLayoutID lotId(static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->getStageNo(), pParamStartQuake->mTargetGroup);
            if (pParamStartQuake->mTargetType == cFSMOrderParamStartQuake::TARGET_NPC) {
                pTarget = sNpcManager::getInstance()->getLayoutUnit(lotId, pParamStartQuake->mTargetId);
            } else if (pParamStartQuake->mTargetType == cFSMOrderParamStartQuake::TARGET_EM) {
                pTarget = sEnemyManager::getInstance()->getLayoutUnit(lotId, pParamStartQuake->mTargetId);
            }
            if (pTarget == nullptr) {
                return 0;
            }
            seismicCenterPos = pTarget->getWorldPos();
        }
        break;
    }
    }
    pCamGame->setQuake(1, pParamStartQuake->mHeadTime, pParamStartQuake->mMainTime, pParamStartQuake->mTailTime, pParamStartQuake->mMagnitude, seismicCenterPos, pParamStartQuake->mRadius, pParamStartQuake->mSpread, pParamStartQuake->mDamping, pParamStartQuake->mPeriod, pParamStartQuake->mRoll, pParamStartQuake->mBalance, pParamStartQuake->mIsAsync, pParamStartQuake->mCamera1QuakeTime, pParamStartQuake->mTarget1QuakeTime, pParamStartQuake->mRoll1QuakeTime, pParamStartQuake->mRandDrop, static_cast<cCameraQuake::EASE_TYPE>(pParamStartQuake->mHeadCurve), static_cast<cCameraQuake::EASE_TYPE>(pParamStartQuake->mTailCurve));
    return 0;
}

u32 cFSMCamEv::stateUpdateStopQuake(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamStopQuake* pParamStopQuake = static_cast<cFSMOrderParamStopQuake*>(pParam->cast(cFSMOrderParamStopQuake::DTI));
    if (pParamStopQuake == nullptr) {
        return 0;
    }
    uCamera* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
    if (pCam != nullptr) {
        uCameraGame* pCamGame = static_cast<uCameraGame*>(pCam->cast(uCameraGame::DTI));
        if (pCamGame != nullptr) {
            pCamGame->delQuake(1, pParamStopQuake->mIsForceStop);
        }
    }
    return 0;
}

u32 cFSMCamEv::stateUpdateSetLocationName(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamSetLocationName::DTI.mName;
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
    cFSMOrderParamSetLocationName* pParamLocaName = static_cast<cFSMOrderParamSetLocationName*>(pParam);
    static_cast<sGUIExt*>(sGUI::getInstance())->dispStageName(static_cast<s32>(pParamLocaName->mStageNo));
    return 0;
}

u32 cFSMCamEv::stateUpdatePlayBGM(MtObject* pParam, MtObject* pCaller) {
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
    sSoundManager::getInstance()->startFsmReq(pParamBgmReq->mBgmRequestType, pParamBgmReq->mBgmRequestNo);
    return 0;
}

u32 cFSMCamEv::stateUpdateStopBGM(MtObject* pParam, MtObject* pCaller) {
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
    sSoundManager::getInstance()->endFsmReq(false);
    return 0;
}

bool cFSMCamEv::isCameraAnimationEnded() const {
    if (mpCamCtrl != nullptr) {
        if (!mpCamCtrl->isCameraEnded()) {
            uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::mpInstance)->getGameCamera();
            if (pCam != nullptr) {
                if (pCam->isInitial() && pCam->isAnmEnd()) {
                    return true;
                }
            }
            return false;
        }
    }
    return true;
}

bool cFSMCamEv::isCameraEnded() const {
    if (mpCamCtrl != nullptr) {
        return mpCamCtrl->isCameraEnded();
    } else {
        return true;
    }
}

bool cFSMCamEv::isNpcUnit(u32 npcId) const {
    uNpc* pNpc = sNpcManager::getInstance()->getNpcUnit(npcId);
    if (pNpc != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pNpc) + 16)) & 2) >> 1);
    } else {
        return false;
    }
}

u32 cFSMCamEv::getNpcNum() const {
    return 10000;
}

cFSMCamEv::cFSMCamEv() {
    mpCamCtrl = nullptr;
    mCamRno = 0;
    mIsCancel = false;
    addFSMAction("Camera", "Camera_camev", static_cast<const MtDTI*>(&cFSMCamEv::DTI), static_cast<const MtDTI*>(&cFSMOrderParamCamera::DTI), static_cast<PROCESS_FUNC>(&::cFSMCamEv::stateUpdateCamera), static_cast<PROCESS_FUNC>(&::cFSMCamEv::stateCamera));
    addFSMAction("StartQuake", "StartQuake_camev", static_cast<const MtDTI*>(&cFSMCamEv::DTI), static_cast<const MtDTI*>(&cFSMOrderParamStartQuake::DTI), static_cast<PROCESS_FUNC>(&::cFSMCamEv::stateUpdateStartQuake), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("StopQuake", "StopQuake_camev", static_cast<const MtDTI*>(&cFSMCamEv::DTI), static_cast<const MtDTI*>(&cFSMOrderParamStopQuake::DTI), static_cast<PROCESS_FUNC>(&::cFSMCamEv::stateUpdateStopQuake), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetLocaName", static_cast<const MtDTI*>(&cFSMCamEv::DTI), static_cast<const MtDTI*>(&cFSMOrderParamSetLocationName::DTI), static_cast<PROCESS_FUNC>(&::cFSMCamEv::stateUpdateSetLocationName), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("BGMRequest", "BGMRequest_camev", static_cast<const MtDTI*>(&cFSMCamEv::DTI), static_cast<const MtDTI*>(&cFSMOrderParamBGMRequest::DTI), static_cast<PROCESS_FUNC>(&::cFSMCamEv::stateUpdatePlayBGM), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("BGMStop", "BGMStop_camev", static_cast<const MtDTI*>(&cFSMCamEv::DTI), static_cast<const MtDTI*>(&cFSMOrderParamBGMStop::DTI), static_cast<PROCESS_FUNC>(&::cFSMCamEv::stateUpdateStopBGM), static_cast<cFSMCore::PROCESS_FUNC>(0));
}

cFSMCamEv::~cFSMCamEv() {
    if (mpCamCtrl == nullptr) {
        return;
    }
    delete mpCamCtrl;
    mpCamCtrl = nullptr;
}

void cFSMCamEv::move() {
    if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_START, nKeyCustom::GET_TRG, nKeyCustom::MODE_DEFAULT, 0u) != 0) {
        mIsCancel = true;
    }
    if (sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE) {
        mIsCancel = true;
    }
    if (static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
        static_cast<sCameraExt*>(sCamera::getInstance())->resetGameCamera();
        mIsCancel = true;
    }
    this->cFSMCore::move();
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

void cFSMCamEv::createPropertyFSM(MtPropertyList& s) {
    this->cFSMCore::createPropertyFSM(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsCamEvCancel", reinterpret_cast<MT_MFUNC>(&::cFSMCamEv::isCancelCamEv), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndCamAnm", reinterpret_cast<MT_MFUNC>(&::cFSMCamEv::isCameraAnimationEnded), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndCamera", reinterpret_cast<MT_MFUNC>(&::cFSMCamEv::isCameraEnded), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsNpcUnit", reinterpret_cast<MT_MFUNC>(&::cFSMCamEv::isNpcUnit), static_cast<MT_MFUNC>(0), 163u, reinterpret_cast<MT_MFUNC>(&::cFSMCamEv::getNpcNum), static_cast<MT_MFUNC>(0));
}

bool cFSMCamEv::isCancelCamEv() const {
    return mIsCancel;
}

const MtDTI& cFSMCamEv::getDTI() const {
    return cFSMCamEv::DTI;
}

