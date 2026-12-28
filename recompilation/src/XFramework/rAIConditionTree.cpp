// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rAIConditionTree.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtString.h"
#include "cAIConditionTree.h"
#include "cAIObject.h"
#include "cResource.h"
#include "nAI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cAIDEnum::MyDTI::newInstance() const {
    return new (16u) cAIDEnum;
}

void cAIDEnum::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mElementName", &mElementName, 8192u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
}

MtObject* rAIConditionTreeNode::MyDTI::newInstance() const {
    return new (16u) rAIConditionTreeNode;
}

rAIConditionTree::StateNode::~StateNode() {
    DDON_STUB("rAIConditionTree::StateNode::~StateNode")
    /* stub */
}

rAIConditionTree::ConstF64Node::~ConstF64Node() {
    DDON_STUB("rAIConditionTree::ConstF64Node::~ConstF64Node")
    /* stub */
}

rAIConditionTree::ConstEnumNode::~ConstEnumNode() {
    DDON_STUB("rAIConditionTree::ConstEnumNode::~ConstEnumNode")
    /* stub */
}

rAIConditionTreeNode::~rAIConditionTreeNode() {
    // Approximate from the ELF
    if (mpChildList != nullptr) {
        if (mChildNum != 0) {
            u32 v0_0 = mChildNum;
            rAIConditionTreeNode* * v0_1 = mpChildList;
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
        MtMemoryAllocator::getAllocator(rAIConditionTreeNode::DTI)->memFree(static_cast<void*>(mpChildList));
    }
    mChildNum = 0;
    mpChildList = nullptr;
}

void rAIConditionTreeNode::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
}

rAIConditionTreeNode* rAIConditionTreeNode::getChild(u32 index) {
    if (index < mChildNum) {
        return mpChildList[index];
    } else {
        return nullptr;
    }
}

void rAIConditionTreeNode::setChild(rAIConditionTreeNode* pNode, u32 index) {
    if (index < mChildNum) {
        mpChildList[index] = pNode;
    }
}

static auto ddon_emit_0x01bd92d0 __attribute__((used)) = &rAIConditionTreeNode::getChildNum;

static auto ddon_emit_0x01bd92e0 __attribute__((used)) = &rAIConditionTreeNode::setChildNum;

const MtDTI& rAIConditionTreeNode::getWorkNodeClassDTI() const {
    return cAIConditionTreeNode::DTI;
}

bool rAIConditionTreeNode::createChildList(u32 num) {
    destroyChildList();
    if (num != 0) {
        mpChildList = static_cast<rAIConditionTreeNode**>(getAllocator()->memAlloc(sizeof(rAIConditionTreeNode*) * num, 16u));
        if (mpChildList == nullptr) {
            return false;
        }
        mChildNum = num;
        memset(mpChildList, 0, sizeof(rAIConditionTreeNode*) * num);
    }
    return true;
}

void rAIConditionTreeNode::copy(rAIConditionTreeNode* pNode) {
    if (!createChildList(pNode->mChildNum)) {
        return;
    }
    for (u32 i = 0; i < pNode->mChildNum; i++) {
        rAIConditionTreeNode* pChildNode = pNode->mpChildList[i];
        rAIConditionTreeNode* pDestChildNode = nullptr;
        if (pChildNode != nullptr) {
            pDestChildNode = static_cast<rAIConditionTreeNode*>(pChildNode->getDTI().newInstance());
            if (pDestChildNode == nullptr) {
                return;
            }
            pDestChildNode->copy(pChildNode);
        }
        setChild(pDestChildNode, i);
    }
}

bool rAIConditionTreeNode::openEdit() {
    return true;
}

bool rAIConditionTreeNode::closeEdit() {
    return true;
}

MtObject* rAIConditionTree::MyDTI::newInstance() const {
    return new (16u) rAIConditionTree;
}

rAIConditionTree::~rAIConditionTree() {
    destroyTreeList();
}

bool rAIConditionTree::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeBinary(in, static_cast<u16>(2), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr;
}

void rAIConditionTree::clear() {
    destroyTreeList();
}

