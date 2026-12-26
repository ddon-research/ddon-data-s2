#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Community.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class CDataCommunityCharacterBaseInfo;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataMailAttachmentInfo;
class CDataMailAttachmentList;
class CDataMailGPInfo;
class CDataMailInfo;
class CDataMailItemInfo;
class CDataMailLegendPawnInfo;
class CDataMailOptionCourseInfo;
class CDataMailTextInfo;
class CDataServerMailTextInfo;

// Type aliases from DWARF
using CCommunityCharacterBaseInfo = CDataCommunityCharacterBaseInfo;
using CMailAttachmentInfo = CDataMailAttachmentInfo;
using CMailAttachmentList = CDataMailAttachmentList;
using CMailTextInfo = CDataMailTextInfo;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using __uint64_t = long unsigned int;
using b8 = bool;
using s64 = __int64_t;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class CDataMailAttachmentInfo : public CPacketDataBase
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
    explicit CDataMailAttachmentInfo();
    explicit CDataMailAttachmentInfo(u64, b8);
public:
    u64 m_ullAttachmentId;  // offset: 0x8
    b8 m_bIsReceived;  // offset: 0x10
    static MyDTI DTI;
};

class CDataMailGPInfo : public CPacketDataBase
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
    explicit CDataMailGPInfo();
    explicit CDataMailGPInfo(const CMailAttachmentInfo&, u32, u32);
public:
    CMailAttachmentInfo m_AttachmentInfo;  // offset: 0x8
    u32 m_unNum;  // offset: 0x20
    u32 m_unType;  // offset: 0x24
    static MyDTI DTI;
};

class CDataMailInfo : public CPacketDataBase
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
    explicit CDataMailInfo();
    explicit CDataMailInfo(u64, u8, u8, const CCommunityCharacterBaseInfo&, const char*, const char*, s64);
public:
    u64 m_ullId;  // offset: 0x8
    u8 m_ucState;  // offset: 0x10
    u8 m_ucItemState;  // offset: 0x11
    CCommunityCharacterBaseInfo m_BaseInfo;  // offset: 0x18
    MtString m_wstrSenderName;  // offset: 0x48
    MtString m_wstrMailText;  // offset: 0x50
    s64 m_llSenderDate;  // offset: 0x58
    static MyDTI DTI;
};

class CDataMailItemInfo : public CPacketDataBase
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
    explicit CDataMailItemInfo();
    explicit CDataMailItemInfo(const CMailAttachmentInfo&, u32, u16);
public:
    CMailAttachmentInfo m_AttachmentInfo;  // offset: 0x8
    u32 m_unItemId;  // offset: 0x20
    u16 m_usNum;  // offset: 0x24
    static MyDTI DTI;
};

class CDataMailLegendPawnInfo : public CPacketDataBase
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
    explicit CDataMailLegendPawnInfo();
    explicit CDataMailLegendPawnInfo(const CMailAttachmentInfo&, u32, const char*);
public:
    CMailAttachmentInfo m_AttachmentInfo;  // offset: 0x8
    u32 m_unPawnId;  // offset: 0x20
    MtString m_wstrName;  // offset: 0x28
    static MyDTI DTI;
};

class CDataMailOptionCourseInfo : public CPacketDataBase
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
    explicit CDataMailOptionCourseInfo();
    explicit CDataMailOptionCourseInfo(const CMailAttachmentInfo&, u32, u32, u32);
public:
    CMailAttachmentInfo m_AttachmentInfo;  // offset: 0x8
    u32 m_unOptionCourseId;  // offset: 0x20
    u32 m_unOptionCourseLineupId;  // offset: 0x24
    u32 m_unTime;  // offset: 0x28
    static MyDTI DTI;
};

class CDataMailAttachmentList : public CPacketDataBase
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
    explicit CDataMailAttachmentList();
    explicit CDataMailAttachmentList(const MtTypedArray<CDataMailItemInfo>&, const MtTypedArray<CDataMailGPInfo>&, const MtTypedArray<CDataMailOptionCourseInfo>&, const MtTypedArray<CDataMailLegendPawnInfo>&);
