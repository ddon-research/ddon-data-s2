// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsGroup.h"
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

MtObject* uCnsGroup::cNode::MyDTI::newInstance() const {
    return new (16u) uCnsGroup::cNode;
}

uCnsGroup::cNode::cNode() {
    mJointNo = 255;
}

uCnsGroup::cNode::~cNode() {
}

void uCnsGroup::cNode::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mJointNo", &mJointNo, 0u, 0u);
}

MtUI* uCnsGroup::cNode::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uCnsGroup::cGroup::MyDTI::newInstance() const {
    return new (16u) cGroup(nullptr, 0u);
}

uCnsGroup::cGroup::cGroup(uCnsGroup* pCnsGroup, u32 idx) {
    mpCnsGroup = pCnsGroup;
    mNodeNum = 0;
    mppNodes = nullptr;
    mpCnsChildlen = nullptr;
    mIsReady = false;
}

uCnsGroup::cGroup::~cGroup() {
    for (u32 i = 0; i < mNodeNum; i++) {
        delete mppNodes[i];
    }
    getAllocator()->memFree(mppNodes);
    if (mpCnsChildlen != nullptr) {
        delete[] mpCnsChildlen;
        mpCnsChildlen = nullptr;
    }
}

void uCnsGroup::cGroup::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Update", static_cast<MT_MFUNC32>(&::uCnsGroup::cGroup::updateForProperty), 0u, 1u);
    s << MtProperty(static_cast<MtObject*>(this), "Remove", reinterpret_cast<MT_MFUNC32>(&::uCnsGroup::cGroup::remove), 0u, 1u);
    s << MtProperty(static_cast<MtObject*>(this), "Depend Reset", static_cast<MT_MFUNC>(&::uCnsGroup::cGroup::reset), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NodeNum", &mNodeNum, 2051u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "Nodes", reinterpret_cast<MT_MFUNC>(&::uCnsGroup::cGroup::getNode), reinterpret_cast<MT_MFUNC>(&::uCnsGroup::cGroup::setNode), 160u, reinterpret_cast<MT_MFUNC>(&::uCnsGroup::cGroup::getNodeNum), reinterpret_cast<MT_MFUNC>(&::uCnsGroup::cGroup::setNodeNum));
}

void uCnsGroup::cGroup::updateForProperty(u32 updateDepend) {
    update(updateDepend != 0);
}

static auto ddon_emit_0x01bbd5c0 __attribute__((used)) = &uCnsGroup::cGroup::getNodeNum;

void uCnsGroup::cGroup::setNodeNum(u32 num) {
    if (mNodeNum == num) {
        return;
    }
    remove(false);
    if (num != 0) {
        cNode** ppTmp = static_cast<cNode**>(getAllocator()->memAlloc(sizeof(cNode*) * num, 16));
        u32 n = mNodeNum < num ? mNodeNum : num;
        for (u32 i = 0; i < n; i++) {
            ppTmp[i] = mppNodes[i];
        }
        if (num < mNodeNum) {
            for (u32 i = num; i < mNodeNum; i++) {
                delete mppNodes[i];
            }
        } else if (mNodeNum < num) {
            for (u32 i = mNodeNum; i < num; i++) {
                ppTmp[i] = createNode(i);
            }
        }
        if (mppNodes != nullptr) {
            getAllocator()->memFree(mppNodes);
        }
        mppNodes = ppTmp;
    } else {
        for (u32 i = 0; i < mNodeNum; i++) {
            delete mppNodes[i];
        }
        if (mppNodes != nullptr) {
            getAllocator()->memFree(mppNodes);
            mppNodes = nullptr;
        }
    }
    mNodeNum = num;
    resizeCnsChildlen();
    resetNodeRef();
}

MtUI* uCnsGroup::cGroup::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void uCnsGroup::cGroup::setPri(u32 pri) {
    u32 i = 0;
    if (mNodeNum != 0) {
        do {
            mpCnsChildlen[i].setPri(pri);
            i += 1u;
        } while (i < mNodeNum);
    }
}

