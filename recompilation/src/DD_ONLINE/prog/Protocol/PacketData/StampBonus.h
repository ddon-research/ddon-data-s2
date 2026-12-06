#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataStampBonus;
class CDataStampBonusDaily;
class CDataStampBonusTotal;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataStampBonus : public CPacketDataBase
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
    explicit CDataStampBonus();
    explicit CDataStampBonus(u32, u32);
public:
    u32 m_unBonusType;  // offset: 0x8
    u32 m_unBonusValue;  // offset: 0xc
    static MyDTI DTI;
};

class CDataStampBonusDaily : public CPacketDataBase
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
    explicit CDataStampBonusDaily();
    explicit CDataStampBonusDaily(const MtTypedArray<CDataStampBonus>&, u16, u8);
public:
    MtTypedArray<CDataStampBonus> m_StampBonus;  // offset: 0x8
    u16 m_usStampNum;  // offset: 0x28
    u8 m_ucRecieveState;  // offset: 0x2a
    static MyDTI DTI;
};

class CDataStampBonusTotal : public CPacketDataBase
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
    explicit CDataStampBonusTotal();
    explicit CDataStampBonusTotal(const MtTypedArray<CDataStampBonus>&, u16, u8);
public:
    MtTypedArray<CDataStampBonus> m_StampBonus;  // offset: 0x8
    u16 m_usStampNum;  // offset: 0x28
    u8 m_ucRecieveState;  // offset: 0x2a
    static MyDTI DTI;
};

inline void* CDataStampBonus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStampBonus::CDataStampBonus() {
    this->m_unBonusType = 0;
    this->m_unBonusValue = 0;
}

inline void* CDataStampBonusDaily::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStampBonusDaily::CDataStampBonusDaily() {
    this->m_usStampNum = 0;
    this->m_ucRecieveState = 0;
}

inline void* CDataStampBonusTotal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStampBonusTotal::CDataStampBonusTotal() {
    this->m_usStampNum = 0;
    this->m_ucRecieveState = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataStampBonus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataStampBonus::DTI);
}

inline MtAllocator* CDataStampBonusDaily::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataStampBonusDaily::DTI);
}

inline MtAllocator* CDataStampBonusTotal::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataStampBonusTotal::DTI);
}

template <> inline int nPacket::Read<CDataStampBonus>(CPacket& packet, CDataStampBonus& d) {
    if (::nPacket::Read(packet, d.m_unBonusType) != 0) {
        return ::nPacket::Read(packet, d.m_unBonusValue) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataStampBonusDaily>(CPacket& packet, CDataStampBonusDaily& d) {
    if (::nPacket::Read(packet, d.m_StampBonus) != 0) {
        if (::nPacket::Read(packet, d.m_usStampNum) != 0) {
            return ::nPacket::Read(packet, d.m_ucRecieveState) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataStampBonusTotal>(CPacket& packet, CDataStampBonusTotal& d) {
    if (::nPacket::Read(packet, d.m_StampBonus) != 0) {
        if (::nPacket::Read(packet, d.m_usStampNum) != 0) {
            return ::nPacket::Read(packet, d.m_ucRecieveState) != 0;
        }
    }
    return 0;
}
