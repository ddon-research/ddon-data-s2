// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cAIConditionTree.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cAIObject.h"
#include "cAISvUserProcess.h"
#include "nAI.h"
#include "rAIConditionTree.h"
#include "sAI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cAIConditionTree::getDTI() const {
    return cAIConditionTree::DTI;
}

cAIConditionTree::cAIConditionTree() {
    DDON_STUB("cAIConditionTree::cAIConditionTree")
    /* stub */
}

cAIConditionTree::~cAIConditionTree() {
    DDON_STUB("cAIConditionTree::~cAIConditionTree")
    /* stub */
}

void cAIConditionTree::setReferenceObject(MtObject* pObj) {
    mReferenceObjectProperty.clear();
    mpReferenceObject = pObj;
    if (pObj == nullptr) {
        return;
    }
    pObj->createProperty(mReferenceObjectProperty);
}

__attribute__((weak)) bool cAIConditionTree::setResource(rAIConditionTree* pResource) {
    DDON_STUB("cAIConditionTree::setResource")
    return {};
}

bool cAIConditionTree::getResultByBool() {
    switch (mResultType - 1u) {
        case 0:
        {
            return mResultBool;
        }
        case 1:
        {
            return mResultS32 != 0;
        }
        case 3:
        {
            return mResultS32 != 0;
        }
        case 5:
        {
            return mResultS32 == 1;
        }
        case 6:
        {
            return mResultS64 != 0;
        }
        default:
        {
            return false;
        }
    }
}

bool cAIConditionTree::operate(u32 id) {
    // Approximate from the ELF
    u32 v0_1 = mTreeNum;
    bool v2_0;
    if (v0_1 != 0) {
        TreeInfo* v0_3 = mTreeList;
        TreeInfo* p0_0 = v0_3;
        for (unsigned int i0_2 = 0;;) {
            if (p0_0->mName.mId != id) {
                if ((i0_2 + 1u) < v0_1) {
                    p0_0 += 1;
                    i0_2 = i0_2 + 1u;
                } else {
                    break;
                }
            } else {
                if ((&v0_3[i0_2]) != nullptr) {
                    v2_0 = operate(&v0_3[i0_2]);
                } else {
                    v2_0 = false;
                }
                return v2_0;
            }
        }
        v2_0 = false;
    } else {
        v2_0 = false;
    }
    return v2_0;
}

__attribute__((weak)) bool cAIConditionTree::operate(cAIConditionTree::TreeInfo* pTree) {
    DDON_STUB("cAIConditionTree::operate")
    return {};
}

__attribute__((weak)) void cAIConditionTree::destroyTreeList() {
    DDON_STUB("cAIConditionTree::destroyTreeList")
    /* stub */
}

__attribute__((weak)) cAIConditionTreeNode* cAIConditionTree::createWorkNode(rAIConditionTreeNode* pResNode) {
    DDON_STUB("cAIConditionTree::createWorkNode")
    return nullptr;
}

inline cAIConditionTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::MyDTI cAIConditionTree::DTI("cAIConditionTree", &::cAIObject::DTI, 112ul, 0u, 0u);

