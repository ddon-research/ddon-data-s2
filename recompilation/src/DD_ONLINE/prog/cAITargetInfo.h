#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cGeneralPointPtr.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cGeneralPoint;
class cGeneralPointPtr;
class cPrioThkCmdAddHiPrioEnemy;
class uDDOModel;

// Declarations
class cAITargetInfo;
class cAITargetInfoArray;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cAITargetInfo : public MtObject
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
    cAITargetInfo();
    bool isEnableHitInfo() const;
    const MtVector3& getAITargetInfoOfsPos() const;
    f32 getAITargetInfRadius() const;
    template <typename T> T* getTargetUnit();
public:
    uDDOModel* mpTargetUnit;  // offset: 0x8
    cGeneralPointPtr mpTargetPoint;  // offset: 0x10
    f32 mEnableFrame;  // offset: 0x20
    f32 mEvaluation;  // offset: 0x24
    static MyDTI DTI;
};

class cAITargetInfoArray : public MtTypedArray<cAITargetInfo>
{
    friend class cPrioThkCmdAddHiPrioEnemy;
public:
    using CheckFunc = bool(MtObject::*)(cAITargetInfo*, void*);
    using EvaFunc = f32(MtObject::*)(cAITargetInfo*, cAITargetInfoArray*, f32, void*);
    using CheckFuncStatic = bool(*)(cAITargetInfo*, void*);
public:
    cAITargetInfoArray();
    void moveAITargetInfoArray(f32 deltatime);
    void updatePtr();
    cAITargetInfo* findUnit(const uDDOModel* pUnit);
    cAITargetInfo* findPoint(cGeneralPoint* pGp);
    cAITargetInfo* findNear(const MtVector3& pos, f32 maxLen);
    cAITargetInfo* findNearFunc(const MtVector3& pos, CheckFuncStatic func, void* pParam, f32 maxLen);
    void addInfoUnit(uDDOModel* pUnit, f32 frame, f32 eva, bool isAddEva);
    void addInfoPoint(cGeneralPoint* pGp, f32 frame, f32 eva, bool isAddEva);
    void setCheckFuncDef();
    void setEvaFuncDef();
    f32 getMaxEvaluation() const;
    cGeneralPoint* getHitPoint(u32 idx);
private:
    bool checkFuncDef(cAITargetInfo* pTarget, void* pParam);
    f32 evaFuncDef(cAITargetInfo* pTarget, cAITargetInfoArray* pArray, f32 deltaTime, void* pParam);
    uDDOModel* getHitUnitCore(u32 idx);
    f32 calcEnvMinMax(f32 eva);
    static bool sortFunc(const cAITargetInfo* pA, const cAITargetInfo* pB, u32);
public:
    template <typename T> void setCheckFunc(MtObject* pFuncOwner, T func, void* pParam);
    template <typename T> void setEvaFunc(MtObject* pFuncOwner, T func, void* pParam);
    template <typename T> T* getHitUnit(u32 idx);
private:
    MtObject* mpChkFuncOwner;  // offset: 0x20
    CheckFunc mCheckFunc;  // offset: 0x28
    void* mpCheckEvaParam;  // offset: 0x38
    MtObject* mpEvaFuncOwner;  // offset: 0x40
    EvaFunc mEvaFunc;  // offset: 0x48
    void* mpEvaEvaParam;  // offset: 0x58
    f32 mMaxEvaluation;  // offset: 0x60
    f32 mMinEvaluation;  // offset: 0x64
    f32 mSubEvaluation;  // offset: 0x68
};

inline void* cAITargetInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAITargetInfo::cAITargetInfo() {
    this->mpTargetUnit = nullptr;
    this->mEnableFrame = 0.0f;
    this->mEvaluation = 0.0f;
}

inline f32 cAITargetInfoArray::getMaxEvaluation() const {
    return this->mMaxEvaluation;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpAIPawnEmChecker.h"
#include "uCharacter.h"
#include "uDDOModel.h"

template <typename T>
T* cAITargetInfo::getTargetUnit() {
    if (mpTargetUnit != nullptr) {
        return static_cast<T*>(mpTargetUnit->cast(T::DTI));
    }
    return nullptr;
}

template <typename T>
T* cAITargetInfoArray::getHitUnit(u32 idx) {
    uDDOModel* p_unit = getHitUnitCore(idx);
    if (p_unit == nullptr) {
        return nullptr;
    }
    return static_cast<T*>(p_unit->cast(T::DTI));
}

inline f32 cAITargetInfo::getAITargetInfRadius() const {
    if (mpTargetPoint != nullptr) {
        return static_cast<const cGeneralPoint*>(mpTargetPoint)->mRadius;
    }
    const uDDOModel* p_unit = mpTargetUnit;
    if (p_unit != nullptr && p_unit->isCharacter()) {
        const cpAIPawnEmChecker* p_em_chk = static_cast<const uCharacter*>(p_unit)->mpAIPawnEmChecker;
        f32 ret = p_em_chk->getRangeSize();
        return ret;
    }
    return 0.0f;
}

inline bool cAITargetInfo::isEnableHitInfo() const {
    if (mEnableFrame <= 0.0f) {
        return false;
    }
    uDDOModel* p_unit = mpTargetUnit;
    if (p_unit != nullptr) {
        return p_unit->isEnable();
    }
    return mpTargetPoint != nullptr;
}

inline f32 cAITargetInfoArray::calcEnvMinMax(f32 eva) {
    eva = eva > mMinEvaluation ? eva : mMinEvaluation;
    return eva < mMaxEvaluation ? eva : mMaxEvaluation;
}

inline cAITargetInfo* cAITargetInfoArray::findPoint(cGeneralPoint* pGp) {
    for (s32 i = static_cast<s32>(length()) - 1; i >= 0; i--) {
        cAITargetInfo* p_info = at(i);
        if (p_info->mpTargetPoint.get() == pGp) {
            return p_info;
        }
    }
    return nullptr;
}

inline cAITargetInfo* cAITargetInfoArray::findUnit(const uDDOModel* pUnit) {
    for (s32 i = static_cast<s32>(length()) - 1; i >= 0; i--) {
        cAITargetInfo* p_info = at(i);
        if (p_info->mpTargetUnit == pUnit) {
            return p_info;
        }
    }
    return nullptr;
}

inline void* cAITargetInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAITargetInfo::DTI)->memAlloc(sz, align, ::cAITargetInfo::DTI.::MtDTI::getID());
}

inline void cAITargetInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAITargetInfo::DTI)->memFree(p_addr);
}
