#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cDDMaterialCtrl.h"
#include "uScrModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector4;
class cDDMaterialCtrl;
class rModel;

// Declarations
class uScrBaseModelDayNight;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uScrBaseModelDayNight : public uScrBaseModel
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
    uScrBaseModelDayNight();
    virtual ~uScrBaseModelDayNight();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void setModel(rModel* pmod);  // vtable slot 29
    cDDMaterialCtrl* getMaterialCtrl();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setMaterialMode(u32 mode);
    u32 getMaterialMode();
private:
    cDDMaterialCtrl mMatCtrl;  // offset: 0x11f0
    MtVector4 mNightColor;  // offset: 0x24a0
public:
    static MyDTI DTI;
};

inline void* uScrBaseModelDayNight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* uScrBaseModelDayNight::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uScrBaseModelDayNight::DTI);
}

inline void* uScrBaseModelDayNight::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uScrBaseModelDayNight::DTI.::MtDTI::getID());
}

inline uScrBaseModelDayNight::uScrBaseModelDayNight() {
    mNightColor = MtVector4::Zero;
}

inline void uScrBaseModelDayNight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uScrBaseModelDayNight::DTI)->memFree(p_addr);
}
