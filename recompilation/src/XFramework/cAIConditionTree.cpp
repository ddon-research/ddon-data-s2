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

MtObject* cAIConditionTreeNode::MyDTI::newInstance() const {
    return new (16u) cAIConditionTreeNode;
}

cAIConditionTree::OperationWorkNode::~OperationWorkNode() {
    DDON_STUB("cAIConditionTree::OperationWorkNode::~OperationWorkNode")
    /* stub */
}

cAIConditionTree::ConstWorkNode::~ConstWorkNode() {
    DDON_STUB("cAIConditionTree::ConstWorkNode::~ConstWorkNode")
    /* stub */
}

cAIConditionTree::ConstEnumWorkNode::~ConstEnumWorkNode() {
    DDON_STUB("cAIConditionTree::ConstEnumWorkNode::~ConstEnumWorkNode")
    /* stub */
}

__attribute__((noinline)) cAIConditionTree::VariableWorkNode::~VariableWorkNode() {
    DDON_STUB("cAIConditionTree::VariableWorkNode::~VariableWorkNode")
    /* stub */
}

cAIConditionTreeNode::~cAIConditionTreeNode() {
    destroyChildList();
}

bool cAIConditionTreeNode::operate(cAIConditionTree* pOwner) {
    return operateChild(pOwner);
}

bool cAIConditionTreeNode::createChildList(u32 num) {
    destroyChildList();
    if (num != 0) {
        mpChildList = static_cast<cAIConditionTreeNode**>(getAllocator()->memAlloc(sizeof(cAIConditionTreeNode*) * num, 16u));
        if (mpChildList == nullptr) {
            return false;
        }
        mChildNum = num;
        memset(mpChildList, 0, sizeof(cAIConditionTreeNode*) * num);
    }
    return true;
}

MtObject* cAIConditionTree::MyDTI::newInstance() const {
    return new (16u) cAIConditionTree;
}

MtObject* cAIConditionTree::TreeInfo::MyDTI::newInstance() const {
    return new (16u) cAIConditionTree::TreeInfo;
}

cAIConditionTree::cAIConditionTree() {
    mpResource = nullptr;
    mResultType = 0;
    mResultBool = false;
    mResultS32 = 0;
    mResultS64 = 0;
    mResultF32 = 0.0f;
    mResultF64 = 0.0;
    mResultString = "";
    mTreeNum = 0;
    mpOwnerObject = nullptr;
    mpReferenceObject = nullptr;
    mTreeList = nullptr;
}

cAIConditionTree::~cAIConditionTree() {
    destroyTreeList();
}

