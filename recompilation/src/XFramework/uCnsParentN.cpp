// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsParentN.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "rCnsParentN.h"
#include "uCnsSkeleton.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uCnsParentN::cParentNode::MyDTI::newInstance() const {
    return new (16u) uCnsParentN::cParentNode;
}

uCnsParentN::cParentNode::~cParentNode() {
}

void uCnsParentN::cParentNode::createProperty(MtPropertyList& s) {
    this->uCnsSkeleton::cNode::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mParentJointNo", &mParentJointNo, 0u, 0u);
}

MtObject* uCnsParentN::MyDTI::newInstance() const {
    return new (16u) uCnsParentN;
}

void uCnsParentN::usage() {
}

uCnsParentN::~uCnsParentN() {
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void uCnsParentN::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsParentN::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsParentN::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpParentModel", reinterpret_cast<MT_MFUNC>(&::uCnsParentN::getParentModel), reinterpret_cast<MT_MFUNC>(&::uCnsParentN::setParentModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mNodeNum", &mNodeNum, 2051u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mppNodes", reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getNode), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setNode), 160u, reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getNodeNum), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setNodeNum));
    s << MtProperty(static_cast<MtObject*>(this), "mAttr", &mAttr, 0u, 0u);
}

uModel* uCnsParentN::getParentModel() {
    return mpParentModel;
}

void uCnsParentN::setParentModel(uModel* pModel) {
    mpParentModel = pModel;
    update();
}

MtUI* uCnsParentN::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsParentN::move() {
    if (mpParentModel != nullptr) {
        if ((mpParentModel->mBeFlag - 1u) > 1u) {
            mpParentModel = nullptr;
        }
    }
    this->uConstraint::move();
}

void uCnsParentN::draw(cDraw* pDraw) {
}

void uCnsParentN::setCnsParentNRes(rCnsParentN* pRes) {
    if (mpResource != pRes) {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
        mpResource = pRes;
        if (pRes != nullptr) {
            pRes->addRef();
            uConstraint::setResource(pRes);
            mAttr = pRes->mData.attr;
            setNodeNum(pRes->mData.jointNum);
            for (u32 i = 0; i < mNodeNum; i++) {
                setJoint(pRes->mpJointNo[i], i);
                setParentJoint(pRes->mpJointNo[mNodeNum + i], i);
            }
        }
    }
}

void uCnsParentN::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rCnsParentN::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                setCnsParentNRes(static_cast<rCnsParentN*>(pRes));
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    } else {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
    }
}

void uCnsParentN::adjustChild(u32 idx, uModel::Joint* pJnt) {
    if (mpParentModel == nullptr) {
        return;
    }
    uModel::Joint* pPJnt = mpParentModel->getJointFromNo(mppParentNodes[idx]->mParentJointNo);
    if (pPJnt == nullptr) {
        return;
    }
    MtMatrix Mat;
    switch (mAttr) {
    case ATTR_SRT:
        Mat = pPJnt->mWmat;
        break;
    case ATTR_ROTATE | ATTR_TRANS:
        Mat.m[0] = pPJnt->mWmat.m[0].normalizeFast() * pJnt->mWmat.m[0].length();
        Mat.m[1] = pPJnt->mWmat.m[1].normalizeFast() * pJnt->mWmat.m[1].length();
        Mat.m[2] = pPJnt->mWmat.m[2].normalizeFast() * pJnt->mWmat.m[2].length();
        Mat.m[3] = pPJnt->mWmat.m[3];
        break;
    case ATTR_TRANS | ATTR_SCALE:
        Mat.m[0] = pJnt->mWmat.m[0].normalizeFast() * pPJnt->mWmat.m[0].length();
        Mat.m[1] = pJnt->mWmat.m[1].normalizeFast() * pPJnt->mWmat.m[1].length();
        Mat.m[2] = pJnt->mWmat.m[2].normalizeFast() * pPJnt->mWmat.m[2].length();
        Mat.m[3] = pPJnt->mWmat.m[3];
        break;
    case ATTR_ROTATE | ATTR_SCALE:
        Mat.m[0] = pPJnt->mWmat.m[0];
        Mat.m[1] = pPJnt->mWmat.m[1];
        Mat.m[2] = pPJnt->mWmat.m[2];
        Mat.m[3] = pJnt->mWmat.m[3];
        break;
    case ATTR_ROTATE:
        Mat.m[0] = pPJnt->mWmat.m[0].normalizeFast() * pJnt->mWmat.m[0].length();
        Mat.m[1] = pPJnt->mWmat.m[1].normalizeFast() * pJnt->mWmat.m[1].length();
        Mat.m[2] = pPJnt->mWmat.m[2].normalizeFast() * pJnt->mWmat.m[2].length();
        Mat.m[3] = pJnt->mWmat.m[3];
        break;
    case ATTR_SCALE:
        Mat.m[0] = pJnt->mWmat.m[0].normalizeFast() * pPJnt->mWmat.m[0].length();
        Mat.m[1] = pJnt->mWmat.m[1].normalizeFast() * pPJnt->mWmat.m[1].length();
        Mat.m[2] = pJnt->mWmat.m[2].normalizeFast() * pPJnt->mWmat.m[2].length();
        Mat.m[3] = pJnt->mWmat.m[3];
        break;
    case ATTR_TRANS:
        Mat.m[0] = pJnt->mWmat.m[0];
        Mat.m[1] = pJnt->mWmat.m[1];
        Mat.m[2] = pJnt->mWmat.m[2];
        Mat.m[3] = pPJnt->mWmat.m[3];
        break;
    default:
        return;
    }
    f32 weight = mBlendWeight;
    if (weight == 1.0f) {
        pJnt->mWmat = Mat;
    } else {
        pJnt->mWmat.setInterpolationXY(Mat, pJnt->mWmat, weight);
    }
}