void uCnsGroup::cGroup::remove(bool resetFlg) {
    if (mNodeNum == 0) {
        mIsReady = false;
        if (resetFlg) {
            mpCnsGroup->reset();
        }
        return;
    }
    u32 i = 0;
    do {
        mpCnsChildlen[i].removeConstraint();
        i += 1u;
    } while (i < mNodeNum);
    mIsReady = false;
    if (resetFlg) {
        mpCnsGroup->reset();
    }
}

bool uCnsGroup::cGroup::update(bool resetFlg) {
    mIsReady = false;
    uModel* pModel = mpCnsGroup->getModel();
    if (pModel != nullptr) {
        if (mNodeNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                cCnsChild* t0 = mpCnsChildlen;
                if (!t0[i0_3].setConstraint(pModel, static_cast<s32>(getNode(i0_3)->mJointNo))) {
                    remove(false);
                    return false;
                } else {
                    if ((i0_3 + 1u) < mNodeNum) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            mIsReady = true;
            init();
        }
    }
    if (resetFlg) {
        mpCnsGroup->reset();
    }
    return mIsReady;
}

void uCnsGroup::cGroup::resizeCnsChildlen() {
    if (mNodeNum != 0) {
        delete[] mpCnsChildlen;
        mpCnsChildlen = new (16u) cCnsChild[mNodeNum];
        for (u32 i = 0; i < mNodeNum; i++) {
            mpCnsChildlen[i].mIndex = i;
            mpCnsChildlen[i].mpGroup = this;
        }
    } else {
        delete[] mpCnsChildlen;
        mpCnsChildlen = nullptr;
    }
}

MtObject* uCnsGroup::cCnsChild::MyDTI::newInstance() const {
    return new (16u) uCnsGroup::cCnsChild;
}

MtObject* uCnsGroup::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(uCnsGroup::DTI)->memAlloc(sizeof(uCnsGroup), 16u, uCnsGroup::DTI.getID())) uCnsGroup;
}

uCnsGroup::uCnsGroup() : mGroupNum(0), mppGroups(nullptr), mpTmpResource(nullptr) {
}