void rAIConditionTree::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpTreeList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTree::getTree), reinterpret_cast<MT_MFUNC>(&::rAIConditionTree::setTree), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTree::getTreeNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTree::setTreeNum));
}

rAIConditionTree::TreeInfo* rAIConditionTree::getTree(u32 index) {
    if (index < mTreeNum) {
        return mpTreeList[index];
    } else {
        return nullptr;
    }
}

void rAIConditionTree::setTree(rAIConditionTree::TreeInfo* pTree, u32 index) {
    if (index < mTreeNum) {
        mpTreeList[index] = pTree;
    }
}

static auto ddon_emit_0x01bd9300 __attribute__((used)) = &rAIConditionTree::getTreeNum;

static auto ddon_emit_0x01bd9310 __attribute__((used)) = &rAIConditionTree::setTreeNum;

bool rAIConditionTree::createTreeList(u32 num) {
    destroyTreeList();
    if (num != 0) {
        mpTreeList = static_cast<TreeInfo**>(getAllocator()->memAlloc(sizeof(TreeInfo*) * num, 16u));
        if (mpTreeList == nullptr) {
            return false;
        }
        mTreeNum = num;
        memset(mpTreeList, 0, sizeof(TreeInfo*) * num);
    }
    return true;
}

__attribute__((weak)) void rAIConditionTree::copy(rAIConditionTree* pResource) {
    DDON_STUB("rAIConditionTree::copy")
    /* stub */
}

void rAIConditionTree::move(rAIConditionTree* pResource) {
    destroyTreeList();
    if (!createTreeList(pResource->getTreeNum())) {
        return;
    }
    for (u32 i = 0; i < pResource->getTreeNum(); i++) {
        TreeInfo* pSrc = pResource->getTree(i);
        setTree(pSrc, i);
        pResource->setTree(nullptr, i);
    }
    pResource->destroyTreeList();
}

inline rAIConditionTreeNode::rAIConditionTreeNode() {
    mChildNum = 0;
    mpChildList = nullptr;
    mpParent = nullptr;
}

inline rAIConditionTree::OperationNode::OperationNode() {
    mOperator = 0;
}

MtObject* rAIConditionTree::OperationNode::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(rAIConditionTree::OperationNode::DTI)->memAlloc(sizeof(rAIConditionTree::OperationNode), 16u, rAIConditionTree::OperationNode::DTI.getID())) rAIConditionTree::OperationNode;
}

const MtDTI& rAIConditionTree::OperationNode::getWorkNodeClassDTI() const {
    return cAIConditionTree::OperationWorkNode::DTI;
}

void rAIConditionTree::OperationNode::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
    s << MtProperty(static_cast<MtObject*>(this), "mOperator", &mOperator, 0u, 0u);
}

void rAIConditionTree::OperationNode::copy(rAIConditionTreeNode* pNode) {
    rAIConditionTreeNode::copy(pNode);
    OperationNode* pOpe = static_cast<OperationNode*>(pNode);
    mOperator = pOpe->mOperator;
}

MtObject* rAIConditionTree::StateNode::MyDTI::newInstance() const {
    return new (16u) StateNode(1);
}

const MtDTI& rAIConditionTree::StateNode::getWorkNodeClassDTI() const {
    return cAIConditionTree::ConstWorkNode::DTI;
}

void rAIConditionTree::StateNode::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
    s << MtProperty(static_cast<MtObject*>(this), "mState", &mState, 0u, 0u);
}

void rAIConditionTree::StateNode::copy(rAIConditionTreeNode* pNode) {
    rAIConditionTreeNode::copy(pNode);
    StateNode* pState = static_cast<StateNode*>(pNode);
    mState = pState->mState;
}

inline rAIConditionTree::VariableNode::VariableNode() {
    mIsBitNo = false;
    mIsArray = false;
    mIsDynamicIndex = false;
    mIndex = 0;
    mUseEnumIndex = false;
    mpOwnerInstance = nullptr;
}

MtObject* rAIConditionTree::VariableNode::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(rAIConditionTree::VariableNode::DTI)->memAlloc(sizeof(rAIConditionTree::VariableNode), 16u, rAIConditionTree::VariableNode::DTI.getID())) rAIConditionTree::VariableNode;
}

