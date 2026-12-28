// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rAIFSM.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtString.h"
#include "cAIObject.h"
#include "cAIUserProcess.h"
#include "cResource.h"
#include "nAI.h"
#include "rAIConditionTree.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cAIFSMLink::MyDTI::newInstance() const {
    return new (16u) cAIFSMLink;
}

void cAIFSMLink::createProperty(MtPropertyList& s) {
    this->cAIResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDestinationNodeId", &mDestinationNodeId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mExistCondition", &mExistCondition, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConditionId", &mConditionId, 0u, 0u);
}

void cAIFSMLink::copy(cAIFSMLink* pSource) {
    mDestinationNodeId = pSource->mDestinationNodeId;
    mExistCondition = pSource->mExistCondition;
    mConditionId = pSource->mConditionId;
}

MtObject* cAIFSMNodeProcess::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cAIFSMNodeProcess::DTI)->memAlloc(sizeof(cAIFSMNodeProcess), 16u, cAIFSMNodeProcess::DTI.getID())) cAIFSMNodeProcess(nullptr);
}

void cAIFSMNodeProcess::setup() {
    cAIUserProcessContainer* pContainer = getProcessContainer();
    if (pContainer != nullptr) {
        mpUpdateProcess = pContainer->searchProcess("update");
        mpStateProcess = pContainer->searchProcess("state");
        mpExitProcess = pContainer->searchProcess("exit");
        mpStatusChangeProcess = pContainer->searchProcess("statuschange");
        mpExportProcess = pContainer->searchProcess("export");
        mpImportProcess = pContainer->searchProcess("import");
    }
    if (mpParameter != nullptr) {
        MtPropertyList s;
        mpParameter->createProperty(s);
        for (MtProperty* pp = s.begin(); pp != nullptr; pp = pp->getNext()) {
            if (pp->getType() == MtProperty::TYPE_CLASS || pp->getType() == MtProperty::TYPE_CLASSREF) {
                MtObject* pClass = pp->getClass();
                if (pClass != nullptr && pClass->getDTI().getID() == nAI::EnumProp::DTI.getID()) {
                    nAI::EnumProp* pEnum = static_cast<nAI::EnumProp*>(pClass);
                    pEnum->open();
                }
            }
        }
    }
}

void cAIFSMNodeProcess::copy(cAIFSMNodeProcess* pProcess) {
    mContainerName = pProcess->mContainerName;
    destroyParameter();
    if (pProcess->mpParameter != nullptr) {
        if (pProcess->mpParameter->getDTI() == cAICopiableParameter::DTI) {
            cAICopiableParameter* pNewParam = static_cast<cAICopiableParameter*>(pProcess->mpParameter->getDTI().newInstance());
            if (pNewParam != nullptr) {
                pNewParam->copy(pProcess->mpParameter);
            }
            mpParameter = pNewParam;
        }
    }
}

MtObject* cAIFSMNode::MyDTI::newInstance() const {
    return new (16u) cAIFSMNode;
}

cAIFSMNode::~cAIFSMNode() {
    destroyLinkList();
    destroySubCluster();
    destroyProcessList();
}

