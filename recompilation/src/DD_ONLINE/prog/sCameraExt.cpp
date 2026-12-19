// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sCameraExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "rCameraParamList.h"
#include "rCameraQuakeList.h"
#include "rLargeCameraParam.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sCollision.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "uDDOModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sCameraExt::getDTI() const {
    return sCameraExt::DTI;
}

void* sCameraExt::operator new(size_t sz, u32 align) {
    return sCameraExt::getAllocator()->memAlloc(sz, align, sCameraExt::DTI.getID());
}

sCameraExt::sCameraExt() {
    DDON_STUB("sCameraExt::sCameraExt")
    /* stub */
}

sCameraExt::~sCameraExt() {
    if (mprParamListTemplate != nullptr) {
        mprParamListTemplate->release();
        mprParamListTemplate = nullptr;
    }
    if (mprLargeCameraParam != nullptr) {
        mprLargeCameraParam->release();
        mprLargeCameraParam = nullptr;
    }
    if (mprQuakeList != nullptr) {
        mprQuakeList->release();
        mprQuakeList = nullptr;
    }
    if (mprParamListJob != nullptr) {
        mprParamListJob->release();
        mprParamListJob = nullptr;
    }
    if (mprParamListCmnAct != nullptr) {
        mprParamListCmnAct->release();
        mprParamListCmnAct = nullptr;
    }
    if (mprParamListCmnEvt == nullptr) {
        return;
    }
    mprParamListCmnEvt->release();
    mprParamListCmnEvt = nullptr;
}

MtUI* sCameraExt::createUI(MtProperty& prop) {
    return this->sCamera::createUI(prop);
}

void sCameraExt::createProperty(MtPropertyList& s) {
    this->sCamera::createProperty(s);
}

__attribute__((weak)) void sCameraExt::move() {
    DDON_STUB("sCameraExt::move")
    /* stub */
}

void sCameraExt::reset() {
    this->sCamera::reset();
}

__attribute__((weak)) void sCameraExt::clear() {
    DDON_STUB("sCameraExt::clear")
    /* stub */
}

void sCameraExt::init() {
    // Approximate from the ELF
    if (!((sGame::getInstance()->mCharData.mCharData.mOption.mCamPosType == 0) || (static_cast<unsigned char>(sGame::getInstance()->mCharData.mCharData.mOption.mCamPosType + 2) == 3))) {
        mDefaultPreset = 2;
    } else {
        mDefaultPreset = static_cast<unsigned char>(sGame::getInstance()->mCharData.mCharData.mOption.mCamPosType + 2);
    }
}

void sCameraExt::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->sCamera::move();
    if (mpPlayerCamera == nullptr) {
        return;
    }
    mpPlayerCamera->applyWorldOffset(offset, absolute_offset);
}

__attribute__((weak)) void sCameraExt::setGameCamera(u32 id) {
    if (mpGameCamera == nullptr) {
        mpGameCamera = new (16u) uCameraGame;
        if (mpGameCamera != nullptr) {
            sUnit::getInstance()->addBottom(LINE_15, mpGameCamera, sUnitExt::GPT_CAMERA);
            sCamera::getInstance()->reset();
            sCamera* t1 = sCamera::getInstance();
            uCameraGame* t2 = mpGameCamera;
            if (t1->mThreadSafe || cSystem::mJobSafe) {
                if (scePthreadMutexLock(&t1->mCS.mCSection) != 0) {
                    abort();
                }
            }
            (t1->*&sCameraExt::mViewport)[0].mpCamera = t2;
            if (t1->mThreadSafe || cSystem::mJobSafe) {
                if (scePthreadMutexUnlock(&t1->mCS.mCSection) != 0) {
                    abort();
                }
            }
            (sCamera::getInstance()->*&sCameraExt::mBGColor) = MtColor(0xff404040u);
            mpGameCamera->init();
        }
    }
    if (mpPlayerCamera == nullptr) {
        mpPlayerCamera = new (16u) uCameraGame;
    }
}

