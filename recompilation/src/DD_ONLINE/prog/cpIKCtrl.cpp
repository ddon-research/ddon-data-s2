// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <math.h>
#include <ymath.h>
#include "cpIKCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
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

inline cIKHandle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cIKHandle::MyDTI cIKHandle::DTI("cIKHandle", &::MtObject::DTI, 160ul, 0u, 0u);

inline cpIKCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpIKCtrl::MyDTI cpIKCtrl::DTI("cpIKCtrl", &::cpComponent::DTI, 1104ul, 0u, 0u);

MtObject* cIKHandle::MyDTI::newInstance() const {
    return new (16u) cIKHandle;
}

cIKHandle::~cIKHandle() {
}

void cIKHandle::setIKActive(bool active) {
    mActive = active;
}

void cIKHandle::setEffector(const MtMatrix& mat) {
    mEff = mat;
    mEff.m[0].setLength(1.0f);
    mEff.m[1].setLength(1.0f);
    mEff.m[2].setLength(1.0f);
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

void cIKHandle::setBehavior(nIKCtrl::EFF_BEHAVIOR behavior) {
    mBehavior = static_cast<u32>(behavior);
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

static auto ddon_emit_0x01a5a1f0 __attribute__((used)) = &cIKHandle::getTargetJoint;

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

MtObject* cpIKCtrl::MyDTI::newInstance() const {
    return new (16u) cpIKCtrl;
}

void* cpIKCtrl::operator new(size_t sz, u32 align) {
    return cpIKCtrl::getAllocator()->memAlloc(sz, align, cpIKCtrl::DTI.getID());
}

cpIKCtrl::cpIKCtrl() {
    mModelType = nIKCtrl::TWO_LEG;
    for (u32 i = 0; i < 5; i++) {
        mIKHandle[i].mpIKCtrl = this;
    }
    for (u32 i = 0; i < 4; i++) {
        mpCnsIK[i] = nullptr;
    }
    for (u32 i = 0; i < 5; i++) {
        mpCnsIKTarget[i] = nullptr;
        mpCnsIKHandle[i] = nullptr;
    }
    mIKHandle[0].mType = nIKCtrl::R_ARM;
    mIKHandle[0].mBehavior = 0;
    mIKHandle[1].mType = nIKCtrl::L_ARM;
    mIKHandle[1].mBehavior = 0;
    mIKHandle[2].mType = nIKCtrl::R_LEG;
    mIKHandle[2].mBehavior = 1;
    mIKHandle[3].mType = nIKCtrl::L_LEG;
    mIKHandle[3].mBehavior = 1;
    mIKHandle[4].mType = nIKCtrl::CENTER;
    mIKHandle[4].mBehavior = 1;
    mpResource = nullptr;
    mpFBIK = nullptr;
    mFBIKActive = false;
    mpModel = nullptr;
    mChestMat = MtMatrix::Identity;
    mIsReset = false;
}

cpIKCtrl::~cpIKCtrl() {
    if (mpFBIK != nullptr) {
        delete mpFBIK;
        mpFBIK = nullptr;
    }
    for (s32 i = 0; i < 4; i++) {
        if (mpCnsIK[i] != nullptr) {
            mpCnsIK[i]->remove();
            if (mpCnsIK[i] != nullptr) {
                delete mpCnsIK[i];
                mpCnsIK[i] = nullptr;
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        if (mpCnsIKHandle[i] != nullptr) {
            mpCnsIKHandle[i]->remove();
            if (mpCnsIKHandle[i] != nullptr) {
                delete mpCnsIKHandle[i];
                mpCnsIKHandle[i] = nullptr;
            }
        }
        if (mpCnsIKTarget[i] != nullptr) {
            mpCnsIKTarget[i]->remove();
            if (mpCnsIKTarget[i] != nullptr) {
                delete mpCnsIKTarget[i];
                mpCnsIKTarget[i] = nullptr;
            }
        }
    }
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
}

void cpIKCtrl::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uModel*>(getOwner());
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent == nullptr) {
        return;
    }
    pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpIKCtrl::compMoveAfter, "");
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

void cpIKCtrl::updateIKBlend() {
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

void cpIKCtrl::after() {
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

void cpIKCtrl::updateEffector() {
    if (!isIKCtrlActive()) {
        return;
    }
    MtVector3 dir;
    for (s32 i = 0; i < 4; i++) {
        if (mIKHandle[i].mActive) {
            continue;
        }
        if (mpCnsIK[i] == nullptr) {
            continue;
        }
        uModel::Joint* pJnt = mpModel->getJointFromNo(mIKHandle[i].mJntNo);
        if (pJnt != nullptr) {
            MtMatrix wmat(pJnt->mWmat);
            dir = mIKHandle[i].mOffset.transformNormal(wmat);
            wmat.m[0].setLength(1.0f);
            wmat.m[1].setLength(1.0f);
            wmat.m[2].setLength(1.0f);
            wmat.m[3] += MtVector4(dir, 0.0f);
            mIKHandle[i].mEff = wmat;
        }
    }
    if (!mIKHandle[4].mActive) {
        uModel::Joint* pJnt = mpModel->getJointFromNo(mIKHandle[4].mJntNo);
        if (pJnt != nullptr) {
            MtMatrix wmat(pJnt->mWmat);
            dir = mIKHandle[4].mOffset.transformNormal(wmat);
            wmat.m[0].setLength(1.0f);
            wmat.m[1].setLength(1.0f);
            wmat.m[2].setLength(1.0f);
            wmat.m[3] += MtVector4(dir, 0.0f);
            mIKHandle[4].mEff = wmat;
        }
    }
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
    s << MtProperty(static_cast<MtObject*>(this), "更新", static_cast<MT_MFUNC>(&::cpIKCtrl::init), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFBIKActive", &mFBIKActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIKHandle", static_cast<MtObject*>(&mIKHandle[0]), 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsIK", reinterpret_cast<MtObject* *>(&mpCnsIK[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsIKHandle", reinterpret_cast<MtObject* *>(&mpCnsIKHandle[0]), 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsIKTarget", reinterpret_cast<MtObject* *>(&mpCnsIKTarget[0]), 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFBIK", reinterpret_cast<MtObject* *>(&mpFBIK), 0u, 0u);
}

static auto ddon_emit_0x01a5a210 __attribute__((used)) = &cpIKCtrl::getResource;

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

void cpIKCtrl::init() {
    if (mpResource == nullptr) {
        return;
    }
    if (mpModel != nullptr) {
        deleteConstraint();
        rFullbodyIKHuman2* pFBIK = static_cast<rFullbodyIKHuman2*>(sArchiveManager::getInstance()->createRes(mpResource->mFullbodyIKResPath.mId, 1, false));
        if (pFBIK != nullptr) {
            createConstraint(true);
            if (mpFBIK != nullptr) {
                setFBIKRes(pFBIK);
                mpFBIK->setup();
            }
            pFBIK->release();
        } else {
            createConstraint(false);
        }
        rCnsIK* pCnsIK = static_cast<rCnsIK*>(sArchiveManager::getInstance()->createRes(mpResource->mCnsIKResPath_RArm.mId, 1, false));
        setCnsIKRes(nIKCtrl::R_ARM, pCnsIK);
        if (pCnsIK != nullptr) {
            mIKHandle[nIKCtrl::R_ARM].mJntNo = pCnsIK->mJoint[pCnsIK->mJointNum - 1].mJntNo;
            mIKHandle[nIKCtrl::R_ARM].mBehavior = pCnsIK->mEffectorBehavior == 1 ? nIKCtrl::EB_ROT_EFFECTOR : nIKCtrl::EB_ROT_MOTION;
            pCnsIK->release();
        }
        pCnsIK = static_cast<rCnsIK*>(sArchiveManager::getInstance()->createRes(mpResource->mCnsIKResPath_LArm.mId, 1, false));
        setCnsIKRes(nIKCtrl::L_ARM, pCnsIK);
        if (pCnsIK != nullptr) {
            mIKHandle[nIKCtrl::L_ARM].mJntNo = pCnsIK->mJoint[pCnsIK->mJointNum - 1].mJntNo;
            mIKHandle[nIKCtrl::L_ARM].mBehavior = pCnsIK->mEffectorBehavior == 1 ? nIKCtrl::EB_ROT_EFFECTOR : nIKCtrl::EB_ROT_MOTION;
            pCnsIK->release();
        }
        pCnsIK = static_cast<rCnsIK*>(sArchiveManager::getInstance()->createRes(mpResource->mCnsIKResPath_RLeg.mId, 1, false));
        setCnsIKRes(nIKCtrl::R_LEG, pCnsIK);
        if (pCnsIK != nullptr) {
            mIKHandle[nIKCtrl::R_LEG].mJntNo = pCnsIK->mJoint[pCnsIK->mJointNum - 1].mJntNo;
            mIKHandle[nIKCtrl::R_LEG].mBehavior = pCnsIK->mEffectorBehavior == 1 ? nIKCtrl::EB_ROT_EFFECTOR : nIKCtrl::EB_ROT_MOTION;
            pCnsIK->release();
        }
        pCnsIK = static_cast<rCnsIK*>(sArchiveManager::getInstance()->createRes(mpResource->mCnsIKResPath_LLeg.mId, 1, false));
        setCnsIKRes(nIKCtrl::L_LEG, pCnsIK);
        if (pCnsIK != nullptr) {
            mIKHandle[nIKCtrl::L_LEG].mJntNo = pCnsIK->mJoint[pCnsIK->mJointNum - 1].mJntNo;
            mIKHandle[nIKCtrl::L_LEG].mBehavior = pCnsIK->mEffectorBehavior == 1 ? nIKCtrl::EB_ROT_EFFECTOR : nIKCtrl::EB_ROT_MOTION;
            pCnsIK->release();
        }
    }
    if (mpCnsIKHandle[nIKCtrl::CENTER] != nullptr) {
        mpCnsIKHandle[nIKCtrl::CENTER]->set(mpModel, 0, 10001);
        mpCnsIKHandle[nIKCtrl::CENTER]->mpIKCtrl = this;
        mpCnsIKHandle[nIKCtrl::CENTER]->mpIKHandle = &mIKHandle[nIKCtrl::CENTER];
        mIKHandle[nIKCtrl::CENTER].mJntNo = 0;
    }
    mIsReset = true;
}

void cpIKCtrl::deleteConstraint() {
    if (mpFBIK != nullptr) {
        delete mpFBIK;
        mpFBIK = nullptr;
    }
    for (s32 i = 0; i < 4; i++) {
        if (mpCnsIK[i] != nullptr) {
            mpCnsIK[i]->remove();
            if (mpCnsIK[i] != nullptr) {
                delete mpCnsIK[i];
                mpCnsIK[i] = nullptr;
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        if (mpCnsIKHandle[i] != nullptr) {
            mpCnsIKHandle[i]->remove();
            if (mpCnsIKHandle[i] != nullptr) {
                delete mpCnsIKHandle[i];
                mpCnsIKHandle[i] = nullptr;
            }
        }
        if (mpCnsIKTarget[i] != nullptr) {
            mpCnsIKTarget[i]->remove();
            if (mpCnsIKTarget[i] != nullptr) {
                delete mpCnsIKTarget[i];
                mpCnsIKTarget[i] = nullptr;
            }
        }
    }
}

__attribute__((weak)) void cpIKCtrl::createConstraint(bool UseFBIK) {
    DDON_STUB("cpIKCtrl::createConstraint")
    /* stub */
}

void cpIKCtrl::setActive(bool active) {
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

void cpIKCtrl::checkResetIKHandle() {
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

void cpIKCtrl::updateIKHandle() {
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

__attribute__((weak)) void cpIKCtrl::updateIKHandle(cIKHandle* pIKHandle) {
    DDON_STUB("cpIKCtrl::updateIKHandle")
    /* stub */
}

void cpIKCtrl::updateChestMatrix(MtMatrix& Result) {
    if (mpResource == nullptr || mpModel == nullptr) {
        return;
    }
    if (mpResource->mRArmType != 0 || mpResource->mLArmType != 0) {
        return;
    }
    uModel::Joint* t0 = mpModel->getJointFromNo(6);
    uModel::Joint* t1 = mpModel->getJointFromNo(10);
    uModel::Joint* t2 = mpModel->getJointFromNo(14);
    uModel::Joint* t3 = mpModel->getJointFromNo(18);
    if (t0 != nullptr && t1 != nullptr && t2 != nullptr && t3 != nullptr) {
        MtVector3 RShoulder = t0->mWmat.m[3];
        MtVector3 LShoulder = t1->mWmat.m[3];
        MtVector3 RThigh = t2->mWmat.m[3];
        MtVector3 LThigh = t3->mWmat.m[3];
        MtVector3 ShoulderMidPos = (RShoulder + LShoulder) * 0.5f;
        MtVector3 ThighMidPos = (RThigh + LThigh) * 0.5f;
        MtVector3 Up = LShoulder - RShoulder;
        MtVector3 Dir = ShoulderMidPos - ThighMidPos;
        nDDOMath::calcRotateVectorYXPos(Result, Dir, Up, ShoulderMidPos);
    }
}

void cpIKCtrl::enableConstraint(bool enable) {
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

MtMatrix cpIKCtrl::makeRotMatrix(const MtVector3& v1, const MtVector3& v2, f32 rate) {
    MtMatrix RotMat;
    MtVector3 op, vs, ve;
    f32 rot, ac;
    if (v1.lengthSq() < FLT_EPSILON || v2.lengthSq() < FLT_EPSILON) {
        RotMat.identity();
        return RotMat;
    }
    vs = v1.normalizeFast();
    ve = v2.normalizeFast();
    op = vs.outerProduct(ve);
    if (op.length() > 0.001f) {
        op = op.normalizeFast();
        ac = vs.innerProduct(ve);
        if (ac < -1.0f) {
            ac = -1.0f;
        }
        if (ac > 1.0f) {
            ac = 1.0f;
        }
        rot = acosf(ac);
        RotMat.setRotateAxis(op, rot * rate);
    } else {
        RotMat.identity();
    }
    return RotMat;
}

MtVector3 cpIKCtrl::calcUpVectorArm(const MtMatrix& BaseMat, const MtMatrix& BaseMatOrg, const MtMatrix& RootMat, const MtMatrix& RootMatOrg, const MtVector3& EffPos, const MtVector3& EffPosOrg, const MtVector3& InnerUpOffset, const MtVector3& OuterUpOffset, f32 ip_sign) {
    MtMatrix NBaseMatOrg;
    MtMatrix NRootMat;
    MtMatrix NRootMatOrg;
    MtVector3 Result = MtVector3::Zero;
    MtVector3 v1;
    MtVector3 v2;
    NBaseMatOrg.m[0] = BaseMatOrg.m[0].normalizeFast();
    NBaseMatOrg.m[1] = BaseMatOrg.m[1].normalizeFast();
    NBaseMatOrg.m[2] = BaseMatOrg.m[2].normalizeFast();
    NBaseMatOrg.m[3] = BaseMatOrg.m[3];
    NRootMat.m[3] = RootMat.m[3];
    NRootMatOrg.m[2] = RootMatOrg.m[2].normalizeFast();
    NRootMatOrg.m[3] = RootMatOrg.m[3];
    MtVector3 RootPos;
    MtVector3 RootPosOrg;
    RootPos = MtVector3(NRootMat.m[3]);
    RootPosOrg = MtVector3(NRootMatOrg.m[3]);
    v1 = (EffPosOrg - RootPosOrg).normalizeFast();
    v2 = (EffPos - RootPos).normalizeFast();
    MtMatrix RotMat = makeRotMatrix(v1, v2, 1.0f);
    MtMatrix RootNewMat = NRootMatOrg * RotMat;
    MtVector3 SafeUp = RootPosOrg + RootNewMat.m[2] * -100.0f;
    f32 eff_ip = MtVector3(NBaseMatOrg.m[0]).innerProduct(v2);
    MtVector3 InnerUp = MtVector3(NBaseMatOrg.m[3]) + InnerUpOffset.transformNormal(NBaseMatOrg) + (v2 + MtVector3(NBaseMatOrg.m[0] * -eff_ip)) * 100.0f;
    MtVector3 OuterUp = MtVector3(NBaseMatOrg.m[3]) + OuterUpOffset.transformNormal(NBaseMatOrg);
    f32 ip = eff_ip * ip_sign;
    if (ip > 0.0f) {
        InnerUp = MtVector3::lerp(InnerUp, OuterUp, ip);
    }
    f32 blend = 0.0f;
    ip = v2.innerProduct(v1);
    if (ip < 0.5f) {
        blend = (ip - 0.5f) / -1.5f;
    }
    Result = MtVector3::lerp(SafeUp, InnerUp, blend);
    return Result;
}

MtVector3 cpIKCtrl::calcUpVectorLeg(const MtMatrix& RootMat, const MtMatrix& RootMatOrg, const MtVector3& EffPos, const MtVector3& EffPosOrg, f32 sign) {
    MtMatrix RootNewMat;
    MtVector3 RootPos;
    MtVector3 RootPosOrg;
    MtVector3 v1;
    MtVector3 v2;
    MtMatrix RotMat;
    
    MtVector3 Result = MtVector3::Zero;
    
    RootPos = MtVector3(RootMat.m[3]);
    RootPosOrg = MtVector3(RootMatOrg.m[3]);
    
    v1 = (EffPosOrg - RootPosOrg).normalizeFast();
    v2 = (EffPos - RootPos).normalizeFast();
    RotMat = makeRotMatrix(v1, v2, 1.0f);
    
    RootNewMat = RootMatOrg * RotMat;
    Result = RootPosOrg + (RootNewMat.m[2] * 100.0f * sign);
    
    return Result;
}

const MtDTI& cpIKCtrl::getDTI() const {
    return cpIKCtrl::DTI;
}

void cpIKCtrl::setOwner(MtObject* pOwner) {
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

const MtDTI& cIKHandle::getDTI() const {
    return cIKHandle::DTI;
}

