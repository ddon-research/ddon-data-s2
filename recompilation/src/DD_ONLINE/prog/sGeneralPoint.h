#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/cSystem.h"
#include "nDDOUtility.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cGeneralPoint;
class cGeneralPointPtr;

// Declarations
class cGeneralPointIterator;
class sGeneralPoint;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cGpCategoryFlag = nDDOUtility::cBitSet<32>;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cGeneralPointIterator
{
public:
    cGeneralPointIterator();
    cGpCategoryFlag& categoryFlag();
    void setOwner(const MtObject* pOwner);
    void setOwnerDTI(const MtDTI* pDti);
    void setObjectID(s32 id);
    void toBegin();
    void toNext();
    bool isEnd() const;
    cGeneralPoint* getGeneralPoint();
private:
    void findCurrent();
public:
    template <typename T> T* getGpCast();
private:
    s32 mCurIdx;  // offset: 0x0
    cGpCategoryFlag mCategoryFlag;  // offset: 0x4
    const MtObject* mpOwner;  // offset: 0x8
    const MtDTI* mpOwnerDTI;  // offset: 0x10
    s32 mObjectID;  // offset: 0x18
};

class sGeneralPoint : public cSystem
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    sGeneralPoint();
    virtual ~sGeneralPoint();
    virtual void move();  // vtable slot 7
    virtual void reset();  // vtable slot 6
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 9
private:
    void updateGeneralPointPtr();
    s32 findEnableGeneralPointPtr(s32 beginIdx, bool enable);
    void clearGeneralPointDelete();
    void updateGeneralPointDelete();
    void updateGeneralPointStack();
    void updateGeneralPointSort();
    s32 findEnableGeneralPoint(s32 beginIdx, bool enable);
    static int sortDataFunc(const void* a, const void* b);
public:
    cGeneralPoint* createPoint(const MtDTI& dti);
    void releasePoint(cGeneralPoint* pGeneral);
    cGeneralPoint* getGeneralPoint(s32 idx);
    s32 getGeneralPointNum() const;
    s32 getCategoryEndIdx(s32 category) const;
    void addPtr(cGeneralPointPtr* pPtr);
    void erasePtr(cGeneralPointPtr* pPtr);
    static sGeneralPoint* getInstance();
    template <typename T> T* createPoint();
public:
    nDDOUtility::cArray<cGeneralPoint*, 2048> mPointRefArray;  // offset: 0x18
    s32 mPointRefNum;  // offset: 0x4018
    s32 mPointRefStackIdx;  // offset: 0x401c
    nDDOUtility::cArray<int, 32> mPointRefEnd;  // offset: 0x4020
    nDDOUtility::cArray<cGeneralPointPtr*, 6144> mPointPtrArray;  // offset: 0x40a0
    s32 mPointPtrNum;  // offset: 0x100a0
    s32 mPointPtrStackIdx;  // offset: 0x100a4
    bool mPointPtrEraseReq;  // offset: 0x100a8
    static MyDTI DTI;
private:
    static sGeneralPoint* mpInstance;
};

inline void* sGeneralPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sGeneralPoint* sGeneralPoint::getInstance() {
    return ::sGeneralPoint::mpInstance;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cGeneralPoint.h"

template <typename T>
T* cGeneralPointIterator::getGpCast() {
    cGeneralPoint* p_ptr = getGeneralPoint();
    if (p_ptr == nullptr) {
        return nullptr;
    }
    return static_cast<T*>(p_ptr->cast(T::DTI));
}

template <typename T>
T* sGeneralPoint::createPoint() {
    return static_cast<T*>(createPoint(T::DTI));
}

#include <stdlib.h>
inline cGeneralPointIterator::cGeneralPointIterator() : mCurIdx(0), mpOwner(nullptr), mpOwnerDTI(nullptr), mObjectID(0) {
}

inline cGpCategoryFlag& cGeneralPointIterator::categoryFlag() {
    return mCategoryFlag;
}

inline void cGeneralPointIterator::setObjectID(s32 id) {
    mObjectID = id;
}

inline void cGeneralPointIterator::setOwner(const MtObject* pOwner) {
    // unproven
    mpOwner = pOwner;
}

inline void cGeneralPointIterator::setOwnerDTI(const MtDTI* pDti) {
    // unproven
    mpOwnerDTI = pDti;
}

inline s32 sGeneralPoint::findEnableGeneralPoint(s32 beginIdx, bool enable) {
    s32 ref_num = mPointRefNum;
    for (s32 i = beginIdx; i < ref_num; i++) {
        cGeneralPoint* p_gp = mPointRefArray[i];
        if (enable) {
            if (p_gp != nullptr && !p_gp->mKillReq) {
                return i;
            }
        } else {
            if (p_gp == nullptr || p_gp->mKillReq) {
                return i;
            }
        }
    }
    return -1;
}

inline s32 sGeneralPoint::findEnableGeneralPointPtr(s32 beginIdx, bool enable) {
    s32 ref_num = mPointPtrNum;
    for (s32 i = beginIdx; i < ref_num; i++) {
        cGeneralPointPtr* p_gp_ptr = mPointPtrArray[i];
        if ((p_gp_ptr != nullptr) == enable) {
            return i;
        }
    }
    return -1;
}

inline s32 sGeneralPoint::getCategoryEndIdx(s32 category) const {
    if (static_cast<u32>(category) < 32u) {
        return mPointRefEnd[category];
    }
    return -1;
}

inline cGeneralPoint* sGeneralPoint::getGeneralPoint(s32 idx) {
    if (idx < mPointRefNum) {
        cGeneralPoint* p_gp = mPointRefArray[idx];
        return p_gp;
    }
    return nullptr;
}

inline s32 sGeneralPoint::getGeneralPointNum() const {
    // unproven
    return mPointRefNum;
}

inline void sGeneralPoint::updateGeneralPointDelete() {
    s32 del_idx = findEnableGeneralPoint(0, false);
    while (del_idx >= 0) {
        if (mPointRefArray[del_idx] != nullptr) {
            delete mPointRefArray[del_idx];
            mPointRefArray[del_idx] = nullptr;
        }
        del_idx = findEnableGeneralPoint(del_idx + 1, false);
    }
}

inline void sGeneralPoint::updateGeneralPointSort() {
    qsort(mPointRefArray.elems, mPointRefNum, sizeof(cGeneralPoint*), sortDataFunc);
    for (u32 i = 0; i < 32; i++) {
        mPointRefEnd[i] = -1;
    }
    s32 ref_num = mPointRefNum;
    for (s32 i = 0; i < ref_num; i++) {
        cGeneralPoint* p_gp = mPointRefArray[i];
        if (p_gp != nullptr) {
            if (p_gp->mCategory < 32) {
                mPointRefEnd[p_gp->mCategory] = i;
            }
        }
    }
}

inline MtAllocator* sGeneralPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sGeneralPoint::DTI);
}

inline void sGeneralPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sGeneralPoint::DTI)->memFree(p_addr);
}
