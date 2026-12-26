#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Character.h"
#include "CharacterCommon.h"
#include "CharacterEdit.h"
#include "Item.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class CDataArisenProfile;
class CDataCharacterEquipData;
class CDataCharacterItemSlotInfo;
class CDataCharacterJobData;
class CDataCharacterMsgSet;
class CDataCommunicationShortCut;
class CDataEditInfo;
class CDataEquipJobItem;
class CDataMatchingProfile;
class CDataOrbPageStatus;
class CDataShortCut;
class CDataStatusInfo;
class CDataWalletPoint;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataCharacterInfo;
class CDataJobExpMode;
class CDataJobPlayPoint;
class CDataJobValueShopItem;
class CDataPlayPointData;

// Type aliases from DWARF
using CArisenProfile = CDataArisenProfile;
using CEditInfo = CDataEditInfo;
using CMatchingProfile = CDataMatchingProfile;
using CPlayPointData = CDataPlayPointData;
using CStatusInfo = CDataStatusInfo;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataJobExpMode : public CPacketDataBase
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
    explicit CDataJobExpMode();
    explicit CDataJobExpMode(u8 in_Job, u8 in_ExpMode);
public:
    u8 m_ucJob;  // offset: 0x8
    u8 m_ucExpMode;  // offset: 0x9
    static MyDTI DTI;
};

class CDataJobValueShopItem : public CPacketDataBase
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
    explicit CDataJobValueShopItem();
    explicit CDataJobValueShopItem(u32, u32, u32, b8, b8, u8);
public:
    u32 m_unLineupId;  // offset: 0x8
    u32 m_unItemId;  // offset: 0xc
    u32 m_unPrice;  // offset: 0x10
    b8 m_bIsCountLimit;  // offset: 0x14
    b8 m_bCanSelectStorage;  // offset: 0x15
    u8 m_ucUnableReason;  // offset: 0x16
    static MyDTI DTI;
};

class CDataPlayPointData : public CPacketDataBase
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
    explicit CDataPlayPointData();
    explicit CDataPlayPointData(u8, u32);
public:
    u8 m_ucExpMode;  // offset: 0x8
    u32 m_unPlayPoint;  // offset: 0xc
    static MyDTI DTI;
};

class CDataJobPlayPoint : public CPacketDataBase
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
    explicit CDataJobPlayPoint();
    explicit CDataJobPlayPoint(u8, const CPlayPointData&);
public:
    u8 m_ucJob;  // offset: 0x8
    CPlayPointData m_Data;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCharacterInfo : public CPacketDataBase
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
    explicit CDataCharacterInfo();
    explicit CDataCharacterInfo(u32, u32, u32, const char*, const char*, const CEditInfo&, const CStatusInfo&, u8, const MtTypedArray<CDataCharacterJobData>&, const MtTypedArray<CDataJobPlayPoint>&, const MtTypedArray<CDataCharacterEquipData>&, const MtTypedArray<CDataCharacterEquipData>&, const MtTypedArray<CDataEquipJobItem>&, u8, const MtTypedArray<CDataCharacterItemSlotInfo>&, const MtTypedArray<CDataWalletPoint>&, u8, u8, const MtTypedArray<CDataOrbPageStatus>&, const MtTypedArray<CDataCharacterMsgSet>&, const MtTypedArray<CDataShortCut>&, const MtTypedArray<CDataCommunicationShortCut>&, const CMatchingProfile&, const CArisenProfile&, b8, b8, b8, b8, u8, u8);
public:
    u32 m_unCharacterId;  // offset: 0x8
    u32 m_unUserId;  // offset: 0xc
    u32 m_unVersion;  // offset: 0x10
    MtString m_wstrFirstName;  // offset: 0x18
    MtString m_wstrLastName;  // offset: 0x20
    CEditInfo m_EditInfo;  // offset: 0x28
    CStatusInfo m_StatusInfo;  // offset: 0xb0
    u8 m_ucJob;  // offset: 0xe8
    MtTypedArray<CDataCharacterJobData> m_CharacterJobDataList;  // offset: 0xf0
    MtTypedArray<CDataJobPlayPoint> m_PlayPointList;  // offset: 0x110
    MtTypedArray<CDataCharacterEquipData> m_CharacterEquipDataList;  // offset: 0x130
    MtTypedArray<CDataCharacterEquipData> m_CharacterEquipViewDataList;  // offset: 0x150
    MtTypedArray<CDataEquipJobItem> m_CharacterEquipJobItemList;  // offset: 0x170
    u8 m_ucJewelrySlotNum;  // offset: 0x190
    MtTypedArray<CDataCharacterItemSlotInfo> m_CharacterItemSlotInfoList;  // offset: 0x198
    MtTypedArray<CDataWalletPoint> m_WalletPointList;  // offset: 0x1b8
    u8 m_ucMyPawnSlotNum;  // offset: 0x1d8
    u8 m_ucRentalPawnSlotNum;  // offset: 0x1d9
    MtTypedArray<CDataOrbPageStatus> m_OrbStatusList;  // offset: 0x1e0
    MtTypedArray<CDataCharacterMsgSet> m_MsgSetList;  // offset: 0x200
    MtTypedArray<CDataShortCut> m_ShortCutList;  // offset: 0x220
    MtTypedArray<CDataCommunicationShortCut> m_CommunicationShortCutList;  // offset: 0x240
    CMatchingProfile m_MatchingProfile;  // offset: 0x260
    CArisenProfile m_ArisenProfile;  // offset: 0x298
    b8 m_bHideEquipHead;  // offset: 0x2c0
    b8 m_bHideEquipLantern;  // offset: 0x2c1
    b8 m_bHideEquipHeadPawn;  // offset: 0x2c2
    b8 m_bHideEquipLanternPawn;  // offset: 0x2c3
    u8 m_ucArisenProfileShareRange;  // offset: 0x2c4
    u8 m_ucOnlineStatus;  // offset: 0x2c5
    static MyDTI DTI;
};

