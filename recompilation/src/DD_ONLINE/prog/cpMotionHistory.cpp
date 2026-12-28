// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpMotionHistory.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpMotionHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpMotionHistory::MyDTI cpMotionHistory::DTI("cpMotionHistory", &::cpComponent::DTI, 240ul, 0u, 0u);

MtObject* cpMotionHistory::MyDTI::newInstance() const {
    return new (16u) cpMotionHistory;
}

void* cpMotionHistory::operator new(size_t sz, u32 align) {
    return cpMotionHistory::getAllocator()->memAlloc(sz, align, cpMotionHistory::DTI.getID());
}

cpMotionHistory::cpMotionHistory() {
    mpParentUnit = nullptr;
    mIsSetHistory = false;
    mBaseMotTypeStartNo = 0;
    mBlendCalcSpeed[2] = 0.0f;
    mBlendCalcSpeed[3] = 0.0f;
    mBlendCalcSpeed[0] = 0.0f;
    mBlendCalcSpeed[1] = 0.0f;
    mHistoryMotTypeStartNo = 4;
    mHistoryMotTypeNum = 4;
    mKeyFrameMax = 1.0f;
    u32 ix = 0;
    do {
        mBlendStartRate[ix] = 0.0f;
        mHistoryMotData[ix].motNo = 0xFFFF;
        ix += 1u;
    } while (ix < mHistoryMotTypeNum);
}

cpMotionHistory::~cpMotionHistory() {
}

void cpMotionHistory::setup() {
    this->cpComponent::setup();
}

void cpMotionHistory::move() {
    if (!mIsSetHistory) {
        return;
    }
    calcHistoryBlend();
}

__attribute__((weak)) void cpMotionHistory::calcHistoryBlend() {
    DDON_STUB("cpMotionHistory::calcHistoryBlend")
    /* stub */
}

MtUI* cpMotionHistory::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cpMotionHistory::setMotionHistory() {
    if (mpParentUnit == nullptr) {
        return;
    }
    if (!mIsSetHistory) {
        return;
    }
    u32 blendNum = mpParentUnit->getBlendNum();
    u32 baseNum = mHistoryMotTypeNum + mBaseMotTypeStartNo;
    u32 historyNum = mHistoryMotTypeNum + mHistoryMotTypeStartNo;
    if (baseNum > blendNum || historyNum > blendNum) {
        return;
    }
    for (u32 ix = 0; ix < mHistoryMotTypeNum && ix < MOT_TYPE_HISTORY_MAX; ++ix) {
        mHistoryMotData[ix].motNo = 0xFFFF;
        u32 motTypeNo = ix + mBaseMotTypeStartNo;
        if (motTypeNo >= MOT_TYPE_NUM) {
            break;
        }
        uModel::Motion* pMot = mpParentUnit->getMotion(static_cast<MOT_TYPE>(motTypeNo));
        u32 motNo = pMot->getMotionNo();
        if (motNo != 0xFFFF) {
            mHistoryMotData[ix].motNo = motNo;
            mHistoryMotData[ix].frame = pMot->getFrame();
            mHistoryMotData[ix].frameMax = pMot->getFrameMax();
            mHistoryMotData[ix].speed = pMot->getSpeed();
            mHistoryMotData[ix].attr = pMot->getAttr();
            mHistoryMotData[ix].blendRate = pMot->getBlendRate();
        }
    }
}

void cpMotionHistory::setHistoryBlendMotion() {
    uDDOModel* t0 = mpParentUnit;
    if (t0 != nullptr) {
        bool t1 = mIsSetHistory;
        if (t1) {
            f32 keyFrame = mKeyFrameMax;
            u16 t2 = t0->mMotion[0].mMotionNo;
            f32 v0_8;
            if (t2 == 0xFFFF) {
                v0_8 = keyFrame;
            } else {
                if (!t0->mMotion[0].hasKeyFrame(0u)) {
                    v0_8 = keyFrame;
                } else {
                    f32 t3 = t0->mMotion[0].getKeyFrameF32(0u);
                    v0_8 = t3;
                }
            }
            if (mHistoryMotTypeNum != 0) {
                if (1.0f > v0_8) {
                    u32 v1_0 = mHistoryMotTypeNum;
                    unsigned int i1_8 = 0;
                    u32 v2_0;
                    for (;;) {
                        u32 t4 = mHistoryMotTypeStartNo;
                        if ((i1_8 + t4) > 7u) {
                            break;
                        } else {
                            u32 t5 = mHistoryMotData[i1_8].motNo;
                            if (t5 == 0xFFFF) {
                                v2_0 = v1_0;
                            } else {
                                uDDOModel* t6 = mpParentUnit;
                                f32 t7 = mHistoryMotData[i1_8].frame;
                                f32 t8 = mHistoryMotData[i1_8].speed;
                                u32 t9 = mHistoryMotData[i1_8].attr;
                                t6->setMotionEx(i1_8 + t4, t5, 0.0f, t7, t8, t9);
                                uDDOModel* t10 = mpParentUnit;
                                f32 t11 = mHistoryMotData[i1_8].blendRate;
                                t10->mMotion[i1_8 + t4].mBlend = t11;
                                mBlendStartRate[i1_8] = t11;
                                v2_0 = mHistoryMotTypeNum;
                            }
                            if ((i1_8 + 1u) >= v2_0) {
                                break;
                            } else {
                                if ((i1_8 + 1u) <= 3u) {
                                    v1_0 = v2_0;
                                    i1_8 = i1_8 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                } else {
                    u32 v4_0 = mHistoryMotTypeNum;
                    unsigned int i4_8 = 0;
                    u32 v5_0;
                    for (;;) {
                        u32 t12 = mHistoryMotTypeStartNo;
                        if ((i4_8 + t12) > 7u) {
                            break;
                        } else {
                            u32 t13 = mHistoryMotData[i4_8].motNo;
                            if (t13 == 0xFFFF) {
                                v5_0 = v4_0;
                            } else {
                                uDDOModel* t14 = mpParentUnit;
                                float t15 = -1.0f;
                                float t16 = 1.0f;
                                t14->setMotionEx(i4_8 + t12, 0xFFFFu, t15, 0.0f, t16, 0u);
                                uDDOModel* t17 = mpParentUnit;
                                t17->mMotion[i4_8 + t12].mBlend = 0.0f;
                                f32 t18 = mHistoryMotData[i4_8].blendRate;
                                mBlendStartRate[i4_8] = t18;
                                v5_0 = mHistoryMotTypeNum;
                            }
                            if ((i4_8 + 1u) < v5_0) {
                                if ((i4_8 + 1u) <= 3u) {
                                    v4_0 = v5_0;
                                    i4_8 = i4_8 + 1u;
                                    continue;
                                }
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
}

void cpMotionHistory::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpParentUnit == nullptr) {
        return;
    }
    if (mpParentUnit->isEnable()) {
        return;
    }
    mpParentUnit = nullptr;
}

void cpMotionHistory::setHistoryMotType(u32 baseStart, u32 historyStart, u32 typeNum) {
    mBaseMotTypeStartNo = baseStart;
    mHistoryMotTypeStartNo = historyStart;
    mHistoryMotTypeNum = (typeNum <= 4u) ? typeNum : 4u;
}

const MtDTI& cpMotionHistory::getDTI() const {
    return cpMotionHistory::DTI;
}

