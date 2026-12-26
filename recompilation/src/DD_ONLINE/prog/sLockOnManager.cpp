// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "sLockOnManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "cDelegate.h"
#include "cGeneralPoint.h"
#include "../../XFramework/cSystem.h"
#include "cpInput.h"
#include "cpLockOn.h"
#include "ctl_storageArray.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
u32 convTargetCategory(u32 myCategory);

const MtDTI& sLockOnManager::getDTI() const {
    return sLockOnManager::DTI;
}

void* sLockOnManager::operator new(size_t sz, u32 align) {
    return sLockOnManager::getAllocator()->memAlloc(sz, align, sLockOnManager::DTI.getID());
}

sLockOnManager::sLockOnManager() {
    sLockOnManager::mpInstance = this;
}

sLockOnManager::~sLockOnManager() {
    // Approximate from the ELF
    if (mTargetArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTargetArray.mpArray));
    }
    mTargetArray.mpArray = nullptr;
    mTargetArray.mBufsiz = 0;
    mTargetArray.mLength = 0;
    sLockOnManager::mpInstance = nullptr;
}

void sLockOnManager::reset() {
    if (mTargetArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTargetArray.mpArray));
    }
    mTargetArray.mpArray = nullptr;
    mTargetArray.mLength = 0;
    mTargetArray.mBufsiz = 0;
}

__attribute__((weak)) void sLockOnManager::sync() {
    DDON_STUB("sLockOnManager::sync")
    /* stub */
}

void sLockOnManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetArray", static_cast<MtObject*>(&mTargetArray), 0u, 0u);
}

void sLockOnManager::add(cpLockOn::cLockOnTarget* pLockOnTarget) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        u32 t0 = mTargetArray.mLength;
        u32 t1 = mTargetArray.mBufsiz;
        if (t0 < t1) {
            mTargetArray.mLength = t0 + 1u;
            mTargetArray.mpArray[t0] = static_cast<MtObject*>(pLockOnTarget);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
            memcpy(t2, static_cast<const void*>(mTargetArray.mpArray), static_cast<size_t>(mTargetArray.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTargetArray.mpArray));
            mTargetArray.mpArray = static_cast<MtObject* *>(t2);
            mTargetArray.mBufsiz = t1 + 32u;
            u32 t3 = mTargetArray.mLength;
            mTargetArray.mLength = t3 + 1u;
            mTargetArray.mpArray[t3] = static_cast<MtObject*>(pLockOnTarget);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        u32 t0 = mTargetArray.mLength;
        u32 t1 = mTargetArray.mBufsiz;
        if (t0 < t1) {
            mTargetArray.mLength = t0 + 1u;
            mTargetArray.mpArray[t0] = static_cast<MtObject*>(pLockOnTarget);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
            memcpy(t2, static_cast<const void*>(mTargetArray.mpArray), static_cast<size_t>(mTargetArray.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTargetArray.mpArray));
            mTargetArray.mpArray = static_cast<MtObject* *>(t2);
            mTargetArray.mBufsiz = t1 + 32u;
            u32 t3 = mTargetArray.mLength;
            mTargetArray.mLength = t3 + 1u;
            mTargetArray.mpArray[t3] = static_cast<MtObject*>(pLockOnTarget);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    }
}

__attribute__((weak)) void sLockOnManager::registerLockOn(cpLockOn* pLockOn) {
    DDON_STUB("sLockOnManager::registerLockOn")
    /* stub */
}

__attribute__((weak)) void sLockOnManager::unregisterLockOn(cpLockOn* pLockOn) {
    DDON_STUB("sLockOnManager::unregisterLockOn")
    /* stub */
}

__attribute__((weak)) cpLockOn::cLockOnTarget* sLockOnManager::searchLockOnTarget(uDDOModel* pModel, cpLockOn::FIND_MODE mode, f32 dist, f32 range, s32 category, f32 height, uDDOModel* pTagOnly) {
    DDON_STUB("sLockOnManager::searchLockOnTarget")
    return nullptr;
}

