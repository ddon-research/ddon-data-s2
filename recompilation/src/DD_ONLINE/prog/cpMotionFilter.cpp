// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "cpMotionFilter.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "rMotionFilter.h"
#include "uCnsMotFilter.h"
#include "../../XFramework/uConstraint.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpMotionFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpMotionFilter::MyDTI cpMotionFilter::DTI("cpMotionFilter", &::cpComponent::DTI, 200ul, 0u, 0u);

MtObject* cpMotionFilter::MyDTI::newInstance() const {
    return new (16u) cpMotionFilter;
}

void* cpMotionFilter::operator new(size_t sz, u32 align) {
    return cpMotionFilter::getAllocator()->memAlloc(sz, align, cpMotionFilter::DTI.getID());
}

cpMotionFilter::cpMotionFilter() {
    mpMotFilter[9] = nullptr;
    mpMotFilter[8] = nullptr;
    mpMotFilter[7] = nullptr;
    mpMotFilter[6] = nullptr;
    mpMotFilter[5] = nullptr;
    mpMotFilter[4] = nullptr;
    mpMotFilter[3] = nullptr;
    mpMotFilter[2] = nullptr;
    mpMotFilter[1] = nullptr;
    mpMotFilter[0] = nullptr;
    mSleep = false;
    mManWoman = 0.0f;
    mSex = 0;
    mManWomanRate = 0.0f;
    mpResource = nullptr;
    mpModel = nullptr;
    mNormalR = 1.0f;
    mNormalL = 1.0f;
}

cpMotionFilter::~cpMotionFilter() {
    for (unsigned int i0_3 = 0; i0_3 != 10; i0_3 = i0_3 + 1u) {
        if (mpMotFilter[i0_3] != nullptr) {
            mpMotFilter[i0_3]->remove();
            if (mpMotFilter[i0_3] != nullptr) {
                delete mpMotFilter[i0_3];
                mpMotFilter[i0_3] = nullptr;
            }
        }
    }
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
}

void cpMotionFilter::removeConstraint() {
    for (u32 i = 0; i != 10; i = i + 1u) {
        if (mpMotFilter[i] != nullptr) {
            mpMotFilter[i]->remove();
            if (mpMotFilter[i] != nullptr) {
                delete mpMotFilter[i];
                mpMotFilter[i] = nullptr;
            }
        }
    }
}

void cpMotionFilter::setup() {
    this->cpComponent::setup();
}

void cpMotionFilter::init() {
    createConstraint();
}

void cpMotionFilter::createConstraint() {
    static const u32 jnt_data[10] = {1, 2, 5, 9, 6, 10, 14, 18, 16, 20};
    removeConstraint();
    for (s32 i = 0; i < 10; i++) {
        if (mpMotFilter[i] != nullptr) {
            mpMotFilter[i]->kill();
            mpMotFilter[i] = nullptr;
        }
        mpMotFilter[i] = new (16u) uCnsMotFilter;
        if (mpMotFilter[i] != nullptr) {
            mpMotFilter[i]->set(mpModel, jnt_data[i], this, 900u);
        }
    }
}

void cpMotionFilter::move() {
    if (mActive) {
        if (mpModel != nullptr) {
            if (!mSleep) {
                if (mpMotFilter[0] != nullptr) {
                    mpMotFilter[0]->move();
                }
                if (mpMotFilter[1] != nullptr) {
                    mpMotFilter[1]->move();
                }
                if (mpMotFilter[2] != nullptr) {
                    mpMotFilter[2]->move();
                }
                if (mpMotFilter[3] != nullptr) {
                    mpMotFilter[3]->move();
                }
                if (mpMotFilter[4] != nullptr) {
                    mpMotFilter[4]->move();
                }
                if (mpMotFilter[5] != nullptr) {
                    mpMotFilter[5]->move();
                }
                if (mpMotFilter[6] != nullptr) {
                    mpMotFilter[6]->move();
                }
                if (mpMotFilter[7] != nullptr) {
                    mpMotFilter[7]->move();
                }
                if (mpMotFilter[8] != nullptr) {
                    mpMotFilter[8]->move();
                }
                if (mpMotFilter[9] != nullptr) {
                    mpMotFilter[9]->move();
                    return;
                }
            }
        }
    }
}

