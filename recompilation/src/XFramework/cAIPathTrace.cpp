// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cAIPathTrace.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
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
#include "cAISvPathFinding.h"
#include "cAITask.h"
#include "sAI.h"
#include "sCollision.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cAINavPathTrace::getDTI() const {
    return cAINavPathTrace::DTI;
}

void* cAINavPathTrace::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cAINavPathTrace::DTI)->memAlloc(sz, align, cAINavPathTrace::DTI.mID);
}

cAINavPathTrace::cAINavPathTrace() {
    DDON_STUB("cAINavPathTrace::cAINavPathTrace")
    /* stub */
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

__attribute__((weak)) void cAINavPathTrace::createJobList(cAITaskJobPrimList& list) {
    DDON_STUB("cAINavPathTrace::createJobList")
    /* stub */
}

__attribute__((weak)) bool cAINavPathTrace::setNode(const MtVector3& sPos, const MtVector3& ePos, bool f) {
    DDON_STUB("cAINavPathTrace::setNode")
    return {};
}

__attribute__((weak)) u32 cAINavPathTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    DDON_STUB("cAINavPathTrace::trace")
    return {};
}

cAISvPathFinding::Node* cAINavPathTrace::getResultNode(u32 index) {
    // Approximate from the ELF
    if (mEnableCurve) {
        if (index < mTracePoint.mLength) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mTracePoint.mpArray[index]) + 16)) < mNumberOfAStar) {
                return static_cast<cAISvPathFinding::Node*>(getResult(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mTracePoint.mpArray[index]) + 16), true));
            }
        }
    } else {
        if ((((mNumberOfAStar - 1u) < index) ? (mNumberOfAStar - 1u) : index) < mNumberOfAStar) {
            return static_cast<cAISvPathFinding::Node*>(getResult(((mNumberOfAStar - 1u) < index) ? (mNumberOfAStar - 1u) : index, true));
        }
    }
    return nullptr;
}

__attribute__((weak)) void cAINavPathTrace::preSearchNodeJob() {
    DDON_STUB("cAINavPathTrace::preSearchNodeJob")
    /* stub */
}

__attribute__((weak)) void cAINavPathTrace::searchAreaJob() {
    DDON_STUB("cAINavPathTrace::searchAreaJob")
    /* stub */
}

