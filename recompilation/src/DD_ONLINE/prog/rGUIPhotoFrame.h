#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtString;

// Declarations
class cGUIPhotoFrameRes;
class rGUIPhotoFrame;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cGUIPhotoFrameRes : public MtObject
{
public:
    enum
    {
        DATA_VERSION = 1,
    };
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
    cGUIPhotoFrameRes();
    virtual ~cGUIPhotoFrameRes();
public:
    MtString mFrameName;  // offset: 0x8
    MtString mResourceName;  // offset: 0x10
    static MyDTI DTI;
};

class rGUIPhotoFrame : public rTbl2<cGUIPhotoFrameRes>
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
    virtual bool loadData(MtDataReader& Reader, cGUIPhotoFrameRes* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cGUIPhotoFrameRes::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGUIPhotoFrameRes::cGUIPhotoFrameRes() {
}

inline void* rGUIPhotoFrame::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cGUIPhotoFrameRes::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIPhotoFrameRes::DTI)->memFree(p_addr);
}

inline void* cGUIPhotoFrameRes::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIPhotoFrameRes::DTI)->memAlloc(sz, align, ::cGUIPhotoFrameRes::DTI.::MtDTI::getID());
}

inline void* cGUIPhotoFrameRes::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIPhotoFrameRes::DTI)->memAlloc(sz, align, ::cGUIPhotoFrameRes::DTI.::MtDTI::getID());
}

inline void cGUIPhotoFrameRes::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIPhotoFrameRes::DTI)->memFree(p_addr);
}

inline void* rGUIPhotoFrame::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rGUIPhotoFrame::DTI)->memAlloc(sz, align, ::rGUIPhotoFrame::DTI.::MtDTI::getID());
}

inline void rGUIPhotoFrame::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rGUIPhotoFrame::DTI)->memFree(p_addr);
}
