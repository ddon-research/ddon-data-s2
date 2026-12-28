#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtOBB;
class MtObject;
class MtStream;

// Declarations
class rISC;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rISC : public cResource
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
    rISC();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    bool isClusterDisp(u32) const;
    void setClusterDisp(bool, u32);
    void setClusterDispAll(bool);
    u32 getClusterNum();
    void setClusterNum(u32);
protected:
    virtual ~rISC();
private:
    void init();
public:
    u32 mClusterDisp[16];  // offset: 0x70
    u32 mIscID;  // offset: 0xb0
    u32 mJoint;  // offset: 0xb4
    bool mEnableBack;  // offset: 0xb8
    MtOBB mCam;  // offset: 0xc0
    MtMatrix mJointInvMat;  // offset: 0x110
    static MyDTI DTI;
protected:
    static const u32 DATA_VERSION = 1;
};

inline void* rISC::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rISC::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rISC::DTI);
}

inline void rISC::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rISC::DTI)->memFree(p_addr);
}
