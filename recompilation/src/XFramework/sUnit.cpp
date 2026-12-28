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

sUnit* sUnit::mpInstance;

MtObject* sUnit::UnitGroup::MyDTI::newInstance() const {
    return new (16u) sUnit::UnitGroup;
}

void sUnit::UnitGroup::createProperty(MtPropertyList& s) {
}

MtUI* sUnit::UnitGroup::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* sUnit::MoveLine::MyDTI::newInstance() const {
    return new (16u) sUnit::MoveLine;
}

static auto ddon_emit_0x01ba9260 __attribute__((used)) = &sUnit::MoveLine::setDeltaTime;

void sUnit::MoveLine::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mParallel", reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::isParallel), reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::setParallel), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mPause", reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::isPause), reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::setPause), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mDraw", reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::isDraw), reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::setDraw), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDeltaTime", reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::getDeltaTime), reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::setDeltaTime), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "UnitNum", reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::getCount), reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::setCount), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "Unit", reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::getUnit), reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::setUnit), 161u, reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::getCount), reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::setCount));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mCastDraw", reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::getCastDraw), reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::setCastDraw), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mRecvDraw", reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::getRecvDraw), reinterpret_cast<MT_MFUNC>(&::sUnit::MoveLine::setRecvDraw), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01ba9270 __attribute__((used)) = &sUnit::MoveLine::isParallel;

static auto ddon_emit_0x01ba9280 __attribute__((used)) = &sUnit::MoveLine::setParallel;

static auto ddon_emit_0x01ba9290 __attribute__((used)) = &sUnit::MoveLine::isPause;

static auto ddon_emit_0x01ba92a0 __attribute__((used)) = &sUnit::MoveLine::setPause;

static auto ddon_emit_0x01ba92c0 __attribute__((used)) = &sUnit::MoveLine::isDraw;

static auto ddon_emit_0x01ba92d0 __attribute__((used)) = &sUnit::MoveLine::setDraw;

static auto ddon_emit_0x01ba92f0 __attribute__((used)) = &sUnit::MoveLine::getDeltaTime;

