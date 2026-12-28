#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtDTI.h"
#include "uGUIItemBaggageEx.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class uGUIItemBase01;

// Declarations
class uGUIStorageEx;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIStorageEx : public uGUIItemBaggageEx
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
    uGUIStorageEx();
    uGUIStorageEx(const uGUIItemBaggageEx::START_STORAGE_DATA* pStorage);
    uGUIStorageEx(nItem::E_STORAGE_TYPE type);
    virtual ~uGUIStorageEx();
protected:
    virtual bool isUseBaggage();  // vtable slot 195
private:
    virtual uGUIItemBase01* createShareUnit();  // vtable slot 192
    virtual void createStorageListCore(nItem::E_STORAGE_TYPE exclusionStorage);  // vtable slot 196
public:
    static MyDTI DTI;
};

inline void* uGUIStorageEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIStorageEx::uGUIStorageEx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline uGUIStorageEx::uGUIStorageEx(nItem::E_STORAGE_TYPE type) : uGUIItemBaggageEx(type) {
}

inline MtAllocator* uGUIStorageEx::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIStorageEx::DTI);
}

inline void uGUIStorageEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIStorageEx::DTI)->memFree(p_addr);
}
