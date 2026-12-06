// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sUnit.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cDraw.h"
#include "cSystem.h"
#include "cUnit.h"
#include "nPrim.h"
#include "nSyncPoint.h"
#include "sMain.h"
#include "sRender.h"
#include "uBaseModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sUnit::getDTI() const {
    return sUnit::DTI;
}

sUnit::sUnit(u32 line_num, u32 group_num) {
    DDON_STUB("sUnit::sUnit")
    /* stub */
}

sUnit::~sUnit() {
    DDON_STUB("sUnit::~sUnit")
    /* stub */
}

__attribute__((weak)) void sUnit::reset() {
    DDON_STUB("sUnit::reset")
    /* stub */
}

void sUnit::move() {
    // Approximate from the ELF
    nSyncPoint::cSyncPointDefinition syncPoint(nSyncPoint::SP_BEFORE_MOVE);
    if (((sMain::mpInstance)->mSkip == 0) && (sMain::mpInstance)->mPause) {
        return;
    }
    if ((sUnit::mpInstance)->mLineNum == 0) {
        return;
    }
    u32 i = 0;
    do {
        move(static_cast<MOVE_LINE>(getMoveLineId(i)));
        i += 1u;
    } while (i < (sUnit::mpInstance)->mLineNum);
}

void sUnit::moveAfter() {
    // Approximate from the ELF
    nSyncPoint::cSyncPointDefinition syncPoint(nSyncPoint::SP_BEFORE_MOVEAFTER);
    if (((sMain::mpInstance)->mSkip == 0) && (sMain::mpInstance)->mPause) {
        return;
    }
    if ((sUnit::mpInstance)->mLineNum == 0) {
        return;
    }
    u32 i = 0;
    do {
        moveAfter(static_cast<MOVE_LINE>(getMoveLineId(i)));
        i += 1u;
    } while (i < (sUnit::mpInstance)->mLineNum);
}

void sUnit::sync() {
    // Approximate from the ELF
    nSyncPoint::cSyncPointDefinition syncPoint(nSyncPoint::SP_BEFORE_SYNC);
    if (((sMain::mpInstance)->mSkip == 0) && (sMain::mpInstance)->mPause) {
        return;
    }
    if ((sUnit::mpInstance)->mLineNum == 0) {
        return;
    }
    u32 i = 0;
    do {
        sync(static_cast<MOVE_LINE>(getMoveLineId(i)));
        i += 1u;
    } while (i < (sUnit::mpInstance)->mLineNum);
}

MtUI* sUnit::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sUnit::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Draw Command Cache Enable", &mbDrawCommandCacheEnableUpdate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Flush Draw Command Cache All Unit", static_cast<MT_MFUNC>(&::sUnit::forceFlushDrawCommandCache), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveLine", static_cast<MtObject*>(&mMoveLine[0]), 32u, (sUnit::mpInstance)->mLineNum);
}

void sUnit::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    u32 i = 0;
    if ((sUnit::mpInstance)->mLineNum != 0) {
        do {
            applyWorldOffset(offset, static_cast<MOVE_LINE>(i), absolute_offset);
            i += 1u;
        } while (i < (sUnit::mpInstance)->mLineNum);
    }
}

MT_CTSTR sUnit::getLineName(MOVE_LINE n) {
    static MT_CTSTR name[64] = {
        "Line0",
        "Line1",
        "Line2",
        "Line3",
        "Line4",
        "Line5",
        "Line6",
        "Line7",
        "Line8",
        "Line9",
        "Line10",
        "Line11",
        "Line12",
        "Line13",
        "Line14",
        "Line15",
        "Line16",
        "Line17",
        "Line18",
        "Line19",
        "Line20",
        "Line21",
        "Line22",
        "Line23",
        "Line24",
        "Line25",
        "Line26",
        "Line27",
        "Line28",
        "Line29",
        "Line30",
        "Line31",
        "Line32",
        "Line33",
        "Line34",
        "Line35",
        "Line36",
        "Line37",
        "Line38",
        "Line39",
        "Line40",
        "Line41",
        "Line42",
        "Line43",
        "Line44",
        "Line45",
        "Line46",
        "Line47",
        "Line48",
        "Line49",
        "Line50",
        "Line51",
        "Line52",
        "Line53",
        "Line54",
        "Line55",
        "Line56",
        "Line57",
        "Line58",
        "Line59",
        "Line60",
        "Line61",
        "Line62",
        "Line63",
    };
    if (n <= 63) {
        return name[n];
    } else {
        return "Undefined";
    }
}

