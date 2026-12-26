#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtStream;
class rSoundPhysicsRigidBody;

// Declarations
class rSoundPhysicsList;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class rSoundPhysicsList : public cResource
{
public:
    class MyDTI;
    struct HEADER;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct HEADER
    {
    public:
        u32 Magic;  // offset: 0x0
        u32 Version;  // offset: 0x4
        u32 NumMaterial;  // offset: 0x8
        u32 Reserve;  // offset: 0xc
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
    rSoundPhysicsList();
    virtual ~rSoundPhysicsList();
    virtual bool load(MtStream& input);  // vtable slot 11
    virtual bool save(MtStream& output);  // vtable slot 12
    virtual void clear();  // vtable slot 15
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    s32 getIndex(const s32 material_no);
    u32 getNumMaterial();
    rSoundPhysicsRigidBody* getResource(const u32 index);
protected:
    HEADER mHeader;  // offset: 0x70
    rSoundPhysicsRigidBody* mSoundResource[65];  // offset: 0x80
    s32 mIndexTable[65];  // offset: 0x288
public:
    static MyDTI DTI;
};

inline void* rSoundPhysicsList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline u32 rSoundPhysicsList::getNumMaterial() {
    return mHeader.NumMaterial;
}

inline void* rSoundPhysicsList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundPhysicsList::DTI)->memAlloc(sz, align, ::rSoundPhysicsList::DTI.::MtDTI::mID);
}

inline void rSoundPhysicsList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsList::DTI)->memFree(p_addr);
}