void cpMotionFilter::update() {
    u32 Num = mpModel->getBlendNum();
    bool filterOn = false;
    u32 sex = 0;
    for (s32 i = 0; static_cast<u32>(i) < Num; i++) {
        u32 seq = mpModel->getSequence(2, static_cast<MOT_TYPE>(i));
        if (seq & (1u << 22)) {
            filterOn = true;
        }
        u16 work = mpModel->getSequenceWork(2, 22, static_cast<MOT_TYPE>(i));
        if (work == 1) {
            sex = 1;
        }
    }
    if (mpResource != nullptr) {
        cMotionFilter* pData = nullptr;
        switch (sex) {
        case 0:
            if (mSex == 0) {
                pData = mpResource->getData(0);
            } else {
                pData = mpResource->getData(1);
            }
            break;
        case 1:
            pData = mpResource->getData(2);
            break;
        default:
            break;
        }
        if (pData != nullptr) {
            mManWoman = mManWomanRate;
            if (mManWomanRate >= 0.0f) {
                mManWoman = nDDOMath::lerp(pData->mMiddle, pData->mMax, mManWomanRate);
            } else {
                mManWoman = nDDOMath::lerp(pData->mMiddle, pData->mMin, -mManWomanRate);
            }
        }
    }
    if (filterOn) {
        setBlend(1.0f, 0.2f);
    } else {
        setBlend(0.0f, 0.5f);
    }
}

void cpMotionFilter::kill() {
}

void cpMotionFilter::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpMotionFilter::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpMotionFilter::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::cpMotionFilter::getResource), reinterpret_cast<MT_MFUNC>(&::cpMotionFilter::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mManWomanRate", &mManWomanRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mManWoman", &mManWoman, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSleep", &mSleep, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpMotFilter", reinterpret_cast<MtObject* *>(&mpMotFilter[0]), 32u, 10u);
}

static auto ddon_emit_0x01a5c230 __attribute__((used)) = &cpMotionFilter::getResource;

void cpMotionFilter::setResource(rMotionFilter* pRes) {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (pRes == nullptr) {
        return;
    }
    mpResource = pRes;
    pRes->addRef();
}

MtMatrix cpMotionFilter::calc_hara(uModel::Joint* pJnt, uModel* pModel) {
    MtMatrix CMat = MtMatrix::Identity;
    
    if (mManWoman != 0.0f) {
        MtVector3 local = getLocalRot(pJnt);
        MtVector3 rot;
        rot.x = 0.0f;
        rot.y = mManWoman * local.y * cond(mManWoman > 0.0f, -0.5f, -0.3f);
        rot.z = mManWoman * local.z * -0.5f;
        rot.x *= 0.0174532942f;
        rot.y *= 0.0174532942f;
        rot.z *= 0.0174532942f;
        CMat.setRotateXYZ(rot);
    }
    
    return CMat;
}

MtMatrix cpMotionFilter::calc_mune(uModel::Joint* pJnt, uModel* pModel) {
    MtMatrix CMat = MtMatrix::Identity;
    
    if (mManWoman != 0.0f) {
        MtVector3 local = getLocalRot(pJnt);
        MtVector3 rot;
        rot.x = 0.0f;
        rot.y = mManWoman * local.y * cond(mManWoman > 0.0f, -0.5f, -0.3f);
        rot.z = mManWoman * local.z * -0.5f;
        rot.x *= 0.0174532942f;
        rot.y *= 0.0174532942f;
        rot.z *= 0.0174532942f;
        CMat.setRotateXYZ(rot);
    }
    
    return CMat;
}

MtMatrix cpMotionFilter::calc_sakotsu_R(uModel::Joint* pJnt, uModel* pModel) {
    MtMatrix CMat = MtMatrix::Identity;
    
    if (mManWoman != 0.0f) {
        MtVector3 local = getLocalRot(pJnt);
        MtVector3 rot;
        rot.x = mManWoman * local.x * -0.3f;
        rot.y = mManWoman * local.y * -0.3f;
        rot.z = mManWoman * local.z * -0.3f;
        rot.x *= 0.0174532942f;
        rot.y *= 0.0174532942f;
        rot.z *= 0.0174532942f;
        CMat.setRotateXYZ(rot);
    }
    
    return CMat;
}

