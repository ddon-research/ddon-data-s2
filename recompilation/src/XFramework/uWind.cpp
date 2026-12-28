// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uWind.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "cDraw.h"
#include "cUnit.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uWind::MyDTI::newInstance() const {
    return new (16u) uWind;
}

void uWind::usage() {
}

MtObject* uWind::WindGenerator::MyDTI::newInstance() const {
    return new (16u) uWind::WindGenerator;
}

uWind::uWind() {
    mIteratorX = 40;
    mIteratorZ = 40;
    mGridPitch = 10.0f;
    mDumpingCoef = 0.98f;
    mRecoveriable = false;
    mUpdateInterval = 2.0f;
    mUpdateCtr = 0.0f;
    mBasePos = MtVector3::Zero;
    mBaseScale = 1.0f;
    mpNextNextVectorBuff = nullptr;
    mpNextVectorBuff = nullptr;
    mpCurrentVectorBuff = nullptr;
    memset(mpVectorBuff, 0, sizeof(mpVectorBuff));
    mDeltaTime = 1.0f;
    setDrawMode(1);
    mWindGenerator[0].mBeFlag = true;
    mWindGenerator[0].mMaxForce = 3.0f;
    mWindGenerator[0].mForceBiasRatio = 0.0f;
    MtVector3 normal = MtVector3(0.39801487f, 0.19900744f, 0.8955334f);
    mWindGenerator[0].mLocalPlane.normal = normal;
    mWindGenerator[0].mLocalPlane.dist = 200.0f;
    mWindGenerator[0].mLogisticTime = 40;
    mWindGenerator[1].mBeFlag = true;
    mWindGenerator[1].mMaxForce = 15.0f;
    mWindGenerator[1].mForceBiasRatio = 0.0f;
    normal = MtVector3(-0.68041384f, 0.27216554f, 0.68041384f);
    mWindGenerator[1].mLocalPlane.normal = normal;
    mWindGenerator[1].mLocalPlane.dist = 150.0f;
    mWindGenerator[1].mLogisticTime = 16;
    mWindGenerator[2].mBeFlag = true;
    mWindGenerator[2].mGeneratorType = 1;
    mWindGenerator[2].mMaxForce = 2.0f;
    mWindGenerator[2].mForceBiasRatio = 0.1f;
    mWindGenerator[2].mLocalSphere.pos.x = 180.0f;
    mWindGenerator[2].mLocalSphere.pos.y = -10.0f;
    mWindGenerator[2].mLocalSphere.r = 30.0f;
    mWindGenerator[2].mLogisticTime = 2;
}

uWind::~uWind() {
    MtVector3* t0 = mpVectorBuff[0];
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t0));
        mpVectorBuff[0] = nullptr;
        MtVector3* t1 = mpVectorBuff[1];
        if (t1 != nullptr) {
            MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t1));
            mpVectorBuff[1] = nullptr;
            MtVector3* t2 = mpVectorBuff[2];
            if (t2 != nullptr) {
                MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t2));
                mpVectorBuff[2] = nullptr;
            }
        } else {
            MtVector3* t2 = mpVectorBuff[2];
            if (t2 != nullptr) {
                MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t2));
                mpVectorBuff[2] = nullptr;
            }
        }
    } else {
        MtVector3* t1 = mpVectorBuff[1];
        if (t1 != nullptr) {
            MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t1));
            mpVectorBuff[1] = nullptr;
            MtVector3* t2 = mpVectorBuff[2];
            if (t2 != nullptr) {
                MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t2));
                mpVectorBuff[2] = nullptr;
            }
        } else {
            MtVector3* t2 = mpVectorBuff[2];
            if (t2 != nullptr) {
                MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t2));
                mpVectorBuff[2] = nullptr;
            }
        }
    }
}

