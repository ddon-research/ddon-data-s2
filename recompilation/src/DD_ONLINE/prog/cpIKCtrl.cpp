// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "cpIKCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../XFramework/rCnsIK.h"
#include "../../XFramework/rFullbodyIKHuman2.h"
#include "rIKCtrl.h"
#include "sArchiveManager.h"
#include "uCnsDDOIK.h"
#include "uCnsIKHandle.h"
#include "uCnsIKTarget.h"
#include "../../XFramework/uConstraint.h"
#include "uDDOModel.h"
#include "uFullbodyIKHumanDDO.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cIKHandle::getDTI() const {
    return cIKHandle::DTI;
}

cIKHandle::~cIKHandle() {
}

void cIKHandle::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mActive", &mActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEff", &mEff, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffset", &mOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTargetModel", reinterpret_cast<MtObject* *>(&mpTargetModel), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mTargetJntNo", reinterpret_cast<MT_MFUNC>(&::cIKHandle::getTargetJoint), reinterpret_cast<MT_MFUNC>(&::cIKHandle::setTargetJointDef), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBlend", &mBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendSpeed", &mBlendSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResist", &mResist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBehavior", &mBehavior, 0u, 0u);
}

void cIKHandle::setIKActive(bool active) {
    mActive = active;
}

__attribute__((weak)) void cIKHandle::setEffector(const MtMatrix& mat) {
    DDON_STUB("cIKHandle::setEffector")
    /* stub */
}

void cIKHandle::setIKTarget(uModel* pModel, u32 JntNo, u32 Pri) {
    mpTargetModel = pModel;
    mTargetJntNo = JntNo;
    if (pModel != nullptr) {
        if (mpIKTarget != nullptr) {
            mpIKTarget->set(pModel, JntNo, Pri);
        }
    } else {
        if (mpIKTarget != nullptr) {
            mpIKTarget->remove();
        }
    }
}

void cIKHandle::setTargetJointDef(u32 JntNo) {
    mTargetJntNo = JntNo;
    if (mpTargetModel != nullptr) {
        if (mpIKTarget != nullptr) {
            mpIKTarget->set(mpTargetModel, JntNo, 9001u);
        }
    } else {
        if (mpIKTarget != nullptr) {
            mpIKTarget->remove();
        }
    }
}

static auto ddon_emit_0x01a5a1f0 __attribute__((used)) = &cIKHandle::getTargetJoint;

void cIKHandle::setBehavior(nIKCtrl::EFF_BEHAVIOR behavior) {
    mBehavior = static_cast<u32>(behavior);
}

void cIKHandle::setCnsIKBlend(f32 blend, f32 blendSpeed) {
    mBlend = blend;
    mBlendSpeed = blendSpeed;
}

f32 cIKHandle::getCnsIKBlendWight() const {
    if (mpCnsIK != nullptr) {
        return mpCnsIK->getBlendWeight();
    } else {
        return 0.0f;
    }
}

inline cIKHandle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cIKHandle::MyDTI cIKHandle::DTI("cIKHandle", &::MtObject::DTI, 160ul, 0u, 0u);

MtObject* cIKHandle::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cIKHandle;
}

const MtDTI& cpIKCtrl::getDTI() const {
    return cpIKCtrl::DTI;
}

void* cpIKCtrl::operator new(size_t sz, u32 align) {
    return cpIKCtrl::getAllocator()->memAlloc(sz, align, cpIKCtrl::DTI.getID());
}

cpIKCtrl::cpIKCtrl() {
    DDON_STUB("cpIKCtrl::cpIKCtrl")
    /* stub */
}

__attribute__((noinline)) cpIKCtrl::~cpIKCtrl() {
    DDON_STUB("cpIKCtrl::~cpIKCtrl")
    /* stub */
}

__attribute__((weak)) void cpIKCtrl::init() {
    DDON_STUB("cpIKCtrl::init")
    /* stub */
}

