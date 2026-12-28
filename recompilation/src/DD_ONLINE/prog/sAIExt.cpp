// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sAIExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cAI.h"
#include "../../XFramework/cAIService.h"
#include "../../XFramework/cAISvPathFinding.h"
#include "../../XFramework/cSystem.h"
#include "nDDOUtility.h"
#include "../../XFramework/rNavigationMesh.h"
#include "res_ptr.h"
#include "../../XFramework/sAI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sAIExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIExt::MyDTI sAIExt::DTI("sAIExt", &::sAI::DTI, 368ul, 0u, 0u);

MtObject* sAIExt::MyDTI::newInstance() const {
    return new (16u) sAIExt;
}

void* sAIExt::operator new(size_t sz, u32 align) {
    return sAIExt::getAllocator()->memAlloc(sz, align, sAIExt::DTI.getID());
}

sAIExt::sAIExt() {
    mIsNaviMeshUpdate = false;
    mAbsoluteWorldOffset = MtVector3::Zero;
    mUpdateUID = 1u;
    mSvNavStack[0].mSvName = "NavigationMesh0";
    mSvNavStack[1].mSvName = "NavigationMesh1";
    mSvNavStack[2].mSvName = "NavigationMesh2";
}

__attribute__((weak)) void sAIExt::move() {
    DDON_STUB("sAIExt::move")
    /* stub */
}

void sAIExt::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    for (u32 i = 0; i < 3; ++i) {
        cSvNav& sv_nav = mSvNavStack.elems[i];
        cAISvNavPathFinding* p_sv_nav = sv_nav.mpSvNav;
        if (p_sv_nav != nullptr) {
            setNaviMeshMatrix(p_sv_nav, absolute_offset);
        }
    }
    mAbsoluteWorldOffset = absolute_offset;
}

cAISvNavPathFinding* sAIExt::getNavigationMeshService() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        cAISvNavPathFinding* t0 = mSvNavStack.elems[0].mpSvNav;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return t0;
    } else {
        cAISvNavPathFinding* t0 = mSvNavStack.elems[0].mpSvNav;
        return t0;
    }
}

cAISvNavPathFinding* sAIExt::getNavigationMeshService(u32 idx) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (idx <= 2u) {
        cAISvNavPathFinding* p_sv_nav = mSvNavStack.elems[idx].mpSvNav;
        if ((p_sv_nav != nullptr) && p_sv_nav->isNavigationMesh()) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return p_sv_nav;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return nullptr;
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return nullptr;
    }
}

cAISvNavPathFinding* sAIExt::getNavigationMeshService(const MtVector3& pos) {
    cSystem::cAutoCriticalSection cs(this);
    for (u32 i = 0; i < 3; i++) {
        cSvNav& sv_nav = mSvNavStack[i];
        cAISvNavPathFinding* p_sv_nav = sv_nav.mpSvNav;
        if (p_sv_nav == nullptr) {
            continue;
        }
        if (!p_sv_nav->isNavigationMesh()) {
            continue;
        }
        MtAABB aabb = p_sv_nav->getRegion();
        aabb += p_sv_nav->getMatrix().pos();
        bool off = false;
            if (aabb.minpos.x > pos.x || aabb.minpos.z > pos.z || pos.x > aabb.maxpos.x || pos.z > aabb.maxpos.z) {
        off = true;
    }
        if (!off) {
            return p_sv_nav;
        }
    }
    return nullptr;
}

