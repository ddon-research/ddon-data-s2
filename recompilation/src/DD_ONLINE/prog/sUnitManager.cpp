// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sUnitManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "nCastUtility.h"
#include "nEnemyID.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHumanEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cUseComp::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* cUseCompNpc::MyDTI::newInstance() const {
    return new (16u) cUseCompNpc;
}

MtObject* cUseCompEnemy::MyDTI::newInstance() const {
    return new (16u) cUseCompEnemy;
}

bool cUseCompNpc::applyInfo(uDDOModel* unit) const {
    if (unit != nullptr) {
        if (unit->mIsNpc) {
            if (mIsCreateLightComp) {
                unit->mIsLightNpc = true;
            }
            if (mIsPartnerPawn) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(unit) + 14249) = 1;
            }
            return true;
        }
    }
    return false;
}

bool cUseCompEnemy::applyInfo(uDDOModel* unit) const {
    if (unit != nullptr) {
        if (unit->mIsEnemy) {
            uEnemy* pEnemy = static_cast<uEnemy*>(unit);
            pEnemy->mEnemyResID = mEnemyEnumID;
        } else {
            if (unit->mIsHumanEnemy) {
                static_cast<uHumanEnemy*>(unit)->setEnemyEnumID(mEnemyEnumID);
            }
        }
        return true;
    } else {
        return false;
    }
}

MtObject* sUnitManager::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* sUnitManager::cLODDistData::MyDTI::newInstance() const {
    return new (16u) sUnitManager::cLODDistData;
}

sUnitManager::sUnitManager() {
    mRefArray.mpArray = nullptr;
    mRefArray.mBufsiz = 0u;
    mRefArray.mLength = 0u;
    mAddArray.mpArray = nullptr;
    mAddArray.mBufsiz = 0u;
    mAddArray.mLength = 0u;
    mDelArray.mpArray = nullptr;
    mDelArray.mBufsiz = 0u;
    mDelArray.mLength = 0u;
    mbModify = false;
    mLODDistData.mpArray = nullptr;
    mLODDistData.mBufsiz = 0u;
    mLODDistData.mLength = 0u;
    mThreadSafe = true;
}

sUnitManager::~sUnitManager() {
    if (mLODDistData.mLength != 0) {
        u32 v0_0 = mLODDistData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mLODDistData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mLODDistData.mpArray[i0_3];
                v1_0 = mLODDistData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mLODDistData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLODDistData.mpArray));
    }
    mLODDistData.mpArray = nullptr;
    mLODDistData.mBufsiz = 0;
    mLODDistData.mLength = 0;
}

void sUnitManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "UnitList", static_cast<MtObject*>(&mRefArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Add List", static_cast<MtObject*>(&mAddArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Del List", static_cast<MtObject*>(&mDelArray), 0u, 0u);
}

MtUI* sUnitManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sUnitManager::init() {
    if (mRefArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRefArray.mpArray));
    }
    mRefArray.mpArray = nullptr;
    mRefArray.mLength = 0;
    mRefArray.mBufsiz = 0;
    if (mAddArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddArray.mpArray));
    }
    mAddArray.mpArray = nullptr;
    mAddArray.mLength = 0;
    mAddArray.mBufsiz = 0;
    if (mDelArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDelArray.mpArray));
    }
    mDelArray.mpArray = nullptr;
    mDelArray.mLength = 0;
    mDelArray.mBufsiz = 0;
    createLodDistData();
}

void sUnitManager::createLodDistData() {
    mLODDistData.deleteAll(true);
    for (u32 i = 0; i < getLodDistDataKindNum(); i++) {
        MtVector2 DistParam = getLosDistDataParam(i);
        mLODDistData.add(new (16u) cLODDistData(DistParam.x, DistParam.y, this));
    }
}

void sUnitManager::reset() {
    releaseUnitAll();
}