void cpIKCtrl::setActive(bool active) {
    // Approximate from the ELF
    mActive = active;
    if (mpCnsIK[0] != nullptr) {
        mpCnsIK[0]->setConstraintEnable(active);
    }
    if (mpCnsIK[1] != nullptr) {
        mpCnsIK[1]->setConstraintEnable(active);
    }
    if (mpCnsIK[2] != nullptr) {
        mpCnsIK[2]->setConstraintEnable(active);
    }
    if (mpCnsIK[3] != nullptr) {
        mpCnsIK[3]->setConstraintEnable(active);
    }
    if (mpCnsIKHandle[0] != nullptr) {
        mpCnsIKHandle[0]->setConstraintEnable(active);
    }
    if (mpCnsIKHandle[1] != nullptr) {
        mpCnsIKHandle[1]->setConstraintEnable(active);
    }
    if (mpCnsIKHandle[2] != nullptr) {
        mpCnsIKHandle[2]->setConstraintEnable(active);
    }
    if (mpCnsIKHandle[3] != nullptr) {
        mpCnsIKHandle[3]->setConstraintEnable(active);
    }
    if (mpCnsIKHandle[4] != nullptr) {
        mpCnsIKHandle[4]->setConstraintEnable(active);
        return;
    }
}

void cpIKCtrl::setOwner(MtObject* pOwner) {
    // Approximate from the ELF
    mpOwner = pOwner;
    const MtDTI& t0 = pOwner->getDTI();
    MT_CTSTR v0_1 = uDDOModel::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            mpModel = static_cast<uModel*>(pOwner);
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cpIKCtrl::setup() {
    DDON_STUB("cpIKCtrl::setup")
    /* stub */
}

void cpIKCtrl::move() {
    if (mpModel == nullptr) {
        return;
    }
    updateIKBlend();
    if (!isIKCtrlActive()) {
        return;
    }
    if (mFBIKActive) {
        return;
    }
    if (mpCnsIK[0] != nullptr) {
        mpCnsIK[0]->move();
    }
    if (mpCnsIK[1] != nullptr) {
        mpCnsIK[1]->move();
    }
    if (mpCnsIK[2] != nullptr) {
        mpCnsIK[2]->move();
    }
    if (mpCnsIK[3] == nullptr) {
        return;
    }
    mpCnsIK[3]->move();
}

void cpIKCtrl::after() {
    // Approximate from the ELF
    uFullbodyIKHumanDDO* v2_4;
    if (isIKCtrlActive()) {
        if (mpFBIK != nullptr) {
            if (!mFBIKActive) {
                return;
            } else {
                if (mpModel == nullptr) {
                    v2_4 = mpFBIK;
                } else {
                    const MtDTI& t0 = mpModel->getDTI();
                    MT_CTSTR v0_1 = uDDOModel::DTI.mName;
                    for (const MtDTI* v0_0 = &t0;;) {
                        if (v0_1 == v0_0->mName) {
                            break;
                        } else {
                            if (v0_0->mpParent != nullptr) {
                                v0_0 = v0_0->mpParent;
                            } else {
                                break;
                            }
                        }
                    }
                    v2_4 = mpFBIK;
                }
            }
        } else {
            return;
        }
    } else {
        return;
    }
    v2_4->updateFullbodyIK();
}

void cpIKCtrl::compMoveAfter() {
    if (mpModel == nullptr) {
        return;
    }
    updateEffector();
}

void cpIKCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpIKCtrl::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::cpIKCtrl::getResource), reinterpret_cast<MT_MFUNC>(&::cpIKCtrl::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "更新", static_cast<MT_MFUNC>(&::cpIKCtrl::init), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mFBIKActive", &mFBIKActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIKHandle", static_cast<MtObject*>(&mIKHandle[0]), 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsIK", reinterpret_cast<MtObject* *>(&mpCnsIK[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsIKHandle", reinterpret_cast<MtObject* *>(&mpCnsIKHandle[0]), 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsIKTarget", reinterpret_cast<MtObject* *>(&mpCnsIKTarget[0]), 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFBIK", reinterpret_cast<MtObject* *>(&mpFBIK), 0u, 0u);
}

void cpIKCtrl::setResource(rIKCtrl* pRes) {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (pRes != nullptr) {
        mpResource = pRes;
        pRes->addRef();
    }
    init();
}

