#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpComponent.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class uDDOModel;
class uWeapon;

// Declarations
class cpFsmItem;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cpFsmItem : public cpComponent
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
    cpFsmItem();
    virtual ~cpFsmItem();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void updatePtr();  // vtable slot 9
    void after();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setFsmItem(uWeapon* pFsmItem);
    uWeapon* getFsmItem();
    void setFsmItem(u16 item);
    void setItemMyRoom(u16 item);
    void setItemMotion(u16 motion);
    void setDispItem(bool disp);
    void killAllEquip();
    void killFsmItem();
protected:
    uDDOModel* mpModel;  // offset: 0x50
    uDDOModel* mpItem;  // offset: 0x58
    u16 mHaveItem;  // offset: 0x60
public:
    static MyDTI DTI;
};

inline void* cpFsmItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "uDDOModel.h"
#include "uWeapon.h"

inline void cpFsmItem::killFsmItem() {
    if (mpItem != nullptr) {
        mpItem->kill();
        mpItem = nullptr;
    }
}

inline void cpFsmItem::setFsmItem(uWeapon* pFsmItem) {
    if (mpItem != nullptr) {
        mpItem->kill();
        mpItem = nullptr;
    }
    if (pFsmItem != nullptr) {
        mpItem = pFsmItem;
    }
}

inline MtAllocator* cpFsmItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpFsmItem::DTI);
}

inline void cpFsmItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpFsmItem::DTI)->memFree(p_addr);
}
