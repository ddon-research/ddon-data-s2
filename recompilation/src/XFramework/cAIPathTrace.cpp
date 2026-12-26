// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <string.h>
#include "cAIPathTrace.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "cAI.h"
#include "cAIObject.h"
#include "cAIService.h"
#include "cAISvDynamicPathFinding.h"
#include "cAISvOpenField.h"
#include "cAISvPathFinding.h"
#include "cAISvPathManager.h"
#include "cAITask.h"
#include "sAI.h"
#include "sCollision.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cAIFieldPathTrace::getDTI() const {
    return cAIFieldPathTrace::DTI;
}

__attribute__((weak)) void cAIFieldPathTrace::createJobList(cAITaskJobPrimList& list) {
    DDON_STUB("cAIFieldPathTrace::createJobList")
    /* stub */
}

__attribute__((weak)) void cAIFieldPathTrace::searchNodeJob() {
    DDON_STUB("cAIFieldPathTrace::searchNodeJob")
    /* stub */
}

__attribute__((weak)) void cAIFieldPathTrace::createPath() {
    DDON_STUB("cAIFieldPathTrace::createPath")
    /* stub */
}

__attribute__((weak)) bool cAIFieldPathTrace::setNode(const MtVector3& sPos, const MtVector3& ePos, bool f) {
    DDON_STUB("cAIFieldPathTrace::setNode")
    return {};
}

__attribute__((weak)) u32 cAIFieldPathTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    DDON_STUB("cAIFieldPathTrace::trace")
    return {};
}

__attribute__((weak)) MtVector3 cAIFieldPathTrace::getTracePos(u32 index) {
    DDON_STUB("cAIFieldPathTrace::getTracePos")
    __builtin_unreachable();
}

