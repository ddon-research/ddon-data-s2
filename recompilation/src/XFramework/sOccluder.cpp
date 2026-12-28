// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sOccluder.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cResource.h"
#include "cSystem.h"
#include "cUnit.h"
#include "rOccluder.h"
#include "uOccluder.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sOccluder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sOccluder::MyDTI sOccluder::DTI("sOccluder", &::cSystem::DTI, 33696ul, 0u, 0u);

sOccluder* sOccluder::mpInstance;

MtObject* sOccluder::MyDTI::newInstance() const {
    return new (16u) sOccluder;
}

sOccluder::sOccluder() {
    mOffset = mWorld = MtMatrix::Identity;
    mDiv = 1000.0f;
    mpOccluder = nullptr;
    mInfoCount = 0;
    mUnitCount = 0;
    mUseOccluder = true;
    mInflateOccluder = false;
    mDebug = false;
    mDrawMode = 0x1135;
    __builtin_memset(mInfo, 0, sizeof(mInfo));
}

sOccluder::~sOccluder() {
    if (mpOccluder == nullptr) {
        return;
    }
    mpOccluder->release();
    mpOccluder = nullptr;
}

void sOccluder::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mUseOccluder", &mUseOccluder, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawMode", &mDrawMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpOccluder", "resource", static_cast<void*>(&mpOccluder), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiv", &mDiv, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInfoCount", &mInfoCount, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDebug", &mDebug, 0u, 0u);
}

MtUI* sOccluder::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sOccluder::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offse) {
    // workaround
    (&mOffset.m[0].x)[0] = 1.0f;
    (&mOffset.m[0].x)[1] = 0.0f;
    (&mOffset.m[0].x)[2] = 0.0f;
    (&mOffset.m[0].x)[3] = 0.0f;
    (&mOffset.m[1].x)[0] = 0.0f;
    (&mOffset.m[1].x)[1] = 1.0f;
    (&mOffset.m[1].x)[2] = 0.0f;
    (&mOffset.m[1].x)[3] = 0.0f;
    (&mOffset.m[2].x)[0] = 0.0f;
    (&mOffset.m[2].x)[1] = 0.0f;
    (&mOffset.m[2].x)[2] = 1.0f;
    (&mOffset.m[2].x)[3] = 0.0f;
    (&mOffset.m[3].x)[0] = absolute_offse.x;
    (&mOffset.m[3].x)[1] = absolute_offse.y;
    (&mOffset.m[3].x)[2] = absolute_offse.z;
    (&mOffset.m[3].x)[3] = 1.0f;
}

bool sOccluder::add(cUnit* punit) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mUnitCount <= 31u) {
        if (mpOccluder != nullptr) {
            if ((mUnitCount + mpOccluder->mOccluderCount) <= 31u) {
                mpUnits[mUnitCount] = punit;
                mUnitCount = mUnitCount + 1u;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return true;
            } else {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return false;
            }
        } else {
            mpUnits[mUnitCount] = punit;
            mUnitCount = mUnitCount + 1u;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return false;
    }
}

void sOccluder::del(cUnit* punit) {
    lock();
    s32 no = -1;
    for (u32 t0 = 0; t0 < mUnitCount; t0++) {
        if (mpUnits[t0] == punit) {
            no = t0;
            break;
        }
    }
    if (no >= 0) {
        mUnitCount--;
        mpUnits[no] = mpUnits[mUnitCount];
    }
    unlock();
}

void sOccluder::reset() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mInfoCount = 0;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

