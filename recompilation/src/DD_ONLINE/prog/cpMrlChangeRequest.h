#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpComponent.h"
#include "../../generated/shared/nDDOGame.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class uDDOModel;

// Declarations
class cpMrlChangeRequest;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpMrlChangeRequest : public cpComponent
{
public:
    class MyDTI;
    struct cChangeElementMaterialRequsetInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct cChangeElementMaterialRequsetInfo
    {
    public:
        enum REQ_TYPE
        {
            REQ_TYPE_NONE = 0,
            REQ_TYPE_ENCHANT = 1,
            REQ_TYPE_RESET = 2,
            REQ_TYPE_ENCHANT_EM = 3,
        };
    public:
        cChangeElementMaterialRequsetInfo();
        void reset();
    public:
        REQ_TYPE mRequestType;  // offset: 0x0
        nDDOGame::ELEMENT_TYPE mElemType;  // offset: 0x4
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
    cpMrlChangeRequest();
    virtual ~cpMrlChangeRequest();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    void requestChangeElementMaterial(nDDOGame::ELEMENT_TYPE elemType);
    void requestResetMaterial();
    void requestEnemyChangeElementMaterial(nDDOGame::ELEMENT_TYPE elemType);
private:
    void checkChangeMaterial(uDDOModel& owner);
private:
    cChangeElementMaterialRequsetInfo mCEMReqInfo;  // offset: 0x50
public:
    static MyDTI DTI;
};

inline void* cpMrlChangeRequest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::cChangeElementMaterialRequsetInfo() : mRequestType(), mElemType(static_cast<nDDOGame::ELEMENT_TYPE>(1)) {
}

inline MtAllocator* cpMrlChangeRequest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpMrlChangeRequest::DTI);
}

inline void cpMrlChangeRequest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpMrlChangeRequest::DTI)->memFree(p_addr);
}