void uWind::setup() {
    MtVector3* t0 = mpVectorBuff[0];
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t0));
        mpVectorBuff[0] = nullptr;
        MtVector3* t1 = mpVectorBuff[1];
        if (t1 != nullptr) {
            MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t1));
            mpVectorBuff[1] = nullptr;
            MtVector3* t2 = mpVectorBuff[2];
            if (t2 != nullptr) {
                MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t2));
                mpVectorBuff[2] = nullptr;
                u32 t3 = mIteratorX;
                u32 t4 = mIteratorZ;
                void* t5 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[0] = static_cast<MtVector3*>(t5);
                memset(t5, 0, (t3 * t4) * 16u);
                void* t6 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[1] = static_cast<MtVector3*>(t6);
                memset(t6, 0, (t3 * t4) * 16u);
                void* t7 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[2] = static_cast<MtVector3*>(t7);
                memset(t7, 0, (t3 * t4) * 16u);
                mpCurrentVectorBuff = mpVectorBuff[0];
                mpNextVectorBuff = mpVectorBuff[1];
                mpNextNextVectorBuff = mpVectorBuff[2];
                mWindGenerator[0].mpParent = this;
                mWindGenerator[1].mpParent = this;
                mWindGenerator[2].mpParent = this;
                mWindGenerator[3].mpParent = this;
                updateGeneratorWPos();
                mAABB.minpos.x = mBasePos.x - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
                mAABB.minpos.y = mBasePos.y + -100000.0f;
                mAABB.minpos.z = mBasePos.z - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
                mAABB.maxpos.x = mBasePos.x + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
            } else {
                u32 t3 = mIteratorX;
                u32 t4 = mIteratorZ;
                void* t5 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[0] = static_cast<MtVector3*>(t5);
                memset(t5, 0, (t3 * t4) * 16u);
                void* t6 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[1] = static_cast<MtVector3*>(t6);
                memset(t6, 0, (t3 * t4) * 16u);
                void* t7 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[2] = static_cast<MtVector3*>(t7);
                memset(t7, 0, (t3 * t4) * 16u);
                mpCurrentVectorBuff = mpVectorBuff[0];
                mpNextVectorBuff = mpVectorBuff[1];
                mpNextNextVectorBuff = mpVectorBuff[2];
                mWindGenerator[0].mpParent = this;
                mWindGenerator[1].mpParent = this;
                mWindGenerator[2].mpParent = this;
                mWindGenerator[3].mpParent = this;
                updateGeneratorWPos();
                mAABB.minpos.x = mBasePos.x - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
                mAABB.minpos.y = mBasePos.y + -100000.0f;
                mAABB.minpos.z = mBasePos.z - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
                mAABB.maxpos.x = mBasePos.x + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
            }
        } else {
            MtVector3* t2 = mpVectorBuff[2];
            if (t2 != nullptr) {
                MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t2));
                mpVectorBuff[2] = nullptr;
                u32 t3 = mIteratorX;
                u32 t4 = mIteratorZ;
                void* t5 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[0] = static_cast<MtVector3*>(t5);
                memset(t5, 0, (t3 * t4) * 16u);
                void* t6 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[1] = static_cast<MtVector3*>(t6);
                memset(t6, 0, (t3 * t4) * 16u);
                void* t7 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[2] = static_cast<MtVector3*>(t7);
                memset(t7, 0, (t3 * t4) * 16u);
                mpCurrentVectorBuff = mpVectorBuff[0];
                mpNextVectorBuff = mpVectorBuff[1];
                mpNextNextVectorBuff = mpVectorBuff[2];
                mWindGenerator[0].mpParent = this;
                mWindGenerator[1].mpParent = this;
                mWindGenerator[2].mpParent = this;
                mWindGenerator[3].mpParent = this;
                updateGeneratorWPos();
                mAABB.minpos.x = mBasePos.x - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
                mAABB.minpos.y = mBasePos.y + -100000.0f;
                mAABB.minpos.z = mBasePos.z - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
                mAABB.maxpos.x = mBasePos.x + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
            } else {
                u32 t3 = mIteratorX;
                u32 t4 = mIteratorZ;
                void* t5 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[0] = static_cast<MtVector3*>(t5);
                memset(t5, 0, (t3 * t4) * 16u);
                void* t6 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[1] = static_cast<MtVector3*>(t6);
                memset(t6, 0, (t3 * t4) * 16u);
                void* t7 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[2] = static_cast<MtVector3*>(t7);
                memset(t7, 0, (t3 * t4) * 16u);
                mpCurrentVectorBuff = mpVectorBuff[0];
                mpNextVectorBuff = mpVectorBuff[1];
                mpNextNextVectorBuff = mpVectorBuff[2];
                mWindGenerator[0].mpParent = this;
                mWindGenerator[1].mpParent = this;
                mWindGenerator[2].mpParent = this;
                mWindGenerator[3].mpParent = this;
                updateGeneratorWPos();
                mAABB.minpos.x = mBasePos.x - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
                mAABB.minpos.y = mBasePos.y + -100000.0f;
                mAABB.minpos.z = mBasePos.z - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
                mAABB.maxpos.x = mBasePos.x + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
            }
        }
    } else {
        MtVector3* t1 = mpVectorBuff[1];
        if (t1 != nullptr) {
            MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t1));
            mpVectorBuff[1] = nullptr;
            MtVector3* t2 = mpVectorBuff[2];
            if (t2 != nullptr) {
                MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t2));
                mpVectorBuff[2] = nullptr;
                u32 t3 = mIteratorX;
                u32 t4 = mIteratorZ;
                void* t5 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[0] = static_cast<MtVector3*>(t5);
                memset(t5, 0, (t3 * t4) * 16u);
                void* t6 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[1] = static_cast<MtVector3*>(t6);
                memset(t6, 0, (t3 * t4) * 16u);
                void* t7 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[2] = static_cast<MtVector3*>(t7);
                memset(t7, 0, (t3 * t4) * 16u);
                mpCurrentVectorBuff = mpVectorBuff[0];
                mpNextVectorBuff = mpVectorBuff[1];
                mpNextNextVectorBuff = mpVectorBuff[2];
                mWindGenerator[0].mpParent = this;
                mWindGenerator[1].mpParent = this;
                mWindGenerator[2].mpParent = this;
                mWindGenerator[3].mpParent = this;
                updateGeneratorWPos();
                mAABB.minpos.x = mBasePos.x - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
                mAABB.minpos.y = mBasePos.y + -100000.0f;
                mAABB.minpos.z = mBasePos.z - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
                mAABB.maxpos.x = mBasePos.x + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
            } else {
                u32 t3 = mIteratorX;
                u32 t4 = mIteratorZ;
                void* t5 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[0] = static_cast<MtVector3*>(t5);
                memset(t5, 0, (t3 * t4) * 16u);
                void* t6 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[1] = static_cast<MtVector3*>(t6);
                memset(t6, 0, (t3 * t4) * 16u);
                void* t7 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[2] = static_cast<MtVector3*>(t7);
                memset(t7, 0, (t3 * t4) * 16u);
                mpCurrentVectorBuff = mpVectorBuff[0];
                mpNextVectorBuff = mpVectorBuff[1];
                mpNextNextVectorBuff = mpVectorBuff[2];
                mWindGenerator[0].mpParent = this;
                mWindGenerator[1].mpParent = this;
                mWindGenerator[2].mpParent = this;
                mWindGenerator[3].mpParent = this;
                updateGeneratorWPos();
                mAABB.minpos.x = mBasePos.x - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
                mAABB.minpos.y = mBasePos.y + -100000.0f;
                mAABB.minpos.z = mBasePos.z - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
                mAABB.maxpos.x = mBasePos.x + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
            }
        } else {
            MtVector3* t2 = mpVectorBuff[2];
            if (t2 != nullptr) {
                MtMemoryAllocator::getAllocator(uWind::DTI)->memFree(static_cast<void*>(t2));
                mpVectorBuff[2] = nullptr;
                u32 t3 = mIteratorX;
                u32 t4 = mIteratorZ;
                void* t5 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[0] = static_cast<MtVector3*>(t5);
                memset(t5, 0, (t3 * t4) * 16u);
                void* t6 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[1] = static_cast<MtVector3*>(t6);
                memset(t6, 0, (t3 * t4) * 16u);
                void* t7 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[2] = static_cast<MtVector3*>(t7);
                memset(t7, 0, (t3 * t4) * 16u);
                mpCurrentVectorBuff = mpVectorBuff[0];
                mpNextVectorBuff = mpVectorBuff[1];
                mpNextNextVectorBuff = mpVectorBuff[2];
                mWindGenerator[0].mpParent = this;
                mWindGenerator[1].mpParent = this;
                mWindGenerator[2].mpParent = this;
                mWindGenerator[3].mpParent = this;
                updateGeneratorWPos();
                mAABB.minpos.x = mBasePos.x - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
                mAABB.minpos.y = mBasePos.y + -100000.0f;
                mAABB.minpos.z = mBasePos.z - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
                mAABB.maxpos.x = mBasePos.x + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
            } else {
                u32 t3 = mIteratorX;
                u32 t4 = mIteratorZ;
                void* t5 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[0] = static_cast<MtVector3*>(t5);
                memset(t5, 0, (t3 * t4) * 16u);
                void* t6 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[1] = static_cast<MtVector3*>(t6);
                memset(t6, 0, (t3 * t4) * 16u);
                void* t7 = MtMemoryAllocator::getAllocator(uWind::DTI)->memAlloc((t3 * t4) * 16u, 16u);
                mpVectorBuff[2] = static_cast<MtVector3*>(t7);
                memset(t7, 0, (t3 * t4) * 16u);
                mpCurrentVectorBuff = mpVectorBuff[0];
                mpNextVectorBuff = mpVectorBuff[1];
                mpNextNextVectorBuff = mpVectorBuff[2];
                mWindGenerator[0].mpParent = this;
                mWindGenerator[1].mpParent = this;
                mWindGenerator[2].mpParent = this;
                mWindGenerator[3].mpParent = this;
                updateGeneratorWPos();
                mAABB.minpos.x = mBasePos.x - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
                mAABB.minpos.y = mBasePos.y + -100000.0f;
                mAABB.minpos.z = mBasePos.z - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
                mAABB.maxpos.x = mBasePos.x + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
            }
        }
    }
    mAABB.maxpos.y = mBasePos.y + 100000.0f;
    mAABB.maxpos.z = mBasePos.z + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
}