public:
    MtTypedArray<CDataMailItemInfo> m_ItemList;  // offset: 0x8
    MtTypedArray<CDataMailGPInfo> m_GPList;  // offset: 0x28
    MtTypedArray<CDataMailOptionCourseInfo> m_OptionCourseList;  // offset: 0x48
    MtTypedArray<CDataMailLegendPawnInfo> m_LegendPawnList;  // offset: 0x68
    static MyDTI DTI;
};

class CDataMailTextInfo : public CPacketDataBase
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
    explicit CDataMailTextInfo();
    explicit CDataMailTextInfo(const char*, const CMailAttachmentList&);
public:
    MtString m_wstrText;  // offset: 0x8
    CMailAttachmentList m_MailAttachmentList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataServerMailTextInfo : public CPacketDataBase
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
    explicit CDataServerMailTextInfo();
    explicit CDataServerMailTextInfo(u64, const CMailTextInfo&);
public:
    u64 m_ullId;  // offset: 0x8
    CMailTextInfo m_MailTextInfo;  // offset: 0x10
    static MyDTI DTI;
};

inline void* CDataMailAttachmentInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMailAttachmentInfo::CDataMailAttachmentInfo() {
    this->m_ullAttachmentId = 0;
    this->m_bIsReceived = false;
}

inline void* CDataMailAttachmentList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMailAttachmentList::CDataMailAttachmentList() {
}

inline void* CDataMailGPInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMailGPInfo::CDataMailGPInfo() {
    this->m_unNum = 0;
    this->m_unType = 0;
}

inline void* CDataMailInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMailInfo::CDataMailInfo() : m_ullId(0ul), m_ucState(static_cast<u8>(0)), m_ucItemState(static_cast<u8>(0)) {
    this->m_llSenderDate = 0;
}

inline void* CDataMailItemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMailItemInfo::CDataMailItemInfo() {
    this->m_unItemId = 0;
    this->m_usNum = 0;
}

inline void* CDataMailLegendPawnInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMailLegendPawnInfo::CDataMailLegendPawnInfo() : m_unPawnId(0u) {
}

inline void* CDataMailOptionCourseInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMailOptionCourseInfo::CDataMailOptionCourseInfo() {
    this->m_unOptionCourseId = 0;
    this->m_unOptionCourseLineupId = 0;
    this->m_unTime = 0;
}

inline void* CDataMailTextInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMailTextInfo::CDataMailTextInfo() {
}

inline void* CDataServerMailTextInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataServerMailTextInfo::CDataServerMailTextInfo() : m_ullId(0ul) {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataMailAttachmentInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMailAttachmentInfo::DTI);
}

inline MtAllocator* CDataMailAttachmentList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMailAttachmentList::DTI);
}

inline void* CDataMailAttachmentList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataMailAttachmentList::DTI)->memAlloc(sz, align, ::CDataMailAttachmentList::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataMailGPInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMailGPInfo::DTI);
}

inline MtAllocator* CDataMailInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMailInfo::DTI);
}

inline MtAllocator* CDataMailItemInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMailItemInfo::DTI);
}

inline MtAllocator* CDataMailLegendPawnInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMailLegendPawnInfo::DTI);
}

inline MtAllocator* CDataMailOptionCourseInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMailOptionCourseInfo::DTI);
}

inline MtAllocator* CDataMailTextInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMailTextInfo::DTI);
}

inline void* CDataMailTextInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataMailTextInfo::DTI)->memAlloc(sz, align, ::CDataMailTextInfo::DTI.::MtDTI::getID());
}

inline void* CDataServerMailTextInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataServerMailTextInfo::DTI)->memAlloc(sz, align, ::CDataServerMailTextInfo::DTI.::MtDTI::getID());
}

