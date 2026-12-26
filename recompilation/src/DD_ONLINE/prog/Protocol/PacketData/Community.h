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
class CDataCharacterListElement;
class CDataCharacterName;
class CDataCommunityCharacterBaseInfo;
class CDataFriendInfo;
class CDataJobBaseInfo;
class CDataPendingCharacterInfo;
class CDataUpdateMatchingProfileInfo;

// Type aliases from DWARF
using CCharacterListElement = CDataCharacterListElement;
using CCharacterName = CDataCharacterName;
using CCommunityCharacterBaseInfo = CDataCommunityCharacterBaseInfo;
using CJobBaseInfo = CDataJobBaseInfo;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataCharacterName : public CPacketDataBase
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
    explicit CDataCharacterName();
    explicit CDataCharacterName(const char* in_strFirstName, const char* in_strLastName);
public:
    MtString m_wstrFirstName;  // offset: 0x8
    MtString m_wstrLastName;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCommunityCharacterBaseInfo : public CPacketDataBase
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
    explicit CDataCommunityCharacterBaseInfo();
    explicit CDataCommunityCharacterBaseInfo(u32, const CCharacterName&, const char*);
public:
    u32 m_unCharacterID;  // offset: 0x8
    CCharacterName m_CharacterName;  // offset: 0x10
    MtString m_wstrClanName;  // offset: 0x28
    static MyDTI DTI;
};

class CDataJobBaseInfo : public CPacketDataBase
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
    explicit CDataJobBaseInfo();
    explicit CDataJobBaseInfo(u8, u8);
public:
    u8 m_ucJob;  // offset: 0x8
    u8 m_ucLv;  // offset: 0x9
    static MyDTI DTI;
};

class CDataPendingCharacterInfo : public CPacketDataBase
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
    explicit CDataPendingCharacterInfo();
    explicit CDataPendingCharacterInfo(u32, const CCharacterName&);
public:
    u32 m_unCharacterID;  // offset: 0x8
    CCharacterName m_CharacterName;  // offset: 0x10
    static MyDTI DTI;
};

class CDataUpdateMatchingProfileInfo : public CPacketDataBase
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
    explicit CDataUpdateMatchingProfileInfo();
    explicit CDataUpdateMatchingProfileInfo(u32, const char*);
public:
    u32 m_unCharacterID;  // offset: 0x8
    MtString m_wstrComment;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCharacterListElement : public CPacketDataBase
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
    explicit CDataCharacterListElement();
    explicit CDataCharacterListElement(const CCommunityCharacterBaseInfo&, u16, u8, const CJobBaseInfo&, const CJobBaseInfo&, const char*);
public:
    CCommunityCharacterBaseInfo m_BaseInfo;  // offset: 0x8
    u16 m_usServerID;  // offset: 0x38
    u8 m_ucOnlineStatus;  // offset: 0x3a
    CJobBaseInfo m_CurrentJobInfo;  // offset: 0x40
    CJobBaseInfo m_EntryJobInfo;  // offset: 0x50
    MtString m_wstrMatchingPlofile;  // offset: 0x60
    static MyDTI DTI;
};

class CDataFriendInfo : public CPacketDataBase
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
    explicit CDataFriendInfo();
    explicit CDataFriendInfo(const CCharacterListElement&, u8, u32, b8);
public:
    CCharacterListElement m_CharacterListElement;  // offset: 0x8
    u8 m_ucPendingStatus;  // offset: 0x70
    u32 m_unFriendNo;  // offset: 0x74
    b8 m_bFavorite;  // offset: 0x78
    static MyDTI DTI;
};

inline void* CDataCharacterListElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterListElement::CDataCharacterListElement() : m_ucOnlineStatus(static_cast<u8>(0)), m_usServerID(static_cast<u16>(0)) {
}

inline void* CDataCharacterName::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterName::CDataCharacterName() {
}

inline void* CDataCommunityCharacterBaseInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCommunityCharacterBaseInfo::CDataCommunityCharacterBaseInfo() : m_unCharacterID(0u) {
}

inline void* CDataFriendInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataFriendInfo::CDataFriendInfo() {
    this->m_ucPendingStatus = 0;
    this->m_unFriendNo = 0;
    this->m_bFavorite = false;
}

inline void* CDataJobBaseInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataJobBaseInfo::CDataJobBaseInfo() {
    this->m_ucJob = 0;
    this->m_ucLv = 0;
}

