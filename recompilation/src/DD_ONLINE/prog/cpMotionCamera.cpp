// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpMotionCamera.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpStateManager.h"
#include "../../generated/shared/nFlag.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCameraParamList.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sFlag.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpMotionCamera::getDTI() const {
    return cpMotionCamera::DTI;
}

void* cpMotionCamera::operator new(size_t sz, u32 align) {
    return cpMotionCamera::getAllocator()->memAlloc(sz, align, cpMotionCamera::DTI.getID());
}

cpMotionCamera::cpMotionCamera() {
    mprCameraParamList = nullptr;
    mIsMotion = false;
}

cpMotionCamera::~cpMotionCamera() {
    if (mprCameraParamList == nullptr) {
        return;
    }
    mprCameraParamList->release();
    mprCameraParamList = nullptr;
}

void cpMotionCamera::setup() {
    this->cpComponent::setup();
    mIsQuake[0] = false;
    mIsQuake[1] = false;
    mIsMotion = false;
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            pModel->updateMotion.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpMotionCamera::updateMotion, "");
        }
    }
}

void cpMotionCamera::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpMotionCamera::setCameraParamList(rCameraParamList* pCameraParamList) {
    if (mprCameraParamList != nullptr) {
        mprCameraParamList->release();
        mprCameraParamList = nullptr;
    }
    mprCameraParamList = pCameraParamList;
    pCameraParamList->addRef();
}

void cpMotionCamera::updateMotion() {
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
        if (pCamera == nullptr) {
            return;
        }
        uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
        if (pModel == nullptr) {
            return;
        }
        bool isSkip = false;
        if (sFlag::getInstance()->chkFlag_SystemFix(nFlag::SYSTEM_FIX_EVENT) || sFlag::getInstance()->chkFlag_SystemFix(nFlag::SYSTEM_FIX_EVENT_FSM)) {
            isSkip = true;
        } else if (pModel->isEnemy()) {
            if (!sGame::getInstance()->getCharData()->getOptionData().mIsCamDrama) {
                isSkip = true;
            } else {
                uModel::Motion* pMot = pModel->getMotion(MOT_BASE);
                if (pMot->getSpeed() < 1.1920929e-07f) {
                    isSkip = true;
                }
            }
        }
        if (isSkip) {
            if (mIsQuake[0] || mIsQuake[1]) {
                static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuakeTask(reinterpret_cast<uintptr>(this));
                mIsQuake[0] = false;
                mIsQuake[1] = false;
            }
            return;
        }
        bool quake = false;
        if (!pModel->isHuman() || sPlayerManager::getInstance()->getMyPlayer() == pModel) {
            for (u32 seqIdx = 26; seqIdx <= 28; seqIdx++) {
                uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
                if (pModel != nullptr) {
                    for (s32 motType = MOT_BASE; motType <= MOT_BLEND1; motType++) {
                        uModel::Motion* pMot = pModel->getMotion(static_cast<MOT_TYPE>(motType));
                        u32 seqWork = pMot->getSequenceWork(2, seqIdx);
                        if (seqWork != 0 && (pMot->getSequence(2) & (1 << seqIdx))) {
                            if (!mIsQuake[motType]) {
                                if (pModel->isEnemy()) {
                                    static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(seqWork, reinterpret_cast<uintptr>(this), pModel->getWorldPos());
                                } else {
                                    static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(seqWork, reinterpret_cast<uintptr>(this), static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera()->getCameraPos());
                                }
                                mIsQuake[motType] = true;
                            }
                            quake = true;
                        }
                    }
                }
            }
        }
        if (!quake) {
            if (mIsQuake[0] || mIsQuake[1]) {
                static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuakeTask(reinterpret_cast<uintptr>(this));
                mIsQuake[0] = false;
                mIsQuake[1] = false;
            }
        }
        u32 preset = pCamera->getPresetNo();
        if (preset != 0) {
            bool isMotion = false;
            u32 seqIdx = preset + 28;
            uModel::Motion* pMot = pModel->getMotion(MOT_BASE);
            u32 seqWork = pMot->getSequenceWork(2, seqIdx);
            if (seqWork != 0) {
                if (pMot->getSequence(2) & (1 << seqIdx)) {
                    if (seqWork <= 999) {
                        if (pModel->getStateActionPtr()->getStateNo() != 264 || pModel->getTarget() == sPlayerManager::getInstance()->getMyPlayer()) {
                            if (mprCameraParamList != nullptr) {
                                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCamera(mprCameraParamList->getParam(seqWork), pModel, pModel, false);
                            }
                        }
                    } else if (sPlayerManager::getInstance()->getMyPlayer() == pModel) {
                        if (seqWork <= 1999) {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(seqWork - 1000, pModel, false);
                        } else if (seqWork <= 2999) {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnEvtResource(seqWork - 2000, pModel, false);
                        } else if (seqWork <= 3999) {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(seqWork - 3000, pModel, false);
                        }
                    }
                }
                isMotion = true;
            }
                if (mIsMotion && !isMotion) {
        static_cast<sCameraExt*>(sCamera::getInstance())->cancelQuakeTask(reinterpret_cast<uintptr>(this));
    }
            mIsMotion = isMotion;
        }
}

inline cpMotionCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpMotionCamera::MyDTI cpMotionCamera::DTI("cpMotionCamera", &::cpComponent::DTI, 96ul, 0u, 0u);

MtObject* cpMotionCamera::MyDTI::newInstance() const {
    return new (16u) cpMotionCamera;
}