const cpLockOn::cLockOnTarget* sLockOnManager::getShootTarget(uDDOModel* pMdl, const MtVector3& shootVec, const MtVector3& shootPos, f32 dist, f32 range, const uDDOModel* pCantLockTarget, MtTypedStorageArray<cpLockOn::cLockOnTarget, 16>* pAr, s32 category) {
    if (category == 0) {
        category = ::convTargetCategory(pMdl->getGpCategory());
    }
    cpLockOn::cLockOnTarget* rslt = nullptr;
    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    f32 curDot = range;
    for (u32 i = 0; i < mTargetArray.length(); i++) {
        cpLockOn::cLockOnTarget* pTrgt = mTargetArray[i];
        if (pTrgt->mAttr & 2) {
            continue;
        }
        if (!pTrgt->isActive()) {
            continue;
        }
        if (pMdl == pTrgt->mpOwner) {
            continue;
        }
        MtVector3 vec = pTrgt->mPos - shootPos;
        f32 lenSq = vec.lengthSq();
        if (lenSq <= FLT_EPSILON || lenSq > dist * dist) {
            continue;
        }
        vec = vec.normalizeFast();
        f32 dot = vec.innerProduct(shootVec);
        if (pAr != nullptr) {
            if (dot > range && pAr->length() < 16) {
                if (pTrgt->getCategory() & category) {
                    MtLineSegment ls(shootPos, pTrgt->mPos);
                    param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_EFF, sCollisionExt::EFF_FILTER_DEFAULT | sCollisionExt::EFF_FILTER_SHL, 1, true);
                    if (!static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, param)) {
                        pAr->add(pTrgt);
                        rslt = pTrgt;
                        curDot = dot;
                    } else if (pMdl->isMyPlayer()) {
                        sCollision::TriangleInfo info;
                        u32 filter = pMdl->getScrFilter();
                        filter &= ~(sCollisionExt::SCR_FILTER_WATER | sCollisionExt::SCR_FILTER_HUGEBLUE | sCollisionExt::SCR_FILTER_FORCE_HUGEBLUE);
                        param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, filter, 1, true);
                        if (!static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, param)) {
                            pAr->add(pTrgt);
                            rslt = pTrgt;
                            curDot = dot;
                        }
                    }
                }
            }
        } else {
            if (dot > curDot) {
                if (pTrgt->getCategory() & category) {
                    MtLineSegment ls(shootPos, pTrgt->mPos);
                    param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_EFF, sCollisionExt::EFF_FILTER_DEFAULT | sCollisionExt::EFF_FILTER_SHL, 1, true);
                    if (!static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, param)) {
                        rslt = pTrgt;
                        curDot = dot;
                    } else if (pMdl->isMyPlayer()) {
                        sCollision::TriangleInfo info;
                        u32 filter = pMdl->getScrFilter();
                        filter &= ~(sCollisionExt::SCR_FILTER_WATER | sCollisionExt::SCR_FILTER_HUGEBLUE | sCollisionExt::SCR_FILTER_FORCE_HUGEBLUE);
                        param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, filter, 1, true);
                        if (!static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, param)) {
                            rslt = pTrgt;
                            curDot = dot;
                        }
                    }
                }
            }
        }
    }
    return rslt;
}