inline void* CDataPendingCharacterInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPendingCharacterInfo::CDataPendingCharacterInfo() {
    this->m_unCharacterID = 0;
}

inline void* CDataUpdateMatchingProfileInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataUpdateMatchingProfileInfo::CDataUpdateMatchingProfileInfo() : m_unCharacterID(0u) {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataCharacterListElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterListElement::DTI);
}

inline MtAllocator* CDataCharacterName::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterName::DTI);
}

inline void* CDataCharacterName::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterName::DTI)->memAlloc(sz, align, ::CDataCharacterName::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataCommunityCharacterBaseInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCommunityCharacterBaseInfo::DTI);
}

inline MtAllocator* CDataFriendInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataFriendInfo::DTI);
}

inline MtAllocator* CDataJobBaseInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataJobBaseInfo::DTI);
}

inline void* CDataPendingCharacterInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPendingCharacterInfo::DTI)->memAlloc(sz, align, ::CDataPendingCharacterInfo::DTI.::MtDTI::getID());
}

inline void CDataPendingCharacterInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataPendingCharacterInfo::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataUpdateMatchingProfileInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUpdateMatchingProfileInfo::DTI);
}

template <> inline int nPacket::Write<CDataCharacterName>(CPacket& packet, const CDataCharacterName& d) {
    if (::nPacket::Write(packet, d.m_wstrFirstName) != 0) {
        if (::nPacket::Write(packet, d.m_wstrLastName) != 0) {
            *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
            return 1;
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataCommunityCharacterBaseInfo>(CPacket& packet, const CDataCommunityCharacterBaseInfo& d) {
    if (::nPacket::Write(packet, d.m_unCharacterID) != 0) {
        if (::nPacket::Write(packet, d.m_CharacterName) != 0) {
            if (::nPacket::Write(packet, d.m_wstrClanName) != 0) {
                *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataCommunityCharacterBaseInfo>(CPacket& packet, CDataCommunityCharacterBaseInfo& d) {
    if (::nPacket::Read(packet, d.m_unCharacterID) != 0) {
        if (::nPacket::Read(packet, d.m_CharacterName.m_wstrFirstName) != 0) {
            if (::nPacket::Read(packet, d.m_CharacterName.m_wstrLastName) != 0) {
                return ::nPacket::Read(packet, d.m_wstrClanName) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataJobBaseInfo>(CPacket& packet, CDataJobBaseInfo& d) {
    if (::nPacket::Read(packet, d.m_ucJob) != 0) {
        return ::nPacket::Read(packet, d.m_ucLv) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataCharacterListElement>(CPacket& packet, CDataCharacterListElement& d) {
    if (::nPacket::Read(packet, d.m_BaseInfo.m_unCharacterID) != 0) {
        if (::nPacket::Read(packet, d.m_BaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
            if (::nPacket::Read(packet, d.m_BaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                if (::nPacket::Read(packet, d.m_BaseInfo.m_wstrClanName) != 0) {
                    if (::nPacket::Read(packet, d.m_usServerID) != 0) {
                        if (::nPacket::Read(packet, d.m_ucOnlineStatus) != 0) {
                            if (::nPacket::Read(packet, d.m_CurrentJobInfo.m_ucJob) != 0) {
                                if (::nPacket::Read(packet, d.m_CurrentJobInfo.m_ucLv) != 0) {
                                    if (::nPacket::Read(packet, d.m_EntryJobInfo.m_ucJob) != 0) {
                                        if (::nPacket::Read(packet, d.m_EntryJobInfo.m_ucLv) != 0) {
                                            return ::nPacket::Read(packet, d.m_wstrMatchingPlofile) != 0;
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

template <> inline int nPacket::Read<CDataUpdateMatchingProfileInfo>(CPacket& packet, CDataUpdateMatchingProfileInfo& d) {
    if (::nPacket::Read(packet, d.m_unCharacterID) != 0) {
        return ::nPacket::Read(packet, d.m_wstrComment) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataFriendInfo>(CPacket& packet, CDataFriendInfo& d) {
    if (::nPacket::Read(packet, d.m_CharacterListElement) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucPendingStatus) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unFriendNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bFavorite) == 0) {
        return 0;
    }
    return 1;
}