__attribute__((weak)) MtObject* cAIFieldPathTrace::MyDTI::newInstance() const {
    DDON_STUB("cAIFieldPathTrace::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAIFieldPathTrace::FieldTracePoint::getDTI() const {
    return cAIFieldPathTrace::FieldTracePoint::DTI;
}

__attribute__((weak)) MtObject* cAIFieldPathTrace::FieldTracePoint::MyDTI::newInstance() const {
    DDON_STUB("cAIFieldPathTrace::FieldTracePoint::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAINavMultiPathTrace::getDTI() const {
    return cAINavMultiPathTrace::DTI;
}

cAINavMultiPathTrace::~cAINavMultiPathTrace() {
    mTempNode[0].removeData();
    mTempNode[1].removeData();
}

__attribute__((weak)) void cAINavMultiPathTrace::createJobList(cAITaskJobPrimList& list) {
    DDON_STUB("cAINavMultiPathTrace::createJobList")
    /* stub */
}

__attribute__((weak)) void cAINavMultiPathTrace::searchNodeJob() {
    DDON_STUB("cAINavMultiPathTrace::searchNodeJob")
    /* stub */
}

__attribute__((weak)) void cAINavMultiPathTrace::straightJob() {
    DDON_STUB("cAINavMultiPathTrace::straightJob")
    /* stub */
}

bool cAINavMultiPathTrace::setNode(const MtVector3& sPos, const MtVector3& ePos, bool f) {
    reset(true);
    cAISvPathManager* t0 = mpPathManager;
    if (t0 == nullptr) {
        cAISvPathManager* pPath = static_cast<cAISvPathManager*>((sAI::mpInstance)->sAI::getService(cAISvPathManager::DTI, static_cast<MT_CTSTR>(nullptr)));
        if (pPath != nullptr) {
            mpStartNode = pPath->getNode(sPos, f);
            Node* t1 = pPath->getNode(ePos, f);
            mpEndNode = t1;
            mStartPos.x = sPos.x;
            mStartPos.y = sPos.y;
            mStartPos.z = sPos.z;
            mStartPos.pad_ = 0.0f;
            mEndPos.x = ePos.x;
            mEndPos.y = ePos.y;
            mEndPos.z = ePos.z;
            mEndPos.pad_ = 0.0f;
            if (mpStartNode != nullptr) {
                return t1 != nullptr;
            } else {
                return false;
            }
        } else {
            mStartPos.x = sPos.x;
            mStartPos.y = sPos.y;
            mStartPos.z = sPos.z;
            mStartPos.pad_ = 0.0f;
            mEndPos.x = ePos.x;
            mEndPos.y = ePos.y;
            mEndPos.z = ePos.z;
            mEndPos.pad_ = 0.0f;
            if (mpStartNode != nullptr) {
                return mpEndNode != nullptr;
            } else {
                return false;
            }
        }
    } else {
        mpStartNode = t0->getNode(sPos, f);
        Node* t1 = t0->getNode(ePos, f);
        mpEndNode = t1;
        mStartPos.x = sPos.x;
        mStartPos.y = sPos.y;
        mStartPos.z = sPos.z;
        mStartPos.pad_ = 0.0f;
        mEndPos.x = ePos.x;
        mEndPos.y = ePos.y;
        mEndPos.z = ePos.z;
        mEndPos.pad_ = 0.0f;
        if (mpStartNode != nullptr) {
            return t1 != nullptr;
        } else {
            return false;
        }
    }
}

__attribute__((weak)) u32 cAINavMultiPathTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    DDON_STUB("cAINavMultiPathTrace::trace")
    return {};
}

__attribute__((weak)) MtVector3 cAINavMultiPathTrace::getTracePos(u32 index) {
    DDON_STUB("cAINavMultiPathTrace::getTracePos")
    __builtin_unreachable();
}

void cAINavMultiPathTrace::EvaluateFunc(MtObject* adr1, f32& cost) {
    Node* pNode = static_cast<Node*>(adr1);
    const MtDTI& t0 = pNode->mpCurrent->getDTI();
    if (t0.mID != cAISvPathFinding::Node::DTI.mID) {
        const MtDTI& t2 = pNode->mpCurrent->getDTI();
        if (t2.mpParent->mID == cAISvPathFinding::Node::DTI.mID) {
            cAISvPathFinding::Node* pNav = static_cast<cAISvPathFinding::Node*>(pNode->mpCurrent);
            cAISvPathManager::PartsInfo* pInfo = static_cast<cAISvPathManager::PartsInfo*>(mpPathManager->mParts.mpArray[pNode->mpParent->mData]);
            if (pNav->mNodeIndex < pInfo->mNumberOfNode) {
                if ((&pInfo->mpNode[pNav->mNodeIndex]) != nullptr) {
                    copyNode(pNav, &pInfo->mpNode[pNav->mNodeIndex], mTempNode[0]);
                    if (mpNCOwner != nullptr) {
                        if (mpNodeCallback != static_cast<cAIPathTrace::NODE_CALLBACK>(0)) {
                            (mpNCOwner->*mpNodeCallback)(mTempNode[0], cost);
                        }
                    }
                }
            }
        }
    } else {
        cAISvPathFinding::Node* pNav = static_cast<cAISvPathFinding::Node*>(pNode->mpCurrent);
        cAISvPathManager::PartsInfo* pInfo = static_cast<cAISvPathManager::PartsInfo*>(mpPathManager->mParts.mpArray[pNode->mpParent->mData]);
        if (pNav->mNodeIndex < pInfo->mNumberOfNode) {
            if ((&pInfo->mpNode[pNav->mNodeIndex]) != nullptr) {
                copyNode(pNav, &pInfo->mpNode[pNav->mNodeIndex], mTempNode[0]);
                if (mpNCOwner != nullptr) {
                    if (mpNodeCallback != static_cast<cAIPathTrace::NODE_CALLBACK>(0)) {
                        (mpNCOwner->*mpNodeCallback)(mTempNode[0], cost);
                    }
                }
            }
        }
    }
}

__attribute__((weak)) bool cAINavMultiPathTrace::LinkEvaluateFunc(MtObject* adr1, MtObject* adr2) {
    DDON_STUB("cAINavMultiPathTrace::LinkEvaluateFunc")
    return {};
}

__attribute__((weak)) void cAINavMultiPathTrace::copyNode(cAISvPathFinding::Node* pMaster, cAISvPathManager::PartsInfo::Node* pData, cAISvPathFinding::Node& Node) {
    DDON_STUB("cAINavMultiPathTrace::copyNode")
    /* stub */
}

__attribute__((weak)) u32 cAINavMultiPathTrace::search() {
    DDON_STUB("cAINavMultiPathTrace::search")
    return {};
}

__attribute__((weak)) void cAINavMultiPathTrace::createStraightPath(const MtVector3& pos) {
    DDON_STUB("cAINavMultiPathTrace::createStraightPath")
    /* stub */
}

__attribute__((weak)) void cAINavMultiPathTrace::createPartsStraight(u32 start, u32 end) {
    DDON_STUB("cAINavMultiPathTrace::createPartsStraight")
    /* stub */
}

__attribute__((weak)) MtObject* cAINavMultiPathTrace::MyDTI::newInstance() const {
    DDON_STUB("cAINavMultiPathTrace::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAINavMultiPathTrace::MultiTracePoint::getDTI() const {
    return cAINavMultiPathTrace::MultiTracePoint::DTI;
}

__attribute__((weak)) MtObject* cAINavMultiPathTrace::MultiTracePoint::MyDTI::newInstance() const {
    DDON_STUB("cAINavMultiPathTrace::MultiTracePoint::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAINavPathTrace::getDTI() const {
    return cAINavPathTrace::DTI;
}

void* cAINavPathTrace::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cAINavPathTrace::DTI)->memAlloc(sz, align, cAINavPathTrace::DTI.mID);
}

cAINavPathTrace::cAINavPathTrace() {
    mHeight = FLT_MAX;
    mOffset = 70.0f;
    mWeight = 0.125f;
    mNumberOfCurvePoint = 6;
    mEnableWidthRev = false;
    mEnableSPointRevision = false;
    mEnableEPointRevision = false;
    mPreStraightExamination = false;
    mPreStraightSec = false;
    mpAreaLinkCallback = nullptr;
    mpALOwner = nullptr;
    mpAreaCallback = nullptr;
    mpAOwner = nullptr;
    mWidthRev = 0.5f;
}

void cAINavPathTrace::createProperty(MtPropertyList& s) {
    this->cAIPathTrace::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPreStraightExamination", &mPreStraightExamination, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableWidthRev", &mEnableWidthRev, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWidthRev", &mWidthRev, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
}

MtUI* cAINavPathTrace::createUI(MtProperty& prop) {
    return this->cAITask::createUI(prop);
}

void cAINavPathTrace::createJobList(cAITaskJobPrimList& list) {
    list << new (16u) cAITaskJobPrim(0u, 0u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAINavPathTrace::preSearchNodeJob));
    list << new (16u) cAITaskJobPrim(0u, 1u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAINavPathTrace::searchAreaJob));
    list << new (16u) cAITaskJobPrim(0u, 2u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAINavPathTrace::searchNodeJob));
    list << new (16u) cAITaskJobPrim(0u, 3u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAINavPathTrace::straightJob));
}

