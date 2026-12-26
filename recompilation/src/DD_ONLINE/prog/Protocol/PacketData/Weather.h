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
class CDataGameTimeBaseInfo;
class CDataMoonSchedule;
class CDataSetConditionMoon;
class CDataSetConditionTime;
class CDataSetConditionWeather;
class CDataWeatherLoop;
class CDataWeatherSchedule;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using s64 = __int64_t;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataGameTimeBaseInfo : public CPacketDataBase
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
    explicit CDataGameTimeBaseInfo();
    explicit CDataGameTimeBaseInfo(u32, u32, u32, u32, u32, u32, s64, s64, u32, u32);
public:
    u32 m_unGameTimeOneDayMin;  // offset: 0x8
    u32 m_unGameTimeYearMonth;  // offset: 0xc
    u32 m_unGameTimeMonthDay;  // offset: 0x10
    u32 m_unGameTimeDayHour;  // offset: 0x14
    u32 m_unGameTimeWeekDay;  // offset: 0x18
    u32 m_unGameTimeMoonAge;  // offset: 0x1c
    s64 m_llOriginalRealTimeSec;  // offset: 0x20
    s64 m_llOriginalGameTimeSec;  // offset: 0x28
    u32 m_unOriginalWeek;  // offset: 0x30
    u32 m_unOriginalMoonAge;  // offset: 0x34
    static MyDTI DTI;
};

class CDataMoonSchedule : public CPacketDataBase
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
    explicit CDataMoonSchedule();
    explicit CDataMoonSchedule(u8, s64, s64);
public:
    u8 m_ucMoonAge;  // offset: 0x8
    s64 m_llBeginTimeSec;  // offset: 0x10
    s64 m_llEndTimeSec;  // offset: 0x18
    static MyDTI DTI;
};

class CDataSetConditionMoon : public CPacketDataBase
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
    explicit CDataSetConditionMoon();
    explicit CDataSetConditionMoon(u32, u32);
public:
    u32 m_unConditionID;  // offset: 0x8
    u32 m_unMoonTypeID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataSetConditionTime : public CPacketDataBase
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
    explicit CDataSetConditionTime();
    explicit CDataSetConditionTime(u32, u8, u8);
public:
    u32 m_unID;  // offset: 0x8
    u8 m_ucStart;  // offset: 0xc
    u8 m_ucEnd;  // offset: 0xd
    static MyDTI DTI;
};

class CDataSetConditionWeather : public CPacketDataBase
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
    explicit CDataSetConditionWeather();
    explicit CDataSetConditionWeather(u32, u32);
public:
    u32 m_unConditionID;  // offset: 0x8
    u32 m_unWeatherTypeID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataWeatherLoop : public CPacketDataBase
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
    explicit CDataWeatherLoop();
    explicit CDataWeatherLoop(u8, u32);
public:
    u8 m_ucWeatherId;  // offset: 0x8
    u32 m_unTimeSec;  // offset: 0xc
    static MyDTI DTI;
};

class CDataWeatherSchedule : public CPacketDataBase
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
    explicit CDataWeatherSchedule();
    explicit CDataWeatherSchedule(u8, s64, s64);
public:
    u8 m_ucWeatherId;  // offset: 0x8
    s64 m_llBeginTimeSec;  // offset: 0x10
    s64 m_llEndTimeSec;  // offset: 0x18
    static MyDTI DTI;
};

inline void* CDataGameTimeBaseInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGameTimeBaseInfo::CDataGameTimeBaseInfo() {
    this->m_unOriginalWeek = 0;
    this->m_unOriginalMoonAge = 0;
    this->m_llOriginalGameTimeSec = 0;
    this->m_llOriginalRealTimeSec = 0;
    this->m_unGameTimeWeekDay = 0;
    this->m_unGameTimeMoonAge = 0;
    this->m_unGameTimeMonthDay = 0;
    this->m_unGameTimeDayHour = 0;
    this->m_unGameTimeOneDayMin = 0;
    this->m_unGameTimeYearMonth = 0;
}

inline void* CDataMoonSchedule::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMoonSchedule::CDataMoonSchedule() {
    this->m_ucMoonAge = 0;
    this->m_llEndTimeSec = 0;
    this->m_llBeginTimeSec = 0;
}

