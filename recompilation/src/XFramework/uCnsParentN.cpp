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

void uCnsParentN::usage() {
}

const MtDTI& uCnsParentN::getDTI() const {
    return uCnsParentN::DTI;
}

uCnsParentN::~uCnsParentN() {
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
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

void uCnsParentN::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsParentN::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsParentN::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpParentModel", reinterpret_cast<MT_MFUNC>(&::uCnsParentN::getParentModel), reinterpret_cast<MT_MFUNC>(&::uCnsParentN::setParentModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mNodeNum", &mNodeNum, 2051u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mppNodes", reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getNode), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setNode), 160u, reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getNodeNum), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setNodeNum));
    s << MtProperty(static_cast<MtObject*>(this), "mAttr", &mAttr, 0u, 0u);
}

MtUI* uCnsParentN::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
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

cResource* uCnsParentN::getResource() {
    return mpResource;
}

void uCnsParentN::setCnsParentNRes(rCnsParentN* pRes) {
    // Approximate from the ELF
    if (pRes != mpResource) {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
        mpResource = pRes;
        if (pRes != nullptr) {
            pRes->addRef();
            this->uConstraint::setResource(static_cast<cResource*>(pRes));
            mAttr = pRes->mData.attr;
            setNodeNum(pRes->mData.jointNum);
            u32 v0_0 = mNodeNum;
            if (v0_0 != 0) {
                u8* v0_1 = pRes->mpJointNo;
                cParentNode* * v0_2 = mppParentNodes;
                for (u32 i = 0;;) {
                    v0_2[i]->::uCnsSkeleton::cNode::mJointNo = v0_1[i];
                    if (i < v0_0) {
                        v0_2[i]->mParentJointNo = v0_1[v0_0 + i];
                    }
                    if ((i + 1u) < v0_0) {
                        i = i + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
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

__attribute__((weak)) void uCnsParentN::adjustChild(u32 idx, uModel::Joint* pJnt) {
    DDON_STUB("uCnsParentN::adjustChild")
    /* stub */
}

__attribute__((weak)) uCnsSkeleton::cNode* uCnsParentN::createNode() {
    DDON_STUB("uCnsParentN::createNode")
    return nullptr;
}

__attribute__((weak)) void uCnsParentN::resetNodeRef() {
    DDON_STUB("uCnsParentN::resetNodeRef")
    /* stub */
}

void uCnsParentN::setParentModel(uModel* pModel) {
    mpParentModel = pModel;
    update();
}

uModel* uCnsParentN::getParentModel() {
    return mpParentModel;
}

MtObject* uCnsParentN::MyDTI::newInstance() const {
    return new (16u) uCnsParentN;
}

const MtDTI& uCnsParentN::cParentNode::getDTI() const {
    return uCnsParentN::cParentNode::DTI;
}

uCnsParentN::cParentNode::~cParentNode() {
}

void uCnsParentN::cParentNode::createProperty(MtPropertyList& s) {
    this->uCnsSkeleton::cNode::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mParentJointNo", &mParentJointNo, 0u, 0u);
}

__attribute__((weak)) MtObject* uCnsParentN::cParentNode::MyDTI::newInstance() const {
    DDON_STUB("uCnsParentN::cParentNode::MyDTI::newInstance")
    return nullptr;
}

inline uCnsParentN::cParentNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsParentN::cParentNode::MyDTI uCnsParentN::cParentNode::DTI("uCnsParentN::cParentNode", &::uCnsSkeleton::cNode::DTI, 16ul, 0u, 0u);

inline uCnsParentN::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsParentN::MyDTI uCnsParentN::DTI("uCnsParentN", &::uCnsSkeleton::DTI, 208ul, 0u, 0u);

