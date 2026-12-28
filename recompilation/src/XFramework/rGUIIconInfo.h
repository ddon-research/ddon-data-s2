#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cResource.h"

#include <string.h>
#include "nGUI.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtStream;
namespace nGUI { struct ICON_INFO; }

// Declarations
class rGUIIconInfo;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rGUIIconInfo : public cResource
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
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    rGUIIconInfo();
    virtual ~rGUIIconInfo();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
    const nGUI::ICON_INFO* getIconInfo();
    bool createIconInfo(nGUI::ICON_INFO* * ppIconInfo, MT_CHAR* * ppNameBuffer, MtAllocator* pAllocator);
protected:
    void* memAlloc(u32 sz);
    void memFree(void* p_addr);
protected:
    u32 mVersion;  // offset: 0x70
    nGUI::ICON_INFO* mpIconInfo;  // offset: 0x78
    MT_CHAR* mpNameBuffer;  // offset: 0x80
public:
    static MyDTI DTI;
    static const u32 VERSION = 65536;
};

inline void* rGUIIconInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rGUIIconInfo::rGUIIconInfo() {
    this->::cResource::mAttr = 16;
    this->mVersion = 0x10000;
    this->mpNameBuffer = nullptr;
    this->mpIconInfo = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void rGUIIconInfo::memFree(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rGUIIconInfo::DTI)->memFree(p_addr);
}

inline void* rGUIIconInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rGUIIconInfo::DTI)->memAlloc(sz, align, ::rGUIIconInfo::DTI.::MtDTI::mID);
}

inline void rGUIIconInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rGUIIconInfo::DTI)->memFree(p_addr);
}
