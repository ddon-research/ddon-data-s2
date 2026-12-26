// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsSkeleton.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uCnsSkeleton::getDTI() const {
    return uCnsSkeleton::DTI;
}

uCnsSkeleton::uCnsSkeleton() : mNodeNum(0), mpCnsChild(nullptr), mppNodes(nullptr), mIsReady(false) {
}

__attribute__((noinline)) uCnsSkeleton::~uCnsSkeleton() {
    DDON_STUB("uCnsSkeleton::~uCnsSkeleton")
    /* stub */
}

void uCnsSkeleton::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mNodeNum", &mNodeNum, 2051u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mppNodes", reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getNode), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setNode), 160u, reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getNodeNum), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setNodeNum));
}

MtUI* uCnsSkeleton::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsSkeleton::move() {
    this->uConstraint::move();
}

void uCnsSkeleton::draw(cDraw* pDraw) {
}

cResource* uCnsSkeleton::getResource() {
    return nullptr;
}

__attribute__((weak)) void uCnsSkeleton::remove() {
    DDON_STUB("uCnsSkeleton::remove")
    /* stub */
}

void uCnsSkeleton::update() {
    uModel* pModel = getModel();
    mIsReady = false;
    if (pModel != nullptr) {
        if (mNodeNum != 0) {
            if (!setConstraint(pModel, static_cast<s32>((*mppNodes)->mJointNo))) {
                remove();
                return;
            } else {
                if (mNodeNum != 0) {
                    for (unsigned int i0_3 = 0;;) {
                        if (!mpCnsChild[i0_3].setConstraint(pModel, static_cast<s32>(mppNodes[mpCnsChild[i0_3].mIndex]->mJointNo))) {
                            remove();
                            return;
                        } else {
                            if ((i0_3 + 1u) < mNodeNum) {
                                i0_3 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            mIsReady = true;
        }
    }
    reset();
}

__attribute__((weak)) void uCnsSkeleton::setPri(u32 pri) {
    DDON_STUB("uCnsSkeleton::setPri")
    /* stub */
}

u32 uCnsSkeleton::getDependentJointNumIndex(u32 cnsIdx) {
    return 0;
}

uModel::Joint* uCnsSkeleton::getDependentJointIndex(u32 cnsIdx, u32 dependIdx) {
    return nullptr;
}

void uCnsSkeleton::setNodeNum(u32 num) {
    // Approximate from the ELF
    u32 v9_11;
    if (mNodeNum == num) {
        return;
    } else {
        remove();
        if (num != 0) {
            cNode* * ppTmp = static_cast<cNode* *>(MtMemoryAllocator::getAllocator(uCnsSkeleton::DTI)->memAlloc(static_cast<size_t>(num) * 8, 16u));
            u32 v0_0 = mNodeNum;
            if (((v0_0 < num) ? v0_0 : num) != 0) {
                u32 v0_1 = ~(((~num) < (~v0_0)) ? (~v0_0) : (~num));
                for (unsigned int i0_2 = 0;;) {
                    ppTmp[i0_2] = mppNodes[i0_2];
                    if (v0_1 != (i0_2 + 1u)) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                }
            }
            if (num < v0_0) {
                u32 v2_0 = v0_0;
                u32 v2_3 = num;
                u32 v3_0;
                for (;;) {
                    if (mppNodes[v2_3] == nullptr) {
                        v3_0 = v2_0;
                    } else {
                        delete mppNodes[v2_3];
                        v3_0 = mNodeNum;
                    }
                    if ((v2_3 + 1u) < v3_0) {
                        v2_0 = v3_0;
                        v2_3 += 1u;
                    } else {
                        break;
                    }
                }
            } else {
                if (v0_0 < num) {
                    cNode* * p5_3 = &ppTmp[v0_0];
                    for (u32 v5_10 = num - v0_0;;) {
                        *p5_3 = createNode();
                        if ((v5_10 - 1u) != 0) {
                            p5_3 += 1;
                            v5_10 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                }
            }
            if (mppNodes != nullptr) {
                MtMemoryAllocator::getAllocator(uCnsSkeleton::DTI)->memFree(static_cast<void*>(mppNodes));
            }
            mppNodes = ppTmp;
            v9_11 = num;
        } else {
            if (mppNodes == nullptr) {
                v9_11 = 0;
            } else {
                if (mNodeNum != 0) {
                    u32 v7_0 = mNodeNum;
                    cNode* * v7_1 = mppNodes;
                    for (unsigned int i7_3 = 0;;) {
                        if (v7_1[i7_3] != nullptr) {
                            delete v7_1[i7_3];
                            if ((i7_3 + 1u) >= mNodeNum) {
                                break;
                            }
                            v7_0 = mNodeNum;
                        } else {
                            if ((i7_3 + 1u) >= v7_0) {
                                break;
                            }
                        }
                        v7_1 = mppNodes;
                        i7_3 += 1u;
                    }
                }
                MtMemoryAllocator::getAllocator(uCnsSkeleton::DTI)->memFree(static_cast<void*>(mppNodes));
                mppNodes = nullptr;
                resetNodeRef();
                v9_11 = 0;
            }
        }
    }
    mNodeNum = v9_11;
    resizeCnsChild();
    resetNodeRef();
}

static auto ddon_emit_0x01b678c0 __attribute__((used)) = &uCnsSkeleton::getNodeNum;

void uCnsSkeleton::setNode(uCnsSkeleton::cNode* pNode, u32 idx) {
}

static auto ddon_emit_0x01b678a0 __attribute__((used)) = &uCnsSkeleton::getNode;

uCnsSkeleton::cNode* uCnsSkeleton::createNode() {
    return new (16u) cNode;
}

__attribute__((weak)) void uCnsSkeleton::resizeCnsChild() {
    DDON_STUB("uCnsSkeleton::resizeCnsChild")
    /* stub */
}

u32 uCnsSkeleton::getCnsChildNum() {
    return mNodeNum;
}

__attribute__((weak)) MtObject* uCnsSkeleton::MyDTI::newInstance() const {
    DDON_STUB("uCnsSkeleton::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uCnsSkeleton::cCnsChild::getDTI() const {
    return uCnsSkeleton::cCnsChild::DTI;
}

void uCnsSkeleton::cCnsChild::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsSkeleton", reinterpret_cast<MtObject* *>(&mpCnsSkeleton), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 2u, 0u);
}

void uCnsSkeleton::cCnsChild::adjust(uModel::Joint* pjnt, uModel* pmod) {
    mpCnsSkeleton->adjust(mIndex, pjnt, pmod);
}

cResource* uCnsSkeleton::cCnsChild::getResource() {
    return nullptr;
}

u32 uCnsSkeleton::cCnsChild::getDependentJointNum() {
    return mpCnsSkeleton->getDependentJointNumIndex(mIndex);
}

uModel::Joint* uCnsSkeleton::cCnsChild::getDependentJoint(u32 Idx) {
    return mpCnsSkeleton->getDependentJointIndex(mIndex, Idx);
}

__attribute__((weak)) MtObject* uCnsSkeleton::cCnsChild::MyDTI::newInstance() const {
    DDON_STUB("uCnsSkeleton::cCnsChild::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uCnsSkeleton::cNode::getDTI() const {
    return uCnsSkeleton::cNode::DTI;
}

void uCnsSkeleton::cNode::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mJointNo", &mJointNo, 0u, 0u);
}

MtUI* uCnsSkeleton::cNode::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uCnsSkeleton::cNode::MyDTI::newInstance() const {
    return new (16u) uCnsSkeleton::cNode;
}

inline uCnsSkeleton::cCnsChild::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsSkeleton::cCnsChild::MyDTI uCnsSkeleton::cCnsChild::DTI("uCnsSkeleton::cCnsChild", &::uConstraint::DTI, 168ul, 0u, 2u);

inline uCnsSkeleton::cNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsSkeleton::cNode::MyDTI uCnsSkeleton::cNode::DTI("uCnsSkeleton::cNode", &::MtObject::DTI, 16ul, 0u, 0u);

inline uCnsSkeleton::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsSkeleton::MyDTI uCnsSkeleton::DTI("uCnsSkeleton", &::uConstraint::DTI, 176ul, 0u, 1u);

