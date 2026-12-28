// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include "sGeneralPoint.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "../../XFramework/cSystem.h"
#include "nDDOUtility.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sGeneralPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGeneralPoint::MyDTI sGeneralPoint::DTI("sGeneralPoint", &::cSystem::DTI, 0x100B0ul, 0u, 0u);

sGeneralPoint* sGeneralPoint::mpInstance;

MtObject* sGeneralPoint::MyDTI::newInstance() const {
    return new (16u) sGeneralPoint;
}

void* sGeneralPoint::operator new(size_t sz, u32 align) {
    return sGeneralPoint::getAllocator()->memAlloc(sz, align, sGeneralPoint::DTI.getID());
}

sGeneralPoint::sGeneralPoint() {
    if (mpInstance == nullptr) {
        mpInstance = this;
    }
    mPointRefNum = 0;
    mPointRefStackIdx = 0;
    mPointPtrNum = 0;
    mPointPtrStackIdx = 0;
    mPointPtrEraseReq = false;
    for (u32 i = 0; i < 32; i++) {
        mPointRefEnd[i] = -1;
    }
    for (u32 i = 0; i < 6144; i++) {
        mPointPtrArray[i] = nullptr;
    }
    for (u32 i = 0; i < 2048; i++) {
        mPointRefArray[i] = nullptr;
    }
}

sGeneralPoint::~sGeneralPoint() {
    if (this == (sGeneralPoint::mpInstance)) {
        sGeneralPoint::mpInstance = nullptr;
    }
    if (mPointPtrStackIdx > 0) {
        unsigned int v0_0 = ~(((~mPointPtrStackIdx) <= -6146) ? 0xFFFFE7FFu : static_cast<unsigned int>(~mPointPtrStackIdx));
        for (unsigned int i0_1 = 0;;) {
            if (mPointPtrArray.elems[(i0_1 <= 6143u) ? i0_1 : 0u] != nullptr) {
                mPointPtrArray.elems[(i0_1 <= 6143u) ? i0_1 : 0u]->mpPtr = nullptr;
            }
            if (v0_0 != (i0_1 + 1u)) {
                i0_1 = i0_1 + 1u;
            } else {
                break;
            }
        }
    }
    mPointPtrNum = 0;
    mPointPtrStackIdx = 0;
    mPointPtrEraseReq = false;
    if (mPointRefStackIdx > 0) {
        unsigned int i3_3 = 0;
        for (unsigned int v3_9 = ~(((~mPointRefStackIdx) <= -2050) ? 0xFFFFF7FFu : static_cast<unsigned int>(~mPointRefStackIdx));;) {
            if (mPointRefArray.elems[(i3_3 <= 2047u) ? i3_3 : 0u] != nullptr) {
                delete mPointRefArray.elems[(i3_3 <= 2047u) ? i3_3 : 0u];
                mPointRefArray.elems[(i3_3 <= 2047u) ? i3_3 : 0u] = nullptr;
            }
            if (v3_9 != (i3_3 + 1u)) {
                i3_3 = i3_3 + 1u;
            } else {
                break;
            }
        }
    }
    mPointRefNum = 0;
    mPointRefStackIdx = 0;
    mPointRefEnd.elems[30] = -1;
    mPointRefEnd.elems[31] = -1;
    mPointRefEnd.elems[28] = -1;
    mPointRefEnd.elems[29] = -1;
    mPointRefEnd.elems[26] = -1;
    mPointRefEnd.elems[27] = -1;
    mPointRefEnd.elems[24] = -1;
    mPointRefEnd.elems[25] = -1;
    mPointRefEnd.elems[22] = -1;
    mPointRefEnd.elems[23] = -1;
    mPointRefEnd.elems[20] = -1;
    mPointRefEnd.elems[21] = -1;
    mPointRefEnd.elems[18] = -1;
    mPointRefEnd.elems[19] = -1;
    mPointRefEnd.elems[16] = -1;
    mPointRefEnd.elems[17] = -1;
    mPointRefEnd.elems[14] = -1;
    mPointRefEnd.elems[15] = -1;
    mPointRefEnd.elems[12] = -1;
    mPointRefEnd.elems[13] = -1;
    mPointRefEnd.elems[10] = -1;
    mPointRefEnd.elems[11] = -1;
    mPointRefEnd.elems[8] = -1;
    mPointRefEnd.elems[9] = -1;
    mPointRefEnd.elems[6] = -1;
    mPointRefEnd.elems[7] = -1;
    mPointRefEnd.elems[4] = -1;
    mPointRefEnd.elems[5] = -1;
    mPointRefEnd.elems[2] = -1;
    mPointRefEnd.elems[3] = -1;
    mPointRefEnd.elems[0] = -1;
    mPointRefEnd.elems[1] = -1;
}