__attribute__((weak)) void sUnit::draw(cDraw* pdraw) {
    DDON_STUB("sUnit::draw")
    /* stub */
}

__attribute__((weak)) void sUnit::move(MOVE_LINE n) {
    DDON_STUB("sUnit::move")
    /* stub */
}

__attribute__((weak)) void sUnit::moveAfter(MOVE_LINE n) {
    DDON_STUB("sUnit::moveAfter")
    /* stub */
}

__attribute__((weak)) void sUnit::sync(MOVE_LINE n) {
    DDON_STUB("sUnit::sync")
    /* stub */
}

__attribute__((weak)) void sUnit::applyWorldOffset(const MtVector3& offset, MOVE_LINE n, const MtVector3& absolute_offset) {
    DDON_STUB("sUnit::applyWorldOffset")
    /* stub */
}

bool sUnit::remove(cUnit* punit) {
    // Approximate from the ELF
    if (punit != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        if (punit->mMoveLine == 127) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return false;
        } else {
            cUnit* t0 = punit->mpNextUnit;
            cUnit* t1 = punit->mpPrevUnit;
            if (t1 != nullptr) {
                t1->mpNextUnit = t0;
                if (punit->mpNextUnit != nullptr) {
                    punit->mpNextUnit->mpPrevUnit = t1;
                } else {
                    mMoveLine[punit->mMoveLine].mpBottom = t1;
                }
            } else {
                mMoveLine[punit->mMoveLine].mpTop = t0;
                if (t0 != nullptr) {
                    t0->mpPrevUnit = t1;
                } else {
                    mMoveLine[punit->mMoveLine].mpBottom = t1;
                }
            }
            punit->mpPrevUnit = nullptr;
            punit->mpNextUnit = nullptr;
            punit->mMoveLine = 127;
            removeUnitGroupAll(punit);
            evRemoveUnit(*punit);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        }
    } else {
        return false;
    }
}