void cAIFSMNode::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUniqueId", &mUniqueId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOwnerId", &mOwnerId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSubCluster", reinterpret_cast<MtObject* *>(&mpSubCluster), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpLinkList", reinterpret_cast<MT_MFUNC>(&::cAIFSMNode::getLink), reinterpret_cast<MT_MFUNC>(&::cAIFSMNode::setLink), 160u, reinterpret_cast<MT_MFUNC>(&::cAIFSMNode::getLinkNum), reinterpret_cast<MT_MFUNC>(&::cAIFSMNode::setLinkNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpProcessList", reinterpret_cast<MT_MFUNC>(&::cAIFSMNode::getProcess), reinterpret_cast<MT_MFUNC>(&::cAIFSMNode::setProcess), 160u, reinterpret_cast<MT_MFUNC>(&::cAIFSMNode::getProcessNum), reinterpret_cast<MT_MFUNC>(&::cAIFSMNode::setProcessNum));
    s << MtProperty(static_cast<MtObject*>(this), "mUIPos", &this->mUIPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColorType", &mColorType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSetting", &mSetting, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUserAttribute", &mUserAttribute, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mExistConditionTrainsitionFromAll", &mExistConditionTrainsitionFromAll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConditionTrainsitionFromAllId", &mConditionTrainsitionFromAllId, 0u, 0u);
}

cAIFSMLink* cAIFSMNode::getLink(u32 index) {
    if (mpLinkList != nullptr) {
        if (index < mLinkNum) {
            return mpLinkList[index];
        }
    }
    return nullptr;
}

void cAIFSMNode::setLink(cAIFSMLink* pLink, u32 index) {
    if (mpLinkList == nullptr) {
        return;
    }
    if (index < mLinkNum) {
        mpLinkList[index] = pLink;
    }
}

static auto ddon_emit_0x01b936e0 __attribute__((used)) = &cAIFSMNode::getLinkNum;

static auto ddon_emit_0x01b936f0 __attribute__((used)) = &cAIFSMNode::setLinkNum;

cAIFSMNodeProcess* cAIFSMNode::getProcess(u32 index) {
    if (mpProcessList != nullptr) {
        if (index < mProcessNum) {
            return mpProcessList[index];
        }
    }
    return nullptr;
}

void cAIFSMNode::setProcess(cAIFSMNodeProcess* pProcess, u32 index) {
    if (mpProcessList == nullptr) {
        return;
    }
    if (index < mProcessNum) {
        mpProcessList[index] = pProcess;
    }
}

static auto ddon_emit_0x01b93700 __attribute__((used)) = &cAIFSMNode::getProcessNum;

static auto ddon_emit_0x01b93710 __attribute__((used)) = &cAIFSMNode::setProcessNum;

void cAIFSMNode::setup() {
    if (mProcessNum == 0) {
        if (mpSubCluster != nullptr) {
            mpSubCluster->setup();
        }
        return;
    }
    u32 i = 0;
    do {
        mpProcessList[i]->cAIFSMNodeProcess::setup();
        i += 1u;
    } while (i < mProcessNum);
    if (mpSubCluster != nullptr) {
        mpSubCluster->setup();
    }
}

void cAIFSMNode::copy(cAIFSMNode* pSource) {
    mId = pSource->mId;
    mUniqueId = pSource->mUniqueId;
    mOwnerId = pSource->mOwnerId;
    destroyLinkList();
    destroySubCluster();
    destroyProcessList();
    if (pSource->mLinkNum != 0) {
        if (!createLinkList(pSource->mLinkNum)) {
            return;
        }
        for (u32 i = 0; i < pSource->mLinkNum; i++) {
            cAIFSMLink* pSrcLink = pSource->getLink(i);
            cAIFSMLink* pDestLink = new (16u) cAIFSMLink();
            if (pDestLink == nullptr) {
                return;
            }
            setLink(pDestLink, i);
            pDestLink->copy(pSrcLink);
        }
    }
    if (pSource->mpSubCluster != nullptr) {
        mpSubCluster = new (16u) cAIFSMCluster();
        if (mpSubCluster == nullptr) {
            return;
        }
        mpSubCluster->copy(pSource->mpSubCluster);
    }
    if (pSource->mProcessNum != 0) {
        if (!createProcessList(pSource->mProcessNum)) {
            return;
        }
        for (u32 i = 0; i < pSource->mProcessNum; i++) {
            cAIFSMNodeProcess* pSrcProc = pSource->getProcess(i);
            cAIFSMNodeProcess* pDestProc = new (16u) cAIFSMNodeProcess(nullptr);
            if (pDestProc == nullptr) {
                return;
            }
            setProcess(pDestProc, i);
            pDestProc->copy(pSrcProc);
        }
    }
    mSetting = pSource->mSetting;
    mUserAttribute = pSource->mUserAttribute;
    mUIPos = pSource->mUIPos;
    mExistConditionTrainsitionFromAll = pSource->mExistConditionTrainsitionFromAll;
    mConditionTrainsitionFromAllId = pSource->mConditionTrainsitionFromAllId;
}

bool cAIFSMNode::createLinkList(u32 num) {
    destroyLinkList();
    if (num != 0) {
        mpLinkList = static_cast<cAIFSMLink**>(getAllocator()->memAlloc(sizeof(cAIFSMLink*) * num, 16u));
        if (mpLinkList == nullptr) {
            return false;
        }
        mLinkNum = num;
        memset(mpLinkList, 0, sizeof(cAIFSMLink*) * num);
    }
    return true;
}

bool cAIFSMNode::createProcessList(u32 num) {
    destroyProcessList();
    if (num != 0) {
        mpProcessList = static_cast<cAIFSMNodeProcess**>(getAllocator()->memAlloc(sizeof(cAIFSMNodeProcess*) * num, 16u));
        if (mpProcessList == nullptr) {
            return false;
        }
        mProcessNum = num;
        memset(mpProcessList, 0, sizeof(cAIFSMNodeProcess*) * num);
    }
    return true;
}

MtObject* cAIFSMCluster::MyDTI::newInstance() const {
    return new (16u) cAIFSMCluster;
}

cAIFSMCluster::~cAIFSMCluster() {
    destroyNodeList();
}

void cAIFSMCluster::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOwnerNodeUniqueId", &mOwnerNodeUniqueId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInitialStateId", &mInitialStateId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpNodeList", reinterpret_cast<MT_MFUNC>(&::cAIFSMCluster::getNode), reinterpret_cast<MT_MFUNC>(&::cAIFSMCluster::setNode), 160u, reinterpret_cast<MT_MFUNC>(&::cAIFSMCluster::getNodeNum), reinterpret_cast<MT_MFUNC>(&::cAIFSMCluster::setNodeNum));
}