MtObject* rAIConditionTree::VariableNode::VariableInfo::MyDTI::newInstance() const {
    return new (16u) rAIConditionTree::VariableNode::VariableInfo;
}

rAIConditionTree::VariableNode::~VariableNode() {
}

const MtDTI& rAIConditionTree::VariableNode::getWorkNodeClassDTI() const {
    return cAIConditionTree::VariableWorkNode::DTI;
}

void rAIConditionTree::VariableNode::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
    s << MtProperty(static_cast<MtObject*>(this), "mVariable", static_cast<MtObject*>(&mVariable), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsBitNo", &mIsBitNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsArray", &mIsArray, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsDynamicIndex", &mIsDynamicIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndexVariable", static_cast<MtObject*>(&mIndexVariable), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseEnumIndex", &mUseEnumIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIndexEnum", static_cast<MtObject*>(&mIndexEnum), 0u, 0u);
}

void rAIConditionTree::VariableNode::copy(rAIConditionTreeNode* pNode) {
    rAIConditionTreeNode::copy(pNode);
    VariableNode* pVar = static_cast<VariableNode*>(pNode);
    mVariable = pVar->mVariable;
    mIsBitNo = pVar->mIsBitNo;
    mIsArray = pVar->mIsArray;
    mIsDynamicIndex = pVar->mIsDynamicIndex;
    mIndex = pVar->mIndex;
    mIndexVariable = pVar->mIndexVariable;
    mUseEnumIndex = pVar->mUseEnumIndex;
    mIndexEnum = pVar->mIndexEnum;
}

MtUI* rAIConditionTree::VariableNode::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

bool rAIConditionTree::VariableNode::openEdit() {
    return true;
}

bool rAIConditionTree::VariableNode::closeEdit() {
    return true;
}

MtObject* rAIConditionTree::ConstS32Node::MyDTI::newInstance() const {
    return new (16u) rAIConditionTree::ConstS32Node;
}

const MtDTI& rAIConditionTree::ConstS32Node::getWorkNodeClassDTI() const {
    return cAIConditionTree::ConstWorkNode::DTI;
}

MtUI* rAIConditionTree::ConstS32Node::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

void rAIConditionTree::ConstS32Node::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsBitNo", &mIsBitNo, 0u, 0u);
}

void rAIConditionTree::ConstS32Node::copy(rAIConditionTreeNode* pNode) {
    rAIConditionTreeNode::copy(pNode);
    ConstS32Node* pConst = static_cast<ConstS32Node*>(pNode);
    mValue = pConst->mValue;
    mIsBitNo = pConst->mIsBitNo;
}

MtObject* rAIConditionTree::ConstS64Node::MyDTI::newInstance() const {
    return new (16u) rAIConditionTree::ConstS64Node;
}

const MtDTI& rAIConditionTree::ConstS64Node::getWorkNodeClassDTI() const {
    return cAIConditionTree::ConstWorkNode::DTI;
}

MtUI* rAIConditionTree::ConstS64Node::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

void rAIConditionTree::ConstS64Node::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsBitNo", &mIsBitNo, 0u, 0u);
}

void rAIConditionTree::ConstS64Node::copy(rAIConditionTreeNode* pNode) {
    rAIConditionTreeNode::copy(pNode);
    ConstS64Node* pConst = static_cast<ConstS64Node*>(pNode);
    mValue = pConst->mValue;
    mIsBitNo = pConst->mIsBitNo;
}

inline rAIConditionTree::ConstF32Node::ConstF32Node() {
    mValue = 0.0f;
}

MtObject* rAIConditionTree::ConstF32Node::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(rAIConditionTree::ConstF32Node::DTI)->memAlloc(sizeof(rAIConditionTree::ConstF32Node), 16u, rAIConditionTree::ConstF32Node::DTI.getID())) rAIConditionTree::ConstF32Node;
}

const MtDTI& rAIConditionTree::ConstF32Node::getWorkNodeClassDTI() const {
    return cAIConditionTree::ConstWorkNode::DTI;
}

void rAIConditionTree::ConstF32Node::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

