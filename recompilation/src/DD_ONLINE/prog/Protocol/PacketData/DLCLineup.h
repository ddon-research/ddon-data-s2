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
class CDataDLCLineupBought;
class CDataDLCLineupHistory;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using s64 = __int64_t;
using size_t = _Sizet;
using u32 = unsigned int;

class CDataDLCLineupBought : public CPacketDataBase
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
    explicit CDataDLCLineupBought();
    explicit CDataDLCLineupBought(const char*, u32, u32);
public:
    MtString m_wstrDLCLineupName;  // offset: 0x8
    u32 m_unDLCLineupId;  // offset: 0x10
    u32 m_unNum;  // offset: 0x14
    static MyDTI DTI;
};

class CDataDLCLineupHistory : public CPacketDataBase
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
    explicit CDataDLCLineupHistory();
    explicit CDataDLCLineupHistory(s64, const char*, const char*, const char*);
public:
    s64 m_llUsedDate;  // offset: 0x8
    MtString m_wstrDLCLineupName;  // offset: 0x10
    MtString m_wstrCharFirstName;  // offset: 0x18
    MtString m_wstrCharLastName;  // offset: 0x20
    static MyDTI DTI;
};

inline void* CDataDLCLineupBought::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDLCLineupBought::CDataDLCLineupBought() {
    this->m_unDLCLineupId = 0;
    this->m_unNum = 0;
}

inline void* CDataDLCLineupHistory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDLCLineupHistory::CDataDLCLineupHistory() {
    this->m_llUsedDate = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataDLCLineupBought::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDLCLineupBought::DTI);
}

inline MtAllocator* CDataDLCLineupHistory::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDLCLineupHistory::DTI);
}

template <> inline int nPacket::Read<CDataDLCLineupBought>(CPacket& packet, CDataDLCLineupBought& d) {
    if (::nPacket::Read(packet, d.m_wstrDLCLineupName) != 0) {
        if (::nPacket::Read(packet, d.m_unDLCLineupId) != 0) {
            return ::nPacket::Read(packet, d.m_unNum) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataDLCLineupHistory>(CPacket& packet, CDataDLCLineupHistory& d) {
    if (::nPacket::Read(packet, d.m_llUsedDate) != 0) {
        if (::nPacket::Read(packet, d.m_wstrDLCLineupName) != 0) {
            if (::nPacket::Read(packet, d.m_wstrCharFirstName) != 0) {
                return ::nPacket::Read(packet, d.m_wstrCharLastName) != 0;
            }
        }
    }
    return 0;
}