void uWind::updateGeneratorWPos() {
    for (u32 i = 0; i < 4; i++) {
        mWindGenerator[i].updateGeneratorWPos();
    }
}

void uWind::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mBasePos.x = offset.x + mBasePos.x;
    mBasePos.y = offset.y + mBasePos.y;
    mBasePos.z = offset.z + mBasePos.z;
}

void uWind::move() {
    sMain* t0 = sMain::mpInstance;
    f32 t1 = t0->mDeltaTime;
    mDeltaTime = t1;
    f32 t2 = mUpdateCtr;
    mUpdateCtr = t1 + t2;
    f32 v0_7 = t1 + t2;
    f32 v0_8 = mUpdateInterval;
    f32 v1_0;
    for (;;) {
        if (v0_7 > v0_8) {
            bool t4 = mRecoveriable;
            if (!t4) {
                v1_0 = 0.0f;
            } else {
                v1_0 = v0_7 - v0_8;
            }
        } else {
            break;
        }
        mUpdateCtr = v1_0;
        updateOrgWind();
        updateSolver();
        v0_7 = mUpdateCtr;
        v0_8 = mUpdateInterval;
    }
}

__attribute__((weak)) void uWind::updateSolver() {
    DDON_STUB("uWind::updateSolver")
    /* stub */
}

