// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpFsmCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cFSMBase.h"
#include "cFSMCore.h"
#include "cFSMUnit.h"
#include "cpComponent.h"
#include "cpEnemyThink.h"
#include "cpKeyCommand.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/uCnsJointOffset.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpFsmCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpFsmCtrl::MyDTI cpFsmCtrl::DTI("cpFsmCtrl", &::cpComponent::DTI, 224ul, 0u, 0u);

MtObject* cpFsmCtrl::MyDTI::newInstance() const {
    return new (16u) cpFsmCtrl;
}

void* cpFsmCtrl::operator new(size_t sz, u32 align) {
    return cpFsmCtrl::getAllocator()->memAlloc(sz, align, cpFsmCtrl::DTI.getID());
}

bool cpFsmCtrl::setupFSM(MT_CTSTR filePath) {
    if (filePath == nullptr) {
        return false;
    }
    if (mpFSMUnit != nullptr) {
        delete mpFSMUnit;
        mpFSMUnit = nullptr;
    }
    mpFSMUnit = new (16u) cFSMUnit;
    if (mpFSMUnit == nullptr) {
        return false;
    }
    mpFSMUnit->setOwner(this);
    mpFSMUnit->setupFSM(filePath);
    mIsPlayOK = true;
    if (getOwner() != nullptr) {
        uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner()->cast(uDDOModel::DTI));
        if (pOwner != nullptr) {
            if (pOwner->isNpc()) {
                uControlNpc* pCtrl = static_cast<uControlNpc*>(pOwner->getCtrl()->cast(uControlNpc::DTI));
                if (pCtrl != nullptr) {
                    if (pCtrl->isFsmEventNpc()) {
                        mIsPlayOK = false;
                    }
                }
            }
            if (pOwner->isEnemy()) {
                uControlEnemy* pCtrl = static_cast<uControlEnemy*>(pOwner->getCtrl()->cast(uControlEnemy::DTI));
                if (pCtrl != nullptr) {
                    if (pCtrl->isFsmEvent()) {
                        mIsPlayOK = false;
                        uEnemy* pEnemy = static_cast<uEnemy*>(pOwner);
                        pEnemy->getScrCollisionPtr()->setActive(false);
                        pEnemy->setMotionSpeed(0, 0.0f);
                    }
                }
            }
        }
    }
    return true;
}

void cpFsmCtrl::move() {
    if (!(mpFSMUnit != nullptr && mpFSMUnit->isEnable())) {
        return;
    }
    if (!mIsPlayOK) {
        if (sArea::getInstance()->getArea(2) != nullptr && !static_cast<aStage*>(sArea::getInstance()->getArea(2))->isFsmEventPlay()) {
            return;
        }
        mIsPlayOK = true;
        if (getOwner() != nullptr) {
            uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner()->cast(uDDOModel::DTI));
            if (pOwner != nullptr) {
                uControlEnemy* pCtrl = static_cast<uControlEnemy*>(pOwner->getCtrl()->cast(uControlEnemy::DTI));
                if (pCtrl != nullptr && pCtrl->isFsmEvent()) {
                    uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner()->cast(uDDOModel::DTI));
                    if (pOwner != nullptr && pOwner->isEnemy()) {
                        pOwner->getScrCollisionPtr()->setActive(true);
                        pOwner->setMotionSpeed(0u, 1.0f);
                    }
                }
            }
        }
    }
    if (getOwner() == nullptr) {
        return;
    }
    uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner()->cast(uDDOModel::DTI));
    if (pOwner == nullptr || pOwner->getCtrl() == nullptr) {
        return;
    }
    const bool isCommunicate = pOwner->getCtrl()->mIsCommunicate;
    const bool isMaster = pOwner->isMaster();
    if (isCommunicate && !isMaster) {
        if (pOwner->getCtrl()->mCtrlType == 16) {
            if (!mpFSMUnit->isChangeMaster()) {
                mpFSMUnit->setChangeMaster();
                uHuman* pHuman = static_cast<uHuman*>(pOwner);
                if (pHuman->mpKeyCommand != nullptr) {
                    pHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
                }
            }
        }
        return;
    }
    if (pOwner->isEnemy()) {
        stopEnemyThink(static_cast<uEnemy*>(pOwner->cast(uEnemy::DTI)));
    }
    mpFSMUnit->move();
    mIsEndSetMotion = false;
}

bool cpFsmCtrl::createConstraint(u32 jointL, u32 jointR, u32 pri) {
    if (getOwner() == nullptr) {
        return false;
    }
    uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner()->cast(uDDOModel::DTI));
    if (pOwner == nullptr || pOwner->getCtrl() == nullptr) {
        return false;
    }
    if (!mCnsEyeBallCtrl.create()) {
        return false;
    }
    mCnsEyeBallCtrl.set(pOwner, jointL, jointR, pri);
    return true;
}

void cpFsmCtrl::updateEyeBallRot(u32 nowFrame, u32 hokanFrame) {
    if (mIsEndEyeBallMove) {
        return;
    }
    f32 framePar = 1.0f;
    if (nowFrame < hokanFrame) {
        framePar = nowFrame != 0 ? static_cast<f32>(nowFrame) / static_cast<f32>(hokanFrame) : 0.0f;
    }
    MtVector3 setEyeRot = mEyeBallRotStart + (mEyeBallRotTarget - mEyeBallRotStart) * framePar;
    mCnsEyeBallCtrl.setRot(setEyeRot);
    mEyeBallRotNow = setEyeRot;
    if (framePar == 1.0f) {
        mEyeBallRotStart = mEyeBallRotTarget;
        notifyEndSetEyeBall();
    }
}

cpFsmCtrl::cpFsmCtrl() : mpFSMUnit(nullptr), mIsEndSetMotion(false), mIsSetVelocity(false), mVelocity(MtVector3::Zero), mAcceleration(MtVector3::Zero), mIsHover(false), mIsPlayOK(false), mIsFingerMotion(false), mFingerMotNo(0u), mFingerHokan(0.0f), mFingerSpeed(0.0f), mEyeBallRotStart(MtVector3::Zero), mEyeBallRotNow(MtVector3::Zero), mEyeBallRotTarget(MtVector3::Zero), mIsEndEyeBallMove(false), mEnableNoFall(false) {
}

cpFsmCtrl::~cpFsmCtrl() {
    if (mCnsEyeBallCtrl.mL != nullptr) {
        mCnsEyeBallCtrl.mL->remove();
        if (mCnsEyeBallCtrl.mL != nullptr) {
            delete mCnsEyeBallCtrl.mL;
            mCnsEyeBallCtrl.mL = nullptr;
        }
    }
    if (mCnsEyeBallCtrl.mR != nullptr) {
        mCnsEyeBallCtrl.mR->remove();
        if (mCnsEyeBallCtrl.mR != nullptr) {
            delete mCnsEyeBallCtrl.mR;
            mCnsEyeBallCtrl.mR = nullptr;
        }
    }
    if (mpFSMUnit == nullptr) {
        return;
    }
    delete mpFSMUnit;
    mpFSMUnit = nullptr;
}

const MtDTI& cpFsmCtrl::getDTI() const {
    return cpFsmCtrl::DTI;
}