bool cAINavPathTrace::setNode(const MtVector3& sPos, const MtVector3& ePos, bool f) {
        reset(true);
        cAISvNavPathFinding* pPath = static_cast<cAISvNavPathFinding*>(mpPath);
        if (pPath == nullptr) {
            pPath = static_cast<cAISvNavPathFinding*>(sAI::getInstance()->getService(cAISvPathFinding::DTI, nullptr));
        }
        if (pPath != nullptr) {
            mpStartNode = pPath->getNode(true, sPos, mHeight, mOffset, f);
            mpEndNode = pPath->getNode(true, ePos, mHeight, mOffset, f);
            mStartPos = sPos;
            mEndPos = ePos;
            if (pPath->isEnableWorldOffset()) {
                mStartPos -= pPath->getWorldOffset();
                mEndPos -= pPath->getWorldOffset();
            }
            if (mEnableEPointRevision && mpEndNode != nullptr) {
                MtTriangle tri = pPath->getTriangle(mpEndNode, false);
                MtContact c;
                MtVector3 EndPos = mEndPos;
                if (pPath->isMovement()) {
                    EndPos = EndPos.transformCoord(pPath->getMatrix().inverseFast());
                }
                if (!MtCollision::closest(tri, EndPos, &c)) {
                    if (pPath->isMovement()) {
                        mEndPos += c.pos - EndPos;
                    } else {
                        mEndPos = c.pos;
                    }
                }
            }
            if (mEnableSPointRevision && mpStartNode != nullptr) {
                MtTriangle tri = pPath->getTriangle(mpStartNode, false);
                MtContact c;
                MtVector3 StartPos = mStartPos;
                if (pPath->isMovement()) {
                    StartPos = StartPos.transformCoord(pPath->getMatrix().inverseFast());
                }
                if (!MtCollision::closest(tri, StartPos, &c)) {
                    if (pPath->isMovement()) {
                        mStartPos += c.pos - StartPos;
                    } else {
                        mStartPos = c.pos;
                    }
                }
            }
        }
        if (mpStartNode == nullptr || mpEndNode == nullptr) {
        return false;
    }
    return true;
}

__attribute__((weak)) u32 cAINavPathTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    DDON_STUB("cAINavPathTrace::trace")
    return {};
}