cAIFSMNode* cAIFSMCluster::getNode(u32 index) {
    if (mpNodeList != nullptr) {
        if (index < mNodeNum) {
            return mpNodeList[index];
        }
    }
    return nullptr;
}

void cAIFSMCluster::setNode(cAIFSMNode* pNode, u32 index) {
    if (mpNodeList == nullptr) {
        return;
    }
    if (index < mNodeNum) {
        mpNodeList[index] = pNode;
    }
}

static auto ddon_emit_0x01b93730 __attribute__((used)) = &cAIFSMCluster::getNodeNum;

static auto ddon_emit_0x01b93740 __attribute__((used)) = &cAIFSMCluster::setNodeNum;

void cAIFSMCluster::setup() {
    u32 i = 0;
    if (mNodeNum != 0) {
        do {
            mpNodeList[i]->setup();
            i += 1u;
        } while (i < mNodeNum);
    }
}

void cAIFSMCluster::copy(cAIFSMCluster* pSource) {
    mId = pSource->mId;
    mInitialStateId = pSource->mInitialStateId;
    destroyNodeList();
    if (pSource->mNodeNum != 0) {
        if (createNodeList(pSource->mNodeNum)) {
            for (u32 i = 0; i < pSource->mNodeNum; i++) {
                cAIFSMNode* pSrcNode = pSource->getNode(i);
                cAIFSMNode* pDestNode = new (16u) cAIFSMNode();
                if (pDestNode == nullptr) {
                    return;
                }
                setNode(pDestNode, i);
                pDestNode->copy(pSrcNode);
            }
        }
    }
}