void sUnitManager::releaseUnitAll() {
    update();
    u32 num = mRefArray.mLength;
    if (num != 0) {
        u32 v0_0 = num;
        for (unsigned int i0_3 = 0;;) {
            if (i0_3 < v0_0) {
                if (mRefArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                    releaseUnit(static_cast<uBaseModel*>(mRefArray.getBuffer()[static_cast<int>(i0_3)]));
                }
            }
            mRefArray.getBuffer()[static_cast<int>(i0_3)] = nullptr;
            if (num == (i0_3 + 1u)) {
                break;
            } else {
                v0_0 = getUnitNum();
                i0_3 += 1u;
            }
        }
    }
    mbModify = true;
    if (mRefArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRefArray.mpArray));
    }
    mRefArray.mpArray = nullptr;
    mRefArray.mBufsiz = 0;
    mRefArray.mLength = 0;
    if (mAddArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddArray.mpArray));
    }
    mAddArray.mpArray = nullptr;
    mAddArray.mLength = 0;
    mAddArray.mBufsiz = 0;
}

void sUnitManager::move() {
    update();
}

void sUnitManager::clear() {
    update();
    u32 num = mRefArray.length();
    for (u32 i = 0; i < num; i++) {
        uBaseModel* p = getUnitDirect(i).mpUnit;
        if (p != nullptr) {
            returnTicket(p->getUnitParam());
            p->setFix(false);
            p->kill();
            mRefArray[i] = nullptr;
        }
    }
    mRefArray.clear(true);
    mbModify = true;
}

bool sUnitManager::update() {
    bool modified = mbModify;
    for (u32 i = 0; i < mDelArray.length(); i++) {
        uBaseModel* p = mDelArray[i];
        if (p != nullptr) {
            if (p->isEnable()) {
                p->setFix(false);
                p->kill();
            }
            mRefArray.erase(p);
            modified = true;
        }
    }
    mDelArray.clear(true);
    u32 num = mRefArray.length();
    for (u32 i = 0; i < num; i++) {
        uBaseModel* p = getUnitNum() > i ? getUnitDirect(i).mpUnit : nullptr;
        if (p == nullptr || !isEnableUnit(p)) {
            mRefArray.erase(i);
            num--;
            i--;
            modified = true;
        }
    }
    u32 add = mAddArray.length();
    if (add != 0) {
        if (add > mRefArray.capacity() - mRefArray.length()) {
            mRefArray.reserve(mRefArray.length() + add + 16);
        }
        for (u32 i = 0; i < add; i++) {
            uBaseModel* pbm = mAddArray[i];
            if (pbm != nullptr && pbm->isEnable()) {
                mRefArray.add(pbm);
                modified = true;
            }
        }
    }
    mAddArray.clear(true);
    mbModify = false;
    return modified;
}

