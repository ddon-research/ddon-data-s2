#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtString;
class MtUI;

// Declarations
class rArchiveImport;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rArchiveImport : public cResource
{
public:
    class MyDTI;
    class cArchiveImport;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cArchiveImport : public MtObject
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
        cArchiveImport();
        virtual ~cArchiveImport();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        MtString mALTFileName;  // offset: 0x8
        bool mbFilter;  // offset: 0x10
        u32 mALTVersion;  // offset: 0x14
        bool m02_00;  // offset: 0x18
        bool m02_01;  // offset: 0x19
        bool m02_02;  // offset: 0x1a
        bool m02_03;  // offset: 0x1b
        bool mALA02_00;  // offset: 0x1c
        bool mALA02_01;  // offset: 0x1d
        bool mALA02_02;  // offset: 0x1e
        bool mALA02_03;  // offset: 0x1f
        bool mALA;  // offset: 0x20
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
    rArchiveImport();
    virtual ~rArchiveImport();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
public:
    MtTypedArray<cArchiveImport> mArchiveImport;  // offset: 0x70
    static MyDTI DTI;
    static const u32 DATA_VERSION = 0;
};

inline void* rArchiveImport::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rArchiveImport::cArchiveImport::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rArchiveImport::cArchiveImport::cArchiveImport() {
    this->mbFilter = false;
    this->mALTVersion = 39321;
    this->mALA = false;
    this->m02_00 = false;
    this->m02_01 = false;
    this->m02_02 = false;
    this->m02_03 = false;
    this->mALA02_00 = false;
    this->mALA02_01 = false;
    this->mALA02_02 = false;
    this->mALA02_03 = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* rArchiveImport::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rArchiveImport::DTI)->memAlloc(sz, align, ::rArchiveImport::DTI.::MtDTI::getID());
}

inline void rArchiveImport::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rArchiveImport::DTI)->memFree(p_addr);
}

inline rArchiveImport::rArchiveImport() {
    this->::cResource::setAttribute(22u);
    this->mArchiveImport.::MtArray::mAutoDelete = true;
}

inline void* rArchiveImport::cArchiveImport::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rArchiveImport::cArchiveImport::DTI)->memAlloc(sz, align, ::rArchiveImport::cArchiveImport::DTI.::MtDTI::getID());
}

inline void rArchiveImport::cArchiveImport::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rArchiveImport::cArchiveImport::DTI)->memFree(p_addr);
}