cAISvNavPathFinding* sAIExt::getNavigationMeshService(const MtVector3& nowPos, const MtVector3& targetPos) {
    cSystem::cAutoCriticalSection cs(this);
    f32 candidate_prio = 3.40282347e+38f;
    cAISvNavPathFinding* p_candidate_sv = nullptr;
    for (u32 i = 0; i < mSvNavStack.size(); i++) {
        cSvNav& sv_nav = mSvNavStack[i];
        cAISvNavPathFinding* p_sv_nav = sv_nav.mpSvNav;
        if (p_sv_nav == nullptr) {
            continue;
        }
        if (!p_sv_nav->isNavigationMesh()) {
            continue;
        }
        MtAABB aabb = p_sv_nav->getRegion();
        aabb += p_sv_nav->getMatrix().pos();
        const bool now_on = isNavMeshIntersect(aabb, nowPos);
        if (!now_on) {
            continue;
        }
        const bool tgt_on = isNavMeshIntersect(aabb, targetPos);
        if (tgt_on) {
            return p_sv_nav;
        }
        f32 prio;
        if (targetPos.z > nowPos.z) {
            prio = targetPos.z - aabb.maxpos.z;
        } else {
            prio = aabb.minpos.z - targetPos.z;
        }
        if (prio > candidate_prio) {
            continue;
        }
        p_candidate_sv = p_sv_nav;
        candidate_prio = prio;
    }
    if (p_candidate_sv != nullptr) {
        return p_candidate_sv;
    }
    cAISvNavPathFinding* p_ret = nullptr;
    f32 sub_z = 10000.0f;
    if (targetPos.z > nowPos.z) {
        for (u32 i = 0; i < mSvNavStack.size(); i++) {
            cSvNav& sv_nav = mSvNavStack[i];
            cAISvNavPathFinding* p_sv_nav = sv_nav.mpSvNav;
            if (p_sv_nav == nullptr) {
                continue;
            }
            if (!p_sv_nav->isNavigationMesh()) {
                continue;
            }
            MtAABB aabb = p_sv_nav->getRegion();
            aabb += p_sv_nav->getMatrix().pos();
            if (nowPos.z <= aabb.minpos.z && aabb.minpos.z < targetPos.z) {
                f32 tmp_z = aabb.minpos.z - nowPos.z;
                if (tmp_z < sub_z) {
                    p_ret = p_sv_nav;
                    sub_z = tmp_z;
                }
            }
        }
    } else {
        for (u32 i = 0; i < mSvNavStack.size(); i++) {
            cSvNav& sv_nav = mSvNavStack[i];
            cAISvNavPathFinding* p_sv_nav = sv_nav.mpSvNav;
            if (p_sv_nav == nullptr) {
                continue;
            }
            if (!p_sv_nav->isNavigationMesh()) {
                continue;
            }
            MtAABB aabb = p_sv_nav->getRegion();
            aabb += p_sv_nav->getMatrix().pos();
            if (nowPos.z >= aabb.maxpos.z && aabb.maxpos.z > targetPos.z) {
                f32 tmp_z = nowPos.z - aabb.maxpos.z;
                if (tmp_z < sub_z) {
                    p_ret = p_sv_nav;
                    sub_z = tmp_z;
                }
            }
        }
    }
    return p_ret;
}

cAISvNavPathFinding* sAIExt::getNavigationMeshService(void* pOwner, s32 handle) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    unsigned int i0_1 = 0;
    cAISvNavPathFinding* v2_7;
    for (;;) {
        if (pOwner == mSvNavStack.elems[i0_1].mpOwnerHandle) {
            if (handle == static_cast<int>(i0_1)) {
                v2_7 = mSvNavStack.elems[i0_1].mpSvNav;
                break;
            }
        }
        if ((i0_1 + 1u) <= 2u) {
            i0_1 = i0_1 + 1u;
        } else {
            v2_7 = nullptr;
            break;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return v2_7;
}

bool sAIExt::isNavigationMesh() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        int t0 = scePthreadMutexLock(&mCS.mCSection);
        if (t0 != 0) {
            abort();
        }
        cAISvNavPathFinding* p_sv = mSvNavStack.elems[0].mpSvNav;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            int t1 = scePthreadMutexUnlock(&mCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            if (p_sv != nullptr) {
                if (p_sv->isNavigationMesh()) {
                    return !mIsNaviMeshUpdate;
                }
            }
            return false;
        } else {
            if (p_sv != nullptr) {
                if (p_sv->isNavigationMesh()) {
                    return !mIsNaviMeshUpdate;
                }
            }
            return false;
        }
    } else {
        cAISvNavPathFinding* p_sv = mSvNavStack.elems[0].mpSvNav;
        if (p_sv != nullptr) {
            if (p_sv->isNavigationMesh()) {
                return !mIsNaviMeshUpdate;
            }
        }
        return false;
    }
}

u32 sAIExt::getNavigationMeshUID(cAISvNavPathFinding* pSvNav) {
    cSystem::cAutoCriticalSection cs(this);
    for (u32 i = 0; i < 3; i++) {
        cSvNav& sv_nav = mSvNavStack[i];
        cAISvNavPathFinding* p_sv_nav = sv_nav.mpSvNav;
        if (p_sv_nav == pSvNav) {
            return sv_nav.mUpdateUID;
        }
    }
    return 0;
}