cAISvPathFinding::Node* cAINavPathTrace::getResultNode(u32 index) {
    if (mEnableCurve) {
        if (index < mTracePoint.mLength) {
            TracePoint* pt = static_cast<TracePoint*>(mTracePoint.mpArray[index]);
            if (pt->mLinkAttribute < mNumberOfAStar) {
                return static_cast<cAISvPathFinding::Node*>(getResult(pt->mLinkAttribute, true));
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        if ((((mNumberOfAStar - 1u) < index) ? (mNumberOfAStar - 1u) : index) < mNumberOfAStar) {
            return static_cast<cAISvPathFinding::Node*>(getResult(((mNumberOfAStar - 1u) < index) ? (mNumberOfAStar - 1u) : index, true));
        } else {
            return nullptr;
        }
    }
}

__attribute__((weak)) void cAINavPathTrace::preSearchNodeJob() {
    DDON_STUB("cAINavPathTrace::preSearchNodeJob")
    /* stub */
}

void cAINavPathTrace::searchAreaJob() {
    switch (mSearchState) {
    case STATE_WAIT: {
        cAISvPathFinding* pFind = mpPath;
        if (pFind == nullptr) {
            pFind = static_cast<cAISvPathFinding*>(sAI::getInstance()->getService(cAISvNavPathFinding::DTI, nullptr));
        }
        if (pFind != nullptr) {
            setNumberOfArea(pFind->getNumberOfArea());
            if (getNumberOfArea() <= 1) {
                nextJob();
                return;
            }
            if (areaInitialize(mpStartNode, mpEndNode, pFind->getRootArea())) {
                break;
            }
            mSearchState = (mpStartNode == nullptr || mpEndNode == nullptr) ? STATE_FAILED_NONE_NODE : STATE_FAILED_MEMORY;
        }
        doneTask();
        break;
    }
    case STATE_SUCCSES:
        if (mSearchOnly) {
            doneTask();
        } else {
            nextJob();
        }
        return;
    }
    mSearchState = search();
    if (mSearchState == STATE_SUCCSES) {
        mSearchState = STATE_AREA_SUCCSES;
        nextJob();
    }
    if (mSearchState & STATE_FAILED) {
        mSearchState = STATE_AREA_FAILED;
        doneTask();
    }
}

void cAINavPathTrace::searchNodeJob() {
    switch (mSearchState) {
    case STATE_WAIT:
    case STATE_AREA_SUCCSES: {
        cAISvPathFinding* pFind = mpPath;
        if (pFind == nullptr) {
            pFind = static_cast<cAISvPathFinding*>(sAI::getInstance()->getService(cAISvNavPathFinding::DTI, nullptr));
        }
        if (pFind == nullptr) {
            doneTask();
            return;
        }
        setNumberOfNode(pFind->getNumberOfNode());
        if (!nodeInitialize(mpStartNode, mpEndNode, mSearchState, false)) {
            mSearchState = (mpStartNode == nullptr || mpEndNode == nullptr) ? STATE_FAILED_NONE_NODE : STATE_FAILED_MEMORY;
            doneTask();
            return;
        }
        break;
    }
    case STATE_SUCCSES:
        if (mSearchOnly) {
            doneTask();
        } else {
            nextJob();
        }
        return;
    }
    mSearchState = search();
    if (mSearchState == STATE_SUCCSES) {
        if (mSearchOnly) {
            doneTask();
        } else {
            nextJob();
        }
    }
    if (mSearchState & STATE_FAILED) {
        if (mpStartNode == mpEndNode) {
            mSearchState = STATE_FAILED_SAME_NODE;
        }
        doneTask();
    }
}

void cAINavPathTrace::straightJob() {
    if (mSearchState == 2) {
        if (mEnableWidthRev) {
            createStraightPathToRandom(mStartPos);
        } else {
            createStraightPath(mStartPos);
        }
        if (mEnableCurve) {
            createCurve();
        }
        mIndex = 1;
    }
    doneTask();
}

__attribute__((weak)) void cAINavPathTrace::createStraightPath(const MtVector3& startPos) {
    DDON_STUB("cAINavPathTrace::createStraightPath")
    /* stub */
}

__attribute__((weak)) void cAINavPathTrace::createStraightPathToRandom(const MtVector3& startpos) {
    DDON_STUB("cAINavPathTrace::createStraightPathToRandom")
    /* stub */
}

bool cAINavPathTrace::getProjectionPos(const MtVector3& pos, MtVector3& tPos) {
    cAISvNavPathFinding* pFind = static_cast<cAISvNavPathFinding*>(mpPath);
    if (pFind == nullptr) {
        pFind = static_cast<cAISvNavPathFinding*>(sAI::getInstance()->getService(cAISvNavPathFinding::DTI, nullptr));
    }
    if (pFind == nullptr) {
        return false;
    }
    cAIGraph::Node* ppNode = pFind->getNode(false, pos, true);
    if (ppNode == nullptr) {
        tPos = pos;
        return false;
    }
    cAISvPathFinding::Node* pNode = static_cast<cAISvPathFinding::Node*>(ppNode->mpCurrent);
    if (pNode == nullptr) {
        tPos = pos;
        return false;
    }
    MtPlane plane(pFind->getVertex(pFind->getNavCell(pNode->mNodeIndex)->mpVertexIndex[0]),
                  pFind->getVertex(pFind->getNavCell(pNode->mNodeIndex)->mpVertexIndex[1]),
                  pFind->getVertex(pFind->getNavCell(pNode->mNodeIndex)->mpVertexIndex[2]));
    MtContact c;
    MtCollision::closest(plane, pos, &c);
    tPos = c.pos;
    return true;
}

bool cAINavPathTrace::isNode(const MtVector3& pos) {
    cAISvNavPathFinding* pFind = static_cast<cAISvNavPathFinding*>(mpPath);
    if (pFind == nullptr) {
        pFind = static_cast<cAISvNavPathFinding*>(sAI::getInstance()->getService(cAISvNavPathFinding::DTI, nullptr));
    }
    if (pFind == nullptr) {
        return false;
    }
    cAIGraph::Node* pNode = pFind->getNode(false, pos, false);
    return pNode != nullptr;
}

__attribute__((weak)) void cAINavPathTrace::setCurveNode(u32 index0, u32 index1, u32 num, MtArray* pA) {
    DDON_STUB("cAINavPathTrace::setCurveNode")
    /* stub */
}

void cAINavPathTrace::EvaluateFunc(MtObject* adr1, f32& cost) {
    if (adr1->getDTI().getID() == cAISvPathFinding::Node::DTI.getID()) {
        if (mpNCOwner != nullptr && mpNodeCallback != nullptr) {
            cAISvPathFinding::Node* node = static_cast<cAISvPathFinding::Node*>(adr1);
            (mpNCOwner->*mpNodeCallback)(*node, cost);
        }
    } else {
        if (mpAOwner != nullptr && mpLinkCallback != nullptr) {
            cAISvNavPathFinding::NavArea* area = static_cast<cAISvNavPathFinding::NavArea*>(adr1);
            (mpAOwner->*mpAreaCallback)(*area, cost);
        }
    }
}

bool cAINavPathTrace::LinkEvaluateFunc(MtObject* adr1, MtObject* adr2) {
    if (adr1->getDTI().getID() == cAISvPathFinding::Node::DTI.getID()) {
        if (mpLCOwner != nullptr && mpLinkCallback != nullptr) {
            cAISvPathFinding::Node* next = static_cast<cAISvPathFinding::Node*>(adr1);
            cAISvPathFinding::Node* current = static_cast<cAISvPathFinding::Node*>(adr2);
            bool link = (mpLCOwner->*mpLinkCallback)(*next, *current);
            return link;
        }
    } else {
        if (mpALOwner != nullptr && mpAreaLinkCallback != nullptr) {
            cAISvNavPathFinding::NavArea* next = static_cast<cAISvNavPathFinding::NavArea*>(adr1);
            cAISvNavPathFinding::NavArea* current = static_cast<cAISvNavPathFinding::NavArea*>(adr2);
            bool link = (mpALOwner->*mpAreaLinkCallback)(*next, *current);
            return link;
        }
    }
    return true;
}

bool cAINavPathTrace::AreaRegionFunc(MtObject* adr1, MtObject* adr2, bool& start, bool& end, MtObject* adr3) {
    cAISvPathFinding::Node* startNode = static_cast<cAISvPathFinding::Node*>(adr1);
    cAISvPathFinding::Node* endNode = static_cast<cAISvPathFinding::Node*>(adr2);
    cAISvNavPathFinding::NavArea* area = static_cast<cAISvNavPathFinding::NavArea*>(adr3);
    if (area->mFirst <= startNode->mNodeIndex && area->mLast > startNode->mNodeIndex) {
        start = true;
    }
    if (area->mFirst <= endNode->mNodeIndex && area->mLast > endNode->mNodeIndex) {
        end = true;
    }
    bool t1 = end;
    if (!start) {
        t1 = false;
    }
    return t1;
}

__attribute__((weak)) void cAINavPathTrace::AreaStatusFunc(u8* statusFlag, MtObject* result, u32 rnum) {
    DDON_STUB("cAINavPathTrace::AreaStatusFunc")
    /* stub */
}

MtObject* cAINavPathTrace::MyDTI::newInstance() const {
    return new (16u) cAINavPathTrace;
}

const MtDTI& cAIPathTrace::getDTI() const {
    return cAIPathTrace::DTI;
}

cAIPathTrace::cAIPathTrace() {
    setHeuristicFunc(static_cast<HEURISTIC_COST_FUNC>(&cAIPathTrace::HeuristicFunc), this);
    setEvaluateFunc(static_cast<NODE_COST_FUNC>(&cAIPathTrace::EvaluateFunc), this);
    setLinkFunc(static_cast<LINK_FUNC>(&cAIPathTrace::LinkEvaluateFunc), this);
    setAreaFunc(static_cast<AREA_FUNC>(&cAIPathTrace::AreaRegionFunc), this);
    setNodeStatusFunc(static_cast<NODE_STATUS_FUNC>(&cAIPathTrace::AreaStatusFunc), this);
    setSizeFunc(static_cast<SIZE_FUNC>(&cAIPathTrace::SizeEvaluateFunc), this);
    mSearchState = STATE_WAIT;
    mpEndNode = nullptr;
    mpStartNode = nullptr;
    mpLinkCallback = nullptr;
    mpLCOwner = nullptr;
    mpNodeCallback = nullptr;
    mpNCOwner = nullptr;
    mIndex = 0;
    mStartPos = MtVector3::Zero;
    mEndPos = MtVector3::Zero;
    mLength = 0.0f;
    mCost = 0.0f;
    mpPath = nullptr;
    mMatrixIndex = 0;
    mSearchOnly = false;
    mPathType = false;
    mUpdate = true;
    mInterrupte = false;
    mGIndex = 0;
    mCurrentGroup = -1;
    mpGroupIndex = nullptr;
    mNumberOfGroup = 0;
    mSlope = 60.0f;
    mEnableCurve = false;
    mEnableAxisY = true;
    mPathRevision = false;
    mSizeEnable = false;
    mLinkSize = 0.0f;
    mLinkHeight = 0.0f;
    mLinkOffset = 0.0f;
    mBackCheck = true;
    mPreFrontIndex = 0;
    mPreBackIndex = 0;
    mInterruption = false;
    mCurrentTime = 0.0f;
    mTimeOut = FLT_MAX;
    cAISvDynamicPathFinding* pDPath = static_cast<cAISvDynamicPathFinding*>(sAI::getInstance()->getService(cAISvDynamicPathFinding::DTI, nullptr));
    if (pDPath != nullptr) {
        mDynamicPathEnable = true;
        pDPath->setTrace(this);
    } else {
        mDynamicPathEnable = false;
    }
}

cAIPathTrace::~cAIPathTrace() {
    if (mTracePoint.mLength != 0) {
        u32 v0_0 = mTracePoint.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTracePoint.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTracePoint.mpArray[i0_3];
                v1_0 = mTracePoint.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
        if (mTracePoint.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTracePoint.mpArray));
        }
        mTracePoint.mpArray = nullptr;
        mTracePoint.mBufsiz = 0;
        mTracePoint.mLength = 0;
    }
    if (mpGroupIndex != nullptr) {
        MtMemoryAllocator::getAllocator(cAIPathTrace::DTI)->memFree(static_cast<void*>(mpGroupIndex));
    }
    if (mDynamicTracePoint.mLength != 0) {
        u32 v4_0 = mDynamicTracePoint.mLength;
        unsigned int i4_3 = 0;
        u32 v5_0;
        for (;;) {
            if (mDynamicTracePoint.mpArray[i4_3] == nullptr) {
                v5_0 = v4_0;
            } else {
                delete mDynamicTracePoint.mpArray[i4_3];
                v5_0 = mDynamicTracePoint.mLength;
            }
            if ((i4_3 + 1u) < v5_0) {
                v4_0 = v5_0;
                i4_3 += 1u;
            } else {
                break;
            }
        }
        if (mDynamicTracePoint.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDynamicTracePoint.mpArray));
        }
        mDynamicTracePoint.mpArray = nullptr;
        mDynamicTracePoint.mBufsiz = 0;
        mDynamicTracePoint.mLength = 0;
    }
    cAIService* t0 = (sAI::mpInstance)->sAI::getService(cAISvDynamicPathFinding::DTI, static_cast<MT_CTSTR>(nullptr));
    if (t0 != nullptr) {
        if (mDynamicPathEnable) {
            static_cast<cAISvDynamicPathFinding*>(t0)->removeTrace(this);
        }
    }
}