void cAIConditionTree::destroyTreeList() {
    if (mTreeList != nullptr) {
        for (u32 i = 0; i < mTreeNum; i++) {
            delete mTreeList[i].mpRootNode;
        }
        delete[] mTreeList;
    }
    mTreeNum = 0;
    mTreeList = nullptr;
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

cAIConditionTreeNode* cAIConditionTree::createWorkNode(rAIConditionTreeNode* pResNode) {
    const MtDTI& dti = pResNode->getWorkNodeClassDTI();
    cAIConditionTreeNode* pWorkNode = static_cast<cAIConditionTreeNode*>(dti.newInstance());
    if (pWorkNode == nullptr) {
        return nullptr;
    }
    pWorkNode->mpResource = pResNode;
    u32 childNum = pResNode->getChildNum();
    if (childNum != 0) {
        if (!pWorkNode->createChildList(childNum)) {
            return nullptr;
        }
        for (u32 i = 0; i < childNum; i++) {
            rAIConditionTreeNode* pResChild = pResNode->getChild(i);
            if (pResChild != nullptr) {
                cAIConditionTreeNode* pChildWork = createWorkNode(pResChild);
                if (pChildWork == nullptr) {
                    return nullptr;
                }
                if (i < pWorkNode->mChildNum) {
                    pWorkNode->mpChildList[i] = pChildWork;
                }
            }
        }
    }
    pWorkNode->setup();
    return pWorkNode;
}

bool cAIConditionTree::operate(cAIConditionTree::TreeInfo* pTree) {
    cAIConditionTreeNode* pRootNode = pTree->mpRootNode;
    if (pRootNode == nullptr) {
        return false;
    }
    if (!pRootNode->operate(this)) {
        return false;
    }
    mResultType = pRootNode->getValueType();
    switch (mResultType) {
    case rAIConditionTreeNode::VTYPE_BOOL:
        mResultBool = pRootNode->getBool();
        return true;
    case rAIConditionTreeNode::VTYPE_S32:
        mResultS32 = pRootNode->getS32();
        return true;
    case rAIConditionTreeNode::VTYPE_S64:
        mResultS64 = pRootNode->getS64();
        return true;
    case rAIConditionTreeNode::VTYPE_F32:
        mResultF32 = pRootNode->getF32();
        return true;
    case rAIConditionTreeNode::VTYPE_F64:
        mResultF64 = pRootNode->getF64();
        return true;
    case rAIConditionTreeNode::VTYPE_BITNO:
        mResultS32 = pRootNode->getBitNo();
        return true;
    case rAIConditionTreeNode::VTYPE_STRING:
    {
        MT_CTSTR str = pRootNode->getString();
        if (mResultString.ptr() != str) {
            mResultString.release();
            if (str == nullptr) {
                mResultString.value = nullptr;
            } else {
                mResultString.create(str);
            }
        }
        return true;
    }
    case rAIConditionTreeNode::VTYPE_STATE:
        mResultS32 = pRootNode->getState();
        return true;
    default:
        mResultType = rAIConditionTreeNode::VTYPE_UNDEFINED;
        return false;
    }
}

bool cAIConditionTree::operate(u32 id) {
    TreeInfo* pInfo = searchTree(id);
    if (pInfo == nullptr) {
        return false;
    }
    return operate(pInfo);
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

MtObject* cAIConditionTree::OperationWorkNode::MyDTI::newInstance() const {
    return new (16u) cAIConditionTree::OperationWorkNode;
}

bool cAIConditionTree::OperationWorkNode::operate(cAIConditionTree* pOwner) {
    if (!operateChild(pOwner)) {
        return false;
    }
    rAIConditionTreeNode::STATE_TYPE result = rAIConditionTreeNode::STATE_TRUE;
    if (mChildNum > 0) {
        rAIConditionTree::OperationNode* pRes = static_cast<rAIConditionTree::OperationNode*>(mpResource);
        u32 ope = pRes->getOperator();
        cAIConditionTreeNode* pNodeL = mpChildList[0];
        if (mChildNum == 1) {
            result = compare(pNodeL, nullptr, ope);
        } else {
            for (u32 i = 1; i < mChildNum; i++) {
                cAIConditionTreeNode* pNodeR = mpChildList[i];
                if (compare(pNodeL, pNodeR, ope) == rAIConditionTreeNode::STATE_FALSE) {
                    result = rAIConditionTreeNode::STATE_FALSE;
                }
                pNodeL = pNodeR;
            }
        }
    }
    mResult = result;
    return true;
}

rAIConditionTreeNode::STATE_TYPE cAIConditionTree::OperationWorkNode::compare(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR, u32 ope) {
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

bool cAIConditionTree::OperationWorkNode::compareEqual(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    if (pNodeL == nullptr || pNodeR == nullptr) {
        return false;
    }
    switch (pNodeL->getValueType()) {
    case rAIConditionTreeNode::VTYPE_BOOL: {
        bool lparam = pNodeL->getBool();
        bool rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL: rparam = pNodeR->getBool(); break;
        case rAIConditionTreeNode::VTYPE_S32: rparam = pNodeR->getS32(); break;
        case rAIConditionTreeNode::VTYPE_S64: rparam = pNodeR->getS64(); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = pNodeR->getBitNo(); break;
        case rAIConditionTreeNode::VTYPE_STATE: rparam = pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE; break;
        default: return false;
        }
        if (lparam == rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_S32: {
        s32 lparam = pNodeL->getS32();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL: rparam = -static_cast<s32>(pNodeR->getBool()); break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64: rparam = pNodeR->getS32(); break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64: rparam = static_cast<s32>(pNodeR->getF32()); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = pNodeR->getBitNo(); break;
        case rAIConditionTreeNode::VTYPE_STATE: rparam = -(pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE); break;
        default: return false;
        }
        if (lparam == rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_S64: {
        s64 lparam = pNodeL->getS64();
        s64 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL: rparam = -static_cast<s64>(pNodeR->getBool()); break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64: rparam = pNodeR->getS64(); break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64: rparam = static_cast<s64>(pNodeR->getF64()); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = pNodeR->getBitNo(); break;
        case rAIConditionTreeNode::VTYPE_STATE: rparam = -static_cast<s64>(pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE); break;
        default: return false;
        }
        if (lparam == rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_F32: {
        f32 lparam = pNodeL->getF32();
        f32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32: rparam = static_cast<f32>(pNodeR->getS32()); break;
        case rAIConditionTreeNode::VTYPE_S64: rparam = static_cast<f32>(pNodeR->getS64()); break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64: rparam = pNodeR->getF32(); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = static_cast<f32>(pNodeR->getBitNo()); break;
        default: return false;
        }
        if (lparam == rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_F64: {
        f64 lparam = pNodeL->getF64();
        f64 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32: rparam = static_cast<f64>(pNodeR->getS32()); break;
        case rAIConditionTreeNode::VTYPE_S64: rparam = static_cast<f64>(pNodeR->getS64()); break;
        case rAIConditionTreeNode::VTYPE_F32: rparam = pNodeR->getF32(); break;
        case rAIConditionTreeNode::VTYPE_F64: rparam = pNodeR->getF64(); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = static_cast<f64>(pNodeR->getBitNo()); break;
        default: return false;
        }
        if (lparam == rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_STRING: {
        MtString lparam = pNodeL->getString();
        if (pNodeR->getValueType() != rAIConditionTreeNode::VTYPE_STRING) { return false; }
        if (lparam.compare(pNodeR->getString()) == 0) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_BITNO: {
        s32 lparam = pNodeL->getBitNo();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL: rparam = -static_cast<s32>(pNodeR->getBool()); break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64: rparam = pNodeR->getS32(); break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64: rparam = static_cast<s32>(pNodeR->getF32()); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = pNodeR->getBitNo(); break;
        case rAIConditionTreeNode::VTYPE_STATE: rparam = -(pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE); break;
        default: return false;
        }
        if (lparam == rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_STATE: {
        s32 lparam = pNodeL->getState();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL: rparam = pNodeR->getBool(); break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64: rparam = pNodeR->getS32() != 0; break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = pNodeR->getBitNo() != 0; break;
        case rAIConditionTreeNode::VTYPE_STATE: rparam = pNodeR->getState(); break;
        default: return false;
        }
        if (lparam == rparam) { return true; }
        break;
    }
    default: break;
    }
    return false;
}

bool cAIConditionTree::OperationWorkNode::compareLess(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    if (pNodeL == nullptr || pNodeR == nullptr) {
        return false;
    }
    switch (pNodeL->getValueType()) {
    case rAIConditionTreeNode::VTYPE_S32: {
        s32 lparam = pNodeL->getS32();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS32();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s32>(pNodeR->getF32());
            break;
        case rAIConditionTreeNode::VTYPE_BITNO:
            rparam = pNodeR->getBitNo();
            break;
        default:
            return false;
        }
        if (lparam < rparam) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_S64: {
        s64 lparam = pNodeL->getS64();
        s64 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS64();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s64>(pNodeR->getF64());
            break;
        case rAIConditionTreeNode::VTYPE_BITNO:
            rparam = pNodeR->getBitNo();
            break;
        default:
            return false;
        }
        if (lparam < rparam) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_F32: {
        f32 lparam = pNodeL->getF32();
        f32 rparam = 0.0f;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = static_cast<f32>(pNodeR->getS32());
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = pNodeR->getF32();
            break;
        case rAIConditionTreeNode::VTYPE_BITNO:
            rparam = static_cast<f32>(pNodeR->getBitNo());
            break;
        default:
            return false;
        }
        if (lparam < rparam) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_F64: {
        f64 lparam = pNodeL->getF64();
        f64 rparam = 0.0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = static_cast<f64>(pNodeR->getS64());
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = pNodeR->getF64();
            break;
        case rAIConditionTreeNode::VTYPE_BITNO:
            rparam = static_cast<f64>(pNodeR->getBitNo());
            break;
        default:
            return false;
        }
        if (lparam < rparam) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_STRING: {
        MtString lparam(pNodeL->getString());
        if (pNodeR->getValueType() != rAIConditionTreeNode::VTYPE_STRING) {
            return false;
        }
        MtString rparam(pNodeL->getString());
        if (lparam < rparam) {
            return true;
        }
    }
    break;
    case rAIConditionTreeNode::VTYPE_BITNO: {
        s32 lparam = pNodeL->getBitNo();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS32();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s32>(pNodeR->getF32());
            break;
        case rAIConditionTreeNode::VTYPE_BITNO:
            rparam = pNodeR->getBitNo();
            break;
        default:
            return false;
        }
        if (lparam < rparam) {
            return true;
        }
        break;
    }
    default:
        break;
    }
    return false;
}

bool cAIConditionTree::OperationWorkNode::compareGreater(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    if (!pNodeL || !pNodeR) {
        return false;
    }
    switch (pNodeL->getValueType()) {
    case rAIConditionTreeNode::VTYPE_S32: {
        s32 lparam = pNodeL->getS32();
        s32 rparam;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64: rparam = pNodeR->getS32(); break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64: rparam = static_cast<s32>(pNodeR->getF32()); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = pNodeR->getBitNo(); break;
        default: return false;
        }
        if (lparam > rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_S64: {
        s64 lparam = pNodeL->getS64();
        s64 rparam;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64: rparam = pNodeR->getS64(); break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64: rparam = static_cast<s64>(pNodeR->getF64()); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = pNodeR->getBitNo(); break;
        default: return false;
        }
        if (lparam > rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_F32: {
        f32 lparam = pNodeL->getF32();
        f32 rparam;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64: rparam = static_cast<f32>(pNodeR->getS32()); break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64: rparam = pNodeR->getF32(); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = static_cast<f32>(pNodeR->getBitNo()); break;
        default: return false;
        }
        if (lparam > rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_F64: {
        f64 lparam = pNodeL->getF64();
        f64 rparam;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64: rparam = static_cast<f64>(pNodeR->getS64()); break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64: rparam = pNodeR->getF64(); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = static_cast<f64>(pNodeR->getBitNo()); break;
        default: return false;
        }
        if (lparam > rparam) { return true; }
        break;
    }
    case rAIConditionTreeNode::VTYPE_STRING: {
        MtString lparam = pNodeL->getString();
        MtString rparam = pNodeR->getString();
        if (pNodeR->getValueType() == rAIConditionTreeNode::VTYPE_STRING) {
            if (lparam.compare(rparam) <= 0) { break; }
            return true;
        }
        return false;
    }
    case rAIConditionTreeNode::VTYPE_BITNO: {
        s32 lparam = pNodeL->getBitNo();
        s32 rparam;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64: rparam = pNodeR->getS32(); break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64: rparam = static_cast<s32>(pNodeR->getF32()); break;
        case rAIConditionTreeNode::VTYPE_BITNO: rparam = pNodeR->getBitNo(); break;
        default: return false;
        }
        if (lparam > rparam) { return true; }
        break;
    }
    default: break;
    }
    return false;
}

bool cAIConditionTree::OperationWorkNode::compareBitOnAnd(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    if (pNodeL == nullptr || pNodeR == nullptr) {
        return false;
    }
    switch (pNodeL->getValueType()) {
    case rAIConditionTreeNode::VTYPE_S32:
    case rAIConditionTreeNode::VTYPE_BITNO: {
        s32 lparam = pNodeL->getS32();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? -1 : 0;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_BITNO:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS32();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s32>(pNodeR->getF32());
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE) ? -1 : 0;
            break;
        default:
            return false;
        }
        if ((lparam & rparam) == rparam) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_S64: {
        s64 lparam = pNodeL->getS64();
        s64 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? -1 : 0;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_BITNO:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS64();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s64>(pNodeR->getF64());
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE) ? -1 : 0;
            break;
        default:
            return false;
        }
        if ((lparam & rparam) == rparam) {
            return true;
        }
        break;
    }
    default:
        break;
    }
    return false;
}

bool cAIConditionTree::OperationWorkNode::compareBitOnOr(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    if (pNodeL == nullptr || pNodeR == nullptr) {
        return false;
    }
    switch (pNodeL->getValueType()) {
    case rAIConditionTreeNode::VTYPE_S32:
    case rAIConditionTreeNode::VTYPE_BITNO: {
        s32 lparam = pNodeL->getS32();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? -1 : 0;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_BITNO:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS32();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s32>(pNodeR->getF32());
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE) ? -1 : 0;
            break;
        default:
            return false;
        }
        if ((lparam & rparam) != 0) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_S64: {
        s64 lparam = pNodeL->getS64();
        s64 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? -1 : 0;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_BITNO:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS64();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s64>(pNodeR->getF64());
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE) ? -1 : 0;
            break;
        default:
            return false;
        }
        if ((lparam & rparam) != 0) {
            return true;
        }
        break;
    }
    default:
        break;
    }
    return false;
}

bool cAIConditionTree::OperationWorkNode::compareAnd(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    if (pNodeL == nullptr || pNodeR == nullptr) {
        return false;
    }
    switch (pNodeL->getValueType()) {
    case rAIConditionTreeNode::VTYPE_BOOL: {
        bool lparam = pNodeL->getBool();
        bool rparam = false;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool();
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = (pNodeR->getS32() != 0);
            break;
        case rAIConditionTreeNode::VTYPE_BITNO:
            rparam = (pNodeR->getBitNo() != 0);
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE);
            break;
        default:
            return false;
        }
        if (rparam && lparam) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_S32:
    case rAIConditionTreeNode::VTYPE_BITNO: {
        s32 lparam = pNodeL->getS32();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? -1 : 0;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_BITNO:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS32();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s32>(pNodeR->getF32());
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE) ? -1 : 0;
            break;
        default:
            return false;
        }
        if (lparam & rparam) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_S64: {
        s64 lparam = pNodeL->getS64();
        s64 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? -1 : 0;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_BITNO:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS64();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s64>(pNodeR->getF64());
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE) ? -1 : 0;
            break;
        default:
            return false;
        }
        if (lparam & rparam) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_STATE: {
        s32 lparam = pNodeL->getState();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? rAIConditionTreeNode::STATE_TRUE : rAIConditionTreeNode::STATE_FALSE;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = (pNodeR->getS32() != 0) ? rAIConditionTreeNode::STATE_TRUE : rAIConditionTreeNode::STATE_FALSE;
            break;
        case rAIConditionTreeNode::VTYPE_BITNO:
            rparam = (pNodeR->getBitNo() != 0) ? rAIConditionTreeNode::STATE_TRUE : rAIConditionTreeNode::STATE_FALSE;
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = pNodeR->getState();
            break;
        default:
            return false;
        }
        if (lparam == rAIConditionTreeNode::STATE_TRUE && rparam == rAIConditionTreeNode::STATE_TRUE) {
            return true;
        }
        break;
    }
    default:
        break;
    }
    return false;
}

