#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtString.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtOBB;
class MtObject;
class MtPropertyList;
class MtStream;
class MtString;

// Declarations
class rAIDynamicLayout;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rAIDynamicLayout : public cResource
{
public:
    class MyDTI;
    class ObjPath;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ObjPath : public MtObject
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
        ObjPath();
        virtual ~ObjPath();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        MtString mName;  // offset: 0x8
        MtOBB mOBB;  // offset: 0x10
        static MyDTI DTI;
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
    rAIDynamicLayout();
    virtual ~rAIDynamicLayout();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getNumberOfPath();
    const MtString& getPathName(u32);
    bool isRegist(MT_CTSTR str, u32* index);
    MtOBB getOBB(MT_CTSTR str);
    MtOBB getOBB(u32 index);
protected:
    void setNumberOfPath(u32 num);
    void setObjPath(ObjPath* pObj, u32 index);
    ObjPath* getObjPath(u32 index);
protected:
    ObjPath* mpObjPath;  // offset: 0x70
    u32 mNumberOfPath;  // offset: 0x78
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION = 1;
};

inline void* rAIDynamicLayout::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIDynamicLayout::rAIDynamicLayout() {
    this->mNumberOfPath = 0;
    this->mpObjPath = nullptr;
    this->::cResource::mAttr = 22;
}

inline u32 rAIDynamicLayout::getNumberOfPath() {
    return this->mNumberOfPath;
}

inline void* rAIDynamicLayout::ObjPath::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIDynamicLayout::ObjPath::ObjPath() {
}

inline rAIDynamicLayout::ObjPath::~ObjPath() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* rAIDynamicLayout::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIDynamicLayout::DTI)->memAlloc(sz, align, ::rAIDynamicLayout::DTI.::MtDTI::mID);
}

inline void* rAIDynamicLayout::ObjPath::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIDynamicLayout::ObjPath::DTI)->memAlloc(sz, align, ::rAIDynamicLayout::ObjPath::DTI.::MtDTI::mID);
}

inline void rAIDynamicLayout::ObjPath::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIDynamicLayout::ObjPath::DTI)->memFree(p_addr);
}