bool sUnit::addTop(MOVE_LINE n, cUnit* punit, u64 groupbit) {
    // Approximate from the ELF
    if (punit != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
            cUnit* t0 = mMoveLine[n].mpTop;
            if (t0 != nullptr) {
                t0->mpPrevUnit = punit;
            }
            punit->mpNextUnit = t0;
            punit->mpPrevUnit = nullptr;
            mMoveLine[n].mpTop = punit;
            if (mMoveLine[n].mpBottom == nullptr) {
                mMoveLine[n].mpBottom = punit;
                punit->mpNextUnit = nullptr;
            }
            punit->mMoveLine = n;
            setUnitGroupBit(punit, groupbit);
            evAddUnit(*punit);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        } else {
            cUnit* t0 = mMoveLine[n].mpTop;
            if (t0 != nullptr) {
                t0->mpPrevUnit = punit;
            }
            punit->mpNextUnit = t0;
            punit->mpPrevUnit = nullptr;
            mMoveLine[n].mpTop = punit;
            if (mMoveLine[n].mpBottom == nullptr) {
                mMoveLine[n].mpBottom = punit;
                punit->mpNextUnit = nullptr;
            }
            punit->mMoveLine = n;
            setUnitGroupBit(punit, groupbit);
            evAddUnit(*punit);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool sUnit::addBottom(MOVE_LINE n, cUnit* punit, u64 groupbit) {
    // Approximate from the ELF
    if (punit != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
            cUnit* t0 = mMoveLine[n].mpBottom;
            if (t0 != nullptr) {
                t0->mpNextUnit = punit;
            }
            punit->mpNextUnit = nullptr;
            punit->mpPrevUnit = t0;
            mMoveLine[n].mpBottom = punit;
            if (mMoveLine[n].mpTop == nullptr) {
                mMoveLine[n].mpTop = punit;
                punit->mpPrevUnit = nullptr;
            }
            punit->mMoveLine = n;
            setUnitGroupBit(punit, groupbit);
            evAddUnit(*punit);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        } else {
            cUnit* t0 = mMoveLine[n].mpBottom;
            if (t0 != nullptr) {
                t0->mpNextUnit = punit;
            }
            punit->mpNextUnit = nullptr;
            punit->mpPrevUnit = t0;
            mMoveLine[n].mpBottom = punit;
            if (mMoveLine[n].mpTop == nullptr) {
                mMoveLine[n].mpTop = punit;
                punit->mpPrevUnit = nullptr;
            }
            punit->mMoveLine = n;
            setUnitGroupBit(punit, groupbit);
            evAddUnit(*punit);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        }
    } else {
        return false;
    }
}

bool sUnit::addBottom(MOVE_LINE n, cUnit* punit, const cUnit* pSrcUnit) {
    if (pSrcUnit != nullptr) {
        return addBottom(n, punit, pSrcUnit->mUnitGroup);
    } else {
        return addBottom(n, punit, u64(0));
    }
}

s32 sUnit::getUnitNum(MOVE_LINE n) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    cUnit* punit = mMoveLine[n].mpTop;
    unsigned int i0_3 = 0;
    for (;;) {
        if (punit == nullptr) {
            break;
        } else {
            punit = punit->mpNextUnit;
            i0_3 += 1u;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return static_cast<s32>(i0_3);
}

void sUnit::killAll(MOVE_LINE n) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    for (cUnit* punit = mMoveLine[n].mpTop;;) {
        if (punit == nullptr) {
            break;
        } else {
            if ((punit->mBeFlag - 3u) > 1u) {
                punit->kill();
            }
        }
        punit = punit->mpNextUnit;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sUnit::killAll() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if ((sUnit::mpInstance)->mLineNum != 0) {
        unsigned int i0_8 = 0;
        cUnit* punit;
        for (;;) {
            punit = mMoveLine[i0_8].mpTop;
            for (;;) {
                if (punit == nullptr) {
                    break;
                } else {
                    if ((punit->mBeFlag - 3u) > 1u) {
                        punit->kill();
                    }
                }
                punit = punit->mpNextUnit;
            }
            if ((i0_8 + 1u) < (sUnit::mpInstance)->mLineNum) {
                i0_8 += 1u;
            } else {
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

__attribute__((weak)) bool sUnit::isDrawUnit(const cUnit* punit) const {
    DDON_STUB("sUnit::isDrawUnit")
    return {};
}

__attribute__((weak)) void sUnit::forceFlushDrawCommandCache() {
    DDON_STUB("sUnit::forceFlushDrawCommandCache")
    /* stub */
}

void sUnit::updateDrawCommandCache() {
    if (mbDrawCommandCacheEnableUpdate != mbDrawCommandCacheEnable) {
        mbDrawCommandCacheEnable = mbDrawCommandCacheEnableUpdate;
        forceFlushDrawCommandCache();
    }
}

__attribute__((weak)) void sUnit::setUnitGroupMove(u32 group, bool flag) {
    if (group < mGroupCount) {
        const u64 t1 = static_cast<u64>(1) << static_cast<unsigned char>(group);
        if (flag) {
            mGroupMoveFlag |= t1;
        } else {
            mGroupMoveFlag &= ~t1;
        }
    }
}

__attribute__((weak)) void sUnit::setUnitGroupDraw(u32 group, bool flag) {
    if (group < mGroupCount) {
        const u64 t1 = static_cast<u64>(1) << static_cast<unsigned char>(group);
        if (flag) {
            mGroupDrawFlag |= t1;
        } else {
            mGroupDrawFlag &= ~t1;
        }
    }
}

MT_CTSTR sUnit::getGroupName(u32 group) {
    static MT_CTSTR name[64] = {
        "SystemFilter",
        "SystemShadow",
        "SystemLight",
        "SystemFog",
        "SystemEffect",
        "SystemBaseModel",
        "SystemGroup6",
        "SystemGroup7",
        "SystemGroup8",
        "SystemGroup9",
        "SystemGroup10",
        "SystemGroup11",
        "SystemGroup12",
        "SystemGroup13",
        "SystemGroup14",
        "SystemGroup15",
        "Group16",
        "Group17",
        "Group18",
        "Group19",
        "Group20",
        "Group21",
        "Group22",
        "Group23",
        "Group24",
        "Group25",
        "Group26",
        "Group27",
        "Group28",
        "Group29",
        "Group30",
        "Group31",
        "Group32",
        "Group33",
        "Group34",
        "Group35",
        "Group36",
        "Group37",
        "Group38",
        "Group39",
        "Group40",
        "Group41",
        "Group42",
        "Group43",
        "Group44",
        "Group45",
        "Group46",
        "Group47",
        "Group48",
        "Group49",
        "Group50",
        "Group51",
        "Group52",
        "Group53",
        "Group54",
        "Group55",
        "Group56",
        "Group57",
        "Group58",
        "Group59",
        "Group60",
        "Group61",
        "Group62",
        "Group63",
    };
    if (group > 63u) {
        return "undefined";
    } else {
        return name[group];
    }
}

__attribute__((weak)) void sUnit::setUnitGroupBit(cUnit* punit, u64 groupbit) {
    DDON_STUB("sUnit::setUnitGroupBit")
    /* stub */
}

void sUnit::setDefaultUnitGroup(cUnit* punit) {
    if (punit == nullptr) {
        return;
    }
    punit->mUnitGroup = punit->getDefaultUnitGroup();
}

void sUnit::setUnitGroup(cUnit* punit, u32 group) {
    // Approximate from the ELF
    if (punit == nullptr) {
        return;
    }
    if (group < mGroupCount) {
        if (group > 15u) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            if (((static_cast<unsigned long>(punit->mUnitGroup) >> static_cast<unsigned long>(group & 63u)) & 1ul) == 0) {
                punit->mUnitGroup = static_cast<u64>(static_cast<unsigned long>(punit->mUnitGroup) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(group) & 63)));
                u32 t0 = mUnitGroup[group].mUnits.mLength;
                u32 t1 = mUnitGroup[group].mUnits.mBufsiz;
                if (t0 < t1) {
                    mUnitGroup[group].mUnits.mLength = t0 + 1u;
                    mUnitGroup[group].mUnits.mpArray[t0] = static_cast<MtObject*>(punit);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                } else {
                    void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
                    memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
                    memcpy(t2, static_cast<const void*>(mUnitGroup[group].mUnits.mpArray), static_cast<size_t>(mUnitGroup[group].mUnits.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mUnitGroup[group].mUnits.mpArray));
                    mUnitGroup[group].mUnits.mpArray = static_cast<MtObject* *>(t2);
                    mUnitGroup[group].mUnits.mBufsiz = t1 + 32u;
                    u32 t3 = mUnitGroup[group].mUnits.mLength;
                    mUnitGroup[group].mUnits.mLength = t3 + 1u;
                    mUnitGroup[group].mUnits.mpArray[t3] = static_cast<MtObject*>(punit);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                }
            } else {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void sUnit::removeUnitGroup(cUnit* punit, u32 group) {
    DDON_STUB("sUnit::removeUnitGroup")
    /* stub */
}

__attribute__((weak)) bool sUnit::isGroupDraw(const cUnit* punit) const {
    if (punit == nullptr) {
        return false;
    }
    return (punit->mUnitGroup & ~mGroupDrawFlag) == 0;
}

__attribute__((weak)) bool sUnit::isGroupMove(const cUnit* punit) const {
    if (punit == nullptr) {
        return false;
    }
    return (punit->mUnitGroup & ~mGroupMoveFlag) == 0;
}

bool sUnit::isGroupMove(u32 group) const {
    // Approximate from the ELF
    if (group < mGroupCount) {
        return ((static_cast<unsigned long>(mGroupMoveFlag) >> static_cast<unsigned long>(group & 63u)) & 1ul) != 0;
    } else {
        return false;
    }
}

const MtArray* sUnit::getGroupArray(u32 group) const {
    if (group < mGroupCount) {
        return &mUnitGroup[group].mUnits;
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sUnit::removeUnitGroupAll(cUnit* punit) {
    // Approximate from the ELF
    if (punit == nullptr) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mGroupCount != 0) {
        u64 group = punit->mUnitGroup;
        unsigned int i2_9 = 0;
        unsigned int i3_2;
        u32 v6_0;
        unsigned int v6_2;
        unsigned int v7_1;
        u32 v7_2;
        unsigned int v7_6;
        for (;;) {
            if ((group & 1ul) != 0) {
                u32 v3_0 = mUnitGroup[i2_9].mUnits.mLength;
                if (v3_0 != 0) {
                    MtObject* * v3_1 = mUnitGroup[i2_9].mUnits.mpArray;
                    i3_2 = 0;
                    for (;;) {
                        if (punit == v3_1[i3_2]) {
                            if (!mUnitGroup[i2_9].mUnits.mAutoDelete) {
                                v6_0 = v3_0;
                            } else {
                                delete punit;
                                v6_0 = mUnitGroup[i2_9].mUnits.mLength;
                            }
                            v6_2 = i3_2 + 1u;
                            if (v6_2 < v6_0) {
                                v7_1 = v6_2;
                                v7_2 = v6_0;
                                v7_6 = i3_2;
                                for (;;) {
                                    mUnitGroup[i2_9].mUnits.mpArray[v7_6] = mUnitGroup[i2_9].mUnits.mpArray[v7_1];
                                    if (v7_2 != (v7_1 + 1u)) {
                                        v7_6 = v7_1;
                                        v7_1 = v7_1 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            mUnitGroup[i2_9].mUnits.mLength = v6_0 - 1u;
                            break;
                        } else {
                            if ((i3_2 + 1u) < v3_0) {
                                i3_2 = i3_2 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            if ((i2_9 + 1u) < mGroupCount) {
                group = group >> 1;
                i2_9 += 1u;
            } else {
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
    punit->mUnitGroup = 0;
}

__attribute__((weak)) void sUnit::resetDrawCommandCacheCount() {
}

__attribute__((weak)) void sUnit::calcDrawCommandCacheRate() {
}

__attribute__((weak)) u32 sUnit::getInvolveSphereUnits(cDraw* pDraw, cUnit* * pUnitArray, u32 maxUnitNum, MtSphere& sphere) {
    DDON_STUB("sUnit::getInvolveSphereUnits")
    return {};
}

void sUnit::drawInvolvingArray(cDraw* pdraw, cUnit* * pUnitArray, u32 unit_num) {
    // Approximate from the ELF
    nPrim::beginBranch(pdraw, static_cast<cDraw*>(nullptr), 0u, true);
    if (unit_num != 0) {
        cUnit* * p0_3 = pUnitArray;
        for (u32 v0_10 = unit_num;;) {
            (*p0_3)->draw(pdraw);
            if ((v0_10 - 1u) != 0) {
                p0_3 += 1;
                v0_10 += 0xFFFFFFFFu;
            } else {
                break;
            }
        }
    }
    nPrim::endBranch(pdraw, static_cast<cDraw*>(nullptr), 0u);
}

u32 sUnit::getMoveLineId(u32 i) {
    return i;
}

u32 sUnit::getNextMoveLineId(u32 i) {
    return i + 1u;
}

u32 sUnit::getPrevMoveLineId(u32 i) {
    return i - 1u;
}

u32 sUnit::getLastMoveLineId() {
    return mLineNum - 1u;
}

u32 sUnit::getMoveLineOrder(u32 i) {
    return i;
}

void sUnit::updateHardwareDispCtrl() {
    // Approximate from the ELF
    u32 LineNum = mLineNum;
    if (LineNum != 0) {
        u32 LineIdx = 0;
        cUnit* pUnit;
        for (;;) {
            pUnit = mMoveLine[LineIdx].mpTop;
            for (;;) {
                if (pUnit == nullptr) {
                    break;
                } else {
                    if (pUnit->mpHardwareDispCtrl != nullptr) {
                        pUnit->mpHardwareDispCtrl->update();
                    }
                }
                pUnit = pUnit->mpNextUnit;
            }
            if (LineNum != (LineIdx + 1u)) {
                LineIdx = LineIdx + 1u;
            } else {
                break;
            }
        }
    }
}

inline sUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUnit::MyDTI sUnit::DTI("sUnit", &::cSystem::DTI, 0x372D90ul, 0u, 0u);

sUnit* sUnit::mpInstance;

__attribute__((weak)) MtObject* sUnit::MyDTI::newInstance() const {
    DDON_STUB("sUnit::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sUnit::MoveLine::getDTI() const {
    return sUnit::MoveLine::DTI;
}

__attribute__((weak)) void sUnit::MoveLine::createProperty(MtPropertyList& s) {
    DDON_STUB("sUnit::MoveLine::createProperty")
    /* stub */
}

MtUI* sUnit::MoveLine::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

cUnit* sUnit::MoveLine::getUnit(u32 index) {
    // Approximate from the ELF
    if (mpTop != nullptr) {
        cUnit* punit = mpTop;
        for (u32 v0_1 = index + 1u;;) {
            if ((v0_1 - 1u) == 0) {
                return punit;
            } else {
                if (punit->mpNextUnit != nullptr) {
                    punit = punit->mpNextUnit;
                    v0_1 += 0xFFFFFFFFu;
                } else {
                    break;
                }
            }
        }
    }
    return nullptr;
}

void sUnit::MoveLine::setUnit(cUnit* punit, u32 i) {
    if (punit == nullptr) {
        return;
    }
    (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLineType), punit, u64(0));
}

u32 sUnit::MoveLine::getCount() {
    // Approximate from the ELF
    unsigned int i0_0 = 0;
    for (cUnit* punit = mpTop;;) {
        if (punit == nullptr) {
            break;
        } else {
            i0_0 += 1u;
            punit = punit->mpNextUnit;
        }
    }
    return i0_0;
}

__attribute__((weak)) void sUnit::MoveLine::setCount(u32) {
}

static auto ddon_emit_0x01ba9270 __attribute__((used)) = &sUnit::MoveLine::isParallel;

static auto ddon_emit_0x01ba9280 __attribute__((used)) = &sUnit::MoveLine::setParallel;

static auto ddon_emit_0x01ba9290 __attribute__((used)) = &sUnit::MoveLine::isPause;

static auto ddon_emit_0x01ba92a0 __attribute__((used)) = &sUnit::MoveLine::setPause;

static auto ddon_emit_0x01ba92c0 __attribute__((used)) = &sUnit::MoveLine::isDraw;

static auto ddon_emit_0x01ba92d0 __attribute__((used)) = &sUnit::MoveLine::setDraw;

static auto ddon_emit_0x01ba92f0 __attribute__((used)) = &sUnit::MoveLine::getDeltaTime;

static auto ddon_emit_0x01ba9260 __attribute__((used)) = &sUnit::MoveLine::setDeltaTime;

static auto ddon_emit_0x01ba9320 __attribute__((used)) = &sUnit::MoveLine::setCastDraw;

static auto ddon_emit_0x01ba9310 __attribute__((used)) = &sUnit::MoveLine::getCastDraw;

static auto ddon_emit_0x01ba9350 __attribute__((used)) = &sUnit::MoveLine::setRecvDraw;

static auto ddon_emit_0x01ba9340 __attribute__((used)) = &sUnit::MoveLine::getRecvDraw;

inline sUnit::MoveLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUnit::MoveLine::MyDTI sUnit::MoveLine::DTI("sUnit::MoveLine", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* sUnit::MoveLine::MyDTI::newInstance() const {
    return new (16u) sUnit::MoveLine;
}

const MtDTI& sUnit::UnitGroup::getDTI() const {
    return sUnit::UnitGroup::DTI;
}

__attribute__((weak)) void sUnit::UnitGroup::createProperty(MtPropertyList& s) {
}

MtUI* sUnit::UnitGroup::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

inline sUnit::UnitGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUnit::UnitGroup::MyDTI sUnit::UnitGroup::DTI("sUnit::UnitGroup", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* sUnit::UnitGroup::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sUnit::UnitGroup;
}