__attribute__((weak)) void uWind::updateOrgWind() {
    DDON_STUB("uWind::updateOrgWind")
    /* stub */
}

MtUI* uWind::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uWind::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRecoveriable", &mRecoveriable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mGridPitch", reinterpret_cast<MT_MFUNC>(&::uWind::getGridPitch), reinterpret_cast<MT_MFUNC>(&::uWind::setGridPitch), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mIteratorX", reinterpret_cast<MT_MFUNC>(&::uWind::getIteratorX), reinterpret_cast<MT_MFUNC>(&::uWind::setIteratorX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mIteratorZ", reinterpret_cast<MT_MFUNC>(&::uWind::getIteratorZ), reinterpret_cast<MT_MFUNC>(&::uWind::setIteratorZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mBasePos", reinterpret_cast<MT_MFUNC>(&::uWind::getBasePos), reinterpret_cast<MT_MFUNC>(&::uWind::setBasePos), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBaseScale", &mBaseScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDeltaTime", &mDeltaTime, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDumpingCoef", &mDumpingCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpdateInterval", &mUpdateInterval, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindGenerator", reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 240))), 32u, 4u);
}

f32 uWind::getGridPitch() {
    return mGridPitch;
}

void uWind::setGridPitch(f32 pitch) {
    mGridPitch = pitch;
    mAABB.minpos.x = mBasePos.x - ((0.5f * pitch) * static_cast<float>(mIteratorX));
    mAABB.minpos.y = mBasePos.y + -100000.0f;
    mAABB.minpos.z = mBasePos.z - ((0.5f * pitch) * static_cast<float>(mIteratorZ));
    mAABB.maxpos.x = mBasePos.x + ((0.5f * pitch) * static_cast<float>(mIteratorX));
    mAABB.maxpos.y = mBasePos.y + 100000.0f;
    mAABB.maxpos.z = mBasePos.z + ((0.5f * pitch) * static_cast<float>(mIteratorZ));
}

