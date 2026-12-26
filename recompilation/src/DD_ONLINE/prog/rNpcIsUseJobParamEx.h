#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtPropertyList;

// Declarations
class cNpcIsUseJobParamEx;
class rNpcIsUseJobParamEx;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cNpcIsUseJobParamEx : public MtObject
{
    friend class rNpcIsUseJobParamEx;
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
    static MT_CTSTR getResName();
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
    cNpcIsUseJobParamEx();
    virtual ~cNpcIsUseJobParamEx() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool hasSameAttributes(u16 stageNo, u16 groupNo, u8 unitNo, u32 questId) const;
private:
    u16 mStageNo;  // offset: 0x8
    u16 mGroupNo;  // offset: 0xa
    u8 mUnitNo;  // offset: 0xc
    u32 mQuestId;  // offset: 0x10
public:
    static const u32 DATA_VERSION = 1;
    static MyDTI DTI;
};

class rNpcIsUseJobParamEx : public rTbl2<cNpcIsUseJobParamEx>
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
    virtual bool loadData(MtDataReader& in, cNpcIsUseJobParamEx* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cNpcIsUseJobParamEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cNpcIsUseJobParamEx::cNpcIsUseJobParamEx() {
    this->mStageNo = 0;
    this->mGroupNo = 0;
    this->mUnitNo = 0;
    this->mQuestId = 0;
}

inline void* rNpcIsUseJobParamEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline bool cNpcIsUseJobParamEx::hasSameAttributes(u16 stageNo, u16 groupNo, u8 unitNo, u32 questId) const {
    return mStageNo == stageNo && mGroupNo == groupNo && mUnitNo == unitNo && mQuestId == questId;
}

inline void cNpcIsUseJobParamEx::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cNpcIsUseJobParamEx::DTI)->memFree(p_addr);
}

inline void* cNpcIsUseJobParamEx::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cNpcIsUseJobParamEx::DTI)->memAlloc(sz, align, ::cNpcIsUseJobParamEx::DTI.::MtDTI::getID());
}

inline void* cNpcIsUseJobParamEx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cNpcIsUseJobParamEx::DTI)->memAlloc(sz, align, ::cNpcIsUseJobParamEx::DTI.::MtDTI::getID());
}

inline void cNpcIsUseJobParamEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cNpcIsUseJobParamEx::DTI)->memFree(p_addr);
}

inline void* rNpcIsUseJobParamEx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rNpcIsUseJobParamEx::DTI)->memAlloc(sz, align, ::rNpcIsUseJobParamEx::DTI.::MtDTI::getID());
}

inline void rNpcIsUseJobParamEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rNpcIsUseJobParamEx::DTI)->memFree(p_addr);
}
