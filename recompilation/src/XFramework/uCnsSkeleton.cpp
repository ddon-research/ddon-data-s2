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

MtObject* uCnsSkeleton::cCnsChild::MyDTI::newInstance() const {
    return new (16u) uCnsSkeleton::cCnsChild;
}

MtObject* uCnsSkeleton::cNode::MyDTI::newInstance() const {
    return new (16u) uCnsSkeleton::cNode;
}

void uCnsSkeleton::cNode::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mJointNo", &mJointNo, 0u, 0u);
}

MtUI* uCnsSkeleton::cNode::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uCnsSkeleton::MyDTI::newInstance() const {
    return new (16u) uCnsSkeleton;
}

uCnsSkeleton::uCnsSkeleton() : mNodeNum(0), mpCnsChild(nullptr), mppNodes(nullptr), mIsReady(false) {
}

uCnsSkeleton::~uCnsSkeleton() {
    delete[] mpCnsChild;
    clearNode();
}

void uCnsSkeleton::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mNodeNum", &mNodeNum, 2051u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mppNodes", reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getNode), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setNode), 160u, reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::getNodeNum), reinterpret_cast<MT_MFUNC>(&::uCnsSkeleton::setNodeNum));
}

static auto ddon_emit_0x01b678a0 __attribute__((used)) = &uCnsSkeleton::getNode;

void uCnsSkeleton::setNode(uCnsSkeleton::cNode* pNode, u32 idx) {
}

static auto ddon_emit_0x01b678c0 __attribute__((used)) = &uCnsSkeleton::getNodeNum;

void uCnsSkeleton::setNodeNum(u32 num) {
    if (mNodeNum == num) {
        return;
    }
    remove();
    if (num != 0) {
        cNode** ppTmp = static_cast<cNode**>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(sizeof(cNode*) * num, 16u));
        u32 n = mNodeNum < num ? mNodeNum : num;
        for (u32 i = 0; i < n; i++) {
            ppTmp[i] = mppNodes[i];
        }
        if (mNodeNum > num) {
            for (u32 i = num; i < mNodeNum; i++) {
                delete mppNodes[i];
            }
        } else if (mNodeNum < num) {
            for (u32 i = mNodeNum; i < num; i++) {
                ppTmp[i] = createNode();
            }
        }
        if (mppNodes != nullptr) {
            MtMemoryAllocator::getAllocator(DTI)->memFree(mppNodes);
        }
                mppNodes = ppTmp;
        mNodeNum = num;
    } else {
                clearNode();
        mNodeNum = 0;
    }
    resizeCnsChild();
    resetNodeRef();
}

MtUI* uCnsSkeleton::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsSkeleton::draw(cDraw* pDraw) {
}

void uCnsSkeleton::remove() {
    u32 num = getCnsChildNum();
    for (u32 i = 0; i < num; i++) {
        mpCnsChild[i].removeConstraint();
    }
    removeConstraint();
    mIsReady = false;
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

void uCnsSkeleton::setPri(u32 pri) {
    uConstraint::setPri(pri);
    u32 num = getCnsChildNum();
    for (u32 i = 0; i < num; i++) {
        mpCnsChild[i].setPri(pri);
    }
}

void uCnsSkeleton::resizeCnsChild() {
    if (mpCnsChild != nullptr) {
        delete[] mpCnsChild;
    }
    if (mNodeNum != 0) {
        mpCnsChild = new (16u) cCnsChild[mNodeNum];
        for (u32 i = 0; i < mNodeNum; i++) {
            mpCnsChild[i].mIndex = i;
            mpCnsChild[i].mpCnsSkeleton = this;
        }
    } else {
        mpCnsChild = nullptr;
    }
    setPri(mPri);
}

const MtDTI& uCnsSkeleton::getDTI() const {
    return uCnsSkeleton::DTI;
}

void uCnsSkeleton::move() {
    this->uConstraint::move();
}

cResource* uCnsSkeleton::getResource() {
    return nullptr;
}

u32 uCnsSkeleton::getDependentJointNumIndex(u32 cnsIdx) {
    return 0;
}

uModel::Joint* uCnsSkeleton::getDependentJointIndex(u32 cnsIdx, u32 dependIdx) {
    return nullptr;
}

uCnsSkeleton::cNode* uCnsSkeleton::createNode() {
    return new (16u) cNode;
}

u32 uCnsSkeleton::getCnsChildNum() {
    return mNodeNum;
}

const MtDTI& uCnsSkeleton::cNode::getDTI() const {
    return uCnsSkeleton::cNode::DTI;
}

void uCnsSkeleton::cCnsChild::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsSkeleton", reinterpret_cast<MtObject* *>(&mpCnsSkeleton), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 2u, 0u);
}

const MtDTI& uCnsSkeleton::cCnsChild::getDTI() const {
    return uCnsSkeleton::cCnsChild::DTI;
}

u32 uCnsSkeleton::cCnsChild::getDependentJointNum() {
    return mpCnsSkeleton->getDependentJointNumIndex(mIndex);
}

uModel::Joint* uCnsSkeleton::cCnsChild::getDependentJoint(u32 Idx) {
    return mpCnsSkeleton->getDependentJointIndex(mIndex, Idx);
}

void uCnsSkeleton::cCnsChild::adjust(uModel::Joint* pjnt, uModel* pmod) {
    mpCnsSkeleton->adjust(mIndex, pjnt, pmod);
}

cResource* uCnsSkeleton::cCnsChild::getResource() {
    return nullptr;
}

inline uCnsSkeleton::cCnsChild::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsSkeleton::cCnsChild::MyDTI uCnsSkeleton::cCnsChild::DTI("uCnsSkeleton::cCnsChild", &::uConstraint::DTI, 168ul, 0u, 2u);

inline uCnsSkeleton::cNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsSkeleton::cNode::MyDTI uCnsSkeleton::cNode::DTI("uCnsSkeleton::cNode", &::MtObject::DTI, 16ul, 0u, 0u);

inline uCnsSkeleton::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsSkeleton::MyDTI uCnsSkeleton::DTI("uCnsSkeleton", &::uConstraint::DTI, 176ul, 0u, 1u);

inline void uCnsSkeleton::clearNode() {
    if (mppNodes != nullptr) {
        for (u32 i = 0; i < mNodeNum; i++) {
            delete mppNodes[i];
        }
        MtMemoryAllocator::getAllocator(DTI)->memFree(mppNodes);
        mppNodes = nullptr;
        resetNodeRef();
    }
}

inline void* uCnsSkeleton::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCnsSkeleton::DTI.::MtDTI::getID());
}

inline void uCnsSkeleton::cCnsChild::operator delete[](void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void* uCnsSkeleton::cCnsChild::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCnsSkeleton::cCnsChild::DTI.::MtDTI::getID());
}

inline void* uCnsSkeleton::cCnsChild::operator new[](size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

