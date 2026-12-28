// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmActFsm.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cComponentManager.h"
#include "cEnemyAction.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpFsmCtrl.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEmActFsmWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActFsmWait::MyDTI cEmActFsmWait::DTI("cEmActFsmWait", &::cEmActNormalBase::DTI, 80ul, 0u, 0u);

MtObject* cEmActFsmWait::MyDTI::newInstance() const {
    return new (16u) cEmActFsmWait;
}

void cEmActFsmWait::init() {
    cEmActNormalBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, mpParam->getUParam2(), mpParam->getFParam2(), mpParam->getFParam0(), mpParam->getFParam3());
    }
    cpComponent* pRootCp = mpModel->getRootComponent();
    if (pRootCp != nullptr) {
        cpFsmCtrl* pFsmCtl = static_cast<cpFsmCtrl*>(pRootCp->find(cpFsmCtrl::DTI, true, true));
        if (pFsmCtl != nullptr) {
            if (pFsmCtl->isSetVelocity()) {
                mpModel->mVelocity = pFsmCtl->getVelocity();
                mpModel->mAcceleration = pFsmCtl->getAcceleration();
                mpModel->getScrCollisionPtr()->setEnableFall(!pFsmCtl->isEnableNoFall());
            }
        }
    }
}

void cEmActFsmWait::move() {
    this->cEmActNormalBase::move();
    if (mpParam == nullptr) {
        return;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        cpComponent* pRootCp = mpModel->mComponentMgr.getRootComponent();
        if (pRootCp != nullptr) {
            cpFsmCtrl* pFsmCp = static_cast<cpFsmCtrl*>(pRootCp->find(cpFsmCtrl::DTI, true, true));
            if (pFsmCp != nullptr) {
                pFsmCp->mIsEndSetMotion = true;
                pFsmCp->mIsFingerMotion = false;
                pFsmCp->mFingerMotNo = 0;
                pFsmCp->mFingerHokan = 0.0f;
                pFsmCp->mFingerSpeed = 0.0f;
            }
            endAction();
            if (mpParam->getFParam1() > 0.0f) {
                if (mpModel != nullptr) {
                    if (mpModel->isEnable()) {
                        if (mpModel->mMotion[0].getFrame() >= mpParam->getFParam1()) {
                            if ((mpParam->mParam2 & 4u) == 0) {
                                setMotion(mpParam->getMotNo0(), true, mpParam->getUParam2(), 5.0f, mpParam->getFParam0(), 1.0f);
                            }
                        }
                    }
                }
            }
        } else {
            endAction();
            if (mpParam->getFParam1() > 0.0f) {
                if (mpModel != nullptr) {
                    if (mpModel->isEnable()) {
                        if (mpModel->mMotion[0].getFrame() >= mpParam->getFParam1()) {
                            if ((mpParam->mParam2 & 4u) == 0) {
                                setMotion(mpParam->getMotNo0(), true, mpParam->getUParam2(), 5.0f, mpParam->getFParam0(), 1.0f);
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (mpParam->getFParam1() > 0.0f) {
            if (mpModel != nullptr) {
                if (mpModel->isEnable()) {
                    if (mpModel->mMotion[0].getFrame() >= mpParam->getFParam1()) {
                        if ((mpParam->mParam2 & 4u) == 0) {
                            setMotion(mpParam->getMotNo0(), true, mpParam->getUParam2(), 5.0f, mpParam->getFParam0(), 1.0f);
                        }
                    }
                }
            }
        }
    }
}

void cEmActFsmWait::final() {
    this->cEmActNormalBase::final();
}

const MtDTI& cEmActFsmWait::getDTI() const {
    return cEmActFsmWait::DTI;
}