static auto ddon_emit_0x01a5a210 __attribute__((used)) = &cpIKCtrl::getResource;

void cpIKCtrl::checkResetIKHandle() {
    // Approximate from the ELF
    if (!mIsReset) {
        return;
    }
    if (mpCnsIK[mIKHandle[0].mType] != nullptr) {
        f32 t0 = mIKHandle[0].mBlend;
        mpCnsIK[mIKHandle[0].mType]->::uConstraint::mBlend = t0;
        mpCnsIK[mIKHandle[0].mType]->::uConstraint::mBlendWeight = t0;
        if (mpCnsIK[mIKHandle[1].mType] != nullptr) {
            f32 t1 = mIKHandle[1].mBlend;
            mpCnsIK[mIKHandle[1].mType]->::uConstraint::mBlend = t1;
            mpCnsIK[mIKHandle[1].mType]->::uConstraint::mBlendWeight = t1;
            if (mpCnsIK[mIKHandle[2].mType] != nullptr) {
                f32 t2 = mIKHandle[2].mBlend;
                mpCnsIK[mIKHandle[2].mType]->::uConstraint::mBlend = t2;
                mpCnsIK[mIKHandle[2].mType]->::uConstraint::mBlendWeight = t2;
                if (mpCnsIK[mIKHandle[3].mType] != nullptr) {
                    f32 t3 = mIKHandle[3].mBlend;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlend = t3;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlendWeight = t3;
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                } else {
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                }
            } else {
                if (mpCnsIK[mIKHandle[3].mType] != nullptr) {
                    f32 t3 = mIKHandle[3].mBlend;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlend = t3;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlendWeight = t3;
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                } else {
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                }
            }
        } else {
            if (mpCnsIK[mIKHandle[2].mType] != nullptr) {
                f32 t2 = mIKHandle[2].mBlend;
                mpCnsIK[mIKHandle[2].mType]->::uConstraint::mBlend = t2;
                mpCnsIK[mIKHandle[2].mType]->::uConstraint::mBlendWeight = t2;
                if (mpCnsIK[mIKHandle[3].mType] != nullptr) {
                    f32 t3 = mIKHandle[3].mBlend;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlend = t3;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlendWeight = t3;
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                } else {
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                }
            } else {
                if (mpCnsIK[mIKHandle[3].mType] != nullptr) {
                    f32 t3 = mIKHandle[3].mBlend;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlend = t3;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlendWeight = t3;
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                } else {
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                }
            }
        }
    } else {
        if (mpCnsIK[mIKHandle[1].mType] != nullptr) {
            f32 t1 = mIKHandle[1].mBlend;
            mpCnsIK[mIKHandle[1].mType]->::uConstraint::mBlend = t1;
            mpCnsIK[mIKHandle[1].mType]->::uConstraint::mBlendWeight = t1;
            if (mpCnsIK[mIKHandle[2].mType] != nullptr) {
                f32 t2 = mIKHandle[2].mBlend;
                mpCnsIK[mIKHandle[2].mType]->::uConstraint::mBlend = t2;
                mpCnsIK[mIKHandle[2].mType]->::uConstraint::mBlendWeight = t2;
                if (mpCnsIK[mIKHandle[3].mType] != nullptr) {
                    f32 t3 = mIKHandle[3].mBlend;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlend = t3;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlendWeight = t3;
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                } else {
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                }
            } else {
                if (mpCnsIK[mIKHandle[3].mType] != nullptr) {
                    f32 t3 = mIKHandle[3].mBlend;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlend = t3;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlendWeight = t3;
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                } else {
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                }
            }
        } else {
            if (mpCnsIK[mIKHandle[2].mType] != nullptr) {
                f32 t2 = mIKHandle[2].mBlend;
                mpCnsIK[mIKHandle[2].mType]->::uConstraint::mBlend = t2;
                mpCnsIK[mIKHandle[2].mType]->::uConstraint::mBlendWeight = t2;
                if (mpCnsIK[mIKHandle[3].mType] != nullptr) {
                    f32 t3 = mIKHandle[3].mBlend;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlend = t3;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlendWeight = t3;
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                } else {
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                }
            } else {
                if (mpCnsIK[mIKHandle[3].mType] != nullptr) {
                    f32 t3 = mIKHandle[3].mBlend;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlend = t3;
                    mpCnsIK[mIKHandle[3].mType]->::uConstraint::mBlendWeight = t3;
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                } else {
                    if (mpCnsIK[mIKHandle[4].mType] != nullptr) {
                        f32 t4 = mIKHandle[4].mBlend;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlend = t4;
                        mpCnsIK[mIKHandle[4].mType]->::uConstraint::mBlendWeight = t4;
                        updateIKHandle();
                    } else {
                        updateIKHandle();
                    }
                }
            }
        }
    }
    mIsReset = false;
}