__attribute__((weak)) MtObject* cAIConditionTree::MyDTI::newInstance() const {
    DDON_STUB("cAIConditionTree::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAIConditionTree::TreeInfo::getDTI() const {
    return cAIConditionTree::TreeInfo::DTI;
}

inline cAIConditionTree::TreeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::TreeInfo::MyDTI cAIConditionTree::TreeInfo::DTI("cAIConditionTree::TreeInfo", &::cAIObject::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* cAIConditionTree::TreeInfo::MyDTI::newInstance() const {
    DDON_STUB("cAIConditionTree::TreeInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAIConditionTree::OperationWorkNode::getDTI() const {
    return cAIConditionTree::OperationWorkNode::DTI;
}

cAIConditionTree::OperationWorkNode::~OperationWorkNode() {
    DDON_STUB("cAIConditionTree::OperationWorkNode::~OperationWorkNode")
    /* stub */
}

__attribute__((weak)) bool cAIConditionTree::OperationWorkNode::operate(cAIConditionTree* pOwner) {
    DDON_STUB("cAIConditionTree::OperationWorkNode::operate")
    return {};
}

rAIConditionTreeNode::VALUE_TYPE cAIConditionTree::OperationWorkNode::getValueType() {
    return rAIConditionTreeNode::VTYPE_STATE;
}

s32 cAIConditionTree::OperationWorkNode::getState() {
    return static_cast<s32>(mResult);
}

rAIConditionTreeNode::STATE_TYPE cAIConditionTree::OperationWorkNode::compare(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR, u32 ope) {
    // Approximate from the ELF
    switch (ope - 1u) {
        case 0:
        {
            if (pNodeL != nullptr) {
                switch (static_cast<unsigned int>(pNodeL->getValueType() - 1)) {
                    case 0:
                    {
                        return static_cast<rAIConditionTreeNode::STATE_TYPE>(pNodeL->getBool());
                    }
                    case 1:
                    {
                        if (pNodeL->getS32() == 0) {
                            return rAIConditionTreeNode::STATE_FALSE;
                        } else {
                            return rAIConditionTreeNode::STATE_TRUE;
                        }
                        break;
                    }
                    case 5:
                    {
                        if (pNodeL->getState() != 1) {
                            return rAIConditionTreeNode::STATE_FALSE;
                        } else {
                            return rAIConditionTreeNode::STATE_TRUE;
                        }
                        break;
                    }
                    case 6:
                    {
                        if (pNodeL->getS64() == 0) {
                            return rAIConditionTreeNode::STATE_FALSE;
                        } else {
                            return rAIConditionTreeNode::STATE_TRUE;
                        }
                        break;
                    }
                    default:
                    {
                        return rAIConditionTreeNode::STATE_FALSE;
                    }
                }
            } else {
                return rAIConditionTreeNode::STATE_FALSE;
            }
            break;
        }
        case 1:
        {
            if (pNodeL != nullptr) {
                switch (static_cast<unsigned int>(pNodeL->getValueType() - 1)) {
                    case 0:
                    {
                        return static_cast<rAIConditionTreeNode::STATE_TYPE>(!pNodeL->getBool());
                    }
                    case 1:
                    {
                        if (pNodeL->getS32() == 0) {
                            return rAIConditionTreeNode::STATE_TRUE;
                        } else {
                            return rAIConditionTreeNode::STATE_FALSE;
                        }
                        break;
                    }
                    case 5:
                    {
                        if (pNodeL->getState() != 1) {
                            return rAIConditionTreeNode::STATE_TRUE;
                        } else {
                            return rAIConditionTreeNode::STATE_FALSE;
                        }
                        break;
                    }
                    case 6:
                    {
                        if (pNodeL->getS64() == 0) {
                            return rAIConditionTreeNode::STATE_TRUE;
                        } else {
                            return rAIConditionTreeNode::STATE_FALSE;
                        }
                        break;
                    }
                    default:
                    {
                        return rAIConditionTreeNode::STATE_TRUE;
                    }
                }
            } else {
                return rAIConditionTreeNode::STATE_TRUE;
            }
            break;
        }
        case 2:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(compareEqual(pNodeL, pNodeR));
        }
        case 3:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(!compareEqual(pNodeL, pNodeR));
        }
        case 4:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(compareLess(pNodeL, pNodeR));
        }
        case 5:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(!compareGreater(pNodeL, pNodeR));
        }
        case 6:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(compareGreater(pNodeL, pNodeR));
        }
        case 7:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(!compareLess(pNodeL, pNodeR));
        }
        case 8:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(compareBitOnAnd(pNodeL, pNodeR));
        }
        case 9:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(compareBitOnOr(pNodeL, pNodeR));
        }
        case 15:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(compareAnd(pNodeL, pNodeR));
        }
        case 16:
        {
            return static_cast<rAIConditionTreeNode::STATE_TYPE>(compareOr(pNodeL, pNodeR));
        }
        default:
        {
            return rAIConditionTreeNode::STATE_FALSE;
        }
    }
}

__attribute__((weak)) bool cAIConditionTree::OperationWorkNode::compareEqual(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    DDON_STUB("cAIConditionTree::OperationWorkNode::compareEqual")
    return {};
}

__attribute__((weak)) bool cAIConditionTree::OperationWorkNode::compareLess(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    DDON_STUB("cAIConditionTree::OperationWorkNode::compareLess")
    return {};
}

__attribute__((weak)) bool cAIConditionTree::OperationWorkNode::compareGreater(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    DDON_STUB("cAIConditionTree::OperationWorkNode::compareGreater")
    return {};
}

__attribute__((weak)) bool cAIConditionTree::OperationWorkNode::compareBitOnAnd(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    DDON_STUB("cAIConditionTree::OperationWorkNode::compareBitOnAnd")
    return {};
}

__attribute__((weak)) bool cAIConditionTree::OperationWorkNode::compareBitOnOr(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    DDON_STUB("cAIConditionTree::OperationWorkNode::compareBitOnOr")
    return {};
}

