#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../XFramework/cAIObject.h"

// Forward declarations
class MtAllocator;
class MtCapsule;
class MtDTI;
class MtObject;
class MtPoint;
class MtSphere;
class MtVector3;
class cAIGridParam;
class cPawnEnableArea;
class uDDOModel;

// Declarations
class cAIGrid;
template <typename T> class cAIGridArrayResult;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cAIGridArrayResultIndex = cAIGridArrayResult<int>;
using cAIGridArrayResultPoint = cAIGridArrayResult<MtPoint>;
using cAIGridArrayResultPos = cAIGridArrayResult<MtVector3>;
using f32 = float;
using s16 = short;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cAIGrid : public cAIObject
{
public:
    class MyDTI;
public:
    using NearCheckFunc = bool(*)(cAIGrid*, s32, s32, const MtVector3&, void*);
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
    cAIGrid();
    cAIGrid(f32 x, f32 z);
    virtual ~cAIGrid();
private:
    void constructor();
public:
    void initGridNum(s32 x, s32 z);
    void initGridLen(f32 x, f32 z);
    void releaseGrid();
    void clearGrid();
    void setMaxMinHeight(f32, f32);
private:
    bool isNoUse() const;
public:
    void moveGridCenter(const MtVector3& centerOfsPos, bool shift);
    void moveGridZero(const MtVector3& zero, bool shift);
    void setGridValue(const cAIGridParam& param, const MtVector3& pos);
    void setGridValue(s32 val, f32 decreaseRatio, f32 maxRadius, f32 minRadius, const MtVector3& pos, u32 flag);
    void setGridValue(s32 val, f32 decreaseRatio, const MtSphere& shape, u32 flag);
    void setGridValue(s32 val, f32 decreaseRatio, const MtCapsule& shape, u32 flag);
    void setGridValue(s32 val, f32 decreaseRatio, const cPawnEnableArea& area, f32 angle, const MtVector3& pos, u32 flag);
    void setGridValue(s32 val, f32 decreaseRatio, f32 maxRadius, f32 minRadius, f32 angleRadius, f32 angle, const MtVector3& pos, u32 flag);
    void copyGrid(const cAIGrid& src);
    void onGrid(const cAIGrid& src, s32 val);
    bool createWayGrid(MtVector3* pDst, const MtVector3& startPos, const MtVector3& targetPos, const cAIGrid& disable, bool disableSlant);
    bool judgeCanUseHealingArrow(const MtVector3& startPos, const MtVector3& targetPos, const cAIGrid& disable);
private:
    void createWayGridSubSetDisable(const cAIGrid& disable);
    void createWayGridSubSetEnable(const MtVector3& pos);
    bool createWayGridSubTrace(const MtVector3& startPos, const MtVector3& targetPos, bool disableSlant);
    void createWayGridSubTraceSub(cAIGridArrayResultPoint& dst, s32 x, s32 z, s32 val, s32 add);
    bool createWayGridSubEnableWay(u32 targetGridX, u32 targetGridZ, u32 srcGridX, u32 srcGridZ);
    bool createWayGridSubEnableWayDisableSlant(u32 targetGridX, u32 targetGridZ, u32 srcGridX, u32 srcGridZ);
public:
    s32 getGridIndex(const MtVector3& pos) const;
    s32 getGridIndex(s32 x, s32 z) const;
    const s32* getGridValue(const MtVector3& pos) const;
    const s32* getGridValue(s32 x, s32 z) const;
    const s32* getGridValue(s32 index) const;
    bool getGridPos(MtVector3* pDst, s32 x, s32 z) const;
    bool getGridPos(MtVector3* pDst, s32 index) const;
    bool getGridPos(MtPoint* pDst, const MtVector3& pos) const;
    void getGridArray(cAIGridArrayResultPos* pDst, s32 minVal, s32 maxVal);
    void getGridArray(cAIGridArrayResultIndex* pDst, s32 minVal, s32 maxVal);
    bool getGridNearPos(MtVector3* pDst, const MtVector3& pos, s32 minVal, s32 maxVal, uDDOModel& owner, NearCheckFunc func, void* pParam);
    bool checkSafePos(const MtVector3& pos, s32 minVal, s32 maxVal, uDDOModel& owner, NearCheckFunc func, void* pParam);
private:
    s32* getGridValuePtr(const MtVector3& pos);
    s32* getGridValuePtr(s32 x, s32 z);
    s32* getGridValuePtr(s32 index);
public:
    static bool isGridNearPosNone(cAIGrid* pGrid, s32 gridIdx, s32 gridVal, const MtVector3& aimPos, void* pParam);
    static bool isGridNearPosRay(cAIGrid* pGrid, s32 gridIdx, s32 gridVal, const MtVector3& aimPos, void* pParam);
    void indexSort(cAIGridArrayResultIndex& dst);
private:
    void getGridPosDirect(MtVector3* pDst, s32 index) const;
    void getGridPointDirect(MtPoint* pDst, s32 index) const;
private:
    MtVector3 mGridZeroRealPos;  // offset: 0x10
    s32 mGridXNum;  // offset: 0x20
    s32 mGridZNum;  // offset: 0x24
    s32* mpGridValue;  // offset: 0x28
    f32 mGridEnableYMin;  // offset: 0x30
    f32 mGridEnableYMax;  // offset: 0x34
public:
    static MyDTI DTI;
};

