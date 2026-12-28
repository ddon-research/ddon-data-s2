#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtPropertyList;
class cpOcdCtrl;
class rOcdPriorityParam;
class sObjCondition;

// Declarations
class cOcdPriorityParam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cOcdPriorityParam : public MtObject
{
    friend class cpOcdCtrl;
    friend class rOcdPriorityParam;
    friend class sObjCondition;

    friend class rOcdPriorityParam;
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
    cOcdPriorityParam();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getOcdUID() const;
    bool isMultiApply() const;
    bool isMultiNumLimit() const;
    u32 getMultiApplyNum() const;
    bool isAnnihilateOcd(u32 OcdUID) const;
    u32 getClass() const;
    u32 getLank() const;
private:
    u32 mOcdUID;  // offset: 0x8
    u32 mOcdClass;  // offset: 0xc
    u32 mOcdLank;  // offset: 0x10
    bool mIsMultiApply;  // offset: 0x14
    bool mIsMultiNumLimit;  // offset: 0x15
    u32 mMultiApplyNum;  // offset: 0x18
    bool mIsAnnihilateGoodOcd[27];  // offset: 0x1c
    bool mIsAnnihilateBadOcd[31];  // offset: 0x37
    bool mIsAnnihilateEnchantOcd[5];  // offset: 0x56
    bool mIsAnnihilateHumanOcd[9];  // offset: 0x5b
    bool mIsAnnihilateEnemyOcd[3];  // offset: 0x64
public:
    static MyDTI DTI;
};

inline void* cOcdPriorityParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool cOcdPriorityParam::isMultiApply() const {
    return this->mIsMultiApply;
}

inline bool cOcdPriorityParam::isMultiNumLimit() const {
    return this->mIsMultiNumLimit;
}

inline u32 cOcdPriorityParam::getMultiApplyNum() const {
    return this->mMultiApplyNum;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u32 cOcdPriorityParam::getClass() const {
    return mOcdClass;
}

inline u32 cOcdPriorityParam::getLank() const {
    return mOcdLank;
}

inline MtAllocator* cOcdPriorityParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cOcdPriorityParam::DTI);
}

inline void* cOcdPriorityParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdPriorityParam::DTI)->memAlloc(sz, align, ::cOcdPriorityParam::DTI.::MtDTI::getID());
}

inline void cOcdPriorityParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdPriorityParam::DTI)->memFree(p_addr);
}