u32 sUnit::MoveLine::getCount() {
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

void sUnit::MoveLine::setCount(u32) {
}

cUnit* sUnit::MoveLine::getUnit(u32 index) {
    u32 i = 0;
    for (cUnit* punit = mpTop; punit != nullptr; punit = punit->mpNextUnit) {
        if (i == index) {
            return punit;
        }
        i++;
    }
    return nullptr;
}

void sUnit::MoveLine::setUnit(cUnit* punit, u32 i) {
    if (punit == nullptr) {
        return;
    }
    (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(mLineType), punit, u64(0));
}

static auto ddon_emit_0x01ba9310 __attribute__((used)) = &sUnit::MoveLine::getCastDraw;

static auto ddon_emit_0x01ba9320 __attribute__((used)) = &sUnit::MoveLine::setCastDraw;

static auto ddon_emit_0x01ba9340 __attribute__((used)) = &sUnit::MoveLine::getRecvDraw;

static auto ddon_emit_0x01ba9350 __attribute__((used)) = &sUnit::MoveLine::setRecvDraw;

MtUI* sUnit::MoveLine::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

bool sUnit::addBottom(MOVE_LINE n, cUnit* punit, u64 groupbit) {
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

MtObject* sUnit::MyDTI::newInstance() const {
    return new (16u) sUnit(32u, 64u);
}

sUnit::sUnit(u32 line_num, u32 group_num) {
    mpInstance = this;
    mLineNum = line_num;
    mCRC = 0;
    mGroupCount = group_num;
    mGroupMoveFlag = mGroupDrawFlag = 0xffffffffffffffff;
    for (u32 i = 0; i < group_num; i++) {
        mUnitGroup[i].mName = getGroupName(i);
    }
    mbDrawCommandCacheEnable = mbDrawCommandCacheEnableUpdate = true;
    mbLimitCastReceiver = true;
    mpDrawHookInstance = nullptr;
    mpDrawHookCallBack = nullptr;
    mpFlipFlowInstance = nullptr;
    mpFlipFlowCallBack = nullptr;
}

sUnit::~sUnit() {
    reset();
    mpInstance = nullptr;
}

void sUnit::draw(cDraw* pdraw) {
    nSyncPoint::cSyncPointDefinition syncPoint(nSyncPoint::SP_BEFORE_DRAW);
    u32 num = sMain::getInstance()->getJobThreadNum();
    u32 mode = pdraw->mContext.drawmode;
    u32 view = 1u << pdraw->mContext.view;
    if (mJobSafe || num == 1) {
        nPrim::beginBranch(pdraw, nullptr, 0, true);
        for (u32 i = 0; i < sUnit::getInstance()->mLineNum; i++) {
            u32 moveLineId = getMoveLineId(i);
            if (!mMoveLine[moveLineId].isDraw()) { continue; }
            if (mbLimitCastReceiver) {
                const u32 draw_mode = pdraw->mContext.drawmode;
                if ((draw_mode & (nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST)) && !mMoveLine[moveLineId].getCastDraw()) { continue; }
                if ((draw_mode & (nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV)) && !mMoveLine[moveLineId].getRecvDraw()) { continue; }
            }
            cUnit* punit = sUnit::getInstance()->mMoveLine[moveLineId].mpTop;
            while (punit) {
                cUnit* pnext = punit->getNextUnit();
                u32 um = punit->getDrawMode();
                if (punit->isDraw() && (um & mode) && (um & pdraw->mContext.drawmask_and) == pdraw->mContext.drawmask_equal && (punit->mDrawView & view) && !(punit->mUnitGroup & ~mGroupDrawFlag)) {
                    punit->draw(pdraw);
                }
                punit = pnext;
            }
        }
        if (pdraw->mContext.pscene == sRender::getInstance()->getPrimaryScene()) {
            MtObject* inst = sUnit::getInstance()->mpDrawHookInstance;
            MT_MFUNCPTRU32 func = sUnit::getInstance()->mpDrawHookCallBack;
            if (inst && func) {
                (inst->*func)(pdraw, 0);
            }
        }
        nPrim::endBranch(pdraw, nullptr, 0);
    } else {
        pdraw->scatterCommand(mSubDraw, num);
        nPrim::beginBranch(pdraw, mSubDraw, num, true);
        for (u32 i = 0; i < 6; i++) {
            sMain::getInstance()->mJobThread[i].job_id = reinterpret_cast<uintptr>(&mSubDraw[i]);
        }
        for (u32 i = 0; i < sUnit::getInstance()->mLineNum; i++) {
            u32 moveLineId = getMoveLineId(i);
            if (!mMoveLine[moveLineId].isDraw()) { continue; }
            if (mbLimitCastReceiver) {
                const u32 draw_mode = pdraw->mContext.drawmode;
                if ((draw_mode & (nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST)) && !mMoveLine[moveLineId].getCastDraw()) { continue; }
                if ((draw_mode & (nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV)) && !mMoveLine[moveLineId].getRecvDraw()) { continue; }
            }
            cUnit* punit = sUnit::getInstance()->mMoveLine[moveLineId].mpTop;
            while (punit) {
                cUnit* pnext = punit->getNextUnit();
                u32 um = punit->getDrawMode();
                if (punit->isDraw() && (um & mode) && (um & pdraw->mContext.drawmask_and) == pdraw->mContext.drawmask_equal && (punit->mDrawView & view) && !(punit->mUnitGroup & ~mGroupDrawFlag)) {
                    sMain::getInstance()->addJob(punit, reinterpret_cast<MT_MFUNC>(&cUnit::draw));
                }
                punit = pnext;
            }
        }
        sMain::getInstance()->executeJob(sMain::JOB_DYNAMICID);
        if (pdraw->mContext.pscene == sRender::getInstance()->getPrimaryScene()) {
            MtObject* inst = sUnit::getInstance()->mpDrawHookInstance;
            MT_MFUNCPTRU32 func = sUnit::getInstance()->mpDrawHookCallBack;
            if (inst && func) {
                (inst->*func)(pdraw, 0);
            }
        }
        nPrim::endBranch(pdraw, mSubDraw, num);
        pdraw->gatherCommand(mSubDraw, num);
    }
}

bool sUnit::isGroupDraw(const cUnit* punit) const {
    if (punit != nullptr) {
        return (punit->mUnitGroup & (~mGroupDrawFlag)) == 0;
    } else {
        return false;
    }
}

void sUnit::reset() {
    for (u32 i = 0; i < ::sUnit::getInstance()->mLineNum; i++) {
        MoveLine* pl = &mMoveLine[getMoveLineId(i)];
        cUnit* punit = pl->mpTop;
        while (punit != nullptr) {
            evRemoveUnit(*punit);
            cUnit* pnext = punit->getNextUnit();
            delete punit;
            punit = pnext;
        }
        pl->mpTop = pl->mpBottom = nullptr;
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

void sUnit::move() {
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

void sUnit::move(MOVE_LINE n) {
    if (::sMain::getInstance()->isPause()) {
        return;
    }
    if (mMoveLine[n].isPause()) {
        return;
    }
    f32 dt = ::sMain::getInstance()->getDeltaTime() * mMoveLine[n].getDeltaTime();
    cUnit* punit = mMoveLine[n].mpTop;
    if (punit == nullptr) {
        return;
    }
    bool parallel = mMoveLine[n].isParallel();
    MT_CTSTR linename = getLineName(n);
    u64 groupMoveFlag = mGroupMoveFlag;
    while (punit != nullptr) {
        cUnit* pnext = punit->getNextUnit();
        __builtin_prefetch(pnext, 0, 3);
        if ((punit->mUnitGroup & ~groupMoveFlag) == 0) {
            punit->setDeltaTime(dt);
            u32 bf = punit->mBeFlag;
            switch (bf) {
            case cUnit::BEFLAG_PRE_MOVE:
                punit->mBeFlag = cUnit::BEFLAG_MOVE;
                punit->setup();
                break;
            case cUnit::BEFLAG_PRE_DELETE:
                punit->mBeFlag = cUnit::BEFLAG_DELETE;
                punit = pnext;
                continue;
            case cUnit::BEFLAG_DELETE:
                punit->mBeFlag = cUnit::BEFLAG_DISABLE;
                remove(punit);
                delete punit;
                punit = pnext;
                continue;
            }
            if (punit->mBeFlag == cUnit::BEFLAG_MOVE && (punit->mUnitAttr & cUnit::UATTR_MOVE)) {
                if (parallel) {
                    ::sMain::getInstance()->addJob(punit, static_cast<MT_MFUNC>(&cUnit::move));
                } else {
                    punit->move();
                }
            }
        }
        punit = pnext;
    }
    if (parallel) {
        ::sMain::getInstance()->executeJob(::sMain::JOB_DYNAMIC);
    }
}

bool sUnit::remove(cUnit* punit) {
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

void sUnit::moveAfter(MOVE_LINE n) {
    if (::sMain::getInstance()->isPause()) {
        return;
    }
    if (mMoveLine[n].isPause()) {
        return;
    }
    cUnit* punit = mMoveLine[n].mpTop;
    if (punit == nullptr) {
        return;
    }
    bool parallel = mMoveLine[n].isParallel();
    MT_CTSTR linename = getLineName(n);
    u64 groupMoveFlag = mGroupMoveFlag;
    while (punit != nullptr) {
        cUnit* pnext = punit->getNextUnit();
        __builtin_prefetch(pnext, 0, 3);
        if ((punit->mUnitGroup & ~groupMoveFlag) == 0) {
            u32 bf = punit->mBeFlag;
            if (bf == cUnit::BEFLAG_MOVE && (punit->mUnitAttr & cUnit::UATTR_MOVE)) {
                if (parallel) {
                    ::sMain::getInstance()->addJob(punit, static_cast<MT_MFUNC>(&cUnit::moveAfter));
                } else {
                    punit->moveAfter();
                }
            }
        }
        punit = pnext;
    }
    if (parallel) {
        ::sMain::getInstance()->executeJob(::sMain::JOB_DYNAMIC);
    }
}

void sUnit::sync(MOVE_LINE n) {
    cUnit* v0_3;
    u64 v0_10;
    if ((sMain::mpInstance)->mSkip == 0) {
        if (!(sMain::mpInstance)->mPause) {
            if ((mMoveLine[n].mPause & 1u) == 0) {
                cUnit* punit = mMoveLine[n].mpTop;
                if (punit != nullptr) {
                    getLineName(n);
                    u64 groupMoveFlag = mGroupMoveFlag;
                    v0_3 = punit;
                    v0_10 = ~groupMoveFlag;
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        if ((mMoveLine[n].mPause & 1u) == 0) {
            cUnit* punit = mMoveLine[n].mpTop;
            if (punit != nullptr) {
                getLineName(n);
                u64 groupMoveFlag = mGroupMoveFlag;
                v0_3 = punit;
                v0_10 = ~groupMoveFlag;
            } else {
                return;
            }
        } else {
            return;
        }
    }
    for (;;) {
        cUnit* pnext = v0_3->mpNextUnit;
        if ((v0_10 & v0_3->mUnitGroup) == 0) {
            if (!(((v0_3->mBeFlag & 7u) != 2) || ((v0_3->mUnitAttr & 1u) != 1))) {
                v0_3->sync();
            }
        }
        if (pnext != nullptr) {
            v0_3 = pnext;
        } else {
            break;
        }
    }
}

void sUnit::applyWorldOffset(const MtVector3& offset, MOVE_LINE n, const MtVector3& absolute_offset) {
    cUnit* punit = mMoveLine[n].mpTop;
    while (punit != nullptr) {
        __builtin_prefetch(punit->mpNextUnit, 0, 3);
        punit->applyWorldOffset(offset, absolute_offset);
        punit = punit->mpNextUnit;
    }
}

MtUI* sUnit::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sUnit::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Draw Command Cache Enable", &mbDrawCommandCacheEnableUpdate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Flush Draw Command Cache All Unit", static_cast<MT_MFUNC>(&::sUnit::forceFlushDrawCommandCache), 0u);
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

bool sUnit::addTop(MOVE_LINE n, cUnit* punit, u64 groupbit) {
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

void sUnit::setUnitGroupBit(cUnit* punit, u64 groupbit) {
    if (punit == nullptr) {
        return;
    }
    if (mGroupCount == 0) {
        return;
    }
    cAutoCriticalSection cs(this);
    removeUnitGroupAll(punit);
    if (groupbit == 0) {
        setDefaultUnitGroup(punit);
    } else {
        punit->mUnitGroup = groupbit;
    }
    punit->mUnitGroup |= punit->getSystemUnitGroup();
    u64 group = punit->mUnitGroup;
    for (u32 i = 0; i < mGroupCount; i++) {
        if (group & 1) {
            mUnitGroup[i].mUnits.add(punit);
        }
        group >>= 1;
    }
}

bool sUnit::addBottom(MOVE_LINE n, cUnit* punit, const cUnit* pSrcUnit) {
    if (pSrcUnit != nullptr) {
        return addBottom(n, punit, pSrcUnit->mUnitGroup);
    } else {
        return addBottom(n, punit, u64(0));
    }
}

void sUnit::removeUnitGroupAll(cUnit* punit) {
    if (punit == nullptr) {
        return;
    }
    lock();
    u64 group = punit->mUnitGroup;
    for (u32 i = 0; i < mGroupCount; i++) {
        if (group & 1) {
            mUnitGroup[i].mUnits.erase(punit);
        }
        group >>= 1;
    }
    unlock();
    punit->mUnitGroup = 0;
}

s32 sUnit::getUnitNum(MOVE_LINE n) {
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

bool sUnit::isDrawUnit(const cUnit* punit) const {
    if (((punit->mBeFlag & 7u) == 2) && ((punit->mUnitAttr & 18u) == 18)) {
        if ((mMoveLine[punit->mMoveLine].mDraw & 1u) != 0) {
            return (punit->mUnitGroup & (~mGroupDrawFlag)) == 0;
        }
    }
    return false;
}

void sUnit::setUnitGroupMove(u32 group, bool flag) {
    if (group < mGroupCount) {
        const u64 t1 = static_cast<u64>(1) << static_cast<unsigned char>(group);
        if (flag) {
            mGroupMoveFlag |= t1;
        } else {
            mGroupMoveFlag &= ~t1;
        }
    }
}

void sUnit::setUnitGroupDraw(u32 group, bool flag) {
    if (group < mGroupCount) {
        const u64 t1 = static_cast<u64>(1) << static_cast<unsigned char>(group);
        if (flag) {
            mGroupDrawFlag |= t1;
        } else {
            mGroupDrawFlag &= ~t1;
        }
    }
}

bool sUnit::isGroupMove(const cUnit* punit) const {
    if (punit != nullptr) {
        return (punit->mUnitGroup & (~mGroupMoveFlag)) == 0;
    } else {
        return false;
    }
}

bool sUnit::isGroupMove(u32 group) const {
    if (group < mGroupCount) {
        return ((mGroupMoveFlag >> (group & 63u)) & 1ul) != 0;
    } else {
        return false;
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

void sUnit::setDefaultUnitGroup(cUnit* punit) {
    if (punit == nullptr) {
        return;
    }
    punit->mUnitGroup = punit->getDefaultUnitGroup();
}

void sUnit::setUnitGroup(cUnit* punit, u32 group) {
    if (punit == nullptr) {
        return;
    }
    if (group < mGroupCount && group >= 16) {
        lock();
        if ((punit->mUnitGroup & (1ull << group)) == 0) {
            punit->mUnitGroup |= 1ull << group;
            mUnitGroup[group].mUnits.add(punit);
        }
        unlock();
    }
}

void sUnit::removeUnitGroup(cUnit* punit, u32 group) {
    if (punit == nullptr) {
        return;
    }
    if (group >= mGroupCount || group < 16) {
        return;
    }
    cAutoCriticalSection cs(this);
    if (punit->mUnitGroup & (1ull << group)) {
        punit->mUnitGroup &= ~(1ull << group);
        mUnitGroup[group].mUnits.erase(punit);
    }
}

const MtArray* sUnit::getGroupArray(u32 group) const {
    if (group < mGroupCount) {
        return &mUnitGroup[group].mUnits;
    } else {
        return nullptr;
    }
}

void sUnit::forceFlushDrawCommandCache() {
    if ((sUnit::mpInstance)->mLineNum != 0) {
        sUnit* v0_0 = sUnit::mpInstance;
        unsigned int i0_8 = 0;
        cUnit* v1_3;
        const MtDTI* v2_0;
        sUnit* v5_0;
        for (;;) {
            if (mMoveLine[i0_8].mpTop == nullptr) {
                v5_0 = v0_0;
            } else {
                v1_3 = mMoveLine[i0_8].mpTop;
                for (;;) {
                    cUnit* pnext = v1_3->mpNextUnit;
                    const MtDTI& t0 = v1_3->getDTI();
                    MT_CTSTR v2_1 = uBaseModel::DTI.mName;
                    v2_0 = &t0;
                    for (;;) {
                        if (v2_1 != v2_0->mName) {
                            if (v2_0->mpParent != nullptr) {
                                v2_0 = v2_0->mpParent;
                            } else {
                                break;
                            }
                        } else {
                            static_cast<uBaseModel*>(v1_3)->clearCommandCache();
                            break;
                        }
                    }
                    if (pnext != nullptr) {
                        v1_3 = pnext;
                    } else {
                        break;
                    }
                }
                v5_0 = sUnit::mpInstance;
            }
            if ((i0_8 + 1u) < v5_0->mLineNum) {
                v0_0 = v5_0;
                i0_8 += 1u;
            } else {
                break;
            }
        }
    }
}

void sUnit::resetDrawCommandCacheCount() {
}

void sUnit::calcDrawCommandCacheRate() {
}

void sUnit::updateDrawCommandCache() {
    if (mbDrawCommandCacheEnableUpdate != mbDrawCommandCacheEnable) {
        mbDrawCommandCacheEnable = mbDrawCommandCacheEnableUpdate;
        forceFlushDrawCommandCache();
    }
}

u32 sUnit::getInvolveSphereUnits(cDraw* pDraw, cUnit* * pUnitArray, u32 maxUnitNum, MtSphere& sphere) {
    const u32 nLine = mLineNum;
    u32 num = 0;
    u32 mode = pDraw->mContext.drawmode;
    u32 view = 1u << pDraw->mContext.view;
    for (u32 i = 0; i < nLine; i++) {
        if (!mMoveLine[i].isDraw()) {
            continue;
        }
        if ((mode & (nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST)) && !mMoveLine[i].getCastDraw()) {
            continue;
        }
        if ((mode & (nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV)) && !mMoveLine[i].getRecvDraw()) {
            continue;
        }
        cUnit* pUnit = mMoveLine[i].mpTop;
        while (pUnit != nullptr) {
            cUnit* pnext = pUnit->getNextUnit();
            u32 um = pUnit->getDrawMode();
            if (pUnit->isDraw() && (um & mode) && ((um & pDraw->mContext.drawmask_and) == pDraw->mContext.drawmask_equal) && (pUnit->getDrawView() & view) && ((pUnit->getUnitGroup() & ~mGroupDrawFlag) == 0)) {
                MtSphere unit_sphere;
                if (pUnit->getBoundary(&unit_sphere)) {
                    bool including = false;
                    if (strstr(pUnit->getDTI().getName(), "Instancing") != nullptr) {
                        including = true;
                    } else {
                        including = MtCollision::intersect(unit_sphere, sphere);
                    }
                    if (including) {
                        if (num < maxUnitNum) {
                            pUnitArray[num++] = pUnit;
                        }
                    }
                }
            }
            pUnit = pnext;
        }
    }
    return num;
}

void sUnit::drawInvolvingArray(cDraw* pdraw, cUnit* * pUnitArray, u32 unit_num) {
    nPrim::beginBranch(pdraw, nullptr, 0, true);
    for (u32 i = 0; i < unit_num; ++i) {
        cUnit* punit = pUnitArray[i];
        punit->draw(pdraw);
    }
    nPrim::endBranch(pdraw, nullptr, 0);
}

void sUnit::updateHardwareDispCtrl() {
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

const MtDTI& sUnit::UnitGroup::getDTI() const {
    return sUnit::UnitGroup::DTI;
}

const MtDTI& sUnit::MoveLine::getDTI() const {
    return sUnit::MoveLine::DTI;
}

const MtDTI& sUnit::getDTI() const {
    return sUnit::DTI;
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

inline sUnit::UnitGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUnit::UnitGroup::MyDTI sUnit::UnitGroup::DTI("sUnit::UnitGroup", &::MtObject::DTI, 48ul, 0u, 0u);

inline sUnit::MoveLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUnit::MoveLine::MyDTI sUnit::MoveLine::DTI("sUnit::MoveLine", &::MtObject::DTI, 48ul, 0u, 0u);

inline sUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUnit::MyDTI sUnit::DTI("sUnit", &::cSystem::DTI, 0x372D90ul, 0u, 0u);

inline sUnit::MoveLine::MoveLine() {
    // unproven
    mpTop = mpBottom = nullptr;
    mParallel = 1;
    mPause = 0;
    mDraw = 1;
    mLineType = 127;
    mDeltaTime = 1.0f;
    mPhase = 0;
    mIsInParallel = 0;
}

