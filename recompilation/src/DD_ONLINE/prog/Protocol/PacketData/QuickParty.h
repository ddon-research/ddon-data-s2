#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataQuickPartyMatching;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u32 = unsigned int;

class CDataQuickPartyMatching : public CPacketDataBase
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
    explicit CDataQuickPartyMatching();
    explicit CDataQuickPartyMatching(u32, u32, b8, b8, b8);
public:
    u32 m_unParam1;  // offset: 0x8
    u32 m_unParam2;  // offset: 0xc
    b8 m_bIsJobBalance;  // offset: 0x10
    b8 m_bIsLevelBalance;  // offset: 0x11
    b8 m_bIsLeader;  // offset: 0x12
    static MyDTI DTI;
};

inline void* CDataQuickPartyMatching::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuickPartyMatching::CDataQuickPartyMatching() {
    this->m_bIsLeader = false;
    this->m_bIsJobBalance = false;
    this->m_bIsLevelBalance = false;
    this->m_unParam1 = 0;
    this->m_unParam2 = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataQuickPartyMatching::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuickPartyMatching::DTI);
}

inline void* CDataQuickPartyMatching::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuickPartyMatching::DTI)->memAlloc(sz, align, ::CDataQuickPartyMatching::DTI.::MtDTI::getID());
}

template <> inline int nPacket::Write<CDataQuickPartyMatching>(CPacket& packet, const CDataQuickPartyMatching& d) {
    if (::nPacket::Write(packet, d.m_unParam1) != 0) {
        if (::nPacket::Write(packet, d.m_unParam2) != 0) {
            if (::nPacket::Write(packet, d.m_bIsJobBalance) != 0) {
                if (::nPacket::Write(packet, d.m_bIsLevelBalance) != 0) {
                    if (::nPacket::Write(packet, d.m_bIsLeader) != 0) {
                        *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