MtMatrix cpMotionFilter::calc_sakotsu_L(uModel::Joint* pJnt, uModel* pModel) {
    MtMatrix CMat = MtMatrix::Identity;
    
    if (mManWoman != 0.0f) {
        MtVector3 local = getLocalRot(pJnt);
        MtVector3 rot;
        rot.x = mManWoman * local.x * -0.3f;
        rot.y = mManWoman * local.y * -0.3f;
        rot.z = mManWoman * local.z * -0.3f;
        rot.x *= 0.0174532942f;
        rot.y *= 0.0174532942f;
        rot.z *= 0.0174532942f;
        CMat.setRotateXYZ(rot);
    }
    
    return CMat;
}

MtMatrix cpMotionFilter::calc_ashikubi_R(uModel::Joint* pJnt, uModel* pModel) {
    MtMatrix CMat = MtMatrix::Identity;
    MtVector3 n = pJnt->mWmat.m[2].normalizeFast();
    if (n.y < 0.0f) {
        n.y = -n.y;
    }
    mNormalR = 1.0f - n.y;
    if (n.y > 1.0f) {
        mNormalR = 0.0f;
    }
    if (mManWoman != 0.0f) {
        MtVector3 rot(0.0f, 0.0f, 0.0f);
        rot.y = (mManWoman * -20.0f) * mNormalR;
        rot.y *= 0.0174532942f;
        CMat.setRotateXYZ(rot);
    }
    return CMat;
}

MtMatrix cpMotionFilter::calc_ashikubi_L(uModel::Joint* pJnt, uModel* pModel) {
    MtMatrix CMat = MtMatrix::Identity;
    MtVector3 n = pJnt->mWmat.m[2].normalizeFast();
    if (n.y < 0.0f) {
        n.y = -n.y;
    }
    if (n.y > 1.0f) {
        n.y = 1.0f;
    }
    mNormalL = 1.0f - n.y;
    if (mManWoman != 0.0f) {
        MtVector3 rot(0.0f, 0.0f, 0.0f);
        rot.y = mManWoman * 20.0f * mNormalL;
        rot.y *= 0.0174532942f;
        CMat.setRotateXYZ(rot);
    }
    return CMat;
}

MtMatrix cpMotionFilter::calc_rotate(uModel::Joint* pJnt, uModel* pModel) {
    MtMatrix CMat = MtMatrix::Identity;
    MtMatrix mtx;
    MtVector3 rot;
    u32 jntNo = pJnt->getNo();
    f32 rate = 1.0f;
    switch (jntNo) {
    case 6:
        rot = mRotData[0];
        break;
    case 10:
        rot = mRotData[1];
        break;
    case 14:
        rate = mNormalR;
        rot = mRotData[2];
        break;
    case 18:
        rate = mNormalL;
        rot = mRotData[3];
        break;
    default:
        return CMat;
    }
    rot *= rate * (mManWoman * 0.017453292f);
    if (rot.x > 1.1920929e-07f) {
        uModel::Joint* pJnt2 = pModel->getJointFromNo(jntNo + 2);
        if (pJnt2 != nullptr) {
            MtVector3 Axis = pJnt2->mWmat.m[3] - pJnt->mWmat.m[3];
            Axis = Axis.normalize();
            Axis = Axis.transformNormal(pJnt->mWmat.inverse());
            Axis = Axis.normalize();
            CMat.setRotateAxis(Axis, rot.x);
        }
    }
    if (rot.y > 1.1920929e-07f) {
        mtx.setRotateY(rot.y);
        CMat = mtx * CMat;
    }
    if (rot.z > 1.1920929e-07f) {
        mtx.setRotateZ(rot.z);
        CMat = mtx * CMat;
    }
    return CMat;
}

void cpMotionFilter::setManWoman(f32 rate) {
    mManWomanRate = rate;
}

const MtDTI& cpMotionFilter::getDTI() const {
    return cpMotionFilter::DTI;
}