__attribute__((weak)) void cpIKCtrl::updateIKHandle() {
    if (mIKHandle[0].mpTargetModel != nullptr) {
        if ((mIKHandle[0].mpTargetModel->mBeFlag - 1u) > 1u) {
            mIKHandle[0].mpTargetModel = nullptr;
        }
    }
    updateIKHandle(&mIKHandle[0]);
    if (mIKHandle[1].mpTargetModel != nullptr) {
        if ((mIKHandle[1].mpTargetModel->mBeFlag - 1u) > 1u) {
            mIKHandle[1].mpTargetModel = nullptr;
        }
    }
    updateIKHandle(&mIKHandle[1]);
    if (mIKHandle[2].mpTargetModel != nullptr) {
        if ((mIKHandle[2].mpTargetModel->mBeFlag - 1u) > 1u) {
            mIKHandle[2].mpTargetModel = nullptr;
        }
    }
    updateIKHandle(&mIKHandle[2]);
    if (mIKHandle[3].mpTargetModel != nullptr) {
        if ((mIKHandle[3].mpTargetModel->mBeFlag - 1u) > 1u) {
            mIKHandle[3].mpTargetModel = nullptr;
        }
    }
    updateIKHandle(&mIKHandle[3]);
    if (mIKHandle[4].mpTargetModel != nullptr) {
        if ((mIKHandle[4].mpTargetModel->mBeFlag - 1u) > 1u) {
            mIKHandle[4].mpTargetModel = nullptr;
        }
    }
    updateIKHandle(&mIKHandle[4]);
}

__attribute__((weak)) void cpIKCtrl::updateChestMatrix(MtMatrix& Result) {
    DDON_STUB("cpIKCtrl::updateChestMatrix")
    /* stub */
}

void cpIKCtrl::enableConstraint(bool enable) {
    // Approximate from the ELF
    if (mpCnsIKHandle[0] != nullptr) {
        mpCnsIKHandle[0]->::uConstraint::mEnable = enable;
        mpCnsIKTarget[0]->::uConstraint::mEnable = enable;
    }
    if (mpCnsIKHandle[1] != nullptr) {
        mpCnsIKHandle[1]->::uConstraint::mEnable = enable;
        mpCnsIKTarget[1]->::uConstraint::mEnable = enable;
    }
    if (mpCnsIKHandle[2] != nullptr) {
        mpCnsIKHandle[2]->::uConstraint::mEnable = enable;
        mpCnsIKTarget[2]->::uConstraint::mEnable = enable;
    }
    if (mpCnsIKHandle[3] != nullptr) {
        mpCnsIKHandle[3]->::uConstraint::mEnable = enable;
        mpCnsIKTarget[3]->::uConstraint::mEnable = enable;
    }
    if (mpCnsIKHandle[4] != nullptr) {
        mpCnsIKHandle[4]->::uConstraint::mEnable = enable;
        mpCnsIKTarget[4]->::uConstraint::mEnable = enable;
    }
    if (mpCnsIK[0] != nullptr) {
        mpCnsIK[0]->::uConstraint::mEnable = enable;
    }
    if (mpCnsIK[1] != nullptr) {
        mpCnsIK[1]->::uConstraint::mEnable = enable;
    }
    if (mpCnsIK[2] != nullptr) {
        mpCnsIK[2]->::uConstraint::mEnable = enable;
    }
    if (mpCnsIK[3] != nullptr) {
        mpCnsIK[3]->::uConstraint::mEnable = enable;
    }
}