uBaseModel* sUnitManager::getLayoutUnit(u32 uid) {
    u32 num = mRefArray.mLength;
    if (num != 0) {
        MtObject* * v0_1 = mRefArray.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            uBaseModel* p = static_cast<uBaseModel*>(v0_1[static_cast<int>(i0_2)]);
            if (p != nullptr) {
                if (p->isEnable()) {
                    if (p->mUnitParam == uid) {
                        return p;
                    }
                }
            }
            if ((i0_2 + 1u) < num) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    MtObject* v5_3;
    if (mAddArray.mLength == 0) {
        v5_3 = nullptr;
    } else {
        MtObject* * v3_2 = mAddArray.getBuffer();
        num = mAddArray.mLength;
        for (unsigned int i3_1 = 0;;) {
            uBaseModel* p = static_cast<uBaseModel*>(v3_2[static_cast<int>(i3_1)]);
            if (p != nullptr) {
                if (p->isEnable()) {
                    if (p->mUnitParam == uid) {
                        v5_3 = p;
                        break;
                    }
                }
            }
            if ((i3_1 + 1u) < num) {
                i3_1 += 1u;
            } else {
                v5_3 = nullptr;
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return static_cast<uBaseModel*>(v5_3);
}

uBaseModel* sUnitManager::getLayoutUnit(nLayout::stLayoutID lot, u32 no) {
    u32 num = mRefArray.length();
    for (u32 i = 0; i < num; i++) {
        if (mRefArray[i] == nullptr) {
            continue;
        }
        uDDOModel* p = static_cast<uDDOModel*>(mRefArray[i]);
        if (!p->isEnable()) {
            continue;
        }
        if (compareLayoutID(p->getLayoutId(), lot) && p->getSetNo() == no) {
            return p;
        }
    }
    lock();
    uBaseModel* punit = nullptr;
    num = mAddArray.length();
    for (u32 i = 0; i < num; i++) {
        if (mAddArray[i] == nullptr) {
            continue;
        }
        uDDOModel* p = static_cast<uDDOModel*>(mAddArray[i]);
        if (!p->isEnable()) {
            continue;
        }
        if (compareLayoutID(p->getLayoutId(), lot) && p->getSetNo() == no) {
            punit = p;
            break;
        }
    }
    unlock();
    return punit;
}

void sUnitManager::addUnit(uBaseModel* p, u32 unique_id, u32 line, u64 unit_group, u32 add_type) {
    if (p == nullptr) {
        return;
    }
    if (add_type == ADD_TYPE_TOP) {
        sUnit::getInstance()->addTop(static_cast<MOVE_LINE>(line), p, unit_group);
    } else {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(line), p, unit_group);
    }
    lock();
    mAddArray.add(p);
    unlock();
    p->setUnitParam(unique_id);
}

estUnitType<uDDOModel, void> sUnitManager::newDDOModel(const MtDTI& dti, cUseComp* info) {
    MtObject* pObj = dti.newInstance();
    if (pObj == nullptr) {
        return nullptr;
    }
    if (!pObj->isKindOf(uDDOModel::DTI)) {
        return nullptr;
    }
    uDDOModel* pDDOModel = static_cast<uDDOModel*>(pObj);
    if (info != nullptr) {
        info->applyInfo(pDDOModel);
    }
    pDDOModel->buildComponent();
    return pDDOModel;
}

estUnitType<uBaseModel, void> sUnitManager::createUnit(const MtDTI& dti, u32 unique_id, u32 line, u64 unit_group, u32 add_type, cUseComp* info) {
    if (dti != uBaseModel::DTI) {
        return nullptr;
    }
    uBaseModel* p;
    if (dti == uDDOModel::DTI) {
        p = newDDOModel(dti, info).mpUnit;
    } else {
        p = static_cast<uBaseModel*>(dti.newInstance());
    }
    if (p == nullptr) {
        return nullptr;
    }
    addUnit(p, unique_id, line, unit_group, add_type);
    return p;
}

void sUnitManager::releaseUnit(uBaseModel* p) {
    if (p == nullptr) {
        return;
    } else {
        u32 v0_0 = mRefArray.mLength;
        if (v0_0 != 0) {
            MtObject* * v0_2 = mRefArray.mpArray;
            unsigned int i0_1 = 0;
            for (;;) {
                if (p == v0_2[i0_1]) {
                    break;
                } else {
                    if ((i0_1 + 1u) < v0_0) {
                        i0_1 = i0_1 + 1u;
                    } else {
                        goto region_869874;
                    }
                }
            }
            if (i0_1 != 0xFFFFFFFFu) {
                goto region_8698ab;
            }
        }
    }
    region_869874:;
    u32 v3_0;
    v3_0 = mAddArray.mLength;
    if (v3_0 == 0) {
        return;
    } else {
        MtObject* * v3_2 = mAddArray.mpArray;
        unsigned int i3_1 = 0;
        for (;;) {
            if (p != v3_2[i3_1]) {
                if ((i3_1 + 1u) >= v3_0) {
                    return;
                } else {
                    i3_1 = i3_1 + 1u;
                }
            } else {
                break;
            }
        }
        if (i3_1 == 0xFFFFFFFFu) {
            return;
        }
    }
    region_8698ab:;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            goto region_8699d4;
        }
    }
    u32 v7_0;
    v7_0 = mDelArray.mLength;
    if (v7_0 != 0) {
        MtObject* * v7_2 = mDelArray.mpArray;
        unsigned int i7_1 = 0;
        for (;;) {
            if (p == v7_2[i7_1]) {
                break;
            } else {
                if ((i7_1 + 1u) < v7_0) {
                    i7_1 = i7_1 + 1u;
                } else {
                    goto region_8698f8;
                }
            }
        }
        if (i7_1 != 0xFFFFFFFFu) {
            goto region_8699ac;
        }
    }
    region_8698f8:;
    returnTicket(p->getUnitParam());
    u32 t0;
    t0 = mDelArray.mLength;
    u32 t1;
    t1 = mDelArray.mBufsiz;
    if (t0 < t1) {
        mDelArray.mLength = t0 + 1u;
        mDelArray.mpArray[t0] = static_cast<MtObject*>(p);
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mDelArray.mpArray), static_cast<size_t>(mDelArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDelArray.mpArray));
        mDelArray.mpArray = static_cast<MtObject* *>(t2);
        mDelArray.mBufsiz = t1 + 32u;
        u32 t3 = mDelArray.mLength;
        mDelArray.mLength = t3 + 1u;
        mDelArray.mpArray[t3] = static_cast<MtObject*>(p);
    }
    region_8699ac:;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return;
        }
    } else {
        return;
    }
    region_8699d4:;
    abort();
}

