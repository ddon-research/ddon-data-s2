// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nFsm.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cFSMOrderParam.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sEventManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sUnit.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

f32 nFsm::getDeltaSec() {
    return sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps;
}

const MtDTI& nFsm::cCameraCtrl::getDTI() const {
    return nFsm::cCameraCtrl::DTI;
}

void* nFsm::cCameraCtrl::operator new(size_t sz, u32 align) {
    return ::nFsm::cCameraCtrl::getAllocator()->memAlloc(sz, align, ::nFsm::cCameraCtrl::DTI.getID());
}

bool nFsm::cCameraCtrl::isCameraEnded() const {
    return mRno0 == 3;
}

void nFsm::cCameraCtrl::start(const cFSMOrderParamCamera* const pParamCamera) {
    // Approximate from the ELF
    mRno0 = 1;
    mRno1 = 0;
    mCamId = static_cast<u32>(pParamCamera->mCamId);
    mCamRes = pParamCamera->mCamRes;
    const u8 t0 = pParamCamera->mCamType;
    mIsCameraEnemy = t0 == 2;
    if (t0 == 2) {
        mPlStopTimer = 0.0f;
        mSetPosType = 0;
        mStartPosNo = 0;
        uCameraGame* pCam = static_cast<sCameraExt*>(::sCamera::getInstance())->getGameCamera();
        if (pCam != nullptr) {
            if (pCam->isInitial()) {
                pCam->mbFinal = true;
            }
        }
    } else {
        mPlStopTimer = pParamCamera->mPlStopTime;
        mSetPosType = pParamCamera->mSetPosType;
        mStartPosNo = pParamCamera->mStartPosNo;
        uCameraGame* pCam = static_cast<sCameraExt*>(::sCamera::getInstance())->getGameCamera();
        if (pCam != nullptr) {
            if (pCam->isInitial()) {
                pCam->mbFinal = true;
            }
        }
    }
}

void nFsm::cCameraCtrl::end() {
    if (isDisable()) {
        mRno0 = 0;
        mRno1 = 0;
    }
}