__attribute__((weak)) void cAINavPathTrace::searchNodeJob() {
    DDON_STUB("cAINavPathTrace::searchNodeJob")
    /* stub */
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

__attribute__((weak)) bool cAINavPathTrace::getProjectionPos(const MtVector3& pos, MtVector3& tPos) {
    DDON_STUB("cAINavPathTrace::getProjectionPos")
    return {};
}

__attribute__((weak)) bool cAINavPathTrace::isNode(const MtVector3& pos) {
    DDON_STUB("cAINavPathTrace::isNode")
    return {};
}

__attribute__((weak)) void cAINavPathTrace::setCurveNode(u32 index0, u32 index1, u32 num, MtArray* pA) {
    DDON_STUB("cAINavPathTrace::setCurveNode")
    /* stub */
}

__attribute__((weak)) void cAINavPathTrace::EvaluateFunc(MtObject* adr1, f32& cost) {
    DDON_STUB("cAINavPathTrace::EvaluateFunc")
    /* stub */
}

__attribute__((weak)) bool cAINavPathTrace::LinkEvaluateFunc(MtObject* adr1, MtObject* adr2) {
    DDON_STUB("cAINavPathTrace::LinkEvaluateFunc")
    return {};
}

__attribute__((weak)) bool cAINavPathTrace::AreaRegionFunc(MtObject* adr1, MtObject* adr2, bool& start, bool& end, MtObject* adr3) {
    DDON_STUB("cAINavPathTrace::AreaRegionFunc")
    return {};
}

__attribute__((weak)) void cAINavPathTrace::AreaStatusFunc(u8* statusFlag, MtObject* result, u32 rnum) {
    DDON_STUB("cAINavPathTrace::AreaStatusFunc")
    /* stub */
}

inline cAINavPathTrace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAINavPathTrace::MyDTI cAINavPathTrace::DTI("cAINavPathTrace", &::cAIPathTrace::DTI, 816ul, 0u, 0u);

__attribute__((weak)) MtObject* cAINavPathTrace::MyDTI::newInstance() const {
    DDON_STUB("cAINavPathTrace::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAIPathTrace::getDTI() const {
    return cAIPathTrace::DTI;
}

cAIPathTrace::cAIPathTrace() {
    DDON_STUB("cAIPathTrace::cAIPathTrace")
    /* stub */
}

__attribute__((noinline)) cAIPathTrace::~cAIPathTrace() {
    // Approximate from the ELF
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

__attribute__((weak)) bool cAIPathTrace::setNode(const MtVector3& sPos, const MtVector3& ePos, bool f) {
    DDON_STUB("cAIPathTrace::setNode")
    return {};
}

u32 cAIPathTrace::trace(MtVector3& dest, const MtVector3& pos, f32 r, bool f) {
    return 0;
}

cAISvPathFinding::Node* cAIPathTrace::getResultNode(u32 index) {
    return nullptr;
}

__attribute__((weak)) MtVector3 cAIPathTrace::getTracePos(u32 index) {
    DDON_STUB("cAIPathTrace::getTracePos")
    __builtin_unreachable();
}

__attribute__((weak)) void cAIPathTrace::reset(bool f) {
    DDON_STUB("cAIPathTrace::reset")
    /* stub */
}

__attribute__((weak)) void cAIPathTrace::createCurve() {
    DDON_STUB("cAIPathTrace::createCurve")
    /* stub */
}

__attribute__((weak)) bool cAIPathTrace::isInterruption(cAISvPathFinding* pFind) {
    DDON_STUB("cAIPathTrace::isInterruption")
    return {};
}

bool cAIPathTrace::DynamicPathJudge(const MtVector3& pos) {
    // Approximate from the ELF
    const f32 t0 = pos.x;
    const f32 t1 = pos.y;
    const f32 t2 = pos.z;
    sAI* t3 = sAI::mpInstance;
    cAIService* t4 = t3->getService(cAISvDynamicPathFinding::DTI, static_cast<MT_CTSTR>(nullptr));
    unsigned int v3_3;
    if (t4 == nullptr) {
        v3_3 = 0;
    } else {
        u32 GroupNum = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t4) + 68);
        if (GroupNum == 0) {
            v3_3 = 0;
        } else {
            float t6 = 1.0f;
            for (unsigned int i0_3 = 0;;) {
                s32 t7 = mCurrentGroup;
                if (t7 != static_cast<int>(i0_3)) {
                    cAISvDynamicPathFinding::GroupManagement::Group* pGroup = static_cast<cAISvDynamicPathFinding*>(t4)->getGroupPath(i0_3);
                    float t8 = 20.0f;
                    f32 t9 = pGroup->mAABB.maxpos.x;
                    f32 t10 = pGroup->mAABB.maxpos.y;
                    f32 t11 = pGroup->mAABB.maxpos.z;
                    float t12 = -20.0f;
                    f32 t13 = pGroup->mAABB.minpos.x;
                    f32 t14 = pGroup->mAABB.minpos.y;
                    f32 t15 = pGroup->mAABB.minpos.z;
                    if ((t1 + 1.0f) > (t8 + t10)) {
                    } else {
                        if ((((!(t0 > (t8 + t9)) && !(t2 > (t8 + t11))) && !((t12 + t13) > t0)) && !((t12 + t14) > (t1 + 1.0f))) && !((t12 + t15) > t2)) {
                            mCurrentGroup = static_cast<s32>(i0_3);
                            v3_3 = (i0_3 & 0xFFFFFF00u) | 1u;
                            return static_cast<bool>(static_cast<unsigned char>(v3_3));
                        }
                    }
                }
                if ((i0_3 + 1u) < GroupNum) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_3 = 0;
        }
    }
    return static_cast<bool>(static_cast<unsigned char>(v3_3));
}

__attribute__((weak)) u32 cAIPathTrace::pathComposition(u32 sIndex, u32 gIndex, const MtVector3& pos) {
    DDON_STUB("cAIPathTrace::pathComposition")
    return {};
}

__attribute__((weak)) bool cAIPathTrace::intersectRegion(MtVector3& p, u32& index, const MtAABB& aabb) {
    DDON_STUB("cAIPathTrace::intersectRegion")
    return {};
}

bool cAIPathTrace::getProjectionPos(const MtVector3& pos, MtVector3& tPos) {
    return false;
}

bool cAIPathTrace::isNode(const MtVector3& pos) {
    return false;
}

__attribute__((weak)) void cAIPathTrace::EvaluateFunc(MtObject* adr1, f32& cost) {
    DDON_STUB("cAIPathTrace::EvaluateFunc")
    /* stub */
}

__attribute__((weak)) bool cAIPathTrace::LinkEvaluateFunc(MtObject* adr1, MtObject* adr2) {
    DDON_STUB("cAIPathTrace::LinkEvaluateFunc")
    return {};
}

__attribute__((weak)) f32 cAIPathTrace::HeuristicFunc(MtObject* adr1, MtObject* adr2) {
    DDON_STUB("cAIPathTrace::HeuristicFunc")
    return {};
}

bool cAIPathTrace::AreaRegionFunc(MtObject*, MtObject*, bool&, bool&, MtObject*) {
    return true;
}

bool cAIPathTrace::SizeEvaluateFunc(MtObject* adr1, u32 index) {
    if (mSizeEnable) {
        if (adr1->getDTI().mID == cAISvPathFinding::Node::DTI.mID) {
            cAISvPathFinding::Node* pNode = static_cast<cAISvPathFinding::Node*>(adr1);
            if (0.001f > pNode->mpLink[index].mSize) {
                return true;
            } else {
                if (0.001f > pNode->mpLink[index].mHeight) {
                    return true;
                } else {
                    if ((pNode->mpLink[index].mSize + 0.001f) > mLinkSize) {
                        if ((pNode->mpLink[index].mHeight + 0.001f) > mLinkHeight) {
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

inline cAIPathTrace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPathTrace::MyDTI cAIPathTrace::DTI("cAIPathTrace", &::cAIAStar::DTI, 752ul, 0u, 1u);

MtObject* cAIPathTrace::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cAIPathTrace::TracePoint::getDTI() const {
    return cAIPathTrace::TracePoint::DTI;
}

inline cAIPathTrace::TracePoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPathTrace::TracePoint::MyDTI cAIPathTrace::TracePoint::DTI("cAIPathTrace::TracePoint", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* cAIPathTrace::TracePoint::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cAIPathTrace::TracePoint;
}