bool cAIConditionTree::OperationWorkNode::compareOr(cAIConditionTreeNode* pNodeL, cAIConditionTreeNode* pNodeR) {
    if (pNodeL == nullptr || pNodeR == nullptr) {
        return false;
    }
    switch (pNodeL->getValueType()) {
    case rAIConditionTreeNode::VTYPE_S32:
    case rAIConditionTreeNode::VTYPE_BITNO: {
        s32 lparam = pNodeL->getS32();
        s32 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? -1 : 0;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_BITNO:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS32();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s32>(pNodeR->getF32());
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE) ? -1 : 0;
            break;
        default:
            return false;
        }
        if (lparam | rparam) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_BOOL: {
        bool lparam = pNodeL->getBool();
        bool rparam = false;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool();
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = (pNodeR->getS32() != 0);
            break;
        case rAIConditionTreeNode::VTYPE_BITNO:
            rparam = (pNodeR->getBitNo() != 0);
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE);
            break;
        default:
            return false;
        }
        if (!lparam) {
            if (!rparam) {
                break;
            }
        }
        return true;
    }
    case rAIConditionTreeNode::VTYPE_STATE: {
        s32 lparam = pNodeL->getState();
        s32 rparam = rAIConditionTreeNode::STATE_FALSE;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? rAIConditionTreeNode::STATE_TRUE : rAIConditionTreeNode::STATE_FALSE;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
            rparam = (pNodeR->getS32() != 0) ? rAIConditionTreeNode::STATE_TRUE : rAIConditionTreeNode::STATE_FALSE;
            break;
        case rAIConditionTreeNode::VTYPE_BITNO:
            rparam = (pNodeR->getBitNo() != 0) ? rAIConditionTreeNode::STATE_TRUE : rAIConditionTreeNode::STATE_FALSE;
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = pNodeR->getState();
            break;
        default:
            return false;
        }
        if (lparam == rAIConditionTreeNode::STATE_TRUE || rparam == rAIConditionTreeNode::STATE_TRUE) {
            return true;
        }
        break;
    }
    case rAIConditionTreeNode::VTYPE_S64: {
        s64 lparam = pNodeL->getS64();
        s64 rparam = 0;
        switch (pNodeR->getValueType()) {
        case rAIConditionTreeNode::VTYPE_BOOL:
            rparam = pNodeR->getBool() ? -1 : 0;
            break;
        case rAIConditionTreeNode::VTYPE_S32:
        case rAIConditionTreeNode::VTYPE_BITNO:
        case rAIConditionTreeNode::VTYPE_S64:
            rparam = pNodeR->getS64();
            break;
        case rAIConditionTreeNode::VTYPE_F32:
        case rAIConditionTreeNode::VTYPE_F64:
            rparam = static_cast<s64>(pNodeR->getF64());
            break;
        case rAIConditionTreeNode::VTYPE_STATE:
            rparam = (pNodeR->getState() == rAIConditionTreeNode::STATE_TRUE) ? -1 : 0;
            break;
        default:
            return false;
        }
        if (lparam | rparam) {
            return true;
        }
        break;
    }
    default:
        break;
    }
    return false;
}