cpLockOn::cLockOnTarget* sLockOnManager::getLockOnTarget(uDDOModel* pTargetModel) {
    MtObject* v2_3;
    if (pTargetModel != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        u32 v0_0 = mTargetArray.mLength;
        if (v0_0 == 0) {
            v2_3 = nullptr;
        } else {
            MtObject* * v0_2 = mTargetArray.getBuffer();
            for (unsigned int i0_1 = 0;;) {
                cpLockOn::cLockOnTarget* pLockOnTarget = static_cast<cpLockOn::cLockOnTarget*>(v0_2[static_cast<int>(i0_1)]);
                if (pLockOnTarget != nullptr) {
                    if (pTargetModel == pLockOnTarget->mpOwner) {
                        v2_3 = pLockOnTarget;
                        break;
                    }
                }
                if ((i0_1 + 1u) < v0_0) {
                    i0_1 += 1u;
                } else {
                    v2_3 = nullptr;
                    break;
                }
            }
        }
    } else {
        return nullptr;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return static_cast<cpLockOn::cLockOnTarget*>(v2_3);
}

cpLockOn::cLockOnTarget* sLockOnManager::getMagicTarget(uDDOModel* pMdl, const MtVector3& shootVec, const MtVector3& shootPos, f32 dist, f32 range, const uDDOModel* pCantLockTarget, MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>* pAr, s32 category) {
    if (category == 0) {
        category = ::convTargetCategory(pMdl->getGpCategory());
    }
    cpLockOn::cLockOnTarget* rslt = nullptr;
    sCollision::Param param(0x7fffffffu, 0x3fffffffu, nullptr, 0u, 10u, nullptr, true, 1u, 0u, true);
    f32 curDot = range;
    for (u32 i = 0; i < mTargetArray.length(); i++) {
        cpLockOn::cLockOnTarget* pTrgt = mTargetArray[i];
        if ((pTrgt->mAttr & 2) != 0) {
            continue;
        }
        if (!pTrgt->isActive()) {
            continue;
        }
        if (pMdl == pTrgt->mpOwner) {
            continue;
        }
        MtVector3 vec = pTrgt->mPos - shootPos;
        f32 lenSq = vec.lengthSq();
        if (lenSq <= FLT_EPSILON || lenSq > dist * dist) {
            continue;
        }
        vec = vec.normalizeFast();
        f32 dot = vec.innerProduct(shootVec);
        if (pAr != nullptr) {
            if (dot > range && pAr->length() < pAr->capacity()) {
                if ((category & pTrgt->getCategory()) == 0) {
                    continue;
                }
                MtLineSegment ls(shootPos, pTrgt->mPos);
                param.setCollisionTarget(2u, 0x20000101u, 1u, true);
                if (!static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, param)) {
                    pAr->add(pTrgt);
                    if (dot > curDot) {
                        curDot = dot;
                        rslt = pTrgt;
                    }
                } else if (pMdl->isMyPlayer()) {
                    sCollision::TriangleInfo info;
                    u32 filter = pMdl->getScrFilter();
                    filter &= ~sCollisionExt::SCR_TARGET_FILTER_WATER_DEPTH_CHECK2;
                    param.setCollisionTarget(1u, filter, 1u, true);
                    if (!static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, param)) {
                        pAr->add(pTrgt);
                        if (dot > curDot) {
                            curDot = dot;
                            rslt = pTrgt;
                        }
                    }
                }
            }
        } else if (dot > curDot) {
            if ((category & pTrgt->getCategory()) == 0) {
                continue;
            }
            MtLineSegment ls(shootPos, pTrgt->mPos);
            param.setCollisionTarget(2u, 0x20000101u, 1u, true);
            if (!static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, param)) {
                curDot = dot;
                rslt = pTrgt;
            } else if (pMdl->isMyPlayer()) {
                sCollision::TriangleInfo info;
                u32 filter = pMdl->getScrFilter();
                filter &= ~sCollisionExt::SCR_TARGET_FILTER_WATER_DEPTH_CHECK2;
                param.setCollisionTarget(1u, filter, 1u, true);
                if (!static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, param)) {
                    curDot = dot;
                    rslt = pTrgt;
                }
            }
        }
    }
    return rslt;
}

bool sLockOnManager::getAllLockOnTarget(uDDOModel* pTargetModel, MtTypedArray<cpLockOn::cLockOnTarget>& arr) {
    if (pTargetModel == nullptr) {
        return false;
    }
    bool found = false;
    for (u32 i = 0; i < mTargetArray.length(); i++) {
        cpLockOn::cLockOnTarget* pTmpTgt = mTargetArray[i];
        if (pTmpTgt == nullptr) {
            continue;
        }
        if (!pTmpTgt->isActive()) {
            continue;
        }
        if (pTmpTgt->mpOwner != pTargetModel) {
            continue;
        }
        arr.add(pTmpTgt);
        found = true;
    }
    return found;
}

f32 sLockOnManager::calcLineLength(const MtVector3& BasePos, f32 AngleY, const MtVector3& TargetPos) {
    MtMatrix mat;
    MtVector3 vec0;
    MtVector3 vec1;
    MtVector3 vec2;
    f32 dist;
    mat.setRotateY(AngleY);
    vec0 = MtVector3(0.0f, 0.0f, 1.0f);
    vec0 = vec0.transformCoord(mat);
    vec1 = TargetPos - BasePos;
    if (vec1.lengthSq() > 0.01f) {
        vec1.setLength(1.0f);
        vec2 = vec1.outerProduct(vec0);
        dist = vec2.length();
    } else {
        dist = 100000.0f;
    }
    return dist;
}

inline sLockOnManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sLockOnManager::MyDTI sLockOnManager::DTI("sLockOnManager", &::cSystem::DTI, 80ul, 0u, 0u);

sLockOnManager* sLockOnManager::mpInstance;

MtObject* sLockOnManager::MyDTI::newInstance() const {
    return new (16u) sLockOnManager;
}