void rAIConditionTree::ConstF32Node::copy(rAIConditionTreeNode* pNode) {
    rAIConditionTreeNode::copy(pNode);
    ConstF32Node* pConst = static_cast<ConstF32Node*>(pNode);
    mValue = pConst->mValue;
}

MtObject* rAIConditionTree::ConstF64Node::MyDTI::newInstance() const {
    return new (16u) rAIConditionTree::ConstF64Node;
}

const MtDTI& rAIConditionTree::ConstF64Node::getWorkNodeClassDTI() const {
    return cAIConditionTree::ConstWorkNode::DTI;
}

void rAIConditionTree::ConstF64Node::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

void rAIConditionTree::ConstF64Node::copy(rAIConditionTreeNode* pNode) {
    rAIConditionTreeNode::copy(pNode);
    ConstF64Node* pConst = static_cast<ConstF64Node*>(pNode);
    mValue = pConst->mValue;
}

MtObject* rAIConditionTree::ConstStringNode::MyDTI::newInstance() const {
    return new (16u) rAIConditionTree::ConstStringNode;
}

const MtDTI& rAIConditionTree::ConstStringNode::getWorkNodeClassDTI() const {
    return cAIConditionTree::ConstWorkNode::DTI;
}

void rAIConditionTree::ConstStringNode::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

void rAIConditionTree::ConstStringNode::copy(rAIConditionTreeNode* pNode) {
    rAIConditionTreeNode::copy(pNode);
    ConstStringNode* pConst = static_cast<ConstStringNode*>(pNode);
    mValue = pConst->mValue;
}

MtObject* rAIConditionTree::ConstEnumNode::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(ConstEnumNode::DTI)->memAlloc(sizeof(ConstEnumNode), 16u, ConstEnumNode::DTI.getID())) ConstEnumNode;
}

const MtDTI& rAIConditionTree::ConstEnumNode::getWorkNodeClassDTI() const {
    return cAIConditionTree::ConstEnumWorkNode::DTI;
}

MtUI* rAIConditionTree::ConstEnumNode::createUI(MtProperty& prop) {
    return this->cAIResource::createUI(prop);
}

void rAIConditionTree::ConstEnumNode::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpChildList", reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChild), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChild), 160u, reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::getChildNum), reinterpret_cast<MT_MFUNC>(&::rAIConditionTreeNode::setChildNum));
    s << MtProperty(static_cast<MtObject*>(this), "mValue", static_cast<MtObject*>(&mValue), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsBitNo", &mIsBitNo, 0u, 0u);
}

void rAIConditionTree::ConstEnumNode::copy(rAIConditionTreeNode* pNode) {
    rAIConditionTreeNode::copy(pNode);
    ConstEnumNode* pConst = static_cast<ConstEnumNode*>(pNode);
    mValue = pConst->mValue;
    mIsBitNo = pConst->mIsBitNo;
}

bool rAIConditionTree::ConstEnumNode::openEdit() {
    return true;
}

bool rAIConditionTree::ConstEnumNode::closeEdit() {
    return true;
}

inline rAIConditionTree::TreeInfo::TreeInfo() {
    mpRootNode = nullptr;
}

MtObject* rAIConditionTree::TreeInfo::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(rAIConditionTree::TreeInfo::DTI)->memAlloc(sizeof(rAIConditionTree::TreeInfo), 16u, rAIConditionTree::TreeInfo::DTI.getID())) rAIConditionTree::TreeInfo;
}

const MtDTI& cAIDEnum::getDTI() const {
    return cAIDEnum::DTI;
}

const MtDTI& rAIConditionTreeNode::getDTI() const {
    return rAIConditionTreeNode::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTreeNode::getValueType() {
    return VTYPE_UNDEFINED;
}

bool rAIConditionTreeNode::getBool() {
    return false;
}

s32 rAIConditionTreeNode::getS32() {
    return 0;
}

s64 rAIConditionTreeNode::getS64() {
    return 0;
}

f32 rAIConditionTreeNode::getF32() {
    return 0.0f;
}

f64 rAIConditionTreeNode::getF64() {
    return 0.0;
}

s32 rAIConditionTreeNode::getBitNo() {
    return 0;
}

MT_CTSTR rAIConditionTreeNode::getString() {
    return nullptr;
}

s32 rAIConditionTreeNode::getState() {
    return 0;
}

MT_CTSTR rAIConditionTreeNode::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Component";
}

