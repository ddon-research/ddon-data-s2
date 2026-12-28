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

MtObject* cAIPathTrace::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* cAIPathTrace::TracePoint::MyDTI::newInstance() const {
    return new (16u) cAIPathTrace::TracePoint;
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

void cAIPathTrace::createProperty(MtPropertyList& s) {
    s << MtProperty(this, "mStartPos", &mStartPos, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "mpStartNode", reinterpret_cast<MtObject**>(&mpStartNode), MtProperty::ATTR_NOSERIALIZE, 0);
    
    s << MtProperty(this, "mEndPos", &mEndPos, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "mpEndNode", reinterpret_cast<MtObject**>(&mpEndNode), MtProperty::ATTR_NOSERIALIZE, 0);
    
    s << MtProperty(this, "mDynamicPathEnable", &mDynamicPathEnable, 0, 0);
    
    s << MtProperty(this, "mWeight", &mWeight, 0, 0);
    s << MtProperty(this, "mNumberOfCurvePoint", &mNumberOfCurvePoint, 0, 0);
    s << MtProperty(this, "mSlope", &mSlope, 0, 0);
    s << MtProperty(this, "mEnableCurve", &mEnableCurve, 0, 0);
    s << MtProperty(this, "mEnableAxisY", &mEnableAxisY, 0, 0);
    
    cAIAStar::createProperty(s);
    
    MtProperty* pp = s.find(MtProperty::TYPE_GROUP, "AI Task");
    if (pp != nullptr) {
        pp->setAttr(MtProperty::ATTR_NOSERIALIZE);
    }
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

__attribute__((weak)) u32 cAIPathTrace::pathComposition(u32 sIndex, u32 gIndex, const MtVector3& pos) {
    DDON_STUB("cAIPathTrace::pathComposition")
    return {};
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

__attribute__((weak)) void cAIPathTrace::reset(bool f) {
    DDON_STUB("cAIPathTrace::reset")
    /* stub */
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

MtObject* cAINavPathTrace::MyDTI::newInstance() const {
    return new (16u) cAINavPathTrace;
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

__attribute__((weak)) void cAINavPathTrace::createStraightPathToRandom(const MtVector3& startpos) {
    DDON_STUB("cAINavPathTrace::createStraightPathToRandom")
    /* stub */
}

__attribute__((weak)) void cAINavPathTrace::createStraightPath(const MtVector3& startPos) {
    DDON_STUB("cAINavPathTrace::createStraightPath")
    /* stub */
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

void cAINavPathTrace::AreaStatusFunc(u8* statusFlag, MtObject* result, u32 rnum) {
    cAIAStar::AStarResult* r = static_cast<cAIAStar::AStarResult*>(result);
    for (u32 i = 0; i < rnum; i++) {
        cAISvNavPathFinding::NavArea* area = static_cast<cAISvNavPathFinding::NavArea*>(r[i].mpNode->mpCurrent);
        for (u32 j = area->mFirst; j < area->mLast; j++) {
            statusFlag[j] = 0;
        }
        if (i == 0) {
            cAISvNavPathFinding::NavArea* pParent = area->mpParent;
            if (pParent != nullptr) {
                for (u32 j = pParent->mMiddle; j < pParent->mLast; j++) {
                    statusFlag[j] = 0;
                }
            }
        }
    }
}

MtObject* cAINavMultiPathTrace::MultiTracePoint::MyDTI::newInstance() const {
    return new (16u) cAINavMultiPathTrace::MultiTracePoint;
}

MtObject* cAINavMultiPathTrace::MyDTI::newInstance() const {
    return new (16u) cAINavMultiPathTrace;
}

cAINavMultiPathTrace::~cAINavMultiPathTrace() {
    mTempNode[0].removeData();
    mTempNode[1].removeData();
}

void cAINavMultiPathTrace::createJobList(cAITaskJobPrimList& list) {
    list << new (16u) cAITaskJobPrim(0u, 0u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAINavMultiPathTrace::searchNodeJob));
    list << new (16u) cAITaskJobPrim(0u, 1u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAINavMultiPathTrace::straightJob));
}

void cAINavMultiPathTrace::searchNodeJob() {
    switch (mSearchState) {
    case STATE_WAIT:
    case STATE_AREA_SUCCSES: {
        cAISvPathManager* pFind;
        if (mpPath == nullptr) {
            pFind = static_cast<cAISvPathManager*>(sAI::getInstance()->getService(cAISvPathManager::DTI, nullptr));
        } else {
            pFind = mpPathManager;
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

__attribute__((weak)) void cAINavMultiPathTrace::straightJob() {
    DDON_STUB("cAINavMultiPathTrace::straightJob")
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

MtVector3 cAINavMultiPathTrace::getTracePos(u32 index) {
    if (index >= mTracePoint.length()) {
        return MtVector3::Zero;
    }
    MultiTracePoint* pPoint = static_cast<MultiTracePoint*>(mTracePoint[index]);
    cAISvPathManager::PartsInfo* pInfo = mpPathManager->getParts(pPoint->mPartsIndex);
    MtMatrix mat = mpPathManager->getService(pInfo->getService())->getMatrix(pInfo->getMatrixID());
    MtVector3 pos = pPoint->mPos.transformCoord(mat);
    return pos;
}

void cAINavMultiPathTrace::EvaluateFunc(MtObject* adr1, f32& cost) {
    cAIGraph::Node* pNode = static_cast<cAIGraph::Node*>(adr1);
    if (pNode->mpCurrent->getDTI().getID() == cAISvPathFinding::Node::DTI.getID() || pNode->mpCurrent->getDTI().mpParent->getID() == cAISvPathFinding::Node::DTI.getID()) {
        cAISvPathFinding::Node* pNav = static_cast<cAISvPathFinding::Node*>(pNode->mpCurrent);
        cAISvPathManager::PartsInfo* pInfo = mpPathManager->getParts(pNode->mpParent->getData());
        cAISvPathManager::PartsInfo::Node* pPartsNode = pInfo->getNode(pNav->mNodeIndex);
        if (pPartsNode != nullptr) {
            copyNode(pNav, pPartsNode, mTempNode[0]);
            if (mpNCOwner != nullptr && mpNodeCallback != nullptr) {
                (mpNCOwner->*mpNodeCallback)(mTempNode[0], cost);
            }
        }
    }
}

void cAINavMultiPathTrace::copyNode(cAISvPathFinding::Node* pMaster, cAISvPathManager::PartsInfo::Node* pData, cAISvPathFinding::Node& Node) {
    Node.mNodeIndex = pMaster->mNodeIndex;
    Node.mPos = pMaster->mPos;
    if (pMaster->mNumberOfAttr != Node.mNumberOfAttr) {
        if (Node.mpNodeAttr) {
            MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memFree(Node.mpNodeAttr);
            Node.mpNodeAttr = nullptr;
        }
        Node.mNumberOfAttr = pMaster->mNumberOfAttr;
        if (Node.mNumberOfAttr) {
            Node.mpNodeAttr = static_cast<u32*>(MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memAlloc(sizeof(u32) * Node.mNumberOfAttr, 16));
        }
    }
    if (pMaster->mNumberOfLink != Node.mNumberOfLink) {
        if (Node.mpLink) {
            for (u32 i = 0; i < Node.mNumberOfLink; i++) {
                if (Node.mpLink[i].mpAttr) {
                    MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memFree(Node.mpLink[i].mpAttr);
                    Node.mpLink[i].mpAttr = nullptr;
                }
            }
            MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memFree(Node.mpLink);
            Node.mpLink = nullptr;
        }
        Node.mNumberOfLink = pMaster->mNumberOfLink;
        if (Node.mNumberOfLink) {
            Node.mpLink = static_cast<cAISvPathFinding::Link*>(MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memAlloc(sizeof(cAISvPathFinding::Link) * Node.mNumberOfLink, 16));
            for (u32 i = 0; i < Node.mNumberOfLink; i++) {
                Node.mpLink[i].mNumberOfAttribute = pMaster->mpLink[i].mNumberOfAttribute;
                if (Node.mpLink[i].mNumberOfAttribute) {
                    Node.mpLink[i].mpAttr = static_cast<u32*>(MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memAlloc(sizeof(u32) * Node.mpLink[i].mNumberOfAttribute, 16));
                }
            }
        }
    } else {
        for (u32 i = 0; i < pMaster->mNumberOfLink; i++) {
            if (pMaster->mpLink[i].mNumberOfAttribute != Node.mpLink[i].mNumberOfAttribute) {
                if (Node.mpLink[i].mpAttr) {
                    MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memFree(Node.mpLink[i].mpAttr);
                    Node.mpLink[i].mpAttr = nullptr;
                }
                Node.mpLink[i].mNumberOfAttribute = pMaster->mpLink[i].mNumberOfAttribute;
                if (Node.mpLink[i].mNumberOfAttribute) {
                    Node.mpLink[i].mpAttr = static_cast<u32*>(MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memAlloc(sizeof(u32) * Node.mpLink[i].mNumberOfAttribute, 16));
                }
            }
        }
    }
    Node.mNumberOfAttr = pMaster->mNumberOfAttr;
    for (u32 i = 0; i < pMaster->mNumberOfAttr; i++) {
        Node.mpNodeAttr[i] = pData->mpNodeAttribute[i];
    }
    Node.mNumberOfLink = pMaster->mNumberOfLink;
    for (u32 i = 0; i < pMaster->mNumberOfLink; i++) {
        Node.mpLink[i].mCost = pMaster->mpLink[i].mCost;
        Node.mpLink[i].mLowNode = pMaster->mpLink[i].mLowNode;
        Node.mpLink[i].mNodeIndex = pMaster->mpLink[i].mNodeIndex;
        Node.mpLink[i].mNumberOfAttribute = pData->mpLink[i].mNumberOfAttribute;
        for (u32 j = 0; j < Node.mpLink[i].mNumberOfAttribute; j++) {
            Node.mpLink[i].mpAttr[j] = pData->mpLink[i].mpLinkAttribute[j];
        }
    }
}

bool cAINavMultiPathTrace::LinkEvaluateFunc(MtObject* adr1, MtObject* adr2) {
    cAIGraph::Node* pNode1 = static_cast<cAIGraph::Node*>(adr1);
    cAIGraph::Node* pNode2 = static_cast<cAIGraph::Node*>(adr2);
    if (pNode1->mpCurrent != nullptr && pNode2->mpCurrent != nullptr) {
        if (pNode1->mpCurrent->getDTI().getID() == cAISvPathFinding::Node::DTI.getID() || pNode1->mpCurrent->getDTI().mpParent->getID() == cAISvPathFinding::Node::DTI.getID()) {
            cAISvPathFinding::Node* next = static_cast<cAISvPathFinding::Node*>(pNode1->mpCurrent);
            cAISvPathFinding::Node* current = static_cast<cAISvPathFinding::Node*>(pNode2->mpCurrent);
            cAISvPathManager::PartsInfo* pInfo1 = mpPathManager->getParts(pNode1->mpParent->getData());
            cAISvPathManager::PartsInfo* pInfo2 = mpPathManager->getParts(pNode2->mpParent->getData());
            cAISvPathManager::PartsInfo::Node* pPartsNode1 = pInfo1->getNode(next->mNodeIndex);
            cAISvPathManager::PartsInfo::Node* pPartsNode2 = pInfo2->getNode(current->mNodeIndex);
            if (pPartsNode1 != nullptr && pPartsNode2 != nullptr) {
                copyNode(next, pPartsNode1, mTempNode[0]);
                copyNode(current, pPartsNode2, mTempNode[1]);
                if (mpLCOwner != nullptr && mpLinkCallback != nullptr) {
                    bool link = (mpLCOwner->*mpLinkCallback)(mTempNode[0], mTempNode[1]);
                    return link;
                }
            } else {
                return false;
            }
        }
    }
    return true;
}

__attribute__((weak)) void cAINavMultiPathTrace::createPartsStraight(u32 start, u32 end) {
    DDON_STUB("cAINavMultiPathTrace::createPartsStraight")
    /* stub */
}

MtObject* cAIWayPathTrace::MyDTI::newInstance() const {
    return new (16u) cAIWayPathTrace;
}

void cAIWayPathTrace::createJobList(cAITaskJobPrimList& list) {
    list << new (16u) cAITaskJobPrim(0u, 0u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIWayPathTrace::searchNodeJob));
    list << new (16u) cAITaskJobPrim(0u, 1u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIWayPathTrace::createPath));
}

void cAIWayPathTrace::searchNodeJob() {
    switch (mSearchState) {
    case STATE_WAIT: {
        cAISvPathFinding* pFind = mpPath;
        if (pFind == nullptr) {
            pFind = static_cast<cAISvPathFinding*>(sAI::getInstance()->getService(cAISvWayPathFinding::DTI, nullptr));
        }
        if (pFind != nullptr) {
            setNumberOfNode(pFind->getNumberOfNode());
            if (nodeInitialize(mpStartNode, mpEndNode, mSearchState, false)) {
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

__attribute__((weak)) void cAIWayPathTrace::createPath() {
    DDON_STUB("cAIWayPathTrace::createPath")
    /* stub */
}

bool cAIWayPathTrace::getProjectionPos(const MtVector3& pos, MtVector3& tPos) {
    MtLineSegment line(pos, MtVector3(pos.x, -pos.y, pos.z));
    sCollision::TriangleInfo Info;
    if (!sCollision::getInstance()->findIntersection(line, false, &Info, sCollision::Param::Default)) {
        tPos = pos;
        return false;
    }
    tPos = Info.getHitPos();
    return true;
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

MtObject* cAIWayGraphTrace::MyDTI::newInstance() const {
    return new (16u) cAIWayGraphTrace;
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

void cAIWayGraphTrace::createJobList(cAITaskJobPrimList& list) {
    list << new (16u) cAITaskJobPrim(0u, 0u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIWayGraphTrace::searchNodeJob_H));
    list << new (16u) cAITaskJobPrim(0u, 1u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIWayGraphTrace::searchNodeJob_LS));
    list << new (16u) cAITaskJobPrim(0u, 2u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIWayGraphTrace::searchNodeJob_L));
    list << new (16u) cAITaskJobPrim(0u, 3u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIWayGraphTrace::searchNodeJob_LE));
    list << new (16u) cAITaskJobPrim(0u, 4u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIWayGraphTrace::createPath));
}

__attribute__((weak)) void cAIWayGraphTrace::searchNodeJob_H() {
    DDON_STUB("cAIWayGraphTrace::searchNodeJob_H")
    /* stub */
}

void cAIWayGraphTrace::searchNodeJob_LS() {
    if (mpStart[0] == nullptr || mpEnd[0] == nullptr || mpStart[0] == mpEnd[0]) {
        nextJob();
        return;
    }
    if (mSearchState == STATE_WAIT) {
        cAISvWayPointGraph* pFind = static_cast<cAISvWayPointGraph*>(mpPath);
        if (pFind == nullptr) {
            pFind = static_cast<cAISvWayPointGraph*>(sAI::getInstance()->getService(cAISvWayPointGraph::DTI, nullptr));
        }
        if (pFind == nullptr) {
            nextJob();
            return;
        }
        mNumberOfNode = pFind->getNumberOfArea();
        if (!nodeInitialize(mpStart[0], mpEnd[0], mSearchState, false)) {
            mSearchCount = 0;
            mSearchState = STATE_WAIT;
            nextJob();
        }
    } else if (mSearchState == STATE_SUCCSES) {
        nextJob();
        return;
    }
    mSearchState = search();
    if (mSearchState == STATE_SUCCSES) {
        u32 n = mNumberOfAStar;
        for (u32 i = 0; i < n; i++) {
            mLowResult.add(getResult(i, true));
        }
        mSearchCount = 0;
        mSearchState = STATE_WAIT;
        nextJob();
    } else if ((mSearchState & STATE_FAILED) != 0) {
        mSearchCount = 0;
        mSearchState = STATE_WAIT;
        nextJob();
    }
}

void cAIWayGraphTrace::searchNodeJob_L() {
    if (mSearchState == STATE_SUCCSES) {
        nextJob();
        return;
    }
    if (mSearchCount < mCompResult.length() - 1) {
        cAISvWayPointGraph* pFind = static_cast<cAISvWayPointGraph*>(mpPath);
        if (pFind == nullptr) {
            pFind = static_cast<cAISvWayPointGraph*>(sAI::getInstance()->getService(cAISvWayPointGraph::DTI, nullptr));
        }
        cAISvPathFinding::Node* pHSNode = static_cast<cAISvPathFinding::Node*>(mCompResult.at(mSearchCount));
        cAISvPathFinding::Node* pHENode = static_cast<cAISvPathFinding::Node*>(mCompResult.at(mSearchCount + 1));
        if (mSearchState == STATE_WAIT) {
            s32 LowIndex = -1;
            for (u32 i = 0; i < pHSNode->mNumberOfLink; i++) {
                for (u32 j = 0; j < pHENode->mNumberOfLink; j++) {
                    if (pHSNode->mpLink[i].mNodeIndex == pHENode->mNodeIndex) {
                        LowIndex = pHSNode->mpLink[i].mLowNode;
                        break;
                    }
                }
                if (LowIndex >= 0) {
                    break;
                }
            }
            if (LowIndex >= 0) {
                cAIGraph::Node* pSNode = pFind->getLowGraph(LowIndex, 0);
                cAIGraph::Node* pENode = pFind->getLowGraph(LowIndex, 1);
                MtVector3 l0 = static_cast<cAISvPathFinding::Node*>(pSNode->mpCurrent)->mPos - pHSNode->mPos;
                MtVector3 l1 = static_cast<cAISvPathFinding::Node*>(pENode->mpCurrent)->mPos - pHSNode->mPos;
                if (l0.lengthSq() > l1.lengthSq()) {
                    cAIGraph::Node* pNode = pSNode;
                    pSNode = pENode;
                    pENode = pNode;
                }
                u32 s = 0;
                u32 e = 0;
                pFind->getLowNodeArea(LowIndex, s, e);
                if (mSearchCount == 0 && mpStart[0] != nullptr) {
                    if (s <= mpStart[0]->mID && mpStart[0]->mID < e) {
                        pSNode = mpStart[0];
                    }
                }
                if (mSearchCount == mCompResult.length() - 2 && mpEnd[2] != nullptr) {
                    if (s <= mpEnd[2]->mID && mpEnd[2]->mID < e) {
                        pENode = mpEnd[2];
                    }
                }
                mNumberOfNode = pFind->getNumberOfArea();
                if (!nodeInitialize(pSNode, pENode, mSearchState, false)) {
                    if (mpHashTable == nullptr || mpStateFlag == nullptr) {
                        mSearchState = STATE_FAILED_MEMORY;
                        doneTask();
                    }
                }
            } else {
                mLowResult.add(pHSNode);
                mLowResult.add(pHENode);
            }
        }
        mSearchState = search();
        if (mSearchState == STATE_SUCCSES) {
            u32 n = mNumberOfAStar;
            for (u32 i = 0; i < n; i++) {
                mLowResult.add(getResult(i, true));
            }
        }
        if (mSearchState != STATE_CONTINUE) {
            mSearchState = STATE_WAIT;
            mSearchCount++;
        }
    } else {
        mSearchCount = 0;
        mSearchState = STATE_WAIT;
        nextJob();
    }
}

void cAIWayGraphTrace::searchNodeJob_LE() {
    if (mSearchState == STATE_SUCCSES) {
        nextJob();
        return;
    }
    if (mpStart[2] != nullptr && mpEnd[2] != nullptr && mpStart[2] != mpEnd[2] && mSearchState == STATE_WAIT) {
        cAISvWayPointGraph* pFind = static_cast<cAISvWayPointGraph*>(mpPath);
        if (pFind == nullptr) {
            pFind = static_cast<cAISvWayPointGraph*>(sAI::getInstance()->getService(cAISvWayPointGraph::DTI, nullptr));
        }
        if (pFind != nullptr) {
            mNumberOfNode = pFind->getNumberOfArea();
            if (!nodeInitialize(mpStart[2], mpEnd[2], mSearchState, false)) {
                if (mpHashTable == nullptr || mpStateFlag == nullptr) {
                    mSearchState = STATE_FAILED_MEMORY;
                    doneTask();
                }
            }
        }
    }
    mSearchState = search();
    if (mSearchState == STATE_SUCCSES) {
        u32 n = mNumberOfAStar;
        for (u32 i = 0; i < n; i++) {
            mLowResult.add(getResult(i, true));
        }
    }
    if (mSearchState == STATE_CONTINUE) {
        return;
    }
    mCompResult.clear(true);
    for (u32 i = 0; i < mLowResult.length(); i++) {
        mCompResult.add(mLowResult[i]);
    }
    mLowResult.clear(true);
    if (mCompResult.length() != 0) {
        mSearchState = STATE_SUCCSES;
    } else if (mpStart[2] == mpEnd[2]) {
        mSearchState = STATE_FAILED_SAME_NODE;
    } else {
        mSearchState = STATE_FAILED;
    }
    nextJob();
}

__attribute__((weak)) void cAIWayGraphTrace::createPath() {
    DDON_STUB("cAIWayGraphTrace::createPath")
    /* stub */
}

bool cAIWayGraphTrace::getProjectionPos(const MtVector3& pos, MtVector3& tPos) {
    MtLineSegment line(pos, MtVector3(pos.x, -pos.y, pos.z));
    sCollision::TriangleInfo Info;
    if (!sCollision::getInstance()->findIntersection(line, false, &Info, sCollision::Param::Default)) {
        tPos = pos;
        return false;
    }
    tPos = Info.getHitPos();
    return true;
}

u32 cAIWayGraphTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    cAISvPathFinding* pFind = mpPath;
    if (pFind == nullptr) {
        pFind = static_cast<cAISvPathFinding*>(sAI::getInstance()->getService(cAISvWayPointGraph::DTI, nullptr));
    }
    
    bool enableWldOfs = pFind->isEnableWorldOffset();
    MtVector3 wldOfs = pFind->getWorldOffset();
    MtVector3 lPos = pos;
    if (enableWldOfs) {
        lPos.x -= wldOfs.x;
        lPos.y -= wldOfs.y;
        lPos.z -= wldOfs.z;
    }
    
    if ((mSearchState & (STATE_WAIT | STATE_CONTINUE)) ||
        mTaskStatus == TASK_ST_WORKING ||
        ((mSearchState & STATE_SUCCSES) && mTracePoint.length() == 0)) {
        if (mpStartNode == nullptr || mpEndNode == nullptr) {
            return TRACE_NONE;
        }
        moveTask();
        if (mBackCheck) {
            if (mTracePoint.length() > 0 && mNumberOfAStar >= 2) {
                cAISvPathFinding::Node* pResult0 = static_cast<cAISvPathFinding::Node*>(getResult(0, true));
                if (pResult0->mNodeIndex == mPreBackIndex) {
                    cAISvPathFinding::Node* pResult1 = static_cast<cAISvPathFinding::Node*>(getResult(1, true));
                    if (pResult1->mNodeIndex == mPreFrontIndex) {
                        mIndex++;
                    }
                }
            }
        }
    }
    
    if (mTracePoint.length() > 0) {
        if (mInterruption && isInterruption(pFind)) {
            reset(true);
            return TRACE_INTERRUPTION;
        }
    
        cAIPathTrace::TracePoint* pPoint = static_cast<cAIPathTrace::TracePoint*>(mTracePoint.at(mIndex));
        dest.x = pPoint->mPos.x;
        dest.y = pPoint->mPos.y;
        dest.z = pPoint->mPos.z;
        dest.pad_ = 0.0f;
        if (enableWldOfs) {
            dest.x += wldOfs.x;
            dest.y += wldOfs.y;
            dest.z += wldOfs.z;
        }
    
        f32 rSq = r * r;
        while (true) {
            bool hit = false;
            if (mGeometry && pPoint->mpData != nullptr && reinterpret_cast<MtGeometry*>(pPoint->mpData)->isIntersect(lPos)) {
                hit = true;
            } else {
                f32 dx = pPoint->mPos.x - lPos.x;
                f32 dy = pPoint->mPos.y - lPos.y;
                f32 dz = pPoint->mPos.z - lPos.z;
                if (rSq > dx * dx + dy * dy + dz * dz) {
                    hit = true;
                }
            }
            if (!hit) {
                return TRACE_CONTINUE;
            }
    
            if (mInterruption) {
                mCurrentTime = 0.0f;
            }
            mIndex++;
            if (mIndex >= mTracePoint.length()) {
                mCompResult.clear(true);
                mTracePoint.deleteAll(true);
                reset(true);
                return TRACE_END;
            }
            if (!f) {
                return TRACE_CONTINUE;
            }
    
            pPoint = static_cast<cAIPathTrace::TracePoint*>(mTracePoint.at(mIndex));
            dest.x = pPoint->mPos.x;
            dest.y = pPoint->mPos.y;
            dest.z = pPoint->mPos.z;
            dest.pad_ = 0.0f;
            if (enableWldOfs) {
                dest.x += wldOfs.x;
                dest.y += wldOfs.y;
                dest.z += wldOfs.z;
            }
        }
    } else {
        if (mTaskStatus == TASK_ST_LAUNCH) {
            return TRACE_SEARCH;
        }
        return TRACE_NONE;
    }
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

MtObject* cAIFieldPathTrace::FieldTracePoint::MyDTI::newInstance() const {
    return new (16u) cAIFieldPathTrace::FieldTracePoint;
}

MtObject* cAIFieldPathTrace::MyDTI::newInstance() const {
    return new (16u) cAIFieldPathTrace;
}

void cAIFieldPathTrace::createJobList(cAITaskJobPrimList& list) {
    list << new (16u) cAITaskJobPrim(0u, 0u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIFieldPathTrace::searchNodeJob));
    list << new (16u) cAITaskJobPrim(0u, 1u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIFieldPathTrace::createPath));
}

void cAIFieldPathTrace::searchNodeJob() {
    switch (mSearchState) {
    case STATE_WAIT:
    case STATE_AREA_SUCCSES: {
        cAISvOpenField* pFind;
        if (mpPath == nullptr) {
            pFind = static_cast<cAISvOpenField*>(sAI::getInstance()->getService(cAISvOpenField::DTI, nullptr));
        } else {
            pFind = mpField;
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

MtVector3 cAIFieldPathTrace::getTracePos(u32 index) {
    if (index >= mTracePoint.length()) {
        return MtVector3::Zero;
    }
    FieldTracePoint* pPoint = static_cast<FieldTracePoint*>(mTracePoint[index]);
    cAISvOpenField* pField = mpField;
    if (pField == nullptr) {
        pField = static_cast<cAISvOpenField*>(sAI::getInstance()->getService(cAISvOpenField::DTI, nullptr));
    }
    cAISvWayPathFinding* pFind = pField->getPath(pPoint->mParent);
    MtVector3 pos = pPoint->mPos.transformCoord(pFind->getMatrix());
    return mEnableWorldOffset ? pos + mWorldOffset : pos;
}

const MtDTI& cAIPathTrace::getDTI() const {
    return cAIPathTrace::DTI;
}

u32 cAIPathTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    return 0;
}

cAISvPathFinding::Node* cAIPathTrace::getResultNode(u32 index) {
    return nullptr;
}

bool cAIPathTrace::getProjectionPos(const MtVector3& pos, MtVector3& tPos) {
    return false;
}

bool cAIPathTrace::isNode(const MtVector3& pos) {
    return false;
}

bool cAIPathTrace::AreaRegionFunc(MtObject*, MtObject*, bool&, bool&, MtObject*) {
    return true;
}

const MtDTI& cAIWayPathTrace::getDTI() const {
    return cAIWayPathTrace::DTI;
}

const MtDTI& cAIFieldPathTrace::getDTI() const {
    return cAIFieldPathTrace::DTI;
}

const MtDTI& cAINavPathTrace::getDTI() const {
    return cAINavPathTrace::DTI;
}

const MtDTI& cAINavMultiPathTrace::getDTI() const {
    return cAINavMultiPathTrace::DTI;
}

const MtDTI& cAIWayGraphTrace::getDTI() const {
    return cAIWayGraphTrace::DTI;
}

const MtDTI& cAIFieldPathTrace::FieldTracePoint::getDTI() const {
    return cAIFieldPathTrace::FieldTracePoint::DTI;
}

const MtDTI& cAIPathTrace::TracePoint::getDTI() const {
    return cAIPathTrace::TracePoint::DTI;
}

const MtDTI& cAINavMultiPathTrace::MultiTracePoint::getDTI() const {
    return cAINavMultiPathTrace::MultiTracePoint::DTI;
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

inline void* cAIFieldPathTrace::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAIFieldPathTrace::DTI.::MtDTI::getID());
}

inline void* cAIFieldPathTrace::FieldTracePoint::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAIFieldPathTrace::FieldTracePoint::DTI.::MtDTI::getID());
}

inline cAINavMultiPathTrace::cAINavMultiPathTrace() {
    mpPathManager = nullptr;
}

inline void* cAINavMultiPathTrace::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAINavMultiPathTrace::DTI.::MtDTI::getID());
}

inline void* cAINavMultiPathTrace::MultiTracePoint::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAINavMultiPathTrace::MultiTracePoint::DTI.::MtDTI::getID());
}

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

