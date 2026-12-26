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

const MtDTI& cpFsmCtrl::getDTI() const {
    return cpFsmCtrl::DTI;
}

void* cpFsmCtrl::operator new(size_t sz, u32 align) {
    return cpFsmCtrl::getAllocator()->memAlloc(sz, align, cpFsmCtrl::DTI.getID());
}

__attribute__((weak)) bool cpFsmCtrl::setupFSM(MT_CTSTR filePath) {
    DDON_STUB("cpFsmCtrl::setupFSM")
    return {};
}

void cpFsmCtrl::move() {
    // Approximate from the ELF
    if (mpFSMUnit == nullptr) {
        return;
    } else {
        if (!mpFSMUnit->isEnable()) {
            return;
        } else {
            if (!mIsPlayOK) {
                if (sArea::getInstance()->mpArea[2] != nullptr) {
                    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEventPlay()) {
                        return;
                    }
                }
                mIsPlayOK = true;
                MtObject* v0_3 = getOwner();
                if (v0_3 != nullptr) {
                    const MtDTI& t4 = v0_3->getDTI();
                    MT_CTSTR v0_1 = uDDOModel::DTI.mName;
                    const MtDTI* v0_0 = &t4;
                    const MtDTI* v1_0;
                    const MtDTI* v2_0;
                    for (;;) {
                        if (v0_1 != v0_0->mName) {
                            if (v0_0->mpParent != nullptr) {
                                v0_0 = v0_0->mpParent;
                            } else {
                                break;
                            }
                        } else {
                            uDDOModel* pOwner = static_cast<uDDOModel*>(v0_3);
                            uControl* v1_3 = pOwner->getCtrl();
                            const MtDTI& t6 = v1_3->getDTI();
                            MT_CTSTR v1_1 = uControlEnemy::DTI.mName;
                            v1_0 = &t6;
                            for (;;) {
                                if (v1_1 != v1_0->mName) {
                                    if (v1_0->mpParent != nullptr) {
                                        v1_0 = v1_0->mpParent;
                                    } else {
                                        goto loop_47fb74_end;
                                    }
                                } else {
                                    if (v1_3 == nullptr) {
                                        goto loop_47fb74_end;
                                    } else {
                                        uControlEnemy* pCtrl = static_cast<uControlEnemy*>(v1_3);
                                        if (!pCtrl->isFsmEvent()) {
                                            goto loop_47fb74_end;
                                        } else {
                                            MtObject* v2_3 = getOwner();
                                            const MtDTI& t7 = v2_3->getDTI();
                                            MT_CTSTR v2_1 = uDDOModel::DTI.mName;
                                            v2_0 = &t7;
                                            for (;;) {
                                                if (v2_1 != v2_0->mName) {
                                                    if (v2_0->mpParent != nullptr) {
                                                        v2_0 = v2_0->mpParent;
                                                    } else {
                                                        goto loop_47fba3_end;
                                                    }
                                                } else {
                                                    if (v2_3 != nullptr) {
                                                        if (static_cast<uDDOModel*>(v2_3)->isEnemy()) {
                                                            static_cast<uDDOModel*>(v2_3)->getScrCollisionPtr()->setActive(true);
                                                            static_cast<uDDOModel*>(v2_3)->setMotionSpeed(0u, 1.0f);
                                                        }
                                                    }
                                                    goto loop_47fba3_end;
                                                }
                                            }
                                            break;
                                        }
                                    }
                                }
                            }
                            loop_47fba3_end:;
                            break;
                        }
                    }
                    loop_47fb74_end:;
                }
            }
        }
    }
    MtObject* v4_3 = getOwner();
    const MtDTI* v4_0;
    MT_CTSTR v4_1;
    if (v4_3 == nullptr) {
        return;
    } else {
        const MtDTI& t0 = v4_3->getDTI();
        v4_1 = uDDOModel::DTI.mName;
        v4_0 = &t0;
    }
    for (;;) {
        if (v4_1 == v4_0->mName) {
            uDDOModel* pOwner = static_cast<uDDOModel*>(v4_3);
            if (pOwner->getCtrl() != nullptr) {
                bool t1 = pOwner->getCtrl()->mIsCommunicate;
                bool t2 = pOwner->isMaster();
                if (t1) {
                    if (!t2) {
                        if (pOwner->getCtrl()->mCtrlType == 16) {
                            if (!mpFSMUnit->isChangeMaster()) {
                                mpFSMUnit->mIsChangeMaster = true;
                                uHuman* pHuman = static_cast<uHuman*>(v4_3);
                                if (pHuman->mpKeyCommand != nullptr) {
                                    pHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
                                }
                            }
                        }
                    } else {
                        if (pOwner->isEnemy()) {
                            if (v4_3->getDTI().MtDTI::operator==(uEnemy::DTI)) {
                                if (v4_3 != nullptr) {
                                    if (pOwner->mComponentMgr.mpRootComponent != nullptr) {
                                        cpComponent* t9 = pOwner->mComponentMgr.mpRootComponent->find(cpEnemyThink::DTI, true, true);
                                        if (t9 != nullptr) {
                                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t9) + 4992) = 1;
                                        }
                                    }
                                }
                            }
                        }
                        mpFSMUnit->move();
                        mIsEndSetMotion = false;
                    }
                } else {
                    if (pOwner->isEnemy()) {
                        if (v4_3->getDTI().MtDTI::operator==(uEnemy::DTI)) {
                            if (v4_3 != nullptr) {
                                if (pOwner->mComponentMgr.mpRootComponent != nullptr) {
                                    cpComponent* t9 = pOwner->mComponentMgr.mpRootComponent->find(cpEnemyThink::DTI, true, true);
                                    if (t9 != nullptr) {
                                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t9) + 4992) = 1;
                                    }
                                }
                            }
                        }
                    }
                    mpFSMUnit->move();
                    mIsEndSetMotion = false;
                }
            }
            return;
        } else {
            if (v4_0->mpParent != nullptr) {
                v4_0 = v4_0->mpParent;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) bool cpFsmCtrl::createConstraint(u32 jointL, u32 jointR, u32 pri) {
    DDON_STUB("cpFsmCtrl::createConstraint")
    return {};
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

inline cpFsmCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpFsmCtrl::MyDTI cpFsmCtrl::DTI("cpFsmCtrl", &::cpComponent::DTI, 224ul, 0u, 0u);

MtObject* cpFsmCtrl::MyDTI::newInstance() const {
    return new (16u) cpFsmCtrl;
}