void sUnitManager::releaseUnit(u32 uniqId) {
    uBaseModel* p = getLayoutUnit(uniqId);
    if (p != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        u32 v0_0 = mDelArray.mLength;
        if (v0_0 != 0) {
            MtObject* * v0_2 = mDelArray.mpArray;
            unsigned int i0_1 = 0;
            for (;;) {
                if (p == v0_2[i0_1]) {
                    break;
                } else {
                    if ((i0_1 + 1u) < v0_0) {
                        i0_1 = i0_1 + 1u;
                    } else {
                        returnTicket(p->getUnitParam());
                        u32 t0 = mDelArray.mLength;
                        u32 t1 = mDelArray.mBufsiz;
                        if (t0 < t1) {
                            mDelArray.mLength = t0 + 1u;
                            mDelArray.mpArray[t0] = static_cast<MtObject*>(p);
                        } else {
                            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
                            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
                            memcpy(t2, static_cast<const void*>(mDelArray.mpArray), static_cast<size_t>(mDelArray.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDelArray.mpArray));
                            mDelArray.mpArray = static_cast<MtObject* *>(t2);
                            mDelArray.mBufsiz = t1 + 32u;
                            u32 t3 = mDelArray.mLength;
                            mDelArray.mLength = t3 + 1u;
                            mDelArray.mpArray[t3] = static_cast<MtObject*>(p);
                        }
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                                return;
                            }
                        }
                        return;
                    }
                }
            }
            if (i0_1 != 0xFFFFFFFFu) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                        return;
                    }
                }
                return;
            }
        }
    } else {
        return;
    }
    returnTicket(p->getUnitParam());
    u32 t0 = mDelArray.mLength;
    u32 t1 = mDelArray.mBufsiz;
    if (t0 < t1) {
        mDelArray.mLength = t0 + 1u;
        mDelArray.mpArray[t0] = static_cast<MtObject*>(p);
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mDelArray.mpArray), static_cast<size_t>(mDelArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDelArray.mpArray));
        mDelArray.mpArray = static_cast<MtObject* *>(t2);
        mDelArray.mBufsiz = t1 + 32u;
        u32 t3 = mDelArray.mLength;
        mDelArray.mLength = t3 + 1u;
        mDelArray.mpArray[t3] = static_cast<MtObject*>(p);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

bool sUnitManager::isEnableUnit(uBaseModel* pUnit) {
    if (pUnit != nullptr) {
        return pUnit->isEnable();
    } else {
        return false;
    }
}

static auto ddon_emit_0x01acfbe0 __attribute__((used)) = &sUnitManager::cLODDistData::getLow;

static auto ddon_emit_0x01acfbf0 __attribute__((used)) = &sUnitManager::cLODDistData::getMed;