void sGeneralPoint::move() {
    updateGeneralPointPtr();
    mPointRefNum = mPointRefStackIdx < 2048 ? mPointRefStackIdx : 2048;
    updateGeneralPointDelete();
    updateGeneralPointStack();
    updateGeneralPointSort();
}

void sGeneralPoint::updateGeneralPointPtr() {
    mPointPtrNum = mPointPtrStackIdx < 6144 ? mPointPtrStackIdx : 6144;
    if (mPointPtrEraseReq) {
        s32 del_idx = findEnableGeneralPointPtr(0, false);
        s32 begin_idx = del_idx + 1;
        while (del_idx >= 0) {
            s32 enable_idx = findEnableGeneralPointPtr(begin_idx, true);
            if (enable_idx < 0) {
                break;
            }
            cGeneralPointPtr* p_ptr = mPointPtrArray[enable_idx];
            mPointPtrArray[del_idx] = p_ptr;
            p_ptr->mRefIdx = del_idx;
            mPointPtrArray[enable_idx] = nullptr;
            begin_idx = enable_idx + 1;
            del_idx = findEnableGeneralPointPtr(del_idx + 1, false);
        }
        s32 ref_num = mPointPtrNum;
        for (s32 i = 0; i < ref_num; i++) {
            if (mPointPtrArray[i] == nullptr) {
                mPointPtrNum = i;
                break;
            }
        }
        mPointPtrStackIdx = mPointPtrNum;
        mPointPtrEraseReq = false;
    }
    s32 ref_num = mPointPtrNum;
    for (s32 i = 0; i < ref_num; i++) {
        cGeneralPointPtr* p_gp_ptr = mPointPtrArray[i];
        if (p_gp_ptr != nullptr) {
            cGeneralPoint* p_ptr = p_gp_ptr->mpPtr;
            if (p_ptr != nullptr && p_ptr->isGpEnable()) {
                p_gp_ptr->mpPtr = nullptr;
            }
        }
    }
}

void sGeneralPoint::updateGeneralPointStack() {
    s32 del_idx = findEnableGeneralPoint(0, false);
    s32 begin_idx = del_idx + 1;
    while (del_idx >= 0) {
        s32 enable_idx = findEnableGeneralPoint(begin_idx, true);
        if (enable_idx < 0) {
            break;
        }
        mPointRefArray[del_idx] = mPointRefArray[enable_idx];
        mPointRefArray[enable_idx] = nullptr;
        begin_idx = enable_idx + 1;
        del_idx = findEnableGeneralPoint(del_idx + 1, false);
    }
    s32 ref_num = mPointRefNum;
    for (s32 i = 0; i < ref_num; i++) {
        cGeneralPoint* p_gp = mPointRefArray[i];
        if (p_gp != nullptr) {
            p_gp->updatePoint();
        } else {
            mPointRefNum = i;
            break;
        }
    }
    mPointRefStackIdx = mPointRefNum;
}

void sGeneralPoint::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    cGeneralPointIterator itr;
    itr.categoryFlag().set(1);
    itr.categoryFlag().set(2);
    itr.categoryFlag().set(3);
    itr.categoryFlag().set(4);
    itr.categoryFlag().set(5);
    itr.categoryFlag().set(6);
    for (itr.toBegin(); !itr.isEnd(); itr.toNext()) {
        cGeneralPoint* p_gp = itr.getGeneralPoint();
        if (p_gp != nullptr) {
            p_gp->applyWorldOffset(offset, absolute_offset);
        }
    }
}

void cGeneralPointIterator::toBegin() {
    mCurIdx = 0;
    findCurrent();
}

bool cGeneralPointIterator::isEnd() const {
    return mCurIdx >= sGeneralPoint::getInstance()->mPointRefNum;
}