u32 uWind::getIteratorX() {
    return mIteratorX;
}

void uWind::setIteratorX(u32 x) {
    mIteratorX = x;
    setup();
}

u32 uWind::getIteratorZ() {
    return mIteratorZ;
}

void uWind::setIteratorZ(u32 z) {
    mIteratorZ = z;
    setup();
}

static auto ddon_emit_0x01b652f0 __attribute__((used)) = &uWind::getBasePos;

void uWind::setBasePos(MtVector3& pos) {
    f32 t0 = pos.x;
    mBasePos.x = t0;
    f32 t1 = pos.y;
    mBasePos.y = t1;
    f32 t2 = pos.z;
    mBasePos.z = t2;
    mBasePos.pad_ = 0.0f;
    mAABB.minpos.x = t0 - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
    mAABB.minpos.y = t1 + -100000.0f;
    mAABB.minpos.z = t2 - ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
    mAABB.maxpos.x = t0 + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorX));
    mAABB.maxpos.y = t1 + 100000.0f;
    mAABB.maxpos.z = t2 + ((mGridPitch * 0.5f) * static_cast<float>(mIteratorZ));
    updateGeneratorWPos();
}

void uWind::draw(cDraw* pdraw) {
}

MtVector3 uWind::getBiasWind(u32 idx) {
    MtVector3 composit_vec(0.0f, 0.0f, 0.0f);
    f32 bias_intensity;
    MtVector3 bias_vec;
    WindGenerator* p_wg;
    for (u32 i = 0; i < WIND_GENERATOR_MAX; i++) {
        p_wg = &mWindGenerator[i];
        if (!p_wg->mBeFlag) {
            continue;
        }
        bias_intensity = p_wg->mForceBiasRatio * p_wg->mMaxForce;
        switch (p_wg->mGeneratorType) {
        case WindGenerator::WGEN_TYPE_PLANE:
            bias_vec = p_wg->mPlane.normal;
            break;
        case WindGenerator::WGEN_TYPE_P_SPHERE:
            bias_vec = getGridWPosFromIdx(idx) - p_wg->mSphere.pos;
            bias_vec = bias_vec.normalize();
            break;
        }
        bias_vec *= bias_intensity;
        composit_vec += bias_vec;
    }
    return composit_vec;
}

MtVector3 uWind::getWindForce(const MtVector3& pos) {
    MtVector3 wind(0.0f, 0.0f, 0.0f);
    s32 idx = getGridIdxFromWPos(pos);
    if (idx >= 0) {
        wind = mpCurrentVectorBuff[idx];
        wind += getBiasWind(idx);
    }
    return wind;
}