MtObject* cAIConditionTree::ConstWorkNode::MyDTI::newInstance() const {
    return new (16u) cAIConditionTree::ConstWorkNode;
}

MtObject* cAIConditionTree::ConstEnumWorkNode::MyDTI::newInstance() const {
    return new (16u) cAIConditionTree::ConstEnumWorkNode;
}

void cAIConditionTree::ConstEnumWorkNode::setup() {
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

MtObject* cAIConditionTree::VariableWorkNode::MyDTI::newInstance() const {
    return new (16u) VariableWorkNode;
}

void cAIConditionTree::VariableWorkNode::setup() {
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

bool cAIConditionTree::VariableWorkNode::operate(cAIConditionTree* pOwner) {
    if (mpChildList) {
        for (u32 i = 0; i < mChildNum; i++) {
            if (mpChildList[i] && !mpChildList[i]->operate(pOwner)) {
                return false;
            }
        }
    }
    rAIConditionTree::VariableNode* pRes = static_cast<rAIConditionTree::VariableNode*>(mpResource);
    if (!mHasProperty) {
        if (!getVariableProperty(mProperty, pRes->mVariable, pOwner)) {
            return false;
        }
        mHasProperty = true;
    }
    if (mProperty.isArray()) {
        u32 index = pRes->mIndex;
        if (pRes->mUseEnumIndex) {
            index = mIndexFromEnum;
        }
        if (pRes->mIsDynamicIndex) {
            MtProperty indexProp;
            indexProp.setName("");
            if (!getVariableProperty(indexProp, pRes->mIndexVariable, pOwner)) {
                return false;
            }
            switch (indexProp.getType()) {
            case MtProperty::TYPE_U8: case MtProperty::TYPE_U16: case MtProperty::TYPE_U32:
            case MtProperty::TYPE_S8: case MtProperty::TYPE_S16: case MtProperty::TYPE_S32:
                index = indexProp.getInteger();
                break;
            case MtProperty::TYPE_U64: case MtProperty::TYPE_S64:
                index = indexProp.getS64();
                break;
            case MtProperty::TYPE_F32:
                index = static_cast<s32>(indexProp.getFloat());
                break;
            case MtProperty::TYPE_F64:
                index = static_cast<s32>(indexProp.getF64());
                break;
            default:
                return false;
            }
        }
        if (index >= mProperty.getCount()) {
            return false;
        }
        mProperty.setIndex(index);
    } else {
        mProperty.setIndex(0);
    }
    switch (mProperty.getType()) {
    case MtProperty::TYPE_BOOL:
        mValueType = rAIConditionTreeNode::VTYPE_BOOL;
        mBoolean = mProperty.getBool();
        break;
    case MtProperty::TYPE_U8: case MtProperty::TYPE_U16: case MtProperty::TYPE_U32:
    case MtProperty::TYPE_S8: case MtProperty::TYPE_S16: case MtProperty::TYPE_S32:
        mValueType = rAIConditionTreeNode::VTYPE_S32;
        mS32 = mProperty.getInteger();
        break;
    case MtProperty::TYPE_U64: case MtProperty::TYPE_S64:
        mValueType = rAIConditionTreeNode::VTYPE_S64;
        mS64 = mProperty.getS64();
        break;
    case MtProperty::TYPE_F32:
        mValueType = rAIConditionTreeNode::VTYPE_F32;
        mF32 = mProperty.getFloat();
        break;
    case MtProperty::TYPE_F64:
        mValueType = rAIConditionTreeNode::VTYPE_F64;
        mF64 = mProperty.getF64();
        break;
    case MtProperty::TYPE_STRING:
        mValueType = rAIConditionTreeNode::VTYPE_STRING;
        mString = mProperty.getString();
        break;
    default:
        mValueType = rAIConditionTreeNode::VTYPE_UNDEFINED;
        break;
    }
    return true;
}

bool cAIConditionTree::VariableWorkNode::getVariableProperty(MtProperty& prop, const rAIConditionTree::VariableNode::VariableInfo& val, cAIConditionTree* pOwner) {
    if (val.mIsSingletonOwner) {
        if (cAISvUserProcess::getInstance(nullptr) == nullptr) {
            return false;
        }
        cAISvUserProcess::UserObjectInfo* pInfo = cAISvUserProcess::getInstance(nullptr)->searchUserObjectInfo(val.mOwnerName.ptr());
        if (pInfo == nullptr) {
            return false;
        }
        if (!pInfo->isSingleton()) {
            return false;
        }
        MtProperty* pp = pInfo->getObjectProperty().find(val.mPropertyName.ptr());
        if (pp != nullptr) {
            prop = *pp;
        }
    } else {
        MtProperty* pp = pOwner->getReferenceObjectProperty().find(val.mPropertyName.ptr());
        if (pp != nullptr) {
            prop = *pp;
        }
    }
    return true;
}

s32 cAIConditionTree::VariableWorkNode::getS32() {
    rAIConditionTree::VariableNode* pRes = static_cast<rAIConditionTree::VariableNode*>(mpResource);
    return pRes->mIsBitNo ? 1 << mS32 : mS32;
}

s64 cAIConditionTree::VariableWorkNode::getS64() {
    rAIConditionTree::VariableNode* pRes = static_cast<rAIConditionTree::VariableNode*>(mpResource);
    if (!pRes->mIsBitNo) {
        return mS64;
    } else {
        return static_cast<s64>(1ul << static_cast<unsigned long>(static_cast<unsigned char>(mS64) & 63));
    }
}

const MtDTI& cAIConditionTreeNode::getDTI() const {
    return cAIConditionTreeNode::DTI;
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

const MtDTI& cAIConditionTree::OperationWorkNode::getDTI() const {
    return cAIConditionTree::OperationWorkNode::DTI;
}

rAIConditionTreeNode::VALUE_TYPE cAIConditionTree::OperationWorkNode::getValueType() {
    return rAIConditionTreeNode::VTYPE_STATE;
}

s32 cAIConditionTree::OperationWorkNode::getState() {
    return static_cast<s32>(mResult);
}

const MtDTI& cAIConditionTree::ConstEnumWorkNode::getDTI() const {
    return cAIConditionTree::ConstEnumWorkNode::DTI;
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

const MtDTI& cAIConditionTree::VariableWorkNode::getDTI() const {
    return cAIConditionTree::VariableWorkNode::DTI;
}

rAIConditionTreeNode::VALUE_TYPE cAIConditionTree::VariableWorkNode::getValueType() {
    return mValueType;
}

bool cAIConditionTree::VariableWorkNode::getBool() {
    return mBoolean;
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

MT_CTSTR cAIConditionTree::VariableWorkNode::getString() {
    return mString.ptr();
}

s32 cAIConditionTree::VariableWorkNode::getState() {
    return mS32;
}

const MtDTI& cAIConditionTree::getDTI() const {
    return cAIConditionTree::DTI;
}

const MtDTI& cAIConditionTree::ConstWorkNode::getDTI() const {
    return cAIConditionTree::ConstWorkNode::DTI;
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

const MtDTI& cAIConditionTree::TreeInfo::getDTI() const {
    return cAIConditionTree::TreeInfo::DTI;
}

inline cAIConditionTreeNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTreeNode::MyDTI cAIConditionTreeNode::DTI("cAIConditionTreeNode", &::cAIObject::DTI, 32ul, 0u, 0u);

inline cAIConditionTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::MyDTI cAIConditionTree::DTI("cAIConditionTree", &::cAIObject::DTI, 112ul, 0u, 0u);

inline cAIConditionTree::TreeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::TreeInfo::MyDTI cAIConditionTree::TreeInfo::DTI("cAIConditionTree::TreeInfo", &::cAIObject::DTI, 40ul, 0u, 0u);

inline cAIConditionTree::OperationWorkNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::OperationWorkNode::MyDTI cAIConditionTree::OperationWorkNode::DTI("cAIConditionTree::OperationWorkNode", &::cAIConditionTreeNode::DTI, 40ul, 0u, 0u);

inline cAIConditionTree::ConstWorkNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::ConstWorkNode::MyDTI cAIConditionTree::ConstWorkNode::DTI("cAIConditionTree::ConstWorkNode", &::cAIConditionTreeNode::DTI, 32ul, 0u, 0u);

inline cAIConditionTree::ConstEnumWorkNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::ConstEnumWorkNode::MyDTI cAIConditionTree::ConstEnumWorkNode::DTI("cAIConditionTree::ConstEnumWorkNode", &::cAIConditionTreeNode::DTI, 40ul, 0u, 0u);

inline cAIConditionTree::VariableWorkNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIConditionTree::VariableWorkNode::MyDTI cAIConditionTree::VariableWorkNode::DTI("cAIConditionTree::VariableWorkNode", &::cAIConditionTreeNode::DTI, 192ul, 0u, 0u);

inline void* cAIConditionTree::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAIConditionTree::DTI)->memAlloc(sz, align, ::cAIConditionTree::DTI.getID());
}

inline cAIConditionTree::TreeInfo* cAIConditionTree::searchTree(u32 id) {
    for (u32 i = 0; i < mTreeNum; i++) {
        if (mTreeList[i].mName.mId == id) {
            return &mTreeList[i];
        }
    }
    return nullptr;
}

inline void* cAIConditionTree::ConstEnumWorkNode::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAIConditionTree::ConstEnumWorkNode::DTI.::MtDTI::getID());
}

inline void* cAIConditionTree::ConstWorkNode::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAIConditionTree::ConstWorkNode::DTI.::MtDTI::getID());
}

