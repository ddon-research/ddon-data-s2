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
class cDraw;

// Declarations
class uResidingCallDraw;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uResidingCallDraw : public cUnit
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
    uResidingCallDraw();
    virtual ~uResidingCallDraw();
    void setLivingAdr(u32* pl);
    void setCallDraw(MtObject* object, void(*func)(MtObject*, cDraw*));
    virtual void draw(cDraw* pdraw);  // vtable slot 12
private:
    u32* mpLive;  // offset: 0x48
    MtObject* mpCallObject;  // offset: 0x50
    void(*mfCallDraw)(MtObject*, cDraw*);  // offset: 0x58
public:
    static MyDTI DTI;
};

inline void* uResidingCallDraw::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uResidingCallDraw::setCallDraw(MtObject* object, void(*func)(MtObject*, cDraw*)) {
    mpCallObject = object;
    mfCallDraw = func;
}

inline void uResidingCallDraw::setLivingAdr(u32* pl) {
    mpLive = pl;
}

inline MtAllocator* uResidingCallDraw::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uResidingCallDraw::DTI);
}

inline void uResidingCallDraw::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uResidingCallDraw::DTI)->memFree(p_addr);
}