void sCameraExt::setMotionCamera(uCamera* pCam) {
    // Approximate from the ELF
    if (mpOldCamera != nullptr) {
        return;
    }
    if (pCam == nullptr) {
        return;
    }
    mpOldCamera = mViewport[0].getCamera();
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mViewport[0].mpCamera = pCam;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sCameraExt::cancelMotionCamera(f32 interFrame) {
    // Approximate from the ELF
    uCamera* t0 = mpOldCamera;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mViewport[0].mpCamera = t0;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mpOldCamera = nullptr;
}

uCameraGame* sCameraExt::getGameCamera() {
    return mpGameCamera;
}

uCameraGame* sCameraExt::getPlayerCamera() {
    return mpPlayerCamera;
}

uCamera* sCameraExt::getMainCamera() {
    return mViewport[0].mpCamera;
}

bool sCameraExt::isPlayerTargetCamera() {
    if (mpGameCamera != nullptr) {
        if (mpGameCamera != mViewport[0].mpCamera) {
            return false;
        } else {
            if (mpGameCamera->getCamType() == nCameraGame::TYPE_SDR) {
                if (mpGameCamera->getCamImp() != nullptr) {
                    if (static_cast<const cCamImpSdr*>(mpGameCamera->getCamImp())->getCamImp() != nullptr) {
                        if ((static_cast<const cCamImpSdr*>(mpGameCamera->getCamImp())->getCamImp()->getParam() != nullptr) && (static_cast<const cCamImpSdr*>(mpGameCamera->getCamImp())->getCamImp()->getParam()->mCameraTarget == nCameraGame::TARGET_TYPE_PLAYER)) {
                            return true;
                        }
                    }
                }
                return false;
            } else {
                if (mpGameCamera->getCamType() == nCameraGame::TYPE_TEMPLATE) {
                    return false;
                } else {
                    return mpGameCamera->getCameraTargetType() == nCameraGame::TARGET_TYPE_PLAYER;
                }
            }
        }
    } else {
        return false;
    }
}

void sCameraExt::createParamList() {
    if (mprParamListCmnAct != nullptr) {
        mprParamListCmnAct->release();
        mprParamListCmnAct = nullptr;
    }
    mprParamListCmnAct = static_cast<rCameraParamList*>(sArchiveManager::getInstance()->createRes("camera", "RES_ID_CMN_ACT_CPL", 1u, false));
    if (mprParamListCmnEvt != nullptr) {
        mprParamListCmnEvt->release();
        mprParamListCmnEvt = nullptr;
    }
    mprParamListCmnEvt = static_cast<rCameraParamList*>(sArchiveManager::getInstance()->createRes("camera", "RES_ID_CMN_EVT_CPL", 1u, false));
    if (mprParamListTemplate != nullptr) {
        mprParamListTemplate->release();
        mprParamListTemplate = nullptr;
    }
    mprParamListTemplate = static_cast<rCameraParamList*>(sArchiveManager::getInstance()->createRes("camera", "RES_ID_TEMPLATE_CPL", 1u, false));
    if (mprLargeCameraParam != nullptr) {
        mprLargeCameraParam->release();
        mprLargeCameraParam = nullptr;
    }
    mprLargeCameraParam = static_cast<rLargeCameraParam*>(sArchiveManager::getInstance()->createRes("camera", "RES_ID_EM_LARGE_CAMERA_LCP", 1u, false));
    if (mpGameCamera == nullptr) {
        return;
    }
    mpGameCamera->mIsResetReq = true;
}

const cCamExParam* sCameraExt::getCameraParamCmnAct(u32 no) {
    if (mprParamListCmnAct != nullptr) {
        return mprParamListCmnAct->getParam(no);
    } else {
        return nullptr;
    }
}

const cCamExParam* sCameraExt::getCameraParamTemplate(u32 no) {
    if (mprParamListTemplate != nullptr) {
        return mprParamListTemplate->getParam(no);
    } else {
        return nullptr;
    }
}

void sCameraExt::setParamListJob(rCameraParamList* pRes) {
    if (mprParamListJob != nullptr) {
        mprParamListJob->release();
        mprParamListJob = nullptr;
    }
    mprParamListJob = pRes;
    pRes->addRef();
}

void sCameraExt::createQuakeList() {
    if (mprQuakeList != nullptr) {
        mprQuakeList->release();
        mprQuakeList = nullptr;
    }
    mprQuakeList = static_cast<rCameraQuakeList*>(sArchiveManager::getInstance()->createRes("camera", "RES_ID_CAM_QUAKE_CQL", 1u, false));
}

void sCameraExt::setQuake(u32 resIndex, uintptr task) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGameCamera != nullptr) {
        if (mprQuakeList != nullptr) {
            static_cast<cQuakeParam*>(mprQuakeList->mQuakeList.mpArray[resIndex])->QuakeStart(task);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sCameraExt::setQuakePos(u32 resIndex, uintptr task, const MtVector3& pos) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGameCamera != nullptr) {
        if (mprQuakeList != nullptr) {
            static_cast<cQuakeParam*>(mprQuakeList->mQuakeList.mpArray[resIndex])->QuakeStartPos(task, pos);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sCameraExt::cancelQuake(u32 resIndex, uintptr task) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGameCamera != nullptr) {
        if (mprQuakeList != nullptr) {
            static_cast<cQuakeParam*>(mprQuakeList->mQuakeList.mpArray[resIndex])->QuakeCancel(task);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sCameraExt::cancelQuakeTask(uintptr task) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGameCamera != nullptr) {
        if (mprQuakeList != nullptr) {
            mpGameCamera->mQuake.del(task, true);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sCameraExt::cancelQuakeAll() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGameCamera != nullptr) {
        mpGameCamera->mQuake.del(0ul, true);
        mpGameCamera->mQuake.del(1ul, true);
        mpGameCamera->mQuake.del(2ul, true);
        mpGameCamera->mQuake.del(3ul, true);
        mpGameCamera->mQuake.del(4ul, true);
        mpGameCamera->mQuake.del(5ul, true);
        mpGameCamera->mQuake.del(6ul, true);
        mpGameCamera->mQuake.del(7ul, true);
        mpGameCamera->mQuake.del(8ul, true);
        mpGameCamera->mQuake.del(9ul, true);
        mpGameCamera->mQuake.del(10ul, true);
        mpGameCamera->mQuake.del(11ul, true);
        mpGameCamera->mQuake.del(12ul, true);
        mpGameCamera->mQuake.del(13ul, true);
        mpGameCamera->mQuake.del(14ul, true);
        mpGameCamera->mQuake.del(15ul, true);
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sCameraExt::resetGameCamera() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGameCamera != nullptr) {
        mpGameCamera->mIsResetReq = true;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) bool sCameraExt::requestExGameCamera(const cCamExParam* pParam, const uDDOModel* pRsrcOwner, const uDDOModel* pReqOwner, bool isForceSet) {
    DDON_STUB("sCameraExt::requestExGameCamera")
    return {};
}

bool sCameraExt::requestExGameCameraCmnActResource(u32 no, const uDDOModel* pReqOwner, bool isForceSet) {
    // Approximate from the ELF
    if (sPlayerManager::getInstance()->mpMyPlayer != nullptr) {
        if (mprParamListCmnAct != nullptr) {
            if (mRequestStop != 0) {
                return false;
            } else {
                uCameraGame* t0 = mpGameCamera;
                if (t0 != nullptr) {
                    if (!isForceSet && !t0->canChangeExCamera(mprParamListCmnAct->getParam(no), pReqOwner)) {
                        return false;
                    }
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                            abort();
                        }
                        uCameraGame* t1 = mpGameCamera;
                        if (mprParamListCmnAct != nullptr) {
                            const cCamExParam* t2 = mprParamListCmnAct->getParam(no);
                            bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                if (t4 != 0) {
                                    abort();
                                }
                                return t3;
                            } else {
                                return t3;
                            }
                        } else {
                            bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                if (t4 != 0) {
                                    abort();
                                }
                                return t3;
                            } else {
                                return t3;
                            }
                        }
                    } else {
                        uCameraGame* t1 = mpGameCamera;
                        if (mprParamListCmnAct != nullptr) {
                            const cCamExParam* t2 = mprParamListCmnAct->getParam(no);
                            bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                if (t4 != 0) {
                                    abort();
                                }
                                return t3;
                            } else {
                                return t3;
                            }
                        } else {
                            bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                if (t4 != 0) {
                                    abort();
                                }
                                return t3;
                            } else {
                                return t3;
                            }
                        }
                    }
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool sCameraExt::requestExGameCameraCmnEvtResource(u32 no, const uDDOModel* pReqOwner, bool isForceSet) {
    // Approximate from the ELF
    if (sPlayerManager::getInstance()->mpMyPlayer != nullptr) {
        if (mprParamListCmnEvt != nullptr) {
            if (mRequestStop != 0) {
                return false;
            } else {
                uCameraGame* t0 = mpGameCamera;
                if (t0 != nullptr) {
                    if (!isForceSet && !t0->canChangeExCamera(mprParamListCmnEvt->getParam(no), pReqOwner)) {
                        return false;
                    }
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                            abort();
                        }
                        uCameraGame* t1 = mpGameCamera;
                        if (mprParamListCmnEvt != nullptr) {
                            const cCamExParam* t2 = mprParamListCmnEvt->getParam(no);
                            bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                if (t4 != 0) {
                                    abort();
                                }
                                return t3;
                            } else {
                                return t3;
                            }
                        } else {
                            bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                if (t4 != 0) {
                                    abort();
                                }
                                return t3;
                            } else {
                                return t3;
                            }
                        }
                    } else {
                        uCameraGame* t1 = mpGameCamera;
                        if (mprParamListCmnEvt != nullptr) {
                            const cCamExParam* t2 = mprParamListCmnEvt->getParam(no);
                            bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                if (t4 != 0) {
                                    abort();
                                }
                                return t3;
                            } else {
                                return t3;
                            }
                        } else {
                            bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                if (t4 != 0) {
                                    abort();
                                }
                                return t3;
                            } else {
                                return t3;
                            }
                        }
                    }
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool sCameraExt::requestExGameCameraJobResource(u32 no, const uDDOModel* pReqOwner, bool isForceSet) {
    // Approximate from the ELF
    if (sPlayerManager::getInstance()->mpMyPlayer != nullptr) {
        if (mprParamListJob != nullptr) {
            if (mRequestStop != 0) {
                return false;
            } else {
                uCameraGame* t0 = mpGameCamera;
                if (t0 != nullptr) {
                    if (!isForceSet) {
                        if (no < mprParamListJob->mParamList.mLength) {
                            if (t0->canChangeExCamera(mprParamListJob->getParam(no), pReqOwner)) {
                                if (mThreadSafe || (cSystem::mJobSafe)) {
                                    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                                        abort();
                                    }
                                    uCameraGame* t1 = mpGameCamera;
                                    if (no < mprParamListJob->mParamList.mLength) {
                                        const cCamExParam* t2 = mprParamListJob->getParam(no);
                                        bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t4 != 0) {
                                                abort();
                                            }
                                            return t3;
                                        } else {
                                            return t3;
                                        }
                                    } else {
                                        bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t4 != 0) {
                                                abort();
                                            }
                                            return t3;
                                        } else {
                                            return t3;
                                        }
                                    }
                                } else {
                                    uCameraGame* t1 = mpGameCamera;
                                    if (no < mprParamListJob->mParamList.mLength) {
                                        const cCamExParam* t2 = mprParamListJob->getParam(no);
                                        bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t4 != 0) {
                                                abort();
                                            }
                                            return t3;
                                        } else {
                                            return t3;
                                        }
                                    } else {
                                        bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t4 != 0) {
                                                abort();
                                            }
                                            return t3;
                                        } else {
                                            return t3;
                                        }
                                    }
                                }
                            } else {
                                return false;
                            }
                        } else {
                            if (t0->canChangeExCamera(static_cast<const cCamExParam*>(nullptr), pReqOwner)) {
                                if (mThreadSafe || (cSystem::mJobSafe)) {
                                    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                                        abort();
                                    }
                                    uCameraGame* t1 = mpGameCamera;
                                    if (no < mprParamListJob->mParamList.mLength) {
                                        const cCamExParam* t2 = mprParamListJob->getParam(no);
                                        bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t4 != 0) {
                                                abort();
                                            }
                                            return t3;
                                        } else {
                                            return t3;
                                        }
                                    } else {
                                        bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t4 != 0) {
                                                abort();
                                            }
                                            return t3;
                                        } else {
                                            return t3;
                                        }
                                    }
                                } else {
                                    uCameraGame* t1 = mpGameCamera;
                                    if (no < mprParamListJob->mParamList.mLength) {
                                        const cCamExParam* t2 = mprParamListJob->getParam(no);
                                        bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t4 != 0) {
                                                abort();
                                            }
                                            return t3;
                                        } else {
                                            return t3;
                                        }
                                    } else {
                                        bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                        if (mThreadSafe || (cSystem::mJobSafe)) {
                                            int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                            if (t4 != 0) {
                                                abort();
                                            }
                                            return t3;
                                        } else {
                                            return t3;
                                        }
                                    }
                                }
                            } else {
                                return false;
                            }
                        }
                    } else {
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                                abort();
                            }
                            uCameraGame* t1 = mpGameCamera;
                            if (no < mprParamListJob->mParamList.mLength) {
                                const cCamExParam* t2 = mprParamListJob->getParam(no);
                                bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                if (mThreadSafe || (cSystem::mJobSafe)) {
                                    int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                    if (t4 != 0) {
                                        abort();
                                    }
                                    return t3;
                                } else {
                                    return t3;
                                }
                            } else {
                                bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                if (mThreadSafe || (cSystem::mJobSafe)) {
                                    int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                    if (t4 != 0) {
                                        abort();
                                    }
                                    return t3;
                                } else {
                                    return t3;
                                }
                            }
                        } else {
                            uCameraGame* t1 = mpGameCamera;
                            if (no < mprParamListJob->mParamList.mLength) {
                                const cCamExParam* t2 = mprParamListJob->getParam(no);
                                bool t3 = t1->requestExCamera(t2, static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                if (mThreadSafe || (cSystem::mJobSafe)) {
                                    int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                    if (t4 != 0) {
                                        abort();
                                    }
                                    return t3;
                                } else {
                                    return t3;
                                }
                            } else {
                                bool t3 = t1->requestExCamera(static_cast<const cCamExParam*>(nullptr), static_cast<const uDDOModel*>(sPlayerManager::getInstance()->getMyPlayer()), pReqOwner, true);
                                if (mThreadSafe || (cSystem::mJobSafe)) {
                                    int t4 = scePthreadMutexUnlock(&mCS.mCSection);
                                    if (t4 != 0) {
                                        abort();
                                    }
                                    return t3;
                                } else {
                                    return t3;
                                }
                            }
                        }
                    }
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void sCameraExt::requestRecoil(f32 scaleX, f32 frameX, f32 scaleY, f32 frameY) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mRecoilScaleX = scaleX;
    mRecoilFrameX = frameX;
    mRecoilScaleY = scaleY;
    mRecoilFrameY = frameY;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sCameraExt::clearExtendAnimationTimeForSS() {
}