void nFsm::cCameraCtrl::move() {
    // Approximate from the ELF
    if (isDisable()) {
        if (::sArea::getInstance()->mpArea[2] != nullptr) {
            if (::sEventManager::getInstance() != nullptr) {
                if (mCamRes != 0) {
                    if (::sEventManager::getInstance()->getEventCameraParam(mCamId) == nullptr) {
                        mRno0 = 3;
                        mRno1 = 0;
                    } else {
                        uCameraGame* t0 = static_cast<sCameraExt*>(::sCamera::getInstance())->getGameCamera();
                        if (t0 != nullptr) {
                            if (t0->isInitial()) {
                                if (mRno0 != 3) {
                                    if (mRno0 == 2) {
                                        if (mPlStopTimer > 0.0f) {
                                            if (!mIsCameraEnemy) {
                                                mPlStopTimer = mPlStopTimer - (::sMain::getInstance()->mDeltaTime / ::sMain::getInstance()->mFps);
                                                if (mPlStopTimer > 0.0f) {
                                                    moveUpdate();
                                                } else {
                                                    if (moveUpdate()) {
                                                        mRno0 = 3;
                                                        mRno1 = 0;
                                                    }
                                                }
                                            } else {
                                                if (moveUpdate()) {
                                                    mRno0 = 3;
                                                    mRno1 = 0;
                                                }
                                            }
                                        } else {
                                            if (moveUpdate()) {
                                                mRno0 = 3;
                                                mRno1 = 0;
                                            }
                                        }
                                    } else {
                                        if (mRno0 == 1) {
                                            mRno0 = 2;
                                            mRno1 = 0;
                                        }
                                    }
                                } else {
                                    mRno0 = 0;
                                    mRno1 = 0;
                                }
                            }
                        }
                    }
                } else {
                    if (static_cast<aStage*>(::sArea::getInstance()->mpArea[2])->getCameraParamEvt(mCamId) != nullptr) {
                        uCameraGame* t0 = static_cast<sCameraExt*>(::sCamera::getInstance())->getGameCamera();
                        if (t0 != nullptr) {
                            if (t0->isInitial()) {
                                if (mRno0 != 3) {
                                    if (mRno0 == 2) {
                                        if (mPlStopTimer > 0.0f) {
                                            if (!mIsCameraEnemy) {
                                                mPlStopTimer = mPlStopTimer - (::sMain::getInstance()->mDeltaTime / ::sMain::getInstance()->mFps);
                                                if (mPlStopTimer > 0.0f) {
                                                    moveUpdate();
                                                } else {
                                                    if (moveUpdate()) {
                                                        mRno0 = 3;
                                                        mRno1 = 0;
                                                    }
                                                }
                                            } else {
                                                if (moveUpdate()) {
                                                    mRno0 = 3;
                                                    mRno1 = 0;
                                                }
                                            }
                                        } else {
                                            if (moveUpdate()) {
                                                mRno0 = 3;
                                                mRno1 = 0;
                                            }
                                        }
                                    } else {
                                        if (mRno0 == 1) {
                                            mRno0 = 2;
                                            mRno1 = 0;
                                        }
                                    }
                                } else {
                                    mRno0 = 0;
                                    mRno1 = 0;
                                }
                            }
                        }
                    } else {
                        mRno0 = 3;
                        mRno1 = 0;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) bool nFsm::cCameraCtrl::moveUpdate() {
    // Approximate from the ELF
    uCameraGame* pCamera = static_cast<sCameraExt*>(::sCamera::getInstance())->getGameCamera();
    if (pCamera != nullptr) {
        if (pCamera->isInitial()) {
            if (::sArea::getInstance()->mpArea[2] != nullptr) {
                if (::sEventManager::getInstance() != nullptr) {
                    if (mRno1 == 1) {
                        if (mCamRes != 0) {
                            if (pCamera->isEventCamera(mCamId)) {
                                ::sEventManager::getInstance()->requestEventCamera(mCamId, static_cast<const uDDOModel*>(nullptr));
                                return false;
                            }
                        } else {
                            if (pCamera->isStageCamera(mCamId)) {
                                static_cast<aStage*>(::sArea::getInstance()->mpArea[2])->requestCameraEvt(mCamId, static_cast<const uDDOModel*>(nullptr));
                                return false;
                            }
                        }
                        return true;
                    } else {
                        if (mRno1 == 0) {
                            if (mCamRes != 0) {
                                ::sEventManager::getInstance()->requestEventCamera(mCamId, static_cast<const uDDOModel*>(nullptr));
                                if (pCamera->isEventCamera(mCamId)) {
                                    mRno1 = 1;
                                    return false;
                                } else {
                                    uCameraGame* pPlCam = static_cast<sCameraExt*>(::sCamera::getInstance())->getGameCamera();
                                    if (pPlCam != nullptr) {
                                        if (((pPlCam->mBeFlag & 7u) == 2) && ((pPlCam->mUnitAttr & 1u) == 1)) {
                                            ::sUnit::getInstance()->isGroupMove(static_cast<const cUnit*>(pPlCam));
                                        }
                                    }
                                    return false;
                                }
                            } else {
                                static_cast<aStage*>(::sArea::getInstance()->mpArea[2])->requestCameraEvt(mCamId, static_cast<const uDDOModel*>(nullptr));
                                if (pCamera->isStageCamera(mCamId)) {
                                    mRno1 = 1;
                                    return false;
                                } else {
                                    uCameraGame* pPlCam = static_cast<sCameraExt*>(::sCamera::getInstance())->getGameCamera();
                                    if (pPlCam != nullptr) {
                                        if (((pPlCam->mBeFlag & 7u) == 2) && ((pPlCam->mUnitAttr & 1u) == 1)) {
                                            ::sUnit::getInstance()->isGroupMove(static_cast<const cUnit*>(pPlCam));
                                        }
                                    }
                                    return false;
                                }
                            }
                        } else {
                            return false;
                        }
                    }
                } else {
                    return true;
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

nFsm::cCameraCtrl::cCameraCtrl() {
    mPlStopTimer = 0.0f;
    mCamId = 0;
    mCamRes = 0;
    mIsCameraEnemy = false;
    mRno0 = 0;
    mRno1 = 0;
    mSetPosType = 0;
    mStartPosNo = 0;
}

void nFsm::cCameraCtrl::createProperty(MtPropertyList& s) {
    // Approximate from the ELF
    s << ::MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mCamId", &mCamId, 0u, 0u);
    s << ::MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mRno0", &mRno0, 1u, 0u);
    s << ::MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mRno1", &mRno1, 1u, 0u);
}

MtUI* nFsm::cCameraCtrl::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

inline nFsm::cCameraCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nFsm::cCameraCtrl::MyDTI nFsm::cCameraCtrl::DTI("nFsm::cCameraCtrl", &::MtObject::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* nFsm::cCameraCtrl::MyDTI::newInstance() const {
    return new (16u) cCameraCtrl;
}

