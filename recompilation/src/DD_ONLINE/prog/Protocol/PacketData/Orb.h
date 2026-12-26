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
class CDataOrbGainStatus;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class CDataOrbGainStatus : public CPacketDataBase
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
    explicit CDataOrbGainStatus();
    explicit CDataOrbGainStatus(u32, u32, u32, u32, u32, u32);
public:
    u32 m_unGainHp;  // offset: 0x8
    u32 m_unGainStamina;  // offset: 0xc
    u32 m_unGainAttack;  // offset: 0x10
    u32 m_unGainDefense;  // offset: 0x14
    u32 m_unGainMagicAttack;  // offset: 0x18
    u32 m_unGainMagicDefense;  // offset: 0x1c
    static MyDTI DTI;
};

inline void* CDataOrbGainStatus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOrbGainStatus::CDataOrbGainStatus() {
    this->m_unGainMagicAttack = 0;
    this->m_unGainMagicDefense = 0;
    this->m_unGainAttack = 0;
    this->m_unGainDefense = 0;
    this->m_unGainHp = 0;
    this->m_unGainStamina = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline void* CDataOrbGainStatus::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataOrbGainStatus::DTI)->memAlloc(sz, align, ::CDataOrbGainStatus::DTI.::MtDTI::getID());
}

inline void CDataOrbGainStatus::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataOrbGainStatus::DTI)->memFree(p_addr);
}
