// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsMatrix.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCnsMatrix.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCnsMatrix::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsMatrix::MyDTI uCnsMatrix::DTI("uCnsMatrix", &::uConstraint::DTI, 240ul, 0u, 0u);

MtObject* uCnsMatrix::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(uCnsMatrix::DTI)->memAlloc(sizeof(uCnsMatrix), 16u, uCnsMatrix::DTI.getID())) uCnsMatrix;
}

void uCnsMatrix::usage() {
}

uCnsMatrix::uCnsMatrix() {
    mpCnsMatrixRes = nullptr;
    mMat = MtMatrix::Identity;
    mJoint = 0;
    mPos = true;
    mRot = true;
}

uCnsMatrix::~uCnsMatrix() {
    if (mpCnsMatrixRes == nullptr) {
        return;
    }
    mpCnsMatrixRes->release();
    mpCnsMatrixRes = nullptr;
}

void uCnsMatrix::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsMatrixRes", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsMatrix::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsMatrix::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Joint", reinterpret_cast<MT_MFUNC>(&::uCnsMatrix::getJoint), reinterpret_cast<MT_MFUNC>(&::uCnsMatrix::setJointForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMat", &mMat, 0u, 0u);
}

static auto ddon_emit_0x01b67730 __attribute__((used)) = &uCnsMatrix::getJoint;

void uCnsMatrix::setJointForProperty(u32 JntNo) {
    mJoint = static_cast<s32>(JntNo);
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), mJoint);
}

MtUI* uCnsMatrix::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsMatrix::set(uModel* pModel, u32 JntNo, u32 Pri) {
    setModel(pModel);
    setPri(Pri);
    mJoint = static_cast<s32>(JntNo);
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), mJoint);
}

void uCnsMatrix::update() {
    setConstraint(getModel(), mJoint);
}

void uCnsMatrix::remove() {
    removeConstraint();
}

void uCnsMatrix::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = static_cast<s32>((*pJnts)->mNo);
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), mJoint);
}

void uCnsMatrix::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (mEnable) {
        MtMatrix OrgMat = pJnt->mWmat;
        if (mBlendWeight < 1.0f) {
            MtMatrix LMatC;
            MtMatrix LMatJ;
            MtMatrix LMat;
            MtMatrix PMat;
            MtMatrix IPMat;
            s32 ParentIdx = pJnt->getParentIndex();
            if (ParentIdx != 0xff) {
                uModel::Joint* pParent = &pModel->mJoint[ParentIdx];
                PMat = pParent->mWmat;
            } else {
                PMat = pModel->getWorldMatrix(-1);
            }
            IPMat = PMat.inverse();
            LMatC = mMat * IPMat;
            LMatJ = pJnt->mWmat * IPMat;
            f32 w = mBlendWeight;
            LMat.setInterpolationXY(LMatC, LMatJ, w);
            pJnt->mWmat = LMat * PMat;
        } else {
            pJnt->mWmat = mMat;
        }
        if (!mPos) {
            pJnt->mWmat.m[3] = OrgMat.m[3];
        }
        if (!mRot) {
            pJnt->mWmat.m[0] = OrgMat.m[0];
            pJnt->mWmat.m[1] = OrgMat.m[1];
            pJnt->mWmat.m[2] = OrgMat.m[2];
        }
    }
}

void uCnsMatrix::draw(cDraw* pDraw) {
}

void uCnsMatrix::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rCnsMatrix::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent == nullptr) {
                    return;
                } else {
                    v0_0 = v0_0->mpParent;
                }
            } else {
                break;
            }
        }
    }
    if (pRes != mpCnsMatrixRes) {
        if (mpCnsMatrixRes != nullptr) {
            mpCnsMatrixRes->release();
            mpCnsMatrixRes = nullptr;
        }
        if (pRes != nullptr) {
            pRes->addRef();
            mpCnsMatrixRes = static_cast<rCnsMatrix*>(pRes);
            this->uConstraint::setResource(pRes);
            mMat.m[0].x = mpCnsMatrixRes->mMat.m[0].x;
            mMat.m[0].y = mpCnsMatrixRes->mMat.m[0].y;
            mMat.m[0].z = mpCnsMatrixRes->mMat.m[0].z;
            mMat.m[0].w = mpCnsMatrixRes->mMat.m[0].w;
            mMat.m[1] = mpCnsMatrixRes->mMat.m[1];
            mMat.m[2] = mpCnsMatrixRes->mMat.m[2];
            mMat.m[3] = mpCnsMatrixRes->mMat.m[3];
            mJoint = static_cast<s32>(mpCnsMatrixRes->mJoint);
            if (getModel() != nullptr) {
                setConstraint(getModel(), mJoint);
            }
        }
    }
}

cResource* uCnsMatrix::getResource() {
    return mpCnsMatrixRes;
}

const MtDTI& uCnsMatrix::getDTI() const {
    return uCnsMatrix::DTI;
}

void uCnsMatrix::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mMat.m[3] += MtVector4(offset, 0.0f);
}