inline void* CDataCharacterInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataJobExpMode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataJobExpMode::CDataJobExpMode() {
    this->m_ucJob = 0;
    this->m_ucExpMode = 0;
}

inline void* CDataJobPlayPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataJobPlayPoint::CDataJobPlayPoint() : m_ucJob(static_cast<u8>(0)) {
}

inline void* CDataJobValueShopItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataJobValueShopItem::CDataJobValueShopItem() {
    this->m_ucUnableReason = 0;
    this->m_bIsCountLimit = false;
    this->m_bCanSelectStorage = false;
    this->m_unPrice = 0;
    this->m_unLineupId = 0;
    this->m_unItemId = 0;
}

inline void* CDataPlayPointData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPlayPointData::CDataPlayPointData() {
    this->m_ucExpMode = 0;
    this->m_unPlayPoint = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline void* CDataCharacterInfo::operator new(size_t sz, u32 align) {
    return CDataCharacterInfo::getAllocator()->memAlloc(sz, align, CDataCharacterInfo::DTI.getID());
}

inline MtAllocator* CDataCharacterInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterInfo::DTI);
}

inline MtAllocator* CDataJobExpMode::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataJobExpMode::DTI);
}

inline void CDataJobExpMode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataJobExpMode::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataJobPlayPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataJobPlayPoint::DTI);
}

inline MtAllocator* CDataJobValueShopItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataJobValueShopItem::DTI);
}

inline MtAllocator* CDataPlayPointData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPlayPointData::DTI);
}

inline void* CDataPlayPointData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPlayPointData::DTI)->memAlloc(sz, align, ::CDataPlayPointData::DTI.::MtDTI::getID());
}

template <> int nPacket::Write<CDataJobPlayPoint>(CPacket& packet, const MtTypedArray<CDataJobPlayPoint>& mtar);

template <> inline int nPacket::Write<CDataPlayPointData>(CPacket& packet, const CDataPlayPointData& d) {
    if (::nPacket::Write(packet, d.m_ucExpMode) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unPlayPoint) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataPlayPointData>(CPacket& packet, CDataPlayPointData& d) {
    if (::nPacket::Read(packet, d.m_ucExpMode) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unPlayPoint) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataJobPlayPoint>(CPacket& packet, const CDataJobPlayPoint& d) {
    if (::nPacket::Write(packet, d.m_ucJob) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_Data) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataJobPlayPoint>(CPacket& packet, CDataJobPlayPoint& d) {
    if (::nPacket::Read(packet, d.m_ucJob) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Data) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataJobExpMode>(CPacket& packet, const CDataJobExpMode& d) {
    if (::nPacket::Write(packet, d.m_ucJob) != 0) {
        if (::nPacket::Write(packet, d.m_ucExpMode) != 0) {
            *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
            return 1;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataJobValueShopItem>(CPacket& packet, CDataJobValueShopItem& d) {
    if (::nPacket::Read(packet, d.m_unLineupId) != 0) {
        if (::nPacket::Read(packet, d.m_unItemId) != 0) {
            if (::nPacket::Read(packet, d.m_unPrice) != 0) {
                if (::nPacket::Read(packet, d.m_bIsCountLimit) != 0) {
                    if (::nPacket::Read(packet, d.m_bCanSelectStorage) != 0) {
                        return ::nPacket::Read(packet, d.m_ucUnableReason) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataCharacterInfo>(CPacket& packet, const CDataCharacterInfo& d) {
    if (::nPacket::Write(packet, d.m_unCharacterId) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unUserId) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unVersion) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrFirstName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrLastName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_EditInfo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_StatusInfo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucJob) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterJobDataList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_PlayPointList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterEquipDataList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterEquipViewDataList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterEquipJobItemList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucJewelrySlotNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterItemSlotInfoList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_WalletPointList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucMyPawnSlotNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucRentalPawnSlotNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_OrbStatusList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_MsgSetList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ShortCutList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CommunicationShortCutList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_MatchingProfile) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ArisenProfile) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bHideEquipHead) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bHideEquipLantern) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bHideEquipHeadPawn) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bHideEquipLanternPawn) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucArisenProfileShareRange) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucOnlineStatus) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataCharacterInfo>(CPacket& packet, CDataCharacterInfo& d) {
    if (::nPacket::Read(packet, d.m_unCharacterId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unUserId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unVersion) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_wstrFirstName) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_wstrLastName) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_EditInfo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_StatusInfo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucJob) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CharacterJobDataList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_PlayPointList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CharacterEquipDataList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CharacterEquipViewDataList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CharacterEquipJobItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucJewelrySlotNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CharacterItemSlotInfoList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_WalletPointList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucMyPawnSlotNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucRentalPawnSlotNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_OrbStatusList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_MsgSetList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ShortCutList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CommunicationShortCutList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_MatchingProfile) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ArisenProfile) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bHideEquipHead) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bHideEquipLantern) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bHideEquipHeadPawn) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bHideEquipLanternPawn) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucArisenProfileShareRange) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucOnlineStatus) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataJobExpMode>(CPacket& packet, const MtTypedArray<CDataJobExpMode>& mtar) {
    u32 num = mtar.mLength;
    if (num > mtar.mBufsiz) {
        return 0;
    }
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