__attribute__((weak)) void cAIPathTrace::createProperty(MtPropertyList& s) {
    DDON_STUB("cAIPathTrace::createProperty")
    /* stub */
}

MtUI* cAIPathTrace::createUI(MtProperty& prop) {
    return this->cAITask::createUI(prop);
}

bool cAIPathTrace::setNode(const MtVector3& sPos, const MtVector3& ePos, bool f) {
    if (mBackCheck) {
        if (mNumberOfAStar > mIndex && mIndex != 0 && mNumberOfAStar != 0) {
            mPreFrontIndex = getResultNode(mIndex)->mNodeIndex;
            mPreBackIndex = mIndex != 0 ? getResultNode(mIndex - 1)->mNodeIndex : mPreFrontIndex;
        } else {
            mPreFrontIndex = 0;
            mPreBackIndex = 0;
        }
    }
    reset(true);
    cAISvPathFinding* pPath = mpPath;
    if (pPath == nullptr) {
        pPath = static_cast<cAISvPathFinding*>(sAI::getInstance()->getService(cAISvPathFinding::DTI, nullptr));
    }
    if (pPath != nullptr) {
        mpStartNode = pPath->getNode(true, sPos, f);
        mpEndNode = pPath->getNode(true, ePos, f);
    }
    mStartPos = sPos;
    mEndPos = ePos;
    if (pPath->isEnableWorldOffset()) {
        mStartPos -= pPath->getWorldOffset();
        mEndPos -= pPath->getWorldOffset();
    }
    return mpStartNode != nullptr && mpEndNode != nullptr;
}