__attribute__((weak)) void cpIKCtrl::deleteConstraint() {
    DDON_STUB("cpIKCtrl::deleteConstraint")
    /* stub */
}

__attribute__((weak)) MtMatrix cpIKCtrl::makeRotMatrix(const MtVector3& v1, const MtVector3& v2, f32 rate) {
    DDON_STUB("cpIKCtrl::makeRotMatrix")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 cpIKCtrl::calcUpVectorArm(const MtMatrix& BaseMat, const MtMatrix& BaseMatOrg, const MtMatrix& RootMat, const MtMatrix& RootMatOrg, const MtVector3& EffPos, const MtVector3& EffPosOrg, const MtVector3& InnerUpOffset, const MtVector3& OuterUpOffset, f32 ip_sign) {
    DDON_STUB("cpIKCtrl::calcUpVectorArm")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 cpIKCtrl::calcUpVectorLeg(const MtMatrix& RootMat, const MtMatrix& RootMatOrg, const MtVector3& EffPos, const MtVector3& EffPosOrg, f32 sign) {
    DDON_STUB("cpIKCtrl::calcUpVectorLeg")
    __builtin_unreachable();
}

__attribute__((weak)) void cpIKCtrl::updateIKBlend() {
    // Approximate from the ELF
    uCnsDDOIK* v0_0 = mpCnsIK[mIKHandle[0].mType];
    if (v0_0 != nullptr) {
        if (mIKHandle[0].mActive) {
            if (mActive) {
                goto region_48d0dd;
            }
        }
    } else {
        goto region_48d0dd;
    }
    v0_0->mBlendSpeed = 1.0f;
    v0_0->mBlend = 0.0f;
    region_48d0dd:;
    uCnsDDOIK* v2_0 = mpCnsIK[mIKHandle[1].mType];
    if (v2_0 != nullptr) {
        if (mIKHandle[1].mActive) {
            if (mActive) {
                goto region_48d10a;
            }
        }
    } else {
        goto region_48d10a;
    }
    v2_0->mBlendSpeed = 1.0f;
    v2_0->mBlend = 0.0f;
    region_48d10a:;
    uCnsDDOIK* v4_0 = mpCnsIK[mIKHandle[2].mType];
    if (v4_0 != nullptr) {
        if (mIKHandle[2].mActive) {
            if (mActive) {
                goto region_48d137;
            }
        }
    } else {
        goto region_48d137;
    }
    v4_0->mBlendSpeed = 1.0f;
    v4_0->mBlend = 0.0f;
    region_48d137:;
    uCnsDDOIK* v6_0 = mpCnsIK[mIKHandle[3].mType];
    if (v6_0 != nullptr) {
        if (mIKHandle[3].mActive) {
            if (mActive) {
                goto region_48d164;
            }
        }
    } else {
        goto region_48d164;
    }
    v6_0->mBlendSpeed = 1.0f;
    v6_0->mBlend = 0.0f;
    region_48d164:;
    uCnsDDOIK* v8_0 = mpCnsIK[mIKHandle[4].mType];
    if (v8_0 != nullptr) {
        if (mIKHandle[4].mActive) {
            if (mActive) {
                return;
            }
        }
    } else {
        return;
    }
    v8_0->mBlendSpeed = 1.0f;
    v8_0->mBlend = 0.0f;
}

__attribute__((weak)) void cpIKCtrl::updateEffector() {
    DDON_STUB("cpIKCtrl::updateEffector")
    /* stub */
}

__attribute__((weak)) void cpIKCtrl::updateIKHandle(cIKHandle* pIKHandle) {
    DDON_STUB("cpIKCtrl::updateIKHandle")
    /* stub */
}

__attribute__((weak)) void cpIKCtrl::createConstraint(bool UseFBIK) {
    DDON_STUB("cpIKCtrl::createConstraint")
    /* stub */
}

inline cpIKCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpIKCtrl::MyDTI cpIKCtrl::DTI("cpIKCtrl", &::cpComponent::DTI, 1104ul, 0u, 0u);

__attribute__((weak)) MtObject* cpIKCtrl::MyDTI::newInstance() const {
    return new (16u) cpIKCtrl;
}