void sUnitManager::cLODDistData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mLow", reinterpret_cast<MT_MFUNC>(&::sUnitManager::cLODDistData::getLow), reinterpret_cast<MT_MFUNC>(&::sUnitManager::cLODDistData::setLow), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mMed", reinterpret_cast<MT_MFUNC>(&::sUnitManager::cLODDistData::getMed), reinterpret_cast<MT_MFUNC>(&::sUnitManager::cLODDistData::setMed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void sUnitManager::cLODDistData::setLow(f32 set) {
    mLow = set;
    sUnitManager* v0_9 = mpOwner;
    if (v0_9 != nullptr) {
        if (v0_9->mLODDistData.mLength != 0) {
            if (v0_9->mRefArray.mLength != 0) {
                for (unsigned int i0_3 = 0;;) {
                    MtObject* t0 = v0_9->mRefArray.mpArray[i0_3];
                    u32 t1 = v0_9->getLodDistDataKind(static_cast<uBaseModel*>(t0));
                    MtObject* * t2 = v0_9->mLODDistData.mpArray;
                    f32 t3 = static_cast<cLODDistData*>(t2[t1])->mLow;
                    static_cast<uBaseModel*>(t0)->mLODLowDist = t3;
                    u32 t4 = v0_9->getLodDistDataKind(static_cast<uBaseModel*>(t0));
                    static_cast<uBaseModel*>(t0)->mLODMidDist = static_cast<cLODDistData*>(v0_9->mLODDistData.mpArray[t4])->mMed;
                    if ((i0_3 + 1u) < v0_9->mRefArray.mLength) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void sUnitManager::cLODDistData::setMed(f32 set) {
    mMed = set;
    sUnitManager* v0_9 = mpOwner;
    if (v0_9 != nullptr) {
        if (v0_9->mLODDistData.mLength != 0) {
            if (v0_9->mRefArray.mLength != 0) {
                for (unsigned int i0_3 = 0;;) {
                    MtObject* t0 = v0_9->mRefArray.mpArray[i0_3];
                    u32 t1 = v0_9->getLodDistDataKind(static_cast<uBaseModel*>(t0));
                    MtObject* * t2 = v0_9->mLODDistData.mpArray;
                    f32 t3 = static_cast<cLODDistData*>(t2[t1])->mLow;
                    static_cast<uBaseModel*>(t0)->mLODLowDist = t3;
                    u32 t4 = v0_9->getLodDistDataKind(static_cast<uBaseModel*>(t0));
                    static_cast<uBaseModel*>(t0)->mLODMidDist = static_cast<cLODDistData*>(v0_9->mLODDistData.mpArray[t4])->mMed;
                    if ((i0_3 + 1u) < v0_9->mRefArray.mLength) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

const MtDTI& cUseCompNpc::getDTI() const {
    return cUseCompNpc::DTI;
}

const MtDTI& cUseCompEnemy::getDTI() const {
    return cUseCompEnemy::DTI;
}

const MtDTI& sUnitManager::cLODDistData::getDTI() const {
    return sUnitManager::cLODDistData::DTI;
}

const MtDTI& sUnitManager::getDTI() const {
    return sUnitManager::DTI;
}

u32 sUnitManager::getLodDistDataKindNum() {
    return 1;
}

u32 sUnitManager::getLodDistDataKind(uBaseModel* bm) {
    return 0;
}

MtVector2 sUnitManager::getLosDistDataParam(u32 num) {
    MtVector2 result;
    result.x = 3000.0f;
    result.y = 1000.0f;
    return result;
}

inline cUseComp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cUseComp::MyDTI cUseComp::DTI("cUseComp", &::MtObject::DTI, 8ul, 0u, 1u);

inline cUseCompNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cUseCompNpc::MyDTI cUseCompNpc::DTI("cUseCompNpc", &::cUseComp::DTI, 16ul, 0u, 0u);

inline cUseCompEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cUseCompEnemy::MyDTI cUseCompEnemy::DTI("cUseCompEnemy", &::cUseComp::DTI, 16ul, 0u, 0u);

inline sUnitManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUnitManager::MyDTI sUnitManager::DTI("sUnitManager", &::cSystem::DTI, 160ul, 0u, 1u);

inline sUnitManager::cLODDistData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUnitManager::cLODDistData::MyDTI sUnitManager::cLODDistData::DTI("sUnitManager::cLODDistData", &::MtObject::DTI, 24ul, 0u, 0u);

template MtTypedArray<sUnitManager::cLODDistData>::~MtTypedArray();

template MtTypedArray<uBaseModel>::~MtTypedArray();

