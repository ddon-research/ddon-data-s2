#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataScreenShotCategory;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class CDataScreenShotCategory : public CPacketDataBase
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
    explicit CDataScreenShotCategory();
    explicit CDataScreenShotCategory(u32, const char*);
public:
    u32 m_unId;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    static MyDTI DTI;
};

inline void* CDataScreenShotCategory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataScreenShotCategory::CDataScreenShotCategory() : m_unId(0u) {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataScreenShotCategory::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataScreenShotCategory::DTI);
}

template <> inline int nPacket::Read<CDataScreenShotCategory>(CPacket& packet, CDataScreenShotCategory& d) {
    if (::nPacket::Read(packet, d.m_unId) != 0) {
        return ::nPacket::Read(packet, d.m_wstrName) != 0;
    }
    return 0;
}
