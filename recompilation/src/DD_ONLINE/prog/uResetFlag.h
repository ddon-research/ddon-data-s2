#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;

// Declarations
class uResetFlag;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uResetFlag : public cUnit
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
    uResetFlag();
    virtual ~uResetFlag();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    bool getResetSoftBody();
    bool getPauseSoftBody();
    bool getGrassWind();
    f32 getSoftBodyLength();
    f32 getJointExLength();
private:
    bool mResetSoftBody;  // offset: 0x48
    bool mPauseSoftBody;  // offset: 0x49
    bool mGrassWind;  // offset: 0x4a
    f32 mSoftBodyLength;  // offset: 0x4c
    f32 mJointExLength;  // offset: 0x50
    bool mTreeHIGH_LOD;  // offset: 0x54
public:
    static MyDTI DTI;
};

inline void* uResetFlag::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uResetFlag::uResetFlag() {
    this->mResetSoftBody = false;
    this->mPauseSoftBody = false;
    this->mGrassWind = false;
    this->mSoftBodyLength = 1000.0f;
    this->mJointExLength = 2000.0f;
    this->mTreeHIGH_LOD = false;
}

inline f32 uResetFlag::getSoftBodyLength() {
    return this->mSoftBodyLength;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline bool uResetFlag::getGrassWind() {
    return this->mGrassWind;
}

inline bool uResetFlag::getPauseSoftBody() {
    return this->mPauseSoftBody;
}

inline bool uResetFlag::getResetSoftBody() {
    return this->mResetSoftBody;
}

inline void* uResetFlag::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uResetFlag::DTI)->memAlloc(sz, align, ::uResetFlag::DTI.::MtDTI::getID());
}

inline void uResetFlag::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uResetFlag::DTI)->memFree(p_addr);
}