template <typename T>
class cAIGridArrayResult
{
public:
    cAIGridArrayResult();
    ~cAIGridArrayResult();
    bool init(s32 max);
    void release();
    void addResult(const T& val);
    void addResultOnly(const T& val);
    const T& getResult(s32 idx) const;
    s32 getResultNum() const;
public:
    T* mpGridRet;  // offset: 0x0
    s16 mGridNum;  // offset: 0x8
    s16 mGridMax;  // offset: 0xa
};

inline void* cAIGrid::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtPrimitive2D.h"
#include "sWorldOffset.h"

template <typename T>
inline bool cAIGridArrayResult<T>::init(s32 max) {
    release();
    MtAllocator* p_allocator = MtMemory::getAllocator(14);
    T* p_ret = static_cast<T*>(p_allocator->memAlloc(sizeof(T) * max, 16u));
    if (p_ret == nullptr) {
        return false;
    }
    mpGridRet = p_ret;
    mGridNum = 0;
    mGridMax = static_cast<s16>(max);
    return true;
}

template <typename T>
inline cAIGridArrayResult<T>::cAIGridArrayResult() {
    mpGridRet = nullptr;
    mGridNum = 0;
    mGridMax = 0;
}

template <typename T>
inline s32 cAIGridArrayResult<T>::getResultNum() const {
    return mGridNum;
}

template <typename T>
inline void cAIGridArrayResult<T>::addResult(const T& val) {
    if (mGridNum >= mGridMax) {
        return;
    }
    s16 idx = mGridNum;
    mpGridRet[idx] = val;
    mGridNum = idx + 1;
}

template <typename T>
inline void cAIGridArrayResult<T>::addResultOnly(const T& val) {
    if (mGridMax <= mGridNum) {
        return;
    }
    s16 num = mGridNum;
    T* p_val = mpGridRet;
    for (s32 i = 0; i < num; i++) {
        if (p_val[i] == val) {
            return;
        }
    }
    mpGridRet[num] = val;
    mGridNum = num + 1;
}

template <typename T>
inline void cAIGridArrayResult<T>::release() {
    if (mpGridRet != nullptr) {
        MtAllocator* p_allocator = MtMemory::getAllocator(14);
        p_allocator->memFree(mpGridRet);
        mpGridRet = nullptr;
    }
    mGridNum = 0;
    mGridMax = 0;
}

template <typename T>
inline cAIGridArrayResult<T>::~cAIGridArrayResult() {
    release();
}

inline void cAIGrid::createWayGridSubTraceSub(cAIGridArrayResultPoint& dst, s32 x, s32 z, s32 val, s32 add) {
    s32* p_val = getGridValuePtr(x, z);
    if (p_val != nullptr && *p_val == 0) {
        *p_val = val + add;
        dst.addResultOnly(MtPoint(x, z));
    }
}

inline s32 cAIGrid::getGridIndex(const MtVector3& pos) const {
    MtVector3 zero_pos = pos - sWorldOffset::getInstance()->getOffsetPos(mGridZeroRealPos);
    s32 x = static_cast<s32>(zero_pos.x / 150.0f);
    s32 z = static_cast<s32>(zero_pos.z / 150.0f);
    return getGridIndex(x, z);
}

inline s32 cAIGrid::getGridIndex(s32 x, s32 z) const {
    if (x < 0) {
        return -1;
    }
    if (x >= mGridXNum) {
        return -1;
    }
    if (z < 0) {
        return -1;
    }
    if (z >= mGridZNum) {
        return -1;
    }
    s32 idx = z * mGridXNum + x;
    return idx;
}

inline void cAIGrid::getGridPointDirect(MtPoint* pDst, s32 index) const {
    s32 z = index / mGridXNum;
    s32 x = index - z * mGridXNum;
    pDst->x = x;
    pDst->y = z;
}

inline void cAIGrid::getGridPosDirect(MtVector3* pDst, s32 index) const {
    MtVector3 zero_pos = sWorldOffset::getInstance()->getOffsetPos(mGridZeroRealPos);
    MtPoint pos;
    getGridPointDirect(&pos, index);
    pDst->z = (static_cast<f32>(pos.y) * 150.0f + zero_pos.z) + 75.0f;
    pDst->x = (static_cast<f32>(pos.x) * 150.0f + zero_pos.x) + 75.0f;
    pDst->y = zero_pos.y;
}

inline s32* cAIGrid::getGridValuePtr(s32 x, s32 z) {
    s32 idx = getGridIndex(x, z);
    return getGridValuePtr(idx);
}

inline s32* cAIGrid::getGridValuePtr(s32 index) {
    if (index < 0 || index >= mGridXNum * mGridZNum) {
        return nullptr;
    }
    return &mpGridValue[index];
}

inline bool cAIGrid::isNoUse() const {
    return this->mGridXNum <= 0 || this->mGridZNum <= 0;
}

inline MtAllocator* cAIGrid::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cAIGrid::DTI);
}

inline void cAIGrid::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIGrid::DTI)->memFree(p_addr);
}