const MtDTI& rAIConditionTree::OperationNode::getDTI() const {
    return rAIConditionTree::OperationNode::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTree::OperationNode::getValueType() {
    return VTYPE_STATE;
}

MT_CTSTR rAIConditionTree::OperationNode::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Expression";
}

const MtDTI& rAIConditionTree::StateNode::getDTI() const {
    return rAIConditionTree::StateNode::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTree::StateNode::getValueType() {
    return VTYPE_STATE;
}

s32 rAIConditionTree::StateNode::getState() {
    return mState;
}

MT_CTSTR rAIConditionTree::StateNode::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Parameter";
}

const MtDTI& rAIConditionTree::VariableNode::getDTI() const {
    return rAIConditionTree::VariableNode::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTree::VariableNode::getValueType() {
    return VTYPE_UNDEFINED;
}

MT_CTSTR rAIConditionTree::VariableNode::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Parameter";
}

void rAIConditionTree::VariableNode::createEditProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Variable", &mVariable.mPropertyName, 1u, 0u);
    if (mIsArray) {
        if (!mIsDynamicIndex) {
            s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 0u, 0u);
        } else {
            s << MtProperty(static_cast<MtObject*>(this), "Index Variable", &mIndexVariable.mPropertyName, 1u, 0u);
        }
    }
    s << MtProperty(static_cast<MtObject*>(this), "mIsBitNo", &mIsBitNo, 0u, 0u);
}

const MtDTI& rAIConditionTree::ConstS32Node::getDTI() const {
    return rAIConditionTree::ConstS32Node::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTree::ConstS32Node::getValueType() {
    if (!mIsBitNo) {
        return VTYPE_S32;
    } else {
        return VTYPE_BITNO;
    }
}

s32 rAIConditionTree::ConstS32Node::getS32() {
    if (mIsBitNo) {
        return 1 << mValue;
    }
    return mValue;
}

s64 rAIConditionTree::ConstS32Node::getS64() {
    if (mIsBitNo) {
        return static_cast<s64>(1ul << static_cast<unsigned long>(static_cast<unsigned char>(mValue) & 63));
    } else {
        return mValue;
    }
}

s32 rAIConditionTree::ConstS32Node::getBitNo() {
    return mValue;
}

MT_CTSTR rAIConditionTree::ConstS32Node::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Parameter";
}

void rAIConditionTree::ConstS32Node::createEditProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

const MtDTI& rAIConditionTree::ConstS64Node::getDTI() const {
    return rAIConditionTree::ConstS64Node::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTree::ConstS64Node::getValueType() {
    if (!mIsBitNo) {
        return VTYPE_S64;
    } else {
        return VTYPE_BITNO;
    }
}

s32 rAIConditionTree::ConstS64Node::getS32() {
    if (mIsBitNo) {
        return 1 << mValue;
    }
    return static_cast<s32>(mValue);
}

s64 rAIConditionTree::ConstS64Node::getS64() {
    if (mIsBitNo) {
        return static_cast<s64>(1ul << static_cast<unsigned long>(static_cast<unsigned char>(mValue) & 63));
    } else {
        return mValue;
    }
}

s32 rAIConditionTree::ConstS64Node::getBitNo() {
    return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 64));
}

MT_CTSTR rAIConditionTree::ConstS64Node::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Parameter";
}

void rAIConditionTree::ConstS64Node::createEditProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

const MtDTI& rAIConditionTree::ConstF32Node::getDTI() const {
    return rAIConditionTree::ConstF32Node::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTree::ConstF32Node::getValueType() {
    return VTYPE_F32;
}

f32 rAIConditionTree::ConstF32Node::getF32() {
    return mValue;
}

f64 rAIConditionTree::ConstF32Node::getF64() {
    return static_cast<double>(mValue);
}

MT_CTSTR rAIConditionTree::ConstF32Node::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Parameter";
}

void rAIConditionTree::ConstF32Node::createEditProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