void uCnsParentN::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    setNodeNum(Num);
    if (Num != 0) {
        cParentNode* * v0_5 = mppParentNodes;
        u32 v0_1 = mNodeNum;
        for (u32 i = 0;;) {
            v0_5[i]->::uCnsSkeleton::cNode::mJointNo = pJnts[i]->mNo;
            if (i < v0_1) {
                v0_5[i]->mParentJointNo = static_cast<u8>(pJnts[i]->mNo);
            }
            if (Num != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

const MtDTI& uCnsParentN::cParentNode::getDTI() const {
    return uCnsParentN::cParentNode::DTI;
}

const MtDTI& uCnsParentN::getDTI() const {
    return uCnsParentN::DTI;
}

cResource* uCnsParentN::getResource() {
    return mpResource;
}

u32 uCnsParentN::getDependentJointNumIndex(u32 cnsIdx) {
    return mpParentModel != nullptr;
}

uModel::Joint* uCnsParentN::getDependentJointIndex(u32 cnsIdx, u32 dependIdx) {
    if (mpParentModel->mJointTable[mppParentNodes[cnsIdx]->mParentJointNo] != 0xFF) {
        return &mpParentModel->mJoint[mpParentModel->mJointTable[mppParentNodes[cnsIdx]->mParentJointNo]];
    } else {
        return nullptr;
    }
}

uCnsSkeleton::cNode* uCnsParentN::createNode() {
    return new (16u) cParentNode;
}

void uCnsParentN::resetNodeRef() {
    // workaround
    mppParentNodes = reinterpret_cast<cParentNode**>(mppNodes);
}

inline uCnsParentN::cParentNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsParentN::cParentNode::MyDTI uCnsParentN::cParentNode::DTI("uCnsParentN::cParentNode", &::uCnsSkeleton::cNode::DTI, 16ul, 0u, 0u);

inline uCnsParentN::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsParentN::MyDTI uCnsParentN::DTI("uCnsParentN", &::uCnsSkeleton::DTI, 208ul, 0u, 0u);

inline void uCnsParentN::setJoint(u32 jntNo, u32 idx) {
    mppParentNodes[idx]->mJointNo = jntNo;
}

inline void uCnsParentN::setParentJoint(u32 jntNo, u32 idx) {
    if (idx < mNodeNum) {
        mppParentNodes[idx]->mParentJointNo = jntNo;
    }
}

inline uCnsParentN::cParentNode::cParentNode() {
    mParentJointNo = 0xFF;
}

inline void* uCnsParentN::cParentNode::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