MtUI* uWind::WindGenerator::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void uWind::WindGenerator::createProperty(MtPropertyList& s) {
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mBeFlag", &mBeFlag, 0u, 0u);
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mGeneratorType", &mGeneratorType, 0u, 0u);
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mMaxForce", &mMaxForce, 0u, 0u);
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mForceRandomRatio", &mForceRandomRatio, 0u, 0u);
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mForceBiasRatio", &mForceBiasRatio, 0u, 0u);
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mLogisticCoef", &mLogisticCoef, 1u, 0u);
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mLogisticTime", &mLogisticTime, 0u, 0u);
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), "mLogisticVal", &mLogisticVal, 1u, 0u);
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), MtProperty::TYPE_VECTOR3, "mLocalPlane.normal", reinterpret_cast<MT_MFUNC>(&::uWind::WindGenerator::getPlaneNormal), reinterpret_cast<MT_MFUNC>(&::uWind::WindGenerator::setPlaneNormal), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), MtProperty::TYPE_F32, "mLocalPlane.dist", reinterpret_cast<MT_MFUNC>(&::uWind::WindGenerator::getPlaneDist), reinterpret_cast<MT_MFUNC>(&::uWind::WindGenerator::setPlaneDist), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), MtProperty::TYPE_VECTOR3, "mLocalSphere.pos", reinterpret_cast<MT_MFUNC>(&::uWind::WindGenerator::getSpherePos), reinterpret_cast<MT_MFUNC>(&::uWind::WindGenerator::setSpherePos), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(reinterpret_cast<MtObject*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0))), MtProperty::TYPE_F32, "mLocalSphere.r", reinterpret_cast<MT_MFUNC>(&::uWind::WindGenerator::getSphereRadius), reinterpret_cast<MT_MFUNC>(&::uWind::WindGenerator::setSphereRadius), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtVector3 uWind::WindGenerator::getPlaneNormal() {
    MtVector3 result;
    result.x = mLocalPlane.normal.x;
    result.y = mLocalPlane.normal.y;
    result.z = mLocalPlane.normal.z;
    result.pad_ = 0.0f;
    return result;
}

void uWind::WindGenerator::setPlaneNormal(const MtFloat3& normal) {
    MtVector3 nml = normal;
    nml = nml.normalize();
    mLocalPlane.normal = nml;
    updateGeneratorWPos();
}

static auto ddon_emit_0x01b65520 __attribute__((used)) = &uWind::WindGenerator::getPlaneDist;

void uWind::WindGenerator::setPlaneDist(f32 dist) {
    mLocalPlane.dist = dist;
    updateGeneratorWPos();
}

MtVector3 uWind::WindGenerator::getSpherePos() {
    MtVector3 result;
    result.x = mLocalSphere.pos.x;
    result.y = mLocalSphere.pos.y;
    result.z = mLocalSphere.pos.z;
    result.pad_ = 0.0f;
    return result;
}

void uWind::WindGenerator::setSpherePos(const MtFloat3& pos) {
    mLocalSphere.pos = pos;
    updateGeneratorWPos();
}

static auto ddon_emit_0x01b65710 __attribute__((used)) = &uWind::WindGenerator::getSphereRadius;

void uWind::WindGenerator::setSphereRadius(f32 radius) {
    mLocalSphere.r = radius;
    updateGeneratorWPos();
}

MtObject* uShallowWind::MyDTI::newInstance() const {
    return new (16u) uShallowWind;
}

uShallowWind::~uShallowWind() {
    clear();
}