const MtDTI& rAIConditionTree::ConstF64Node::getDTI() const {
    return rAIConditionTree::ConstF64Node::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTree::ConstF64Node::getValueType() {
    return VTYPE_F64;
}

f32 rAIConditionTree::ConstF64Node::getF32() {
    return static_cast<float>(mValue);
}

f64 rAIConditionTree::ConstF64Node::getF64() {
    return mValue;
}

MT_CTSTR rAIConditionTree::ConstF64Node::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Parameter";
}

void rAIConditionTree::ConstF64Node::createEditProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

const MtDTI& rAIConditionTree::ConstStringNode::getDTI() const {
    return rAIConditionTree::ConstStringNode::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTree::ConstStringNode::getValueType() {
    return VTYPE_STRING;
}

MT_CTSTR rAIConditionTree::ConstStringNode::getString() {
    return mValue.ptr();
}

MT_CTSTR rAIConditionTree::ConstStringNode::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Parameter";
}

void rAIConditionTree::ConstStringNode::createEditProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

const MtDTI& rAIConditionTree::ConstEnumNode::getDTI() const {
    return rAIConditionTree::ConstEnumNode::DTI;
}

rAIConditionTreeNode::VALUE_TYPE rAIConditionTree::ConstEnumNode::getValueType() {
    if (!mIsBitNo) {
        return VTYPE_S32;
    } else {
        return VTYPE_BITNO;
    }
}

s32 rAIConditionTree::ConstEnumNode::getS32() {
    if (mIsBitNo) {
        return 1 << mValue.mValue;
    }
    return mValue.mValue;
}

s32 rAIConditionTree::ConstEnumNode::getBitNo() {
    return mValue.mValue;
}

MT_CTSTR rAIConditionTree::ConstEnumNode::getUIClassName() const {
    return "cAIConditionTreeExpressionFormBase::Parameter";
}

void rAIConditionTree::ConstEnumNode::createEditProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mValue", static_cast<MtObject*>(&mValue), 0u, 0u);
}

const MtDTI& rAIConditionTree::getDTI() const {
    return rAIConditionTree::DTI;
}

MT_CTSTR rAIConditionTree::getExt() const {
    return "cdt";
}

void rAIConditionTree::VariableNode::VariableInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPropertyName", &mPropertyName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOwnerName", &mOwnerName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSingletonOwner", &mIsSingletonOwner, 0u, 0u);
}

const MtDTI& rAIConditionTree::VariableNode::VariableInfo::getDTI() const {
    return rAIConditionTree::VariableNode::VariableInfo::DTI;
}

void rAIConditionTree::TreeInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mName", static_cast<MtObject*>(&mName), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRootNode", reinterpret_cast<MtObject* *>(&mpRootNode), 0u, 0u);
}

const MtDTI& rAIConditionTree::TreeInfo::getDTI() const {
    return rAIConditionTree::TreeInfo::DTI;
}

inline cAIDEnum::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIDEnum::MyDTI cAIDEnum::DTI("cAIDEnum", &::cAIObject::DTI, 24ul, 0u, 0u);

inline rAIConditionTreeNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTreeNode::MyDTI rAIConditionTreeNode::DTI("rAIConditionTreeNode", &::cAIResource::DTI, 64ul, 0u, 0u);

inline rAIConditionTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::MyDTI rAIConditionTree::DTI("rAIConditionTree", &::cResource::DTI, 128ul, 0u, 0u);

inline rAIConditionTree::OperationNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::OperationNode::MyDTI rAIConditionTree::OperationNode::DTI("rAIConditionTree::OperationNode", &::rAIConditionTreeNode::DTI, 72ul, 0u, 0u);

inline rAIConditionTree::StateNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::StateNode::MyDTI rAIConditionTree::StateNode::DTI("rAIConditionTree::StateNode", &::rAIConditionTreeNode::DTI, 72ul, 0u, 0u);

inline rAIConditionTree::VariableNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::VariableNode::MyDTI rAIConditionTree::VariableNode::DTI("rAIConditionTree::VariableNode", &::rAIConditionTreeNode::DTI, 200ul, 0u, 0u);