__attribute__((weak)) bool cAIConditionTree::OperationWorkNode::compareAnd(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    DDON_STUB("cAIConditionTree::OperationWorkNode::compareAnd")
    return {};
}

__attribute__((weak)) bool cAIConditionTree::OperationWorkNode::compareOr(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    DDON_STUB("cAIConditionTree::OperationWorkNode::compareOr")
    return {};
}

inline cAIConditionTree::OperationWorkNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::OperationWorkNode::MyDTI cAIConditionTree::OperationWorkNode::DTI("cAIConditionTree::OperationWorkNode", &::cAIConditionTreeNode::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* cAIConditionTree::OperationWorkNode::MyDTI::newInstance() const {
    DDON_STUB("cAIConditionTree::OperationWorkNode::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAIConditionTree::ConstWorkNode::getDTI() const {
    return cAIConditionTree::ConstWorkNode::DTI;
}

cAIConditionTree::ConstWorkNode::~ConstWorkNode() {
    DDON_STUB("cAIConditionTree::ConstWorkNode::~ConstWorkNode")
    /* stub */
}

bool cAIConditionTree::ConstWorkNode::operate(cAIConditionTree* pOwner) {
    return true;
}

rAIConditionTreeNode::VALUE_TYPE cAIConditionTree::ConstWorkNode::getValueType() {
    if (mpResource != nullptr) {
        return mpResource->getValueType();
    } else {
        return rAIConditionTreeNode::VTYPE_UNDEFINED;
    }
}

bool cAIConditionTree::ConstWorkNode::getBool() {
    if (mpResource != nullptr) {
        return mpResource->getBool();
    } else {
        return false;
    }
}

s32 cAIConditionTree::ConstWorkNode::getS32() {
    if (mpResource != nullptr) {
        return mpResource->getS32();
    } else {
        return 0;
    }
}

s64 cAIConditionTree::ConstWorkNode::getS64() {
    if (mpResource != nullptr) {
        return mpResource->getS64();
    } else {
        return 0;
    }
}

f32 cAIConditionTree::ConstWorkNode::getF32() {
    if (mpResource != nullptr) {
        return mpResource->getF32();
    } else {
        return 0.0f;
    }
}

f64 cAIConditionTree::ConstWorkNode::getF64() {
    if (mpResource != nullptr) {
        return mpResource->getF64();
    } else {
        return 0.0;
    }
}

s32 cAIConditionTree::ConstWorkNode::getBitNo() {
    if (mpResource != nullptr) {
        return mpResource->getBitNo();
    } else {
        return 0;
    }
}

MT_CTSTR cAIConditionTree::ConstWorkNode::getString() {
    if (mpResource != nullptr) {
        return mpResource->getString();
    } else {
        return nullptr;
    }
}

s32 cAIConditionTree::ConstWorkNode::getState() {
    if (mpResource != nullptr) {
        return mpResource->getState();
    } else {
        return 0;
    }
}

inline cAIConditionTree::ConstWorkNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::ConstWorkNode::MyDTI cAIConditionTree::ConstWorkNode::DTI("cAIConditionTree::ConstWorkNode", &::cAIConditionTreeNode::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* cAIConditionTree::ConstWorkNode::MyDTI::newInstance() const {
    DDON_STUB("cAIConditionTree::ConstWorkNode::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAIConditionTree::ConstEnumWorkNode::getDTI() const {
    return cAIConditionTree::ConstEnumWorkNode::DTI;
}

cAIConditionTree::ConstEnumWorkNode::~ConstEnumWorkNode() {
    DDON_STUB("cAIConditionTree::ConstEnumWorkNode::~ConstEnumWorkNode")
    /* stub */
}

__attribute__((weak)) void cAIConditionTree::ConstEnumWorkNode::setup() {
    rAIConditionTree::ConstEnumNode* pRes = static_cast<rAIConditionTree::ConstEnumNode*>(mpResource);
    if (pRes != nullptr) {
        alignas(nAI::EnumProp) unsigned char t1[sizeof(nAI::EnumProp)];
        // workaround
        nAI::EnumProp* prop = new (t1) nAI::EnumProp(pRes->mValue);
        prop->open();
        mValue = prop->mValue;
        alignas(nAI::EnumProp) unsigned char t2[sizeof(nAI::EnumProp)];
        // workaround
        *reinterpret_cast<void**>(t1) = *reinterpret_cast<void**>(new (t2) nAI::EnumProp());
        reinterpret_cast<MtString*>(t1 + 0x18)->~MtString();
        reinterpret_cast<MtString*>(t1 + 0x10)->~MtString();
    }
}

bool cAIConditionTree::ConstEnumWorkNode::operate(cAIConditionTree* pOwner) {
    return true;
}

rAIConditionTreeNode::VALUE_TYPE cAIConditionTree::ConstEnumWorkNode::getValueType() {
    if (mpResource != nullptr) {
        return mpResource->getValueType();
    } else {
        return rAIConditionTreeNode::VTYPE_UNDEFINED;
    }
}

s32 cAIConditionTree::ConstEnumWorkNode::getS32() {
    return mValue;
}

inline cAIConditionTree::ConstEnumWorkNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::ConstEnumWorkNode::MyDTI cAIConditionTree::ConstEnumWorkNode::DTI("cAIConditionTree::ConstEnumWorkNode", &::cAIConditionTreeNode::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* cAIConditionTree::ConstEnumWorkNode::MyDTI::newInstance() const {
    DDON_STUB("cAIConditionTree::ConstEnumWorkNode::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAIConditionTree::VariableWorkNode::getDTI() const {
    return cAIConditionTree::VariableWorkNode::DTI;
}

__attribute__((noinline)) cAIConditionTree::VariableWorkNode::~VariableWorkNode() {
    DDON_STUB("cAIConditionTree::VariableWorkNode::~VariableWorkNode")
    /* stub */
}

__attribute__((weak)) void cAIConditionTree::VariableWorkNode::setup() {
    rAIConditionTree::VariableNode* pRes = static_cast<rAIConditionTree::VariableNode*>(mpResource);
    if (pRes != nullptr) {
        if (*reinterpret_cast<bool*>(reinterpret_cast<char*>(pRes) + 0x88)) {
            alignas(nAI::EnumProp) unsigned char t1[sizeof(nAI::EnumProp)];
            // workaround
            nAI::EnumProp* prop = new (t1) nAI::EnumProp(*reinterpret_cast<nAI::EnumProp*>(reinterpret_cast<char*>(pRes) + 0x90));
            prop->open();
            mIndexFromEnum = prop->mValue;
            alignas(nAI::EnumProp) unsigned char t2[sizeof(nAI::EnumProp)];
            // workaround
            *reinterpret_cast<void**>(t1) = *reinterpret_cast<void**>(new (t2) nAI::EnumProp());
            reinterpret_cast<MtString*>(t1 + 0x18)->~MtString();
            reinterpret_cast<MtString*>(t1 + 0x10)->~MtString();
        }
    }
}

__attribute__((weak)) bool cAIConditionTree::VariableWorkNode::operate(cAIConditionTree* pOwner) {
    DDON_STUB("cAIConditionTree::VariableWorkNode::operate")
    return {};
}

rAIConditionTreeNode::VALUE_TYPE cAIConditionTree::VariableWorkNode::getValueType() {
    return mValueType;
}

bool cAIConditionTree::VariableWorkNode::getBool() {
    return mBoolean;
}

s32 cAIConditionTree::VariableWorkNode::getS32() {
    // Approximate from the ELF
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpResource) + 96)) == 0) {
        return mS32;
    } else {
        return static_cast<s32>(static_cast<unsigned int>(1ul << static_cast<unsigned long>(static_cast<unsigned char>(mS32) & 31)));
    }
}

s64 cAIConditionTree::VariableWorkNode::getS64() {
    // Approximate from the ELF
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpResource) + 96)) == 0) {
        return mS64;
    } else {
        return static_cast<s64>(1ul << static_cast<unsigned long>(static_cast<unsigned char>(mS64) & 63));
    }
}