s32 sAIExt::setNavigationMesh(void* pOwner, rNavigationMesh* pNaviMesh, const MtVector3& ofsPos) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    u32 v2_3;
    if (pNaviMesh == nullptr) {
        v2_3 = 0;
    } else {
        for (u32 i = 0;;) {
            if (mSvNavStack.elems[i].mpOwnerHandle == nullptr) {
                if (mSvNavStack.elems[i].mpSvNav != nullptr) {
                    mSvNavStack.elems[i].mpOwnerHandle = pOwner;
                    mSvNavStack.elems[i].mpReqNavMesh.setPtr(pNaviMesh);
                    mSvNavStack.elems[i].mReqOfsPos.x = ofsPos.x;
                    mSvNavStack.elems[i].mReqOfsPos.y = ofsPos.y;
                    mSvNavStack.elems[i].mReqOfsPos.z = ofsPos.z;
                    mSvNavStack.elems[i].mReqOfsPos.pad_ = 0.0f;
                    v2_3 = i;
                    break;
                }
            }
            if ((i + 1u) <= 2u) {
                i = i + 1u;
            } else {
                v2_3 = 0xFFFFFFFF;
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return static_cast<s32>(v2_3);
}

void sAIExt::resetNavigationMesh(void* pOwner, s32 handle) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    for (unsigned int i0_1 = 0; i0_1 <= 2u; i0_1 = i0_1 + 1u) {
        if (pOwner == mSvNavStack.elems[i0_1].mpOwnerHandle) {
            if (handle == static_cast<int>(i0_1)) {
                mSvNavStack.elems[i0_1].mpOwnerHandle = nullptr;
                mSvNavStack.elems[i0_1].mpReqNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
                mSvNavStack.elems[i0_1].mReqOfsPos.x = MtVector3::Zero.x;
                mSvNavStack.elems[i0_1].mReqOfsPos.y = MtVector3::Zero.y;
                mSvNavStack.elems[i0_1].mReqOfsPos.z = MtVector3::Zero.z;
                mSvNavStack.elems[i0_1].mReqOfsPos.pad_ = 0.0f;
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sAIExt::resetNavigationMeshAll() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mSvNavStack.elems[0].mpOwnerHandle = nullptr;
    mSvNavStack.elems[0].mpReqNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
    mSvNavStack.elems[0].mReqOfsPos.x = MtVector3::Zero.x;
    mSvNavStack.elems[0].mReqOfsPos.y = MtVector3::Zero.y;
    mSvNavStack.elems[0].mReqOfsPos.z = MtVector3::Zero.z;
    mSvNavStack.elems[0].mReqOfsPos.pad_ = 0.0f;
    mSvNavStack.elems[1].mpOwnerHandle = nullptr;
    mSvNavStack.elems[1].mpReqNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
    mSvNavStack.elems[1].mReqOfsPos.x = MtVector3::Zero.x;
    mSvNavStack.elems[1].mReqOfsPos.y = MtVector3::Zero.y;
    mSvNavStack.elems[1].mReqOfsPos.z = MtVector3::Zero.z;
    mSvNavStack.elems[1].mReqOfsPos.pad_ = 0.0f;
    mSvNavStack.elems[2].mpOwnerHandle = nullptr;
    mSvNavStack.elems[2].mpReqNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
    mSvNavStack.elems[2].mReqOfsPos.x = MtVector3::Zero.x;
    mSvNavStack.elems[2].mReqOfsPos.y = MtVector3::Zero.y;
    mSvNavStack.elems[2].mReqOfsPos.z = MtVector3::Zero.z;
    mSvNavStack.elems[2].mReqOfsPos.pad_ = 0.0f;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sAIExt::offNaviMeshMatrix() {
    if (mSvNavStack.elems[0].mpSvNav != nullptr) {
        mSvNavStack.elems[0].mpSvNav->mMovement = false;
    }
    if (mSvNavStack.elems[1].mpSvNav != nullptr) {
        mSvNavStack.elems[1].mpSvNav->mMovement = false;
    }
    if (mSvNavStack.elems[2].mpSvNav == nullptr) {
        return;
    }
    mSvNavStack.elems[2].mpSvNav->mMovement = false;
}

void sAIExt::createSvNav() {
    MT_CTSTR sv_name = mSvNavStack.elems[0].mSvName;
    addService(cAISvNavPathFinding::DTI.MtDTI::operator const char *(), sv_name);
    mSvNavStack.elems[0].mpSvNav = static_cast<cAISvNavPathFinding*>(getService(sv_name));
    MT_CTSTR t0 = mSvNavStack.elems[1].mSvName;
    addService(cAISvNavPathFinding::DTI.MtDTI::operator const char *(), t0);
    mSvNavStack.elems[1].mpSvNav = static_cast<cAISvNavPathFinding*>(getService(t0));
    MT_CTSTR t1 = mSvNavStack.elems[2].mSvName;
    addService(cAISvNavPathFinding::DTI.MtDTI::operator const char *(), t1);
    mSvNavStack.elems[2].mpSvNav = static_cast<cAISvNavPathFinding*>(getService(t1));
    mAbsoluteWorldOffset = MtVector3::Zero;
    mUpdateUID = 1;
}

void sAIExt::deleteSvNav() {
    deleteService(mSvNavStack.elems[0].mSvName);
    mSvNavStack.elems[0].mpSvNav = nullptr;
    mSvNavStack.elems[0].mpOwnerHandle = nullptr;
    mSvNavStack.elems[0].mReqOfsPos.x = MtVector3::Zero.x;
    mSvNavStack.elems[0].mReqOfsPos.y = MtVector3::Zero.y;
    mSvNavStack.elems[0].mReqOfsPos.z = MtVector3::Zero.z;
    mSvNavStack.elems[0].mReqOfsPos.pad_ = 0.0f;
    mSvNavStack.elems[0].mUseOfsPos.x = MtVector3::Zero.x;
    mSvNavStack.elems[0].mUseOfsPos.y = MtVector3::Zero.y;
    mSvNavStack.elems[0].mUseOfsPos.z = MtVector3::Zero.z;
    mSvNavStack.elems[0].mUseOfsPos.pad_ = 0.0f;
    mSvNavStack.elems[0].mUpdateUID = 0;
    mSvNavStack.elems[0].mpReqNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
    mSvNavStack.elems[0].mpUseNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
    deleteService(mSvNavStack.elems[1].mSvName);
    mSvNavStack.elems[1].mpSvNav = nullptr;
    mSvNavStack.elems[1].mpOwnerHandle = nullptr;
    mSvNavStack.elems[1].mReqOfsPos.x = MtVector3::Zero.x;
    mSvNavStack.elems[1].mReqOfsPos.y = MtVector3::Zero.y;
    mSvNavStack.elems[1].mReqOfsPos.z = MtVector3::Zero.z;
    mSvNavStack.elems[1].mReqOfsPos.pad_ = 0.0f;
    mSvNavStack.elems[1].mUseOfsPos.x = MtVector3::Zero.x;
    mSvNavStack.elems[1].mUseOfsPos.y = MtVector3::Zero.y;
    mSvNavStack.elems[1].mUseOfsPos.z = MtVector3::Zero.z;
    mSvNavStack.elems[1].mUseOfsPos.pad_ = 0.0f;
    mSvNavStack.elems[1].mUpdateUID = 0;
    mSvNavStack.elems[1].mpReqNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
    mSvNavStack.elems[1].mpUseNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
    deleteService(mSvNavStack.elems[2].mSvName);
    mSvNavStack.elems[2].mpSvNav = nullptr;
    mSvNavStack.elems[2].mpOwnerHandle = nullptr;
    mSvNavStack.elems[2].mReqOfsPos.x = MtVector3::Zero.x;
    mSvNavStack.elems[2].mReqOfsPos.y = MtVector3::Zero.y;
    mSvNavStack.elems[2].mReqOfsPos.z = MtVector3::Zero.z;
    mSvNavStack.elems[2].mReqOfsPos.pad_ = 0.0f;
    mSvNavStack.elems[2].mUseOfsPos.x = MtVector3::Zero.x;
    mSvNavStack.elems[2].mUseOfsPos.y = MtVector3::Zero.y;
    mSvNavStack.elems[2].mUseOfsPos.z = MtVector3::Zero.z;
    mSvNavStack.elems[2].mUseOfsPos.pad_ = 0.0f;
    mSvNavStack.elems[2].mUpdateUID = 0;
    mSvNavStack.elems[2].mpReqNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
    mSvNavStack.elems[2].mpUseNavMesh.setPtr(static_cast<rNavigationMesh*>(nullptr));
}

const MtDTI& sAIExt::getDTI() const {
    return sAIExt::DTI;
}