u32 cAIPathTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    return 0;
}

cAISvPathFinding::Node* cAIPathTrace::getResultNode(u32 index) {
    return nullptr;
}

MtVector3 cAIPathTrace::getTracePos(u32 index) {
    if (index >= mTracePoint.length()) {
        index = mTracePoint.length() - 1;
    }
    cAISvPathFinding* pFind = mpPath;
    if (pFind == nullptr) {
        pFind = static_cast<cAISvPathFinding*>(sAI::getInstance()->getService(cAISvPathFinding::DTI, nullptr));
    }
    MtVector3 pos = static_cast<TracePoint*>(mTracePoint.at(index))->mPos;
    if (pFind != nullptr) {
        if (pFind->isMovement()) {
            pos = pos.transformCoord(pFind->getMatrix());
        }
    }
    if (pFind->isEnableWorldOffset()) {
        pos += pFind->getWorldOffset();
    }
    return pos;
}

__attribute__((weak)) void cAIPathTrace::reset(bool f) {
    DDON_STUB("cAIPathTrace::reset")
    /* stub */
}

__attribute__((weak)) void cAIPathTrace::createCurve() {
    DDON_STUB("cAIPathTrace::createCurve")
    /* stub */
}

bool cAIPathTrace::isInterruption(cAISvPathFinding* pFind) {
    bool interruption = false;
    if (mInterruptionAttribute & INTERRUPTION_LINK) {
        cAISvPathFinding::Node* pNavCurrent = getResultNode(mIndex);
        cAISvPathFinding::Node* pNavNext = getResultNode(mIndex + 1);
        if (pNavCurrent != nullptr && pNavNext != nullptr) {
            cAIGraph::Node* pCurrent = pFind->getNodeToIndex(pNavCurrent->mNodeIndex);
            cAIGraph::Node* pNext = pFind->getNodeToIndex(pNavNext->mNodeIndex);
            if (isInterruption(pCurrent, pNext)) {
                return true;
            }
        }
    }
    if (mInterruptionAttribute & INTERRUPTION_TIMEOUT) {
        mCurrentTime += sMain::getInstance()->getDeltaTime();
        if (mCurrentTime > mTimeOut) {
            interruption = true;
            mCurrentTime = 0.0f;
        }
    }
    return interruption;
}

