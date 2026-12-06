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
class CDataLoadingInfoSchedule;
class CDataLoadingInfoSchedules;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using s64 = __int64_t;
using size_t = _Sizet;
using u32 = unsigned int;

class CDataLoadingInfoSchedule : public CPacketDataBase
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
    explicit CDataLoadingInfoSchedule();
    explicit CDataLoadingInfoSchedule(const char*, u32, u32, s64, s64);
public:
    MtString m_wstrText;  // offset: 0x8
    u32 m_unImageId;  // offset: 0x10
    u32 m_unPriority;  // offset: 0x14
    s64 m_llBeginDateTime;  // offset: 0x18
    s64 m_llEndDateTime;  // offset: 0x20
    static MyDTI DTI;
};

class CDataLoadingInfoSchedules : public CPacketDataBase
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
    explicit CDataLoadingInfoSchedules();
    explicit CDataLoadingInfoSchedules(const MtTypedArray<CDataLoadingInfoSchedule>&);
public:
    MtTypedArray<CDataLoadingInfoSchedule> m_LoadingInfoScheduleList;  // offset: 0x8
    static MyDTI DTI;
};

inline void* CDataLoadingInfoSchedule::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLoadingInfoSchedule::CDataLoadingInfoSchedule() {
    this->m_llEndDateTime = 0;
    this->m_llBeginDateTime = 0;
    this->m_unImageId = 0;
    this->m_unPriority = 0;
}

inline void* CDataLoadingInfoSchedules::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLoadingInfoSchedules::CDataLoadingInfoSchedules() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataLoadingInfoSchedule::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLoadingInfoSchedule::DTI);
}

inline MtAllocator* CDataLoadingInfoSchedules::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLoadingInfoSchedules::DTI);
}

inline void* CDataLoadingInfoSchedules::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataLoadingInfoSchedules::DTI)->memAlloc(sz, align, ::CDataLoadingInfoSchedules::DTI.::MtDTI::getID());
}

template <> inline int nPacket::Read<CDataLoadingInfoSchedule>(CPacket& packet, CDataLoadingInfoSchedule& d) {
    if (::nPacket::Read(packet, d.m_wstrText) != 0) {
        if (::nPacket::Read(packet, d.m_unImageId) != 0) {
            if (::nPacket::Read(packet, d.m_unPriority) != 0) {
                if (::nPacket::Read(packet, d.m_llBeginDateTime) != 0) {
                    return ::nPacket::Read(packet, d.m_llEndDateTime) != 0;
                }
            }
        }
    }
    return 0;
}
