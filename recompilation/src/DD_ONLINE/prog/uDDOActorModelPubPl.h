#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uDDOActorModelPl.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;

// Declarations
class uDDOActorModelPubPl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uDDOActorModelPubPl : public uDDOActorModelPl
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
    uDDOActorModelPubPl();
    virtual ~uDDOActorModelPubPl();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void initEquip();  // vtable slot 45
private:
    void pauseEquipSoftBody(bool isPause);
private:
    bool mSoftBodyPause;  // offset: 0x2f68
    bool mSoftBodyPauseOld;  // offset: 0x2f69
public:
    static MyDTI DTI;
};

inline void* uDDOActorModelPubPl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uDDOActorModelPubPl::uDDOActorModelPubPl() {
    this->mSoftBodyPause = false;
    this->mSoftBodyPauseOld = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uDDOActorModelPubPl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uDDOActorModelPubPl::DTI)->memAlloc(sz, align, ::uDDOActorModelPubPl::DTI.::MtDTI::getID());
}

inline void uDDOActorModelPubPl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDDOActorModelPubPl::DTI)->memFree(p_addr);
}
