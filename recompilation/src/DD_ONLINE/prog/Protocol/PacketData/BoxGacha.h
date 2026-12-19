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
class CDataBoxGachaInfo;
class CDataBoxGachaItemInfo;
class CDataBoxGachaSettlementInfo;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using f64 = double;
using s64 = __int64_t;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataBoxGachaItemInfo : public CPacketDataBase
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
    explicit CDataBoxGachaItemInfo();
    explicit CDataBoxGachaItemInfo(u32, u32, u32, u32, u32, f64, u16);
public:
    u32 m_unItemId;  // offset: 0x8
    u32 m_unItemNum;  // offset: 0xc
    u32 m_unItemStock;  // offset: 0x10
    u32 m_unRank;  // offset: 0x14
    u32 m_unEffect;  // offset: 0x18
    f64 m_dProbability;  // offset: 0x20
    u16 m_usDrawNum;  // offset: 0x28
    static MyDTI DTI;
};

class CDataBoxGachaSettlementInfo : public CPacketDataBase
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
    explicit CDataBoxGachaSettlementInfo();
    explicit CDataBoxGachaSettlementInfo(u32, u32, u32, u32, u8, u8, u32, u32, u32, u32);
public:
    u32 m_unDrawId;  // offset: 0x8
    u32 m_unId;  // offset: 0xc
    u32 m_unPrice;  // offset: 0x10
    u32 m_unBasePrice;  // offset: 0x14
    u8 m_ucDrawNum;  // offset: 0x18
    u8 m_ucBonusNum;  // offset: 0x19
    u32 m_unPurchaseNum;  // offset: 0x1c
    u32 m_unPurchaseMaxNum;  // offset: 0x20
    u32 m_unSpecialPriceNum;  // offset: 0x24
    u32 m_unSpecialPriceMaxNum;  // offset: 0x28
    static MyDTI DTI;
};

class CDataBoxGachaInfo : public CPacketDataBase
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
    explicit CDataBoxGachaInfo();
    explicit CDataBoxGachaInfo(u32, s64, s64, const char*, const char*, const char*, u8, const char*, const char*, const char*, const MtTypedArray<CDataBoxGachaSettlementInfo>&, const MtTypedArray<CDataBoxGachaItemInfo>&);
public:
    u32 m_unId;  // offset: 0x8
    s64 m_llBegin;  // offset: 0x10
    s64 m_llEnd;  // offset: 0x18
    MtString m_wstrName;  // offset: 0x20
    MtString m_wstrDescription;  // offset: 0x28
    MtString m_wstrDetail;  // offset: 0x30
    u8 m_ucWeightDispType;  // offset: 0x38
    MtString m_wstrFreeSpaceText;  // offset: 0x40
    MtString m_wstrListAddr;  // offset: 0x48
    MtString m_wstrImageAddr;  // offset: 0x50
    MtTypedArray<CDataBoxGachaSettlementInfo> m_SettlementList;  // offset: 0x58
    MtTypedArray<CDataBoxGachaItemInfo> m_BoxGachaSets;  // offset: 0x78
    static MyDTI DTI;
};

inline void* CDataBoxGachaInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataBoxGachaInfo::CDataBoxGachaInfo() {
    this->m_unId = 0;
    this->m_ucWeightDispType = 0;
    this->m_llEnd = 0;
    this->m_llBegin = 0;
}

inline void* CDataBoxGachaItemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataBoxGachaItemInfo::CDataBoxGachaItemInfo() {
    this->m_dProbability = 0.0;
    this->m_usDrawNum = 0;
    this->m_unEffect = 0;
    this->m_unItemStock = 0;
    this->m_unRank = 0;
    this->m_unItemId = 0;
    this->m_unItemNum = 0;
}

inline void* CDataBoxGachaSettlementInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataBoxGachaSettlementInfo::CDataBoxGachaSettlementInfo() {
    this->m_ucDrawNum = 0;
    this->m_ucBonusNum = 0;
    this->m_unPrice = 0;
    this->m_unBasePrice = 0;
    this->m_unDrawId = 0;
    this->m_unId = 0;
    this->m_unSpecialPriceNum = 0;
    this->m_unSpecialPriceMaxNum = 0;
    this->m_unPurchaseNum = 0;
    this->m_unPurchaseMaxNum = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataBoxGachaInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataBoxGachaInfo::DTI);
}

inline MtAllocator* CDataBoxGachaItemInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataBoxGachaItemInfo::DTI);
}

inline MtAllocator* CDataBoxGachaSettlementInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataBoxGachaSettlementInfo::DTI);
}

template <>
inline int nPacket::Read<CDataBoxGachaSettlementInfo>(CPacket& packet, CDataBoxGachaSettlementInfo& d) {
    if (::nPacket::Read(packet, d.m_unDrawId) != 0) {
        if (::nPacket::Read(packet, d.m_unId) != 0) {
            if (::nPacket::Read(packet, d.m_unPrice) != 0) {
                if (::nPacket::Read(packet, d.m_unBasePrice) != 0) {
                    if (::nPacket::Read(packet, d.m_ucDrawNum) != 0) {
                        if (::nPacket::Read(packet, d.m_ucBonusNum) != 0) {
                            if (::nPacket::Read(packet, d.m_unPurchaseNum) != 0) {
                                if (::nPacket::Read(packet, d.m_unPurchaseMaxNum) != 0) {
                                    if (::nPacket::Read(packet, d.m_unSpecialPriceNum) != 0) {
                                        return ::nPacket::Read(packet, d.m_unSpecialPriceMaxNum) != 0;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataBoxGachaItemInfo>(CPacket& packet, CDataBoxGachaItemInfo& d) {
    if (::nPacket::Read(packet, d.m_unItemId) != 0) {
        if (::nPacket::Read(packet, d.m_unItemNum) != 0) {
            if (::nPacket::Read(packet, d.m_unItemStock) != 0) {
                if (::nPacket::Read(packet, d.m_unRank) != 0) {
                    if (::nPacket::Read(packet, d.m_unEffect) != 0) {
                        if (::nPacket::Read(packet, d.m_dProbability) != 0) {
                            return ::nPacket::Read(packet, d.m_usDrawNum) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataBoxGachaInfo>(CPacket& packet, CDataBoxGachaInfo& d) {
    if (::nPacket::Read(packet, d.m_unId) != 0) {
        if (::nPacket::Read(packet, d.m_llBegin) != 0) {
            if (::nPacket::Read(packet, d.m_llEnd) != 0) {
                if (::nPacket::Read(packet, d.m_wstrName) != 0) {
                    if (::nPacket::Read(packet, d.m_wstrDescription) != 0) {
                        if (::nPacket::Read(packet, d.m_wstrDetail) != 0) {
                            if (::nPacket::Read(packet, d.m_ucWeightDispType) != 0) {
                                if (::nPacket::Read(packet, d.m_wstrFreeSpaceText) != 0) {
                                    if (::nPacket::Read(packet, d.m_wstrListAddr) != 0) {
                                        if (::nPacket::Read(packet, d.m_wstrImageAddr) != 0) {
                                            if (::nPacket::Read(packet, d.m_SettlementList) != 0) {
                                                return ::nPacket::Read(packet, d.m_BoxGachaSets) != 0;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