__attribute__((weak)) u32 sCameraExt::getLargeCameraRange(u32 emid, f32& range1, f32& range2, bool& isGroup) {
    DDON_STUB("sCameraExt::getLargeCameraRange")
    return {};
}

void sCameraExt::setPhotoMode() {
    if (mpGameCamera != nullptr) {
        mpGameCamera->mPhotoAddHeight = 0.0f;
        mpGameCamera->mPhotoAddOffsetX = 0.0f;
        mpGameCamera->mPhotoAddFov = 0.0f;
        mCameraOffsetX = 0.0f;
        if (mpGameCamera == mViewport[0].mpCamera) {
            if (mpGameCamera->getCamType() == nCameraGame::TYPE_NML) {
                if (mpGameCamera->getCamImp() != nullptr) {
                    if (mpGameCamera->getCamImp()->getParam() != nullptr) {
                        if (mpGameCamera->getCamImp()->getParam()->mCameraTarget == nCameraGame::TARGET_TYPE_PLAYER) {
                            mCameraOffsetX = mpGameCamera->getCamImp()->getParam()->mOffsetX;
                        }
                    }
                }
            }
        }
    } else {
        mCameraOffsetX = 0.0f;
    }
    mPhotoMode = true;
}

void sCameraExt::resetPhotoMode() {
    mPhotoMode = false;
    mPhotoModeException = false;
}