inline void* CDataSetConditionMoon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetConditionMoon::CDataSetConditionMoon() {
    this->m_unConditionID = 0;
    this->m_unMoonTypeID = 0;
}

inline void* CDataSetConditionTime::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetConditionTime::CDataSetConditionTime() {
    this->m_unID = 0;
    this->m_ucStart = 0;
    this->m_ucEnd = 0;
}

inline void* CDataSetConditionWeather::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetConditionWeather::CDataSetConditionWeather() {
    this->m_unConditionID = 0;
    this->m_unWeatherTypeID = 0;
}

inline void* CDataWeatherLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataWeatherLoop::CDataWeatherLoop() {
    this->m_ucWeatherId = 0;
    this->m_unTimeSec = 0;
}

inline void* CDataWeatherSchedule::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataWeatherSchedule::CDataWeatherSchedule() {
    this->m_ucWeatherId = 0;
    this->m_llEndTimeSec = 0;
    this->m_llBeginTimeSec = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataGameTimeBaseInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGameTimeBaseInfo::DTI);
}

inline void* CDataGameTimeBaseInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGameTimeBaseInfo::DTI)->memAlloc(sz, align, ::CDataGameTimeBaseInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataMoonSchedule::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMoonSchedule::DTI);
}

inline void* CDataSetConditionMoon::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataSetConditionMoon::DTI)->memAlloc(sz, align, ::CDataSetConditionMoon::DTI.::MtDTI::getID());
}

inline void CDataSetConditionMoon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataSetConditionMoon::DTI)->memFree(p_addr);
}

inline void* CDataSetConditionTime::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataSetConditionTime::DTI)->memAlloc(sz, align, ::CDataSetConditionTime::DTI.::MtDTI::getID());
}

inline void CDataSetConditionTime::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataSetConditionTime::DTI)->memFree(p_addr);
}

inline void* CDataSetConditionWeather::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataSetConditionWeather::DTI)->memAlloc(sz, align, ::CDataSetConditionWeather::DTI.::MtDTI::getID());
}

inline void CDataSetConditionWeather::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataSetConditionWeather::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataWeatherLoop::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataWeatherLoop::DTI);
}

inline MtAllocator* CDataWeatherSchedule::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataWeatherSchedule::DTI);
}

template <>
inline int nPacket::Read<CDataGameTimeBaseInfo>(CPacket& packet, CDataGameTimeBaseInfo& d) {
    if (::nPacket::Read(packet, d.m_unGameTimeOneDayMin) != 0) {
        if (::nPacket::Read(packet, d.m_unGameTimeYearMonth) != 0) {
            if (::nPacket::Read(packet, d.m_unGameTimeMonthDay) != 0) {
                if (::nPacket::Read(packet, d.m_unGameTimeDayHour) != 0) {
                    if (::nPacket::Read(packet, d.m_unGameTimeWeekDay) != 0) {
                        if (::nPacket::Read(packet, d.m_unGameTimeMoonAge) != 0) {
                            if (::nPacket::Read(packet, d.m_llOriginalRealTimeSec) != 0) {
                                if (::nPacket::Read(packet, d.m_llOriginalGameTimeSec) != 0) {
                                    if (::nPacket::Read(packet, d.m_unOriginalWeek) != 0) {
                                        return ::nPacket::Read(packet, d.m_unOriginalMoonAge) != 0;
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

template <> inline int nPacket::Read<CDataWeatherLoop>(CPacket& packet, CDataWeatherLoop& d) {
    if (::nPacket::Read(packet, d.m_ucWeatherId) != 0) {
        return ::nPacket::Read(packet, d.m_unTimeSec) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataWeatherSchedule>(CPacket& packet, CDataWeatherSchedule& d) {
    if (::nPacket::Read(packet, d.m_ucWeatherId) != 0) {
        if (::nPacket::Read(packet, d.m_llBeginTimeSec) != 0) {
            return ::nPacket::Read(packet, d.m_llEndTimeSec) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataMoonSchedule>(CPacket& packet, CDataMoonSchedule& d) {
    if (::nPacket::Read(packet, d.m_ucMoonAge) != 0) {
        if (::nPacket::Read(packet, d.m_llBeginTimeSec) != 0) {
            return ::nPacket::Read(packet, d.m_llEndTimeSec) != 0;
        }
    }
    return 0;
}
