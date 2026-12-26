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

const MtDTI& uShallowWind::getDTI() const {
    return uShallowWind::DTI;
}

uShallowWind::~uShallowWind() {
    clear();
}

__attribute__((weak)) void uShallowWind::setup() {
    DDON_STUB("uShallowWind::setup")
    /* stub */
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

__attribute__((weak)) void uShallowWind::updateSolver() {
    DDON_STUB("uShallowWind::updateSolver")
    /* stub */
}

void uShallowWind::updateOrgWind() {
    // Approximate from the ELF
    if ((mIteratorZ * mIteratorX) != 0) {
        f32 v0_3 = mDumpingCoef;
        u32 v0_0 = mIteratorZ * mIteratorX;
        MtVector3* p0_1 = mpNextVectorBuff;
        for (unsigned int i0_2 = 0;;) {
            p0_1->x = p0_1->x * v0_3;
            p0_1->y = p0_1->y * v0_3;
            p0_1->z = p0_1->z * v0_3;
            if ((i0_2 + 1u) < v0_0) {
                p0_1 += 1;
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
    this->uWind::updateOrgWind();
    if ((mIteratorZ - 1u) > 1u) {
        u32 v2_6 = mIteratorX;
        float v2_10 = 10000.0f;
        u32 v2_2 = v2_6 - 1u;
        u32 v2_7 = mIteratorZ - 1u;
        u32 v2_8 = v2_6 + 1u;
        unsigned int i2_9 = 1;
        unsigned int i3_0;
        u32 v3_3;
        f32 v4_0;
        for (;;) {
            if (v2_2 > 1u) {
                MtVector3* v3_2 = mpNextVectorBuff;
                f32* v3_1 = mpWaterDepth;
                i3_0 = 1;
                v3_3 = v2_8;
                for (;;) {
                    if ((v3_2[v3_3].y + v3_1[v3_3]) > v2_10) {
                        v4_0 = v2_10;
                    } else {
                        if (0.0f > (v3_2[v3_3].y + v3_1[v3_3])) {
                            v4_0 = 0.0f;
                        } else {
                            v4_0 = v3_2[v3_3].y + v3_1[v3_3];
                        }
                    }
                    v3_1[v3_3] = v4_0;
                    if ((i3_0 + 1u) < v2_2) {
                        i3_0 += 1u;
                        v3_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if ((i2_9 + 1u) < v2_7) {
                v2_8 = v2_6 + v2_8;
                i2_9 += 1u;
            } else {
                break;
            }
        }
    }
}

void uShallowWind::draw(cDraw* pdraw) {
}

__attribute__((weak)) void uShallowWind::updateAdvect() {
    DDON_STUB("uShallowWind::updateAdvect")
    /* stub */
}

void uShallowWind::updateVelocities() {
    // Approximate from the ELF
    f32 v0_13 = mGravity;
    u32 v3_6;
    if ((mIteratorZ - 1u) <= 2u) {
        v3_6 = mIteratorZ - 1u;
    } else {
        u32 v0_7 = mIteratorX;
        u32 v0_6 = mIteratorZ - 1u;
        u32 v0_8 = (v0_7 * 2u) + 1u;
        u32 v0_9 = v0_7 + 1u;
        unsigned int i0_11 = 2;
        u32 v0_12 = v0_7 - 1u;
        u32 v1_1;
        unsigned int i1_3;
        u32 v1_4;
        for (;;) {
            if (v0_12 > 1u) {
                f32* v1_6 = mpSurfaceHeight;
                f32* v1_0 = mpAdvectZ;
                v1_1 = v0_8;
                i1_3 = 1;
                v1_4 = v0_9;
                for (;;) {
                    v1_0[v1_1] = v1_0[v1_1] + ((v1_6[v1_1] - v1_6[v1_4]) * (mDxInv * (mTimeStep * v0_13)));
                    if ((i1_3 + 1u) < v0_12) {
                        v1_1 += 1u;
                        i1_3 += 1u;
                        v1_4 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if ((i0_11 + 1u) < v0_6) {
                v0_8 = v0_7 + v0_8;
                v0_9 = v0_7 + v0_9;
                i0_11 += 1u;
            } else {
                v3_6 = v0_6;
                break;
            }
        }
    }
    if (v3_6 > 1u) {
        u32 v4_7 = mIteratorX;
        u32 v4_2 = v4_7 - 1u;
        u32 v4_8 = v4_7;
        unsigned int i4_9 = 1;
        unsigned int i5_0;
        u32 v5_4;
        for (;;) {
            if (v4_2 > 2u) {
                f32* v5_3 = mpSurfaceHeight;
                f32* v5_2 = mpAdvectX;
                i5_0 = 2;
                v5_4 = v4_8;
                for (;;) {
                    v5_2[v5_4 + 2u] = v5_2[v5_4 + 2u] + ((v5_3[v5_4 + 2u] - v5_3[v5_4 + 1u]) * (mDxInv * (mTimeStep * v0_13)));
                    if ((i5_0 + 1u) < v4_2) {
                        i5_0 += 1u;
                        v5_4 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if ((i4_9 + 1u) < v3_6) {
                v4_8 = v4_7 + v4_8;
                i4_9 += 1u;
            } else {
                break;
            }
        }
    }
}

MtObject* uShallowWind::MyDTI::newInstance() const {
    return new (16u) uShallowWind;
}

void uWind::usage() {
}

const MtDTI& uWind::getDTI() const {
    return uWind::DTI;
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

void uWind::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mBasePos.x = offset.x + mBasePos.x;
    mBasePos.y = offset.y + mBasePos.y;
    mBasePos.z = offset.z + mBasePos.z;
}

void uWind::draw(cDraw* pdraw) {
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

__attribute__((weak)) MtVector3 uWind::getWindForce(const MtVector3& pos) {
    DDON_STUB("uWind::getWindForce")
    __builtin_unreachable();
}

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

static auto ddon_emit_0x01b652f0 __attribute__((used)) = &uWind::getBasePos;

__attribute__((weak)) void uWind::updateSolver() {
    DDON_STUB("uWind::updateSolver")
    /* stub */
}

__attribute__((weak)) void uWind::updateOrgWind() {
    DDON_STUB("uWind::updateOrgWind")
    /* stub */
}

__attribute__((weak)) MtVector3 uWind::getBiasWind(u32 idx) {
    DDON_STUB("uWind::getBiasWind")
    __builtin_unreachable();
}

void uWind::updateGeneratorWPos() {
    for (u32 i = 0; i < 4; i++) {
        mWindGenerator[i].updateGeneratorWPos();
    }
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

MtObject* uWind::MyDTI::newInstance() const {
    return new (16u) uWind;
}

const MtDTI& uWind::WindGenerator::getDTI() const {
    return uWind::WindGenerator::DTI;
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

__attribute__((weak)) MtObject* uWind::WindGenerator::MyDTI::newInstance() const {
    DDON_STUB("uWind::WindGenerator::MyDTI::newInstance")
    return nullptr;
}

inline uWind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uWind::MyDTI uWind::DTI("uWind", &::cUnit::DTI, 752ul, 0u, 0u);

inline uWind::WindGenerator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uWind::WindGenerator::MyDTI uWind::WindGenerator::DTI("uWind::WindGenerator", &::MtObject::DTI, 128ul, 0u, 0u);

inline uShallowWind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShallowWind::MyDTI uShallowWind::DTI("uShallowWind", &::uWind::DTI, 848ul, 0u, 0u);

inline void uWind::WindGenerator::updateGeneratorWPos() {
    if (mpParent == nullptr) {
        return;
    }
    MtVector3 pos = mLocalPlane.getNormal() * mLocalPlane.dist;
    mPlane = MtPlane(mLocalPlane.getNormal(), mpParent->mBasePos - pos);
    mSphere.pos = mLocalSphere.getPos() + mpParent->mBasePos;
    mSphere.r = mLocalSphere.r;
}

