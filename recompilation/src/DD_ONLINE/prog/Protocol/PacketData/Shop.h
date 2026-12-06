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
class CDataGoodsParam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class CDataGoodsParam : public CPacketDataBase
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
    explicit CDataGoodsParam();
    explicit CDataGoodsParam(u32, u32, u32, u32, u32, u32);
public:
    u32 m_unIndex;  // offset: 0x8
    u32 m_unPrice;  // offset: 0xc
    u32 m_unStock;  // offset: 0x10
    u32 m_unMaxStock;  // offset: 0x14
    u32 m_unRequireFavorite;  // offset: 0x18
    u32 m_unItemID;  // offset: 0x1c
    static MyDTI DTI;
};

inline void* CDataGoodsParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGoodsParam::CDataGoodsParam() {
    this->m_unRequireFavorite = 0;
    this->m_unItemID = 0;
    this->m_unStock = 0;
    this->m_unMaxStock = 0;
    this->m_unIndex = 0;
    this->m_unPrice = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataGoodsParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGoodsParam::DTI);
}

template <> inline int nPacket::Read<CDataGoodsParam>(CPacket& packet, CDataGoodsParam& d) {
    if (::nPacket::Read(packet, d.m_unIndex) != 0) {
        if (::nPacket::Read(packet, d.m_unPrice) != 0) {
            if (::nPacket::Read(packet, d.m_unStock) != 0) {
                if (::nPacket::Read(packet, d.m_unMaxStock) != 0) {
                    if (::nPacket::Read(packet, d.m_unRequireFavorite) != 0) {
                        return ::nPacket::Read(packet, d.m_unItemID) != 0;
                    }
                }
            }
        }
    }
    return 0;
}
