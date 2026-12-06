#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataUIListCommand;
class CDataUIListElement;
class CDataUIListElementChild;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class CDataUIListCommand : public CPacketDataBase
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
    explicit CDataUIListCommand();
    explicit CDataUIListCommand(u32, u32);
public:
    u32 m_unCommand;  // offset: 0x8
    u32 m_unCommandResult;  // offset: 0xc
    static MyDTI DTI;
};

class CDataUIListElementChild : public CPacketDataBase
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
    explicit CDataUIListElementChild();
    explicit CDataUIListElementChild(u32, const char*);
public:
    u32 m_unArgNum1;  // offset: 0x8
    MtString m_wstrText1;  // offset: 0x10
    static MyDTI DTI;
};

class CDataUIListElement : public CPacketDataBase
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
    explicit CDataUIListElement();
    explicit CDataUIListElement(const char*, const char*, u32, u32, u32, u64, const MtTypedArray<CDataUIListElementChild>&);
public:
    MtString m_wstrText1;  // offset: 0x8
    MtString m_wstrText2;  // offset: 0x10
    u32 m_unArgNum1;  // offset: 0x18
    u32 m_unArgNum2;  // offset: 0x1c
    u32 m_unArgNum3;  // offset: 0x20
    u64 m_ullTime;  // offset: 0x28
    MtTypedArray<CDataUIListElementChild> m_List;  // offset: 0x30
    static MyDTI DTI;
};

inline void* CDataUIListCommand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataUIListCommand::CDataUIListCommand() {
    this->m_unCommand = 0;
    this->m_unCommandResult = 0;
}

inline void* CDataUIListElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataUIListElement::CDataUIListElement() {
    this->m_ullTime = 0;
    this->m_unArgNum3 = 0;
    this->m_unArgNum1 = 0;
    this->m_unArgNum2 = 0;
}

inline void* CDataUIListElementChild::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataUIListElementChild::CDataUIListElementChild() : m_unArgNum1(0u) {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataUIListCommand::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUIListCommand::DTI);
}

inline MtAllocator* CDataUIListElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUIListElement::DTI);
}

inline MtAllocator* CDataUIListElementChild::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUIListElementChild::DTI);
}

template <> inline int nPacket::Read<CDataUIListCommand>(CPacket& packet, CDataUIListCommand& d) {
    if (::nPacket::Read(packet, d.m_unCommand) != 0) {
        return ::nPacket::Read(packet, d.m_unCommandResult) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataUIListElementChild>(CPacket& packet, CDataUIListElementChild& d) {
    if (::nPacket::Read(packet, d.m_unArgNum1) != 0) {
        return ::nPacket::Read(packet, d.m_wstrText1) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataUIListElement>(CPacket& packet, CDataUIListElement& d) {
    if (::nPacket::Read(packet, d.m_wstrText1) != 0) {
        if (::nPacket::Read(packet, d.m_wstrText2) != 0) {
            if (::nPacket::Read(packet, d.m_unArgNum1) != 0) {
                if (::nPacket::Read(packet, d.m_unArgNum2) != 0) {
                    if (::nPacket::Read(packet, d.m_unArgNum3) != 0) {
                        if (::nPacket::Read(packet, d.m_ullTime) != 0) {
                            return ::nPacket::Read(packet, d.m_List) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