inline void CDataServerMailTextInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataServerMailTextInfo::DTI)->memFree(p_addr);
}

template <>
inline int nPacket::Read<CDataMailInfo>(CPacket& packet, CDataMailInfo& d) {
    if (::nPacket::Read(packet, d.m_ullId) != 0) {
        if (::nPacket::Read(packet, d.m_ucState) != 0) {
            if (::nPacket::Read(packet, d.m_ucItemState) != 0) {
                if (::nPacket::Read(packet, d.m_BaseInfo.m_unCharacterID) != 0) {
                    if (::nPacket::Read(packet, d.m_BaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
                        if (::nPacket::Read(packet, d.m_BaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                            if (::nPacket::Read(packet, d.m_BaseInfo.m_wstrClanName) != 0) {
                                if (::nPacket::Read(packet, d.m_wstrSenderName) != 0) {
                                    if (::nPacket::Read(packet, d.m_wstrMailText) != 0) {
                                        return ::nPacket::Read(packet, d.m_llSenderDate) != 0;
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

template <> inline int nPacket::Read<CDataMailAttachmentInfo>(CPacket& packet, CDataMailAttachmentInfo& d) {
    if (::nPacket::Read(packet, d.m_ullAttachmentId) != 0) {
        return ::nPacket::Read(packet, d.m_bIsReceived) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataMailItemInfo>(CPacket& packet, CDataMailItemInfo& d) {
    if (::nPacket::Read(packet, d.m_AttachmentInfo.m_ullAttachmentId) != 0) {
        if (::nPacket::Read(packet, d.m_AttachmentInfo.m_bIsReceived) != 0) {
            if (::nPacket::Read(packet, d.m_unItemId) != 0) {
                return ::nPacket::Read(packet, d.m_usNum) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataMailGPInfo>(CPacket& packet, CDataMailGPInfo& d) {
    if (::nPacket::Read(packet, d.m_AttachmentInfo.m_ullAttachmentId) != 0) {
        if (::nPacket::Read(packet, d.m_AttachmentInfo.m_bIsReceived) != 0) {
            if (::nPacket::Read(packet, d.m_unNum) != 0) {
                return ::nPacket::Read(packet, d.m_unType) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataMailOptionCourseInfo>(CPacket& packet, CDataMailOptionCourseInfo& d) {
    if (::nPacket::Read(packet, d.m_AttachmentInfo.m_ullAttachmentId) != 0) {
        if (::nPacket::Read(packet, d.m_AttachmentInfo.m_bIsReceived) != 0) {
            if (::nPacket::Read(packet, d.m_unOptionCourseId) != 0) {
                if (::nPacket::Read(packet, d.m_unOptionCourseLineupId) != 0) {
                    return ::nPacket::Read(packet, d.m_unTime) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataMailLegendPawnInfo>(CPacket& packet, CDataMailLegendPawnInfo& d) {
    if (::nPacket::Read(packet, d.m_AttachmentInfo.m_ullAttachmentId) != 0) {
        if (::nPacket::Read(packet, d.m_AttachmentInfo.m_bIsReceived) != 0) {
            if (::nPacket::Read(packet, d.m_unPawnId) != 0) {
                return ::nPacket::Read(packet, d.m_wstrName) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataMailAttachmentList>(CPacket& packet, CDataMailAttachmentList& d) {
    if (::nPacket::Read(packet, d.m_ItemList) != 0) {
        if (::nPacket::Read(packet, d.m_GPList) != 0) {
            if (::nPacket::Read(packet, d.m_OptionCourseList) != 0) {
                return ::nPacket::Read(packet, d.m_LegendPawnList) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataMailTextInfo>(CPacket& packet, CDataMailTextInfo& d) {
    if (::nPacket::Read(packet, d.m_wstrText) != 0) {
        return ::nPacket::Read(packet, d.m_MailAttachmentList) != 0;
    }
    return 0;
}
