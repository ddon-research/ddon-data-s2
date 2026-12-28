#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cUnit.h"
#include "nDraw.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cDraw;
class rGraphPatch;

// Declarations
class uGraphPatch;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGraphPatch : public cUnit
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
    uGraphPatch();
    virtual ~uGraphPatch();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* p_draw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
    rGraphPatch* getResource() const;
    nDraw::PASS_TYPE getPass() const;
    void setPass(nDraw::PASS_TYPE pass);
    u32 getPriority() const;
    void setPriority(u32 pri);
protected:
    rGraphPatch* mpResource;  // offset: 0x48
    u32 mPass;  // offset: 0x50
    u32 mPriority;  // offset: 0x54
public:
    static MyDTI DTI;
};

inline void* uGraphPatch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline nDraw::PASS_TYPE uGraphPatch::getPass() const {
    return static_cast<nDraw::PASS_TYPE>(mPass);
}

inline void uGraphPatch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGraphPatch::DTI)->memFree(p_addr);
}