bool cAIFSMCluster::createNodeList(u32 num) {
    destroyNodeList();
    mpNodeList = static_cast<cAIFSMNode**>(getAllocator()->memAlloc(sizeof(cAIFSMNode*) * num, 16u));
    if (mpNodeList == nullptr) {
        return false;
    }
    mNodeNum = num;
    memset(mpNodeList, 0, sizeof(cAIFSMNode*) * num);
    return true;
}

cAIFSMNode* cAIFSMCluster::searchNode(u32 id) {
    if (mNodeNum != 0) {
        u32 i = 0;
        do {
            if (mpNodeList[i]->mId == id) {
                return mpNodeList[i];
            }
            i += 1u;
        } while (i < mNodeNum);
    }
    return nullptr;
}

u32 cAIFSMCluster::getNodeNumWithSetting(u32 setting) {
    u32 n = 0;
    for (u32 i = 0; i < mNodeNum; i++) {
        if (mpNodeList[i]->checkSetting(setting) != 0) {
            n++;
        }
    }
    return n;
}

MtObject* rAIFSM::MyDTI::newInstance() const {
    return new (16u) rAIFSM;
}

rAIFSM::~rAIFSM() {
    if (mpRootCluster != nullptr) {
        delete mpRootCluster;
    }
    mpRootCluster = nullptr;
    if (mpConditionTree == nullptr) {
        return;
    }
    mpConditionTree->release();
    mpConditionTree = nullptr;
}

bool rAIFSM::load(MtStream& in) {
    MtSerializer sz(65536);
    if (sz.deserializeBinary(in, static_cast<u16>(2), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr) {
        setup();
        return true;
    } else {
        return false;
    }
}

void rAIFSM::clear() {
    if (mpRootCluster != nullptr) {
        delete mpRootCluster;
    }
    mpRootCluster = nullptr;
    if (mpConditionTree == nullptr) {
        return;
    }
    mpConditionTree->release();
    mpConditionTree = nullptr;
}

void rAIFSM::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mOwnerObjectName", &mOwnerObjectName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRootCluster", reinterpret_cast<MtObject* *>(&mpRootCluster), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpConditionTree", reinterpret_cast<MtObject* *>(&mpConditionTree), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFSMAttribute", &mFSMAttribute, 0u, 0u);
}

void rAIFSM::setup() {
    if (mpRootCluster == nullptr) {
        return;
    }
    mpRootCluster->setup();
}

MT_CTSTR rAIFSM::getName() {
    MT_CTSTR str = mPath;
    MT_CTSTR last = str;
    u32 len = strlen(str);
    for (u32 i = 0; i < len; i++) {
        if (str[i] == '\\') {
            last = &str[i + 1];
        }
    }
    return last;
}

u32 rAIFSM::getHierarchyDepth(MtArray* pClusterList) {
    u32 level = 0;
    getHierarchyDepth(mpRootCluster, level, pClusterList);
    return level;
}

void rAIFSM::getHierarchyDepth(cAIFSMCluster* pCluster, u32& level, MtArray* pClusterList) {
    if (pClusterList != nullptr) {
        pClusterList->add(pCluster);
    }
    u32 subLevelMax = 0;
    for (u32 i = 0; i < pCluster->getNodeNum(); i++) {
        cAIFSMNode* pNode = pCluster->getNode(i);
        if (pNode != nullptr) {
            u32 l = 0;
            if (pNode->getSubCluster() != nullptr) {
                getHierarchyDepth(pNode->getSubCluster(), l, pClusterList);
                if (l > subLevelMax) {
                    subLevelMax = l;
                }
            }
        }
    }
    level = subLevelMax + 1;
}

MtObject* rAIFSMList::MyDTI::newInstance() const {
    return new (16u) rAIFSMList;
}

rAIFSMList::~rAIFSMList() {
    destroyInfoList();
}