f32 cAIConditionTree::VariableWorkNode::getF32() {
    return mF32;
}

f64 cAIConditionTree::VariableWorkNode::getF64() {
    return mF64;
}

s32 cAIConditionTree::VariableWorkNode::getBitNo() {
    return mS32;
}

__attribute__((weak)) MT_CTSTR cAIConditionTree::VariableWorkNode::getString() {
    DDON_STUB("cAIConditionTree::VariableWorkNode::getString")
    return {};
}

s32 cAIConditionTree::VariableWorkNode::getState() {
    return mS32;
}

__attribute__((weak)) bool cAIConditionTree::VariableWorkNode::getVariableProperty(MtProperty& prop, const rAIConditionTree::VariableNode::VariableInfo& val, cAIConditionTree* pOwner) {
    DDON_STUB("cAIConditionTree::VariableWorkNode::getVariableProperty")
    return {};
}

inline cAIConditionTree::VariableWorkNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::VariableWorkNode::MyDTI cAIConditionTree::VariableWorkNode::DTI("cAIConditionTree::VariableWorkNode", &::cAIConditionTreeNode::DTI, 192ul, 0u, 0u);

__attribute__((weak)) MtObject* cAIConditionTree::VariableWorkNode::MyDTI::newInstance() const {
    DDON_STUB("cAIConditionTree::VariableWorkNode::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAIConditionTreeNode::getDTI() const {
    return cAIConditionTreeNode::DTI;
}

cAIConditionTreeNode::~cAIConditionTreeNode() {
    // Approximate from the ELF
    if (mpChildList != nullptr) {
        if (mChildNum != 0) {
            u32 v0_0 = mChildNum;
            cAIConditionTreeNode* * v0_1 = mpChildList;
            for (unsigned int i0_3 = 1;;) {
                if (v0_1 != nullptr) {
                    if (v0_1[i0_3 - 1u] != nullptr) {
                        delete v0_1[i0_3 - 1u];
                        mpChildList[i0_3 - 1u] = nullptr;
                        if (i0_3 >= mChildNum) {
                            break;
                        }
                        v0_0 = mChildNum;
                    } else {
                        if (i0_3 >= v0_0) {
                            break;
                        }
                    }
                } else {
                    if (i0_3 >= v0_0) {
                        break;
                    }
                }
                v0_1 = mpChildList;
                i0_3 += 1u;
            }
        }
        MtMemoryAllocator::getAllocator(cAIConditionTreeNode::DTI)->memFree(static_cast<void*>(mpChildList));
    }
    mChildNum = 0;
    mpChildList = nullptr;
}

bool cAIConditionTreeNode::createChildList(u32 num) {
    // Approximate from the ELF
    if (mpChildList != nullptr) {
        if (mChildNum != 0) {
            u32 v0_0 = mChildNum;
            cAIConditionTreeNode* * v0_1 = mpChildList;
            for (unsigned int i0_3 = 1;;) {
                if (v0_1 != nullptr) {
                    if (v0_1[i0_3 - 1u] != nullptr) {
                        delete v0_1[i0_3 - 1u];
                        mpChildList[i0_3 - 1u] = nullptr;
                        if (i0_3 >= mChildNum) {
                            break;
                        }
                        v0_0 = mChildNum;
                    } else {
                        if (i0_3 >= v0_0) {
                            break;
                        }
                    }
                } else {
                    if (i0_3 >= v0_0) {
                        break;
                    }
                }
                v0_1 = mpChildList;
                i0_3 += 1u;
            }
        }
        MtMemoryAllocator::getAllocator(cAIConditionTreeNode::DTI)->memFree(static_cast<void*>(mpChildList));
    }
    mChildNum = 0;
    mpChildList = nullptr;
    if (num != 0) {
        void* t0 = MtMemoryAllocator::getAllocator(cAIConditionTreeNode::DTI)->memAlloc(static_cast<size_t>(num) * 8, 16u);
        if ((mpChildList = static_cast<cAIConditionTreeNode* *>(t0)) != nullptr) {
            mChildNum = num;
            memset(t0, 0, static_cast<size_t>(num) * 8);
            return true;
        } else {
            return false;
        }
    } else {
        return true;
    }
}

__attribute__((weak)) bool cAIConditionTreeNode::operate(cAIConditionTree* pOwner) {
    DDON_STUB("cAIConditionTreeNode::operate")
    return {};
}

rAIConditionTreeNode::VALUE_TYPE cAIConditionTreeNode::getValueType() {
    return rAIConditionTreeNode::VTYPE_UNDEFINED;
}

bool cAIConditionTreeNode::getBool() {
    return false;
}

s32 cAIConditionTreeNode::getS32() {
    return 0;
}

s64 cAIConditionTreeNode::getS64() {
    return 0;
}

f32 cAIConditionTreeNode::getF32() {
    return 0.0f;
}

f64 cAIConditionTreeNode::getF64() {
    return 0.0;
}

s32 cAIConditionTreeNode::getBitNo() {
    return 0;
}

MT_CTSTR cAIConditionTreeNode::getString() {
    return nullptr;
}

s32 cAIConditionTreeNode::getState() {
    return 0;
}

inline cAIConditionTreeNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTreeNode::MyDTI cAIConditionTreeNode::DTI("cAIConditionTreeNode", &::cAIObject::DTI, 32ul, 0u, 0u);

MtObject* cAIConditionTreeNode::MyDTI::newInstance() const {
    return new (16u) cAIConditionTreeNode;
}