cGeneralPoint* cGeneralPointIterator::getGeneralPoint() {
    if (mCurIdx < sGeneralPoint::getInstance()->mPointRefNum) {
        return sGeneralPoint::getInstance()->mPointRefArray.elems[static_cast<unsigned int>((static_cast<unsigned int>(mCurIdx) <= 2047) ? mCurIdx : 0)];
    } else {
        return nullptr;
    }
}

void cGeneralPointIterator::toNext() {
    mCurIdx = mCurIdx + 1;
    findCurrent();
}

void sGeneralPoint::reset() {
}

int sGeneralPoint::sortDataFunc(const void* a, const void* b) {
    const cGeneralPoint* p_a = reinterpret_cast<const cGeneralPoint*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(a) + 0));
    if (p_a != nullptr) {
        const cGeneralPoint* p_b = reinterpret_cast<const cGeneralPoint*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(b) + 0));
        if (p_b != nullptr) {
            return p_a->mCategory - p_b->mCategory;
        } else {
            return -1;
        }
    } else {
        return 1;
    }
}

cGeneralPoint* sGeneralPoint::createPoint(const MtDTI& dti) {
    int32_t t0 = sceAtomicAdd32Relaxed(&mPointRefStackIdx, 1);
    if (t0 <= 2047) {
        MtObject* t1 = dti.newInstance();
        if (t1 != nullptr) {
            mPointRefArray.elems[(static_cast<unsigned int>(t0) <= 2047) ? static_cast<unsigned int>(t0) : 0u] = static_cast<cGeneralPoint*>(t1);
            return static_cast<cGeneralPoint*>(t1);
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

void sGeneralPoint::releasePoint(cGeneralPoint* pGeneral) {
    if (pGeneral == nullptr) {
        return;
    }
    pGeneral->mKillReq = true;
}

void sGeneralPoint::addPtr(cGeneralPointPtr* pPtr) {
    s32 ptr_idx = sceAtomicAdd32Relaxed(&mPointPtrStackIdx, 1);
    if (ptr_idx <= 6143) {
        mPointPtrArray.elems[(static_cast<unsigned int>(ptr_idx) <= 6143) ? static_cast<unsigned int>(ptr_idx) : 0u] = pPtr;
        pPtr->mRefIdx = ptr_idx;
    }
}

void sGeneralPoint::erasePtr(cGeneralPointPtr* pPtr) {
    if (pPtr->mRefIdx > -1) {
        mPointPtrArray.elems[static_cast<unsigned int>((static_cast<unsigned int>(pPtr->mRefIdx) <= 6143) ? pPtr->mRefIdx : 0)] = nullptr;
        mPointPtrEraseReq = true;
    }
}

void cGeneralPointIterator::findCurrent() {
    s32 ref_num = sGeneralPoint::getInstance()->getGeneralPointNum();
    s32 idx = mCurIdx;
    const MtObject* p_ck_owner = mpOwner;
    const MtDTI* p_ck_owner_dti = mpOwnerDTI;
    s32 object_id = mObjectID;
    for (; idx < ref_num; idx++) {
        cGeneralPoint* p_cur = sGeneralPoint::getInstance()->getGeneralPoint(idx);
        if (p_cur == nullptr) {
            continue;
        }
        s32 category = p_cur->getCategory();
        if (!mCategoryFlag.check(category)) {
            s32 end_idx = sGeneralPoint::getInstance()->getCategoryEndIdx(category);
            idx = end_idx;
            continue;
        }
        if (!p_cur->isRefEnable()) {
            continue;
        }
        if (object_id != 0 && p_cur->mObjectID != object_id) {
            continue;
        }
        if (p_ck_owner != nullptr) {
            if (p_ck_owner != p_cur->mpOwner) {
                continue;
            }
        } else if (p_ck_owner_dti != nullptr) {
            MtObject* p_owner = p_cur->mpOwner;
            if (p_owner == nullptr || !p_owner->isKindOf(*p_ck_owner_dti)) {
                continue;
            }
        }
        break;
    }
    mCurIdx = idx;
}

const MtDTI& sGeneralPoint::getDTI() const {
    return sGeneralPoint::DTI;
}