void uShallowWind::clear() {
    MtVector3* t0 = mpCurrentVectorBuff;
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t0));
        mpCurrentVectorBuff = nullptr;
    }
    MtVector3* t1 = mpNextVectorBuff;
    if (t1 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t1));
        mpNextVectorBuff = nullptr;
    }
    f32* t2 = mpSurfaceHeight;
    if (t2 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t2));
        mpSurfaceHeight = nullptr;
    }
    f32* t3 = mpGroundHeight;
    if (t3 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t3));
        mpGroundHeight = nullptr;
    }
    f32* t4 = mpWaterDepth;
    if (t4 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t4));
        mpWaterDepth = nullptr;
    }
    f32* t5 = mpAdvectZ;
    if (t5 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t5));
        mpAdvectZ = nullptr;
    }
    f32* t6 = mpAdvectX;
    if (t6 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t6));
        mpAdvectX = nullptr;
    }
    f32* t7 = mpWaterDepthDash;
    if (t7 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t7));
        mpWaterDepthDash = nullptr;
    }
    f32* t8 = mpAdvectZDash;
    if (t8 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t8));
        mpAdvectZDash = nullptr;
    }
    f32* t9 = mpAdvectXDash;
    if (t9 != nullptr) {
        MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memFree(static_cast<void*>(t9));
        mpAdvectXDash = nullptr;
    }
}

void uShallowWind::setup() {
    clear();
    
    u32 size = (mIteratorX * mIteratorZ) * sizeof(MtVector3);
    mpCurrentVectorBuff = static_cast<MtVector3*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpCurrentVectorBuff, 0, size);
    mpNextVectorBuff = static_cast<MtVector3*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpNextVectorBuff, 0, size);
    
    size = (mIteratorX * mIteratorZ) * sizeof(f32);
    mpSurfaceHeight = static_cast<f32*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpSurfaceHeight, 0, size);
    mpGroundHeight = static_cast<f32*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpGroundHeight, 0, size);
    mpWaterDepth = static_cast<f32*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpWaterDepth, 0, size);
    mpAdvectZ = static_cast<f32*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpAdvectZ, 0, size);
    mpAdvectX = static_cast<f32*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpAdvectX, 0, size);
    mpWaterDepthDash = static_cast<f32*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpWaterDepthDash, 0, size);
    mpAdvectZDash = static_cast<f32*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpAdvectZDash, 0, size);
    mpAdvectXDash = static_cast<f32*>(MtMemoryAllocator::getAllocator(uShallowWind::DTI)->memAlloc(size, 16u));
    memset(mpAdvectXDash, 0, size);
    
    for (u32 z = 0; z < mIteratorZ; z++) {
        for (u32 x = 0; x < mIteratorX; x++) {
            u32 idx = z * mIteratorX + x;
            mpGroundHeight[idx] = 0.0f;
            mpWaterDepth[idx] = 50.0f;
            mpSurfaceHeight[idx] = mpWaterDepth[idx] + mpGroundHeight[idx];
            mpAdvectX[idx] = 0.0f;
            mpAdvectZ[idx] = 0.0f;
        }
    }
    
    mStableHeight = mpSurfaceHeight[0];
    
    for (u32 i = 0; i < WIND_GENERATOR_MAX; i++) {
        mWindGenerator[i].mpParent = this;
    }
    
    updateGeneratorWPos();
    mAABB.minpos.x = mBasePos.x - ((mGridPitch * 0.5f) * static_cast<f32>(mIteratorX));
    mAABB.minpos.y = mBasePos.y + -100000.0f;
    mAABB.minpos.z = mBasePos.z - ((mGridPitch * 0.5f) * static_cast<f32>(mIteratorZ));
    mAABB.maxpos.x = mBasePos.x + ((mGridPitch * 0.5f) * static_cast<f32>(mIteratorX));
    mAABB.maxpos.y = mBasePos.y + 100000.0f;
    mAABB.maxpos.z = mBasePos.z + ((mGridPitch * 0.5f) * static_cast<f32>(mIteratorZ));
}

__attribute__((weak)) void uShallowWind::updateAdvect() {
    DDON_STUB("uShallowWind::updateAdvect")
    /* stub */
}

void uShallowWind::updateVelocities() {
    f32 a = mGravity;
    for (u32 z = 2; z < mIteratorZ - 1; z++) {
        for (u32 x = 1; x < mIteratorX - 1; x++) {
            u32 idx = x + z * mIteratorX;
            mpAdvectZ[idx] += a * mTimeStep * mDxInv * (mpSurfaceHeight[idx] - mpSurfaceHeight[idx - mIteratorX]);
        }
    }
    for (u32 z = 1; z < mIteratorZ - 1; z++) {
        for (u32 x = 2; x < mIteratorX - 1; x++) {
            u32 idx = x + z * mIteratorX;
            mpAdvectX[idx] += a * mTimeStep * mDxInv * (mpSurfaceHeight[idx] - mpSurfaceHeight[idx - 1]);
        }
    }
}