void sCameraExt::setPhotoModeException() {
    if (!mPhotoMode) {
        return;
    }
    mPhotoModeException = true;
}

void sCameraExt::resetPhotoModeException() {
    mPhotoModeException = false;
}

void sCameraExt::resetFallinstantdeath() {
    // Approximate from the ELF
    if (mpGameCamera == nullptr) {
        return;
    }
    mpGameCamera->mIsFallinstantdeathOld = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mpGameCamera != nullptr) {
            mpGameCamera->mIsResetReq = true;
        }
    } else {
        mpGameCamera->mIsResetReq = true;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sCameraExt::isCtrlCameraPhotoMode() {
    // Approximate from the ELF
    if (mPhotoMode) {
        if (mpGameCamera != nullptr) {
            if (!mpGameCamera->mIsCtrlX) {
                if (!mpGameCamera->mIsCtrlY) {
                    if (!mpGameCamera->mIsMoveCam) {
                        return false;
                    }
                }
            }
            return true;
        }
    }
    return false;
}

__attribute__((weak)) bool sCameraExt::isUseblePhotoMode() {
    DDON_STUB("sCameraExt::isUseblePhotoMode")
    return {};
}

__attribute__((weak)) bool sCameraExt::isDispPoint4AndLength(f32 length, MtVector3* pCkPos) {
    DDON_STUB("sCameraExt::isDispPoint4AndLength")
    return {};
}

inline sCameraExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCameraExt::MyDTI sCameraExt::DTI("sCameraExt", &::sCamera::DTI, 3632ul, 0u, 0u);

__attribute__((weak)) MtObject* sCameraExt::MyDTI::newInstance() const {
    DDON_STUB("sCameraExt::MyDTI::newInstance")
    return nullptr;
}