bool cAIPathTrace::DynamicPathJudge(const MtVector3& pos) {
    MtVector3 p = pos;
    p.y += 1.0f;
    cAISvDynamicPathFinding* pDPath = static_cast<cAISvDynamicPathFinding*>(sAI::getInstance()->getService(cAISvDynamicPathFinding::DTI, nullptr));
    if (pDPath != nullptr) {
        u32 GroupNum = pDPath->getNumberOfGroup();
        for (u32 i = 0; i < GroupNum; i++) {
            if (mCurrentGroup == static_cast<s32>(i)) {
                continue;
            }
            cAISvDynamicPathFinding::GroupManagement::Group* pGroup = pDPath->getGroupPath(i);
            MtAABB aabb = pGroup->mAABB;
            aabb.maxpos += MtVector3(20.0f, 20.0f, 20.0f);
            aabb.minpos -= MtVector3(20.0f, 20.0f, 20.0f);
            if (MtCollision::intersect(aabb, p)) {
                mCurrentGroup = i;
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) u32 cAIPathTrace::pathComposition(u32 sIndex, u32 gIndex, const MtVector3& pos) {
    DDON_STUB("cAIPathTrace::pathComposition")
    return {};
}

bool cAIPathTrace::intersectRegion(MtVector3& p, u32& index, const MtAABB& aabb) {
    while (MtCollision::intersect(aabb, p)) {
        index++;
        if (index >= mTracePoint.length()) {
            return false;
        }
        p = static_cast<TracePoint*>(mTracePoint.at(index))->mPos;
    }
    return true;
}

bool cAIPathTrace::getProjectionPos(const MtVector3& pos, MtVector3& tPos) {
    return false;
}

bool cAIPathTrace::isNode(const MtVector3& pos) {
    return false;
}

void cAIPathTrace::EvaluateFunc(MtObject* adr1, f32& cost) {
    if (adr1->getDTI().getID() == cAISvPathFinding::Node::DTI.getID() || adr1->getDTI().getSuper()->getID() == cAISvPathFinding::Node::DTI.getID()) {
        cAISvPathFinding::Node* node = static_cast<cAISvPathFinding::Node*>(adr1);
        if (mpNCOwner != nullptr && mpNodeCallback != nullptr) {
            (mpNCOwner->*mpNodeCallback)(*node, cost);
        }
    }
}

bool cAIPathTrace::LinkEvaluateFunc(MtObject* adr1, MtObject* adr2) {
    if (adr1->getDTI().getID() == cAISvPathFinding::Node::DTI.getID() || adr1->getDTI().getSuper()->getID() == cAISvPathFinding::Node::DTI.getID()) {
        cAISvPathFinding::Node* next = static_cast<cAISvPathFinding::Node*>(adr1);
        cAISvPathFinding::Node* current = static_cast<cAISvPathFinding::Node*>(adr2);
        if (mpLCOwner != nullptr && mpLinkCallback != nullptr) {
            bool link = (mpLCOwner->*mpLinkCallback)(*next, *current);
            return link;
        }
    }
    return true;
}

f32 cAIPathTrace::HeuristicFunc(MtObject* adr1, MtObject* adr2) {
    f32 f = 0.0f;
    if (adr1 != nullptr) {
        if (adr2 != nullptr) {
            if (adr1->getDTI().mID == cAISvPathFinding::Node::DTI.mID || adr1->getDTI().mpParent->mID == cAISvPathFinding::Node::DTI.mID) {
                cAISvPathFinding::Node* node1 = static_cast<cAISvPathFinding::Node*>(adr1);
                cAISvPathFinding::Node* node2 = static_cast<cAISvPathFinding::Node*>(adr2);
                f = (node1->mPos - node2->mPos).length() * 0.01f;
            }
        } else {
            f = 0.0f;
        }
    }
    return f;
}

bool cAIPathTrace::AreaRegionFunc(MtObject*, MtObject*, bool&, bool&, MtObject*) {
    return true;
}

bool cAIPathTrace::SizeEvaluateFunc(MtObject* adr1, u32 index) {
    if (mSizeEnable) {
        const MtDTI& t0 = adr1->getDTI();
        if (t0.mID == cAISvPathFinding::Node::DTI.mID) {
            cAISvPathFinding::Node* pNode = static_cast<cAISvPathFinding::Node*>(adr1);
            f32 size = pNode->mpLink[index].mSize;
            if (0.001f > size) {
                return true;
            } else {
                f32 height = pNode->mpLink[index].mHeight;
                if (0.001f > height) {
                    return true;
                } else {
                    if ((size + 0.001f) > mLinkSize) {
                        if ((height + 0.001f) > mLinkHeight) {
                            return true;
                        }
                    }
                    return false;
                }
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

MtObject* cAIPathTrace::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cAIPathTrace::TracePoint::getDTI() const {
    return cAIPathTrace::TracePoint::DTI;
}

MtObject* cAIPathTrace::TracePoint::MyDTI::newInstance() const {
    return new (16u) cAIPathTrace::TracePoint;
}

const MtDTI& cAIWayGraphTrace::getDTI() const {
    return cAIWayGraphTrace::DTI;
}

__attribute__((weak)) void cAIWayGraphTrace::createJobList(cAITaskJobPrimList& list) {
    DDON_STUB("cAIWayGraphTrace::createJobList")
    /* stub */
}

__attribute__((weak)) u32 cAIWayGraphTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    DDON_STUB("cAIWayGraphTrace::trace")
    return {};
}

__attribute__((weak)) bool cAIWayGraphTrace::setNode(const MtVector3& sPos, const MtVector3& ePos, bool f) {
    DDON_STUB("cAIWayGraphTrace::setNode")
    return {};
}

cAISvPathFinding::Node* cAIWayGraphTrace::getResultNode(u32 index) {
    if (index < mCompResult.mLength) {
        return static_cast<cAISvPathFinding::Node*>(mCompResult.mpArray[index]);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void cAIWayGraphTrace::searchNodeJob_H() {
    DDON_STUB("cAIWayGraphTrace::searchNodeJob_H")
    /* stub */
}

void cAIWayGraphTrace::searchNodeJob_LS() {
    // Approximate from the ELF
    if (mpStart[0] == nullptr) {
        nextJob();
        return;
    } else {
        if (mpEnd[0] == nullptr) {
            nextJob();
            return;
        } else {
            if (mpStart[0] == mpEnd[0]) {
                nextJob();
                return;
            } else {
                if (mSearchState == 1) {
                    cAIService* v0_0;
                    if (mpPath != nullptr) {
                        v0_0 = mpPath;
                    } else {
                        v0_0 = (sAI::mpInstance)->sAI::getService(cAISvWayPointGraph::DTI, static_cast<MT_CTSTR>(nullptr));
                    }
                    if (v0_0 == nullptr) {
                        nextJob();
                        return;
                    }
                    unsigned short v2_0;
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 80)) == 0) {
                        v2_0 = 0;
                    } else {
                        v2_0 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 80)) + 160);
                    }
                    mNumberOfNode = static_cast<u32>(v2_0);
                    if (!nodeInitialize(mpStart[0], mpEnd[0], mSearchState, false)) {
                        mSearchCount = 0;
                        mSearchState = 1;
                        nextJob();
                    }
                } else {
                    if (mSearchState == 2) {
                        nextJob();
                        return;
                    }
                }
            }
        }
    }
    u32 t0 = search();
    mSearchState = t0;
    if (mSearchState != 2) {
        if ((t0 & 16u) == 0) {
            return;
        }
    } else {
        u32 n = mNumberOfAStar;
        if (n != 0) {
            for (unsigned int i4_3 = 0;;) {
                MtObject* t1 = getResult(i4_3, true);
                u32 t2 = mLowResult.mLength;
                u32 t3 = mLowResult.mBufsiz;
                if (t2 < t3) {
                    mLowResult.mLength = t2 + 1u;
                    mLowResult.mpArray[t2] = t1;
                } else {
                    void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
                    memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
                    memcpy(t4, static_cast<const void*>(mLowResult.mpArray), static_cast<size_t>(mLowResult.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLowResult.mpArray));
                    mLowResult.mpArray = static_cast<MtObject* *>(t4);
                    mLowResult.mBufsiz = t3 + 32u;
                    u32 t5 = mLowResult.mLength;
                    mLowResult.mLength = t5 + 1u;
                    mLowResult.mpArray[t5] = t1;
                }
                if (mNumberOfAStar != (i4_3 + 1u)) {
                    i4_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    mSearchCount = 0;
    mSearchState = 1;
    nextJob();
}

__attribute__((weak)) void cAIWayGraphTrace::searchNodeJob_LE() {
    DDON_STUB("cAIWayGraphTrace::searchNodeJob_LE")
    /* stub */
}

__attribute__((weak)) void cAIWayGraphTrace::searchNodeJob_L() {
    DDON_STUB("cAIWayGraphTrace::searchNodeJob_L")
    /* stub */
}

__attribute__((weak)) void cAIWayGraphTrace::createPath() {
    DDON_STUB("cAIWayGraphTrace::createPath")
    /* stub */
}

__attribute__((weak)) bool cAIWayGraphTrace::getProjectionPos(const MtVector3& pos, MtVector3& tPos) {
    DDON_STUB("cAIWayGraphTrace::getProjectionPos")
    return {};
}

void cAIWayGraphTrace::reset(bool f) {
    mSearchCount = 0;
    if (mCompResult.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCompResult.mpArray));
    }
    mCompResult.mpArray = nullptr;
    mCompResult.mLength = 0;
    mCompResult.mBufsiz = 0;
    this->cAIPathTrace::reset(f);
}

MtObject* cAIWayGraphTrace::MyDTI::newInstance() const {
    return new (16u) cAIWayGraphTrace;
}

const MtDTI& cAIWayPathTrace::getDTI() const {
    return cAIWayPathTrace::DTI;
}

__attribute__((weak)) void cAIWayPathTrace::createJobList(cAITaskJobPrimList& list) {
    DDON_STUB("cAIWayPathTrace::createJobList")
    /* stub */
}

__attribute__((weak)) u32 cAIWayPathTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    DDON_STUB("cAIWayPathTrace::trace")
    return {};
}

cAISvPathFinding::Node* cAIWayPathTrace::getResultNode(u32 index) {
    if (mEnableCurve) {
        if ((index % mNumberOfCurvePoint) < mNumberOfAStar) {
            return static_cast<cAISvPathFinding::Node*>(getResult(index % mNumberOfCurvePoint, true));
        }
    } else {
        if (index < mNumberOfAStar) {
            return static_cast<cAISvPathFinding::Node*>(getResult(index, true));
        }
    }
    return nullptr;
}

__attribute__((weak)) void cAIWayPathTrace::searchNodeJob() {
    DDON_STUB("cAIWayPathTrace::searchNodeJob")
    /* stub */
}

__attribute__((weak)) void cAIWayPathTrace::createPath() {
    DDON_STUB("cAIWayPathTrace::createPath")
    /* stub */
}

__attribute__((weak)) bool cAIWayPathTrace::getProjectionPos(const MtVector3& pos, MtVector3& tPos) {
    DDON_STUB("cAIWayPathTrace::getProjectionPos")
    return {};
}

MtObject* cAIWayPathTrace::MyDTI::newInstance() const {
    return new (16u) cAIWayPathTrace;
}

inline cAIPathTrace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPathTrace::MyDTI cAIPathTrace::DTI("cAIPathTrace", &::cAIAStar::DTI, 752ul, 0u, 1u);

inline cAIPathTrace::TracePoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPathTrace::TracePoint::MyDTI cAIPathTrace::TracePoint::DTI("cAIPathTrace::TracePoint", &::MtObject::DTI, 48ul, 0u, 0u);

inline cAINavPathTrace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAINavPathTrace::MyDTI cAINavPathTrace::DTI("cAINavPathTrace", &::cAIPathTrace::DTI, 816ul, 0u, 0u);

inline cAINavMultiPathTrace::MultiTracePoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAINavMultiPathTrace::MultiTracePoint::MyDTI cAINavMultiPathTrace::MultiTracePoint::DTI("cAINavMultiPathTrace::MultiTracePoint", &::cAIPathTrace::TracePoint::DTI, 64ul, 0u, 0u);

inline cAINavMultiPathTrace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAINavMultiPathTrace::MyDTI cAINavMultiPathTrace::DTI("cAINavMultiPathTrace", &::cAINavPathTrace::DTI, 1024ul, 0u, 0u);

inline cAIWayPathTrace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIWayPathTrace::MyDTI cAIWayPathTrace::DTI("cAIWayPathTrace", &::cAIPathTrace::DTI, 752ul, 0u, 0u);

inline cAIWayGraphTrace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIWayGraphTrace::MyDTI cAIWayGraphTrace::DTI("cAIWayGraphTrace", &::cAIPathTrace::DTI, 880ul, 0u, 0u);

inline cAIFieldPathTrace::FieldTracePoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIFieldPathTrace::FieldTracePoint::MyDTI cAIFieldPathTrace::FieldTracePoint::DTI("cAIFieldPathTrace::FieldTracePoint", &::cAIPathTrace::TracePoint::DTI, 64ul, 0u, 0u);

inline cAIFieldPathTrace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIFieldPathTrace::MyDTI cAIFieldPathTrace::DTI("cAIFieldPathTrace", &::cAIWayPathTrace::DTI, 800ul, 0u, 0u);

inline bool cAIPathTrace::isInterruption(cAIGraph::Node* pCurrent, cAIGraph::Node* pNext) {
    if (pCurrent != nullptr && pNext != nullptr) {
        for (cAIGraph::Link* pLink = pCurrent->mpLink; pLink != nullptr; pLink = pLink->mpNext) {
            if (pLink->mpCurrent == pNext && !pLink->mEnable) {
                return true;
            }
        }
    }
    return false;
}