__attribute__((weak)) void uShallowWind::updateSolver() {
    DDON_STUB("uShallowWind::updateSolver")
    /* stub */
}

void uShallowWind::updateOrgWind() {
    for (u32 idx = 0; idx < mIteratorX * mIteratorZ; idx++) {
        mpNextVectorBuff[idx] *= mDumpingCoef;
    }
    uWind::updateOrgWind();
    for (u32 z = 1; z < mIteratorZ - 1; z++) {
        for (u32 x = 1; x < mIteratorX - 1; x++) {
            u32 idx = x + z * mIteratorX;
            f32 depth = mpNextVectorBuff[idx].y + mpWaterDepth[idx];
            if (depth > 10000.0f) {
                depth = 10000.0f;
            } else if (depth < 0.0f) {
                depth = 0.0f;
            }
            mpWaterDepth[idx] = depth;
        }
    }
}

void uShallowWind::draw(cDraw* pdraw) {
}

const MtDTI& uWind::WindGenerator::getDTI() const {
    return uWind::WindGenerator::DTI;
}

const MtDTI& uWind::getDTI() const {
    return uWind::DTI;
}

const MtDTI& uShallowWind::getDTI() const {
    return uShallowWind::DTI;
}

inline uWind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uWind::MyDTI uWind::DTI("uWind", &::cUnit::DTI, 752ul, 0u, 0u);

inline uWind::WindGenerator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uWind::WindGenerator::MyDTI uWind::WindGenerator::DTI("uWind::WindGenerator", &::MtObject::DTI, 128ul, 0u, 0u);

inline uShallowWind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShallowWind::MyDTI uShallowWind::DTI("uShallowWind", &::uWind::DTI, 848ul, 0u, 0u);

inline s32 uWind::getGridIdxFromWPos(const MtVector3& pos) {
    MtVector3 ispos = pos * (1.0f / mBaseScale);
    if (mAABB.minpos.x > ispos.x || mAABB.minpos.z > ispos.z || ispos.x > mAABB.maxpos.x || ispos.z > mAABB.maxpos.z || mAABB.minpos.y > ispos.y || ispos.y > mAABB.maxpos.y) {
        return -1;
    }
    MtVector3 extent = mAABB.getExtent();
    MtVector3 local_pos = ispos - (mBasePos - extent);
    s32 x = static_cast<s32>(local_pos.x / mGridPitch);
    s32 z = static_cast<s32>(local_pos.z / mGridPitch);
    u32 idx = z * mIteratorX + x;
    return idx;
}

inline MtVector3 uWind::getGridWPosFromIdx(u32 idx) {
    // unproven
    MtVector3 pos;
    MtVector3 extent = mAABB.getExtent();
    MtVector3 base_pos = mBasePos - extent;
    base_pos.x += mGridPitch * 0.5f;
    base_pos.z += mGridPitch * 0.5f;
    s32 z = idx / mIteratorX;
    s32 x = idx - z * mIteratorX;
    pos.x = base_pos.x + mGridPitch * x;
    pos.y = mBasePos.y;
    pos.z = base_pos.z + mGridPitch * z;
    return pos;
}

inline void* uWind::WindGenerator::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uWind::WindGenerator::DTI.::MtDTI::getID());
}

inline void uWind::WindGenerator::updateGeneratorWPos() {
    if (mpParent == nullptr) {
        return;
    }
    MtVector3 pos = mLocalPlane.getNormal() * mLocalPlane.dist;
    mPlane = MtPlane(mLocalPlane.getNormal(), mpParent->mBasePos - pos);
    mSphere.pos = mLocalSphere.getPos() + mpParent->mBasePos;
    mSphere.r = mLocalSphere.r;
}