uCnsGroup::~uCnsGroup() {
    if (mGroupNum != 0) {
        u32 v0_0 = mGroupNum;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mppGroups[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mppGroups[i0_3];
                v1_0 = mGroupNum;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    MtMemoryAllocator::getAllocator(uCnsGroup::DTI)->memFree(static_cast<void*>(mppGroups));
    if (mpTmpResource != nullptr) {
        mpTmpResource->release();
        mpTmpResource = nullptr;
    }
}

void uCnsGroup::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsGroup::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsGroup::setResourceNextMove), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void uCnsGroup::setResourceNextMove(cResource* pRes) {
    if (mpTmpResource != nullptr) {
        mpTmpResource->release();
        mpTmpResource = nullptr;
    }
    mpTmpResource = pRes;
    if (pRes != nullptr) {
        pRes->addRef();
    } else {
        setResource(static_cast<cResource*>(nullptr));
    }
}

MtUI* uCnsGroup::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsGroup::move() {
    this->uConstraint::move();
    mIsAdjustCalculated = false;
    if (mpTmpResource == nullptr) {
        return;
    }
    setResource(mpTmpResource);
    if (mpTmpResource != nullptr) {
        mpTmpResource->release();
        mpTmpResource = nullptr;
    }
    if (mGroupNum == 0) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    update();
}

void uCnsGroup::draw(cDraw* pDraw) {
}

void uCnsGroup::remove() {
    if (mGroupNum == 0) {
        removeConstraint();
        return;
    }
    u32 i = 0;
    do {
        mppGroups[i]->remove(false);
        i += 1u;
    } while (i < mGroupNum);
    removeConstraint();
}

void uCnsGroup::update() {
    remove();
    uModel* pModel = getModel();
    if (pModel != nullptr) {
        if (mGroupNum != 0) {
            if (!preupdate()) {
                return;
            } else {
                if (mGroupNum != 0) {
                    unsigned int i0_3 = 0;
                    u32 v1_0;
                    for (;;) {
                        mppGroups[i0_3]->update(false);
                        v1_0 = mGroupNum;
                        if ((i0_3 + 1u) < v1_0) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    if (v1_0 != 0) {
                        u32 v2_0 = v1_0;
                        unsigned int i2_3 = 0;
                        u32 v3_0;
                        for (;;) {
                            if (!mppGroups[i2_3]->mIsReady) {
                                v3_0 = v2_0;
                            } else {
                                setConstraint(pModel, static_cast<s32>((*mppGroups[i2_3]->mppNodes)->mJointNo));
                                v3_0 = mGroupNum;
                            }
                            if ((i2_3 + 1u) < v3_0) {
                                v2_0 = v3_0;
                                i2_3 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            return;
        }
    } else {
        return;
    }
    reset();
}

void uCnsGroup::reset() {
}

void uCnsGroup::setPri(u32 pri) {
    this->uConstraint::setPri(pri);
    u32 i = 0;
    if (mGroupNum != 0) {
        do {
            mppGroups[i]->setPri(pri + 1u);
            i += 1u;
        } while (i < mGroupNum);
    }
}

void uCnsGroup::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
}

void uCnsGroup::setGroupNum(u32 num) {
    if (mGroupNum == num) {
        return;
    }
    remove();
    if (num != 0) {
        uCnsGroup::cGroup** ppTmp = static_cast<uCnsGroup::cGroup**>(MtMemoryAllocator::getAllocator(uCnsGroup::DTI)->memAlloc(static_cast<size_t>(num) * sizeof(uCnsGroup::cGroup*), 16));
        const u32 n = mGroupNum < num ? mGroupNum : num;
        for (u32 i = 0; i < n; i++) {
            ppTmp[i] = mppGroups[i];
        }
        if (num < mGroupNum) {
            for (u32 i = num; i < mGroupNum; i++) {
                delete mppGroups[i];
            }
        } else {
            for (u32 i = mGroupNum; i < num; i++) {
                ppTmp[i] = createGroup(i);
            }
        }
        if (mppGroups != nullptr) {
            MtMemoryAllocator::getAllocator(uCnsGroup::DTI)->memFree(mppGroups);
        }
        mppGroups = ppTmp;
    } else {
        for (u32 i = 0; i < mGroupNum; i++) {
            delete mppGroups[i];
        }
        MtMemoryAllocator::getAllocator(uCnsGroup::DTI)->memFree(mppGroups);
        mppGroups = nullptr;
    }
    mGroupNum = num;
    resetGroupRef();
}

bool uCnsGroup::insertGroup(u32 idx) {
    if (idx > mGroupNum || mGroupNum >= GROUP_MAX) {
        return false;
    }
    cGroup** ppTmp = static_cast<cGroup**>(getAllocator()->memAlloc(sizeof(cGroup*) * (mGroupNum + 1), 16));
    for (u32 i = 0; i < idx; i++) {
        ppTmp[i] = mppGroups[i];
    }
    for (u32 i = idx; i < mGroupNum; i++) {
        ppTmp[i + 1] = mppGroups[i];
    }
    ppTmp[idx] = createGroup(idx);
    if (mppGroups != nullptr) {
        getAllocator()->memFree(mppGroups);
    }
    mppGroups = ppTmp;
    mGroupNum++;
    resetGroupRef();
    return true;
}

bool uCnsGroup::deleteGroup(u32 idx) {
    if (mGroupNum <= idx && mGroupNum == 0) {
        return false;
    }
    mGroupNum--;
    cGroup** ppTmp = static_cast<cGroup**>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(sizeof(cGroup*) * mGroupNum, 16));
    for (u32 i = 0; i < idx; i++) {
        ppTmp[i] = mppGroups[i];
    }
    for (u32 i = idx; i < mGroupNum; i++) {
        ppTmp[i] = mppGroups[i + 1];
    }
    if (mppGroups != nullptr) {
        mppGroups[idx]->remove(false);
        delete mppGroups[idx];
        MtMemoryAllocator::getAllocator(DTI)->memFree(mppGroups);
    }
    mppGroups = ppTmp;
    resetGroupRef();
    return true;
}

const MtDTI& uCnsGroup::getDTI() const {
    return uCnsGroup::DTI;
}

u32 uCnsGroup::getDependentJointNum() {
    return 0;
}

uModel::Joint* uCnsGroup::getDependentJoint(u32 idx) {
    return nullptr;
}

cResource* uCnsGroup::getResource() {
    return nullptr;
}

void uCnsGroup::setModelUpdate(uModel* pModel) {
    setModel(pModel);
    if (mpModel != nullptr) {
        if (mGroupNum != 0) {
            update();
        } else {
            remove();
        }
    } else {
        remove();
    }
}

bool uCnsGroup::preupdate() {
    return true;
}

uCnsGroup::cGroup* uCnsGroup::createGroup(u32 idx) {
    return new (16u) cGroup(this, idx);
}

const MtDTI& uCnsGroup::cGroup::getDTI() const {
    return uCnsGroup::cGroup::DTI;
}

u32 uCnsGroup::cGroup::getDependentJointNum(u32 cnsIdx) {
    return mpCnsGroup->getDependentJointNum();
}

uModel::Joint* uCnsGroup::cGroup::getDependentJoint(u32 cnsIdx, u32 dependIdx) {
    return mpCnsGroup->getDependentJoint(dependIdx);
}

uCnsGroup::cNode* uCnsGroup::cGroup::createNode(u32 idx) {
    return new (16u) uCnsGroup::cNode;
}

uCnsGroup::cNode* uCnsGroup::cGroup::getNode(u32 idx) {
    return mppNodes[idx];
}

const MtDTI& uCnsGroup::cNode::getDTI() const {
    return uCnsGroup::cNode::DTI;
}

const MtDTI& uCnsGroup::cCnsChild::getDTI() const {
    return uCnsGroup::cCnsChild::DTI;
}

u32 uCnsGroup::cCnsChild::getDependentJointNum() {
    return mpGroup->getDependentJointNum(mIndex);
}

uModel::Joint* uCnsGroup::cCnsChild::getDependentJoint(u32 Idx) {
    return mpGroup->getDependentJoint(mIndex, Idx);
}

void uCnsGroup::cCnsChild::adjust(uModel::Joint* pjnt, uModel* pmod) {
    mpGroup->adjust(mIndex, pjnt, pmod);
}

cResource* uCnsGroup::cCnsChild::getResource() {
    return nullptr;
}

inline uCnsGroup::cNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsGroup::cNode::MyDTI uCnsGroup::cNode::DTI("uCnsGroup::cNode", &::MtObject::DTI, 16ul, 0u, 0u);

inline uCnsGroup::cGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsGroup::cGroup::MyDTI uCnsGroup::cGroup::DTI("uCnsGroup::cGroup", &::MtObject::DTI, 48ul, 0u, 0u);

inline uCnsGroup::cCnsChild::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsGroup::cCnsChild::MyDTI uCnsGroup::cCnsChild::DTI("uCnsGroup::cCnsChild", &::uConstraint::DTI, 168ul, 0u, 2u);

inline uCnsGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsGroup::MyDTI uCnsGroup::DTI("uCnsGroup", &::uConstraint::DTI, 176ul, 0u, 1u);

inline void uCnsGroup::cCnsChild::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::uCnsGroup::cCnsChild::DTI)->memFree(p_addr);
}

inline void* uCnsGroup::cCnsChild::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCnsGroup::cCnsChild::DTI.::MtDTI::getID());
}

inline void* uCnsGroup::cCnsChild::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsGroup::cCnsChild::DTI)->memAlloc(sz, align, ::uCnsGroup::cCnsChild::DTI.getID());
}

inline void* uCnsGroup::cGroup::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsGroup::cGroup::DTI)->memAlloc(sz, align, ::uCnsGroup::cGroup::DTI.getID());
}