inline rAIConditionTree::VariableNode::VariableInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::VariableNode::VariableInfo::MyDTI rAIConditionTree::VariableNode::VariableInfo::DTI("rAIConditionTree::VariableNode::VariableInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline rAIConditionTree::ConstS32Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::ConstS32Node::MyDTI rAIConditionTree::ConstS32Node::DTI("rAIConditionTree::ConstS32Node", &::rAIConditionTreeNode::DTI, 80ul, 0u, 0u);

inline rAIConditionTree::ConstS64Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::ConstS64Node::MyDTI rAIConditionTree::ConstS64Node::DTI("rAIConditionTree::ConstS64Node", &::rAIConditionTreeNode::DTI, 88ul, 0u, 0u);

inline rAIConditionTree::ConstF32Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::ConstF32Node::MyDTI rAIConditionTree::ConstF32Node::DTI("rAIConditionTree::ConstF32Node", &::rAIConditionTreeNode::DTI, 72ul, 0u, 0u);

inline rAIConditionTree::ConstF64Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::ConstF64Node::MyDTI rAIConditionTree::ConstF64Node::DTI("rAIConditionTree::ConstF64Node", &::rAIConditionTreeNode::DTI, 72ul, 0u, 0u);

inline rAIConditionTree::ConstStringNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::ConstStringNode::MyDTI rAIConditionTree::ConstStringNode::DTI("rAIConditionTree::ConstStringNode", &::rAIConditionTreeNode::DTI, 72ul, 0u, 0u);

inline rAIConditionTree::ConstEnumNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::ConstEnumNode::MyDTI rAIConditionTree::ConstEnumNode::DTI("rAIConditionTree::ConstEnumNode", &::rAIConditionTreeNode::DTI, 120ul, 0u, 0u);

inline rAIConditionTree::TreeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIConditionTree::TreeInfo::MyDTI rAIConditionTree::TreeInfo::DTI("rAIConditionTree::TreeInfo", &::MtObject::DTI, 40ul, 0u, 0u);

inline void rAIConditionTree::destroyTreeList() {
    if (mpTreeList != nullptr) {
        eraseTreeAll();
        getAllocator()->memFree(mpTreeList);
    }
    mTreeNum = 0;
    mpTreeList = nullptr;
}

inline void rAIConditionTree::eraseTree(u32 index) {
    // unproven
    if (mpTreeList != nullptr && mpTreeList[index] != nullptr) {
        delete mpTreeList[index];
        mpTreeList[index] = nullptr;
    }
}

inline void rAIConditionTree::eraseTreeAll() {
    // unproven
    for (u32 i = 0; i < mTreeNum; i++) {
        eraseTree(i);
    }
}

inline void rAIConditionTree::ConstEnumNode::operator delete(void* p_addr) {
    // unproven
    getAllocator()->memFree(p_addr);
}

inline void* rAIConditionTree::ConstF64Node::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rAIConditionTree::ConstF64Node::DTI.::MtDTI::getID());
}

inline void rAIConditionTree::ConstS32Node::operator delete(void* p_addr) {
    // unproven
    getAllocator()->memFree(p_addr);
}

inline void* rAIConditionTree::ConstS32Node::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rAIConditionTree::ConstS32Node::DTI.::MtDTI::getID());
}

inline void rAIConditionTree::ConstS64Node::operator delete(void* p_addr) {
    // unproven
    getAllocator()->memFree(p_addr);
}

inline void* rAIConditionTree::ConstS64Node::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rAIConditionTree::ConstS64Node::DTI.::MtDTI::getID());
}

inline void rAIConditionTree::ConstStringNode::operator delete(void* p_addr) {
    // unproven
    getAllocator()->memFree(p_addr);
}

inline void* rAIConditionTree::ConstStringNode::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rAIConditionTree::ConstStringNode::DTI.::MtDTI::getID());
}

inline void* rAIConditionTree::StateNode::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rAIConditionTree::StateNode::DTI)->memAlloc(sz, align, ::rAIConditionTree::StateNode::DTI.getID());
}

inline void rAIConditionTreeNode::destroyChildList() {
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

inline void* rAIConditionTreeNode::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rAIConditionTreeNode::DTI.::MtDTI::getID());
}

