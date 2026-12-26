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
class cCharParam;

// Declarations
class cDDOParam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cDDOParam : public MtObject
{
public:
    class MyDTI;
    struct PARAM_CLASS_MEMBER;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct PARAM_CLASS_MEMBER
    {
    public:
        cCharParam* pMember;  // offset: 0x0
        MT_CTSTR name;  // offset: 0x8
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
    cDDOParam();
    virtual ~cDDOParam() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void loadParamResource();
    u32 getMemberListNum();
    const PARAM_CLASS_MEMBER* getMemberList(u32);
    template <typename CHAR_PARAM> static void paramClassCopy(CHAR_PARAM* pSrc, MtObject* pObject);
public:
    static MyDTI DTI;
protected:
    static const PARAM_CLASS_MEMBER memberList[];
};

inline void* cDDOParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cDDOParam::cDDOParam() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

template <typename CHAR_PARAM>
void cDDOParam::paramClassCopy(CHAR_PARAM* pSrc, MtObject* pObject) {
    if (pSrc == nullptr) {
        return;
    }
    CHAR_PARAM* pDst = static_cast<CHAR_PARAM*>(pObject->cast(pSrc->getDTI()));
    if (pDst != nullptr) {
        *pDst = *pSrc;
    }
}

inline void* cDDOParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDDOParam::DTI)->memAlloc(sz, align, ::cDDOParam::DTI.::MtDTI::getID());
}

inline void cDDOParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDDOParam::DTI)->memFree(p_addr);
}
