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
class CDataGameServerListInfo;
class CDataGameTime;
class CDataURLInfo;
class CDataWeatherForecast;
class CDataWorldInfo;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataGameServerListInfo : public CPacketDataBase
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
    explicit CDataGameServerListInfo();
    explicit CDataGameServerListInfo(u16, const char*, const char*, const char*, u32, u32, u32, const char*, u16, b8);
public:
    u16 m_usId;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    MtString m_wstrBrief;  // offset: 0x18
    MtString m_wstrTrafficName;  // offset: 0x20
    u32 m_unTrafficLevel;  // offset: 0x28
    u32 m_unMaxLoginNum;  // offset: 0x2c
    u32 m_unLoginNum;  // offset: 0x30
    MtString m_wstrAddr;  // offset: 0x38
    u16 m_usPort;  // offset: 0x40
    b8 m_bIsHide;  // offset: 0x42
    static MyDTI DTI;
};

class CDataGameTime : public CPacketDataBase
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
    explicit CDataGameTime();
    explicit CDataGameTime(u8, u8, u8, u8, u8, u8, u8, u16);
public:
    u8 m_ucMoon;  // offset: 0x8
    u8 m_ucSec;  // offset: 0x9
    u8 m_ucMin;  // offset: 0xa
    u8 m_ucHour;  // offset: 0xb
    u8 m_ucMDay;  // offset: 0xc
    u8 m_ucMon;  // offset: 0xd
    u8 m_ucWDay;  // offset: 0xe
    u16 m_usYear;  // offset: 0x10
    static MyDTI DTI;
};

class CDataURLInfo : public CPacketDataBase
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
    explicit CDataURLInfo();
    explicit CDataURLInfo(u32, const char*);
public:
    u32 m_unType;  // offset: 0x8
    MtString m_wstrUrl;  // offset: 0x10
    static MyDTI DTI;
};

class CDataWeatherForecast : public CPacketDataBase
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
    explicit CDataWeatherForecast();
    explicit CDataWeatherForecast(u32);
public:
    u32 m_unWeather;  // offset: 0x8
    static MyDTI DTI;
};

class CDataWorldInfo : public CPacketDataBase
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
    explicit CDataWorldInfo();
    explicit CDataWorldInfo(u16, const char*, const char*, u8, u8, u32, u32, u32, u32, const char*, const char*, const char*, const char*, u8);
public:
    u16 m_usId;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    MtString m_wstrBrief;  // offset: 0x18
    u8 m_ucDragonType;  // offset: 0x20
    u8 m_ucSetType;  // offset: 0x21
    u32 m_unTemp0;  // offset: 0x24
    u32 m_unTemp1;  // offset: 0x28
    u32 m_unTemp2;  // offset: 0x2c
    u32 m_unTemp3;  // offset: 0x30
    MtString m_wstrTempStr0;  // offset: 0x38
    MtString m_wstrTempStr1;  // offset: 0x40
    MtString m_wstrTempStr2;  // offset: 0x48
    MtString m_wstrTempStr3;  // offset: 0x50
    u8 m_ucCycleContentsState;  // offset: 0x58
    static MyDTI DTI;
};

inline void* CDataGameServerListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGameServerListInfo::CDataGameServerListInfo() : m_usId(static_cast<u16>(0)) {
    this->m_usPort = 0;
    this->m_bIsHide = false;
    this->m_unLoginNum = 0;
    this->m_unTrafficLevel = 0;
    this->m_unMaxLoginNum = 0;
}

inline void* CDataGameTime::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGameTime::CDataGameTime() {
    this->m_usYear = 0;
    this->m_ucWDay = 0;
    this->m_ucMDay = 0;
    this->m_ucMon = 0;
    this->m_ucMoon = 0;
    this->m_ucSec = 0;
    this->m_ucMin = 0;
    this->m_ucHour = 0;
}

inline void* CDataURLInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataURLInfo::CDataURLInfo() : m_unType(0u) {
}

inline void* CDataWeatherForecast::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataWeatherForecast::CDataWeatherForecast() {
    this->m_unWeather = 0;
}