u32 sOccluder::update(const MtMatrix& vp, const MtMatrix& vpi) {
    if (!mUseOccluder) {
        return 0;
    }
    if (vp.m[0].x == MtMatrix::Identity.m[0].x) {
        if (vp.m[0].y == MtMatrix::Identity.m[0].y) {
            if (vp.m[0].z == MtMatrix::Identity.m[0].z) {
                if (vp.m[0].w == MtMatrix::Identity.m[0].w) {
                    if (vp.m[1].x == MtMatrix::Identity.m[1].x) {
                        if (vp.m[1].y == MtMatrix::Identity.m[1].y) {
                            if (vp.m[1].z == MtMatrix::Identity.m[1].z) {
                                if (vp.m[1].w == MtMatrix::Identity.m[1].w) {
                                    if (vp.m[2].x == MtMatrix::Identity.m[2].x) {
                                        if (vp.m[2].y == MtMatrix::Identity.m[2].y) {
                                            if (vp.m[2].z == MtMatrix::Identity.m[2].z) {
                                                if (vp.m[2].w == MtMatrix::Identity.m[2].w) {
                                                    if (vp.m[3].x == MtMatrix::Identity.m[3].x) {
                                                        if (vp.m[3].y == MtMatrix::Identity.m[3].y) {
                                                            if (vp.m[3].z == MtMatrix::Identity.m[3].z) {
                                                                if (vp.m[3].w == MtMatrix::Identity.m[3].w) {
                                                                    return 0;
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!(((mThreadSafe || (cSystem::mJobSafe)) != false) && (scePthreadMutexLock(&mCS.mCSection) != 0))) {
        u32 v3_0;
        if (mInflateOccluder) {
            v3_0 = updateFrustumEx(vp, vpi);
        } else {
            v3_0 = updateFrustum(vp, vpi);
        }
        u32 v4_9;
        if (!(mThreadSafe || (cSystem::mJobSafe))) {
            return v3_0;
        } else {
            v4_9 = v3_0;
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return v4_9;
        }
    }
    abort();
}

__attribute__((weak)) u32 sOccluder::updateFrustumEx(const MtMatrix& vp, const MtMatrix& vpi) {
    DDON_STUB("sOccluder::updateFrustumEx")
    return {};
}

__attribute__((weak)) u32 sOccluder::updateFrustum(const MtMatrix& vp, const MtMatrix& vpi) {
    DDON_STUB("sOccluder::updateFrustum")
    return {};
}

bool sOccluder::createFrustum(const MtMatrix& vp, const MtMatrix& vpi, const MtVector3* p_source, MtPlane* p_dest_frustum) {
    MtVector3 dir[4];
    MtVector3* pt = dir;
    for (u32 i = 0; i < 4; i++) {
        pt[i] = p_source[i].transformCoord(vp);
    }
    if (pt[0].z < 0.0f || pt[1].z < 0.0f || pt[2].z < 0.0f || pt[3].z < 0.0f) {
        return false;
    }
    for (u32 i = 0; i < 4; i++) {
        pt[i].z = 0.0f;
        pt[i] = pt[i].transformCoord(vpi);
        dir[i] = p_source[i] - pt[i];
    }
    MtVector3 eye_dir = dir[0];
    MtVector3 normal = (p_source[1] - p_source[0]).outerProduct(p_source[2] - p_source[0]);
    f32 en = eye_dir.innerProduct(normal);
    if (en == 0.0f) {
        return false;
    }
    bool inv = en > 0.0f;
    normal = inv ? -normal : normal;
    normal = normal.normalizeFast();
    p_dest_frustum[0].normal = normal;
    p_dest_frustum[0].dist = p_source[0].innerProduct(normal);
    if (!inv) {
        for (u32 i = 0; i < 4; i++) {
            MtVector3 normal = dir[i].outerProduct(p_source[(i + 1) & 3] - p_source[i]).normalizeFast();
            p_dest_frustum[i + 1].normal = normal;
            p_dest_frustum[i + 1].dist = p_source[i].innerProduct(normal);
        }
    } else {
        for (u32 i = 0; i < 4; i++) {
            MtVector3 normal = dir[i].outerProduct(p_source[i] - p_source[(i + 1) & 3]).normalizeFast();
            p_dest_frustum[i + 1].normal = normal;
            p_dest_frustum[i + 1].dist = p_source[i].innerProduct(normal);
        }
    }
    return true;
}

s32 sOccluder::cullingState(const MtVector3* p_quad, MtPlane* p_plane) {
    s32 state = 0;
    for (u32 i = 0; i < 4; i++) {
        s32 flag = 1 << i;
        for (u32 j = 0; j < 5; j++) {
            MtVector3 n = p_plane[j].normal;
            f32 r = n.innerProduct(p_quad[i]);
            if (r > p_plane[j].dist) {
                flag = 0;
                break;
            }
        }
        state |= flag;
    }
    return state;
}

__attribute__((weak)) void sOccluder::inflateFrustum(const MtPlane* p_target, const s32 state, MtVector3* p_source, MtPlane* p_source_frustum) {
    DDON_STUB("sOccluder::inflateFrustum")
    /* stub */
}

void sOccluder::setResource(rOccluder* p_resource) {
    if (mpOccluder != nullptr) {
        mpOccluder->release();
        mpOccluder = nullptr;
    }
    if (p_resource == nullptr) {
        return;
    }
    p_resource->addRef();
    mpOccluder = p_resource;
}

const MtDTI& sOccluder::getDTI() const {
    return sOccluder::DTI;
}