bool rAIFSMList::load(MtStream& in) {
    MtSerializer sz(65536);
    if (sz.deserializeBinary(in, static_cast<u16>(2), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr) {
        setup();
        return true;
    } else {
        return false;
    }
}

void rAIFSMList::clear() {
    destroyInfoList();
}

void rAIFSMList::setup() {
    if (mInfoNum != 0) {
        u32 v0_0 = mInfoNum;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mpInfoList[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                if (mpInfoList[i0_3]->mpFSM == nullptr) {
                    v1_0 = v0_0;
                } else {
                    mpInfoList[i0_3]->mpFSM->setup();
                    v1_0 = mInfoNum;
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void rAIFSMList::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpInfoList", reinterpret_cast<MT_MFUNC>(&::rAIFSMList::getInfo), reinterpret_cast<MT_MFUNC>(&::rAIFSMList::setInfo), 1184u, reinterpret_cast<MT_MFUNC>(&::rAIFSMList::getInfoNum), reinterpret_cast<MT_MFUNC>(&::rAIFSMList::setInfoNum));
}

rAIFSMList::Info* rAIFSMList::getInfo(u32 index) {
    if (mpInfoList != nullptr) {
        if (index < mInfoNum) {
            return mpInfoList[index];
        }
    }
    return nullptr;
}

void rAIFSMList::setInfo(rAIFSMList::Info* pInfo, u32 index) {
    if (mpInfoList == nullptr) {
        return;
    }
    if (index < mInfoNum) {
        mpInfoList[index] = pInfo;
    }
}

u32 rAIFSMList::getInfoNum() {
    return mInfoNum;
}

void rAIFSMList::setInfoNum(u32 num) {
    createInfoList(num);
}

bool rAIFSMList::createInfoList(u32 num) {
    destroyInfoList();
    mpInfoList = static_cast<Info**>(getAllocator()->memAlloc(sizeof(Info*) * num, 16u));
    if (mpInfoList == nullptr) {
        return false;
    }
    mInfoNum = num;
    memset(mpInfoList, 0, sizeof(Info*) * num);
    return true;
}

MtObject* rAIFSMList::Info::MyDTI::newInstance() const {
    return new (16u) Info(nullptr);
}

const MtDTI& cAIFSMLink::getDTI() const {
    return cAIFSMLink::DTI;
}

void cAIFSMNodeProcess::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mContainerName", &mContainerName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCategoryName", &mCategoryName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParameter", reinterpret_cast<MtObject* *>(&mpParameter), 0u, 0u);
}

const MtDTI& cAIFSMNodeProcess::getDTI() const {
    return cAIFSMNodeProcess::DTI;
}

const MtDTI& cAIFSMNode::getDTI() const {
    return cAIFSMNode::DTI;
}

const MtDTI& cAIFSMCluster::getDTI() const {
    return cAIFSMCluster::DTI;
}

const MtDTI& rAIFSM::getDTI() const {
    return rAIFSM::DTI;
}

MT_CTSTR rAIFSM::getExt() const {
    return "fsm";
}

const MtDTI& rAIFSMList::getDTI() const {
    return rAIFSMList::DTI;
}

MT_CTSTR rAIFSMList::getExt() const {
    return "fsl";
}

rAIFSMList::Info::~Info() {
    if (mpFSM != nullptr) {
        delete mpFSM;
    }
    mpFSM = nullptr;
}

void rAIFSMList::Info::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttribute", &mAttribute, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFSM", reinterpret_cast<MtObject* *>(&mpFSM), 0u, 0u);
}

const MtDTI& rAIFSMList::Info::getDTI() const {
    return rAIFSMList::Info::DTI;
}

inline cAIFSMLink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIFSMLink::MyDTI cAIFSMLink::DTI("cAIFSMLink", &::cAIResource::DTI, 24ul, 0u, 0u);

inline cAIFSMNodeProcess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIFSMNodeProcess::MyDTI cAIFSMNodeProcess::DTI("cAIFSMNodeProcess", &::cAIUserProcessReference::DTI, 80ul, 0u, 0u);

inline cAIFSMNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIFSMNode::MyDTI cAIFSMNode::DTI("cAIFSMNode", &::cAIResource::DTI, 80ul, 0u, 0u);

inline cAIFSMCluster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIFSMCluster::MyDTI cAIFSMCluster::DTI("cAIFSMCluster", &::cAIResource::DTI, 32ul, 0u, 0u);

inline rAIFSM::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIFSM::MyDTI rAIFSM::DTI("rAIFSM", &::cResource::DTI, 144ul, 0u, 0u);

inline rAIFSMList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIFSMList::MyDTI rAIFSMList::DTI("rAIFSMList", &::cResource::DTI, 128ul, 0u, 0u);

inline rAIFSMList::Info::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIFSMList::Info::MyDTI rAIFSMList::Info::DTI("rAIFSMList::Info", &::MtObject::DTI, 32ul, 0u, 0u);

inline void cAIFSMCluster::destroyNodeList() {
    if (mpNodeList != nullptr) {
        eraseNodeAll();
        getAllocator()->memFree(mpNodeList);
    }
    mpNodeList = nullptr;
    mNodeNum = 0;
}

inline void cAIFSMCluster::eraseNode(u32 index) {
    // unproven
    if (mpNodeList != nullptr && mpNodeList[index] != nullptr) {
        delete mpNodeList[index];
        mpNodeList[index] = nullptr;
    }
}

inline void cAIFSMCluster::eraseNodeAll() {
    // unproven
    for (u32 i = 0; i < mNodeNum; i++) {
        eraseNode(i);
    }
}

inline void cAIFSMNode::destroyLinkList() {
    if (mpLinkList != nullptr) {
        eraseLinkAll();
        getAllocator()->memFree(mpLinkList);
    }
    mLinkNum = 0;
    mpLinkList = nullptr;
}

inline void cAIFSMNode::destroyProcessList() {
    if (mpProcessList != nullptr) {
        eraseProcessAll();
        getAllocator()->memFree(mpProcessList);
    }
    mProcessNum = 0;
    mpProcessList = nullptr;
}

inline void cAIFSMNode::destroySubCluster() {
    if (mpSubCluster != nullptr) {
        delete mpSubCluster;
    }
    mpSubCluster = nullptr;
}

inline void cAIFSMNode::eraseLink(u32 index) {
    // unproven
    if (mpLinkList != nullptr && mpLinkList[index] != nullptr) {
        delete mpLinkList[index];
        mpLinkList[index] = nullptr;
    }
}

inline void cAIFSMNode::eraseLinkAll() {
    // unproven
    for (u32 i = 0; i < mLinkNum; i++) {
        eraseLink(i);
    }
}

inline void cAIFSMNode::eraseProcess(u32 index) {
    // unproven
    if (mpProcessList != nullptr && mpProcessList[index] != nullptr) {
        delete mpProcessList[index];
        mpProcessList[index] = nullptr;
    }
}

inline void cAIFSMNode::eraseProcessAll() {
    // unproven
    for (u32 i = 0; i < mProcessNum; i++) {
        eraseProcess(i);
    }
}

inline void* cAIFSMNodeProcess::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

inline void rAIFSMList::destroyInfoList() {
    if (mpInfoList != nullptr) {
        eraseInfoAll();
        getAllocator()->memFree(mpInfoList);
    }
    mInfoNum = 0;
    mpInfoList = nullptr;
}

inline void rAIFSMList::eraseInfo(u32 index) {
    // unproven
    if (mpInfoList != nullptr && mpInfoList[index] != nullptr) {
        delete mpInfoList[index];
        mpInfoList[index] = nullptr;
    }
}

inline void rAIFSMList::eraseInfoAll() {
    // unproven
    for (u32 i = 0; i < mInfoNum; i++) {
        eraseInfo(i);
    }
}

inline void* rAIFSMList::Info::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rAIFSMList::Info::DTI.::MtDTI::getID());
}

