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
class CDataCommonString;
class CDataCommonU16;
class CDataCommonU32;
class CDataCommonU64;
class CDataCommonU8;
class CDataQuestId;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class CDataCommonString : public CPacketDataBase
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
    explicit CDataCommonString();
    explicit CDataCommonString(const char*);
public:
    MtString m_wstrValue;  // offset: 0x8
    static MyDTI DTI;
};

class CDataCommonU16 : public CPacketDataBase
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
    explicit CDataCommonU16();
    explicit CDataCommonU16(u16);
public:
    u16 m_usvalue;  // offset: 0x8
    static MyDTI DTI;
};

class CDataCommonU32 : public CPacketDataBase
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
    explicit CDataCommonU32();
    explicit CDataCommonU32(u32 in_value);
public:
    u32 m_unvalue;  // offset: 0x8
    static MyDTI DTI;
};

class CDataCommonU64 : public CPacketDataBase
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
    explicit CDataCommonU64();
    explicit CDataCommonU64(u64);
public:
    u64 m_ullvalue;  // offset: 0x8
    static MyDTI DTI;
};

class CDataCommonU8 : public CPacketDataBase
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
    explicit CDataCommonU8();
    explicit CDataCommonU8(u8 in_value);
public:
    u8 m_ucvalue;  // offset: 0x8
    static MyDTI DTI;
};

class CDataQuestId : public CPacketDataBase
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
    explicit CDataQuestId();
    explicit CDataQuestId(u32);
public:
    u32 m_unQuestId;  // offset: 0x8
    static MyDTI DTI;
};

inline void* CDataCommonString::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCommonString::CDataCommonString() {
}

inline void* CDataCommonU16::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCommonU16::CDataCommonU16() {
    this->m_usvalue = 0;
}

inline void* CDataCommonU32::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCommonU32::CDataCommonU32() {
    this->m_unvalue = 0;
}

inline void* CDataCommonU64::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCommonU64::CDataCommonU64() {
    this->m_ullvalue = 0;
}

inline void* CDataCommonU8::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCommonU8::CDataCommonU8() {
    this->m_ucvalue = 0;
}

inline void* CDataQuestId::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestId::CDataQuestId() {
    this->m_unQuestId = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataCommonU32::CDataCommonU32(u32 in_value) {
    m_unvalue = in_value;
}

inline CDataCommonU8::CDataCommonU8(u8 in_value) {
    m_ucvalue = in_value;
}

inline MtAllocator* CDataCommonString::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCommonString::DTI);
}

inline void* CDataCommonU16::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCommonU16::DTI)->memAlloc(sz, align, ::CDataCommonU16::DTI.::MtDTI::getID());
}

inline void CDataCommonU16::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCommonU16::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCommonU32::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCommonU32::DTI);
}

inline void* CDataCommonU64::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCommonU64::DTI)->memAlloc(sz, align, ::CDataCommonU64::DTI.::MtDTI::getID());
}

inline void CDataCommonU64::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCommonU64::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCommonU8::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCommonU8::DTI);
}

inline MtAllocator* CDataQuestId::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestId::DTI);
}

template <> inline int nPacket::Read<CDataCommonU32>(CPacket& packet, CDataCommonU32& d) {
    return ::nPacket::Read(packet, d.m_unvalue) != 0;
}

template <> inline int nPacket::Write<CDataCommonU8>(CPacket& packet, const CDataCommonU8& d) {
    if (::nPacket::Write(packet, d.m_ucvalue) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataCommonU8>(CPacket& packet, CDataCommonU8& d) {
    return ::nPacket::Read(packet, d.m_ucvalue) != 0;
}

template <> inline int nPacket::Read<CDataCommonString>(CPacket& packet, CDataCommonString& d) {
    return ::nPacket::Read(packet, d.m_wstrValue) != 0;
}

template <> inline int nPacket::Read<CDataQuestId>(CPacket& packet, CDataQuestId& d) {
    return ::nPacket::Read(packet, d.m_unQuestId) != 0;
}

template <> inline int nPacket::Write<CDataCommonU8>(CPacket& packet, const MtTypedArray<CDataCommonU8>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataCommonU8& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}