inline void* cAIConditionTree::OperationWorkNode::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAIConditionTree::OperationWorkNode::DTI.::MtDTI::getID());
}

inline void cAIConditionTree::TreeInfo::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAIConditionTree::TreeInfo::DTI)->memFree(p_addr);
}

inline void* cAIConditionTree::TreeInfo::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAIConditionTree::TreeInfo::DTI.::MtDTI::getID());
}

inline void* cAIConditionTree::VariableWorkNode::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAIConditionTree::VariableWorkNode::DTI.getID());
}

inline void cAIConditionTreeNode::destroyChildList() {
    // unproven
    if (mpChildList != nullptr) {
        for (u32 i = 0; i < mChildNum; i++) {
            if (mpChildList != nullptr && mpChildList[i] != nullptr) {
                delete mpChildList[i];
                mpChildList[i] = nullptr;
            }
        }
        getAllocator()->memFree(mpChildList);
    }
    mChildNum = 0;
    mpChildList = nullptr;
}

inline bool cAIConditionTreeNode::operateChild(cAIConditionTree* pOwner) {
    if (mpChildList != nullptr) {
        for (u32 i = 0; i < mChildNum; i++) {
            if (mpChildList[i] != nullptr) {
                if (!mpChildList[i]->operate(pOwner)) {
                    return false;
                }
            }
        }
    }
    return true;
}