inline void* CDataWorldInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataWorldInfo::CDataWorldInfo() {
    this->m_usId = 0;
    this->m_ucDragonType = 0;
    this->m_ucSetType = 0;
    this->m_unTemp2 = 0;
    this->m_unTemp3 = 0;
    this->m_unTemp0 = 0;
    this->m_unTemp1 = 0;
    this->m_ucCycleContentsState = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataGameServerListInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGameServerListInfo::DTI);
}

inline MtAllocator* CDataGameTime::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGameTime::DTI);
}

inline void* CDataGameTime::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGameTime::DTI)->memAlloc(sz, align, ::CDataGameTime::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataURLInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataURLInfo::DTI);
}

inline MtAllocator* CDataWeatherForecast::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataWeatherForecast::DTI);
}

inline MtAllocator* CDataWorldInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataWorldInfo::DTI);
}

inline void* CDataWorldInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataWorldInfo::DTI)->memAlloc(sz, align, ::CDataWorldInfo::DTI.::MtDTI::getID());
}

template <>
inline int nPacket::Read<CDataGameServerListInfo>(CPacket& packet, CDataGameServerListInfo& d) {
    if (::nPacket::Read(packet, d.m_usId) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            if (::nPacket::Read(packet, d.m_wstrBrief) != 0) {
                if (::nPacket::Read(packet, d.m_wstrTrafficName) != 0) {
                    if (::nPacket::Read(packet, d.m_unTrafficLevel) != 0) {
                        if (::nPacket::Read(packet, d.m_unMaxLoginNum) != 0) {
                            if (::nPacket::Read(packet, d.m_unLoginNum) != 0) {
                                if (::nPacket::Read(packet, d.m_wstrAddr) != 0) {
                                    if (::nPacket::Read(packet, d.m_usPort) != 0) {
                                        return ::nPacket::Read(packet, d.m_bIsHide) != 0;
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

template <> inline int nPacket::Read<CDataURLInfo>(CPacket& packet, CDataURLInfo& d) {
    if (::nPacket::Read(packet, d.m_unType) != 0) {
        return ::nPacket::Read(packet, d.m_wstrUrl) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataWorldInfo>(CPacket& packet, const CDataWorldInfo& d) {
    if (::nPacket::Write(packet, d.m_usId) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrBrief) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucDragonType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucSetType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unTemp0) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unTemp1) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unTemp2) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unTemp3) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrTempStr0) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrTempStr1) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrTempStr2) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrTempStr3) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucCycleContentsState) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataWorldInfo>(CPacket& packet, CDataWorldInfo& d) {
    if (::nPacket::Read(packet, d.m_usId) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            if (::nPacket::Read(packet, d.m_wstrBrief) != 0) {
                if (::nPacket::Read(packet, d.m_ucDragonType) != 0) {
                    if (::nPacket::Read(packet, d.m_ucSetType) != 0) {
                        if (::nPacket::Read(packet, d.m_unTemp0) != 0) {
                            if (::nPacket::Read(packet, d.m_unTemp1) != 0) {
                                if (::nPacket::Read(packet, d.m_unTemp2) != 0) {
                                    if (::nPacket::Read(packet, d.m_unTemp3) != 0) {
                                        if (::nPacket::Read(packet, d.m_wstrTempStr0) != 0) {
                                            if (::nPacket::Read(packet, d.m_wstrTempStr1) != 0) {
                                                if (::nPacket::Read(packet, d.m_wstrTempStr2) != 0) {
                                                    if (::nPacket::Read(packet, d.m_wstrTempStr3) != 0) {
                                                        return ::nPacket::Read(packet, d.m_ucCycleContentsState) != 0;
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
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataGameTime>(CPacket& packet, CDataGameTime& d) {
    if (::nPacket::Read(packet, d.m_ucMoon) != 0) {
        if (::nPacket::Read(packet, d.m_ucSec) != 0) {
            if (::nPacket::Read(packet, d.m_ucMin) != 0) {
                if (::nPacket::Read(packet, d.m_ucHour) != 0) {
                    if (::nPacket::Read(packet, d.m_ucMDay) != 0) {
                        if (::nPacket::Read(packet, d.m_ucMon) != 0) {
                            if (::nPacket::Read(packet, d.m_ucWDay) != 0) {
                                return ::nPacket::Read(packet, d.m_usYear) != 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataWeatherForecast>(CPacket& packet, CDataWeatherForecast& d) {
    return ::nPacket::Read(packet, d.m_unWeather) != 0;
}
