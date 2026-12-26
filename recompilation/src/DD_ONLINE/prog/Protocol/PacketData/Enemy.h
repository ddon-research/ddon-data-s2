#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#include "../../nEnemyID.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

namespace nEnemy {
    enum E_ENEMY_TARGET_TYPE
    {
        ENEMY_TARGET_TYPE_NONE = 1,
        ENEMY_TARGET_TYPE_AREA_BOSS = 6,
        ENEMY_TARGET_TYPE_STAGE_BOSS = 7,
        ENEMY_TARGET_TYPE_MAX = 8,
    };
}  // namespace nEnemy

// Declarations
class CDataDebugEnemySetPresetReq;
class CDataInfectionParam;
class CDataNamedEnemyParamClient;
class CDataSetEnemyData;
class CDataTraningRoomEnemyHeader;
namespace nEnemy { struct stRegionBreakActList; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nEnemy {

    // Forward declarations
    struct stRegionBreakActList;

    struct stRegionBreakActList
    {
    public:
        u32 ActNo;  // offset: 0x0
    };

    ENEMY_ID findEnemyEnumID(u32 id);
    bool isEnemyGroup(ENEMY_GROUP grp, ENEMY_ID enemyID);
    bool checkEnemyGroup(ENEMY_ID startID, ENEMY_ID endID, ENEMY_ID targetID);
    MT_CTSTR makeAltPath(u32 enemyId, MT_CHAR* path);
    MT_CTSTR makeArcPath(u32 enemyId, MT_CHAR* path);

}  // namespace nEnemy

class CDataDebugEnemySetPresetReq : public CPacketDataBase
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
    explicit CDataDebugEnemySetPresetReq();
    explicit CDataDebugEnemySetPresetReq(u32, u32, u32, u32);
public:
    u32 m_ulStageId;  // offset: 0x8
    u32 m_ulGroupId;  // offset: 0xc
    u32 m_ulPresetId;  // offset: 0x10
    u32 m_ulElementId;  // offset: 0x14
    static MyDTI DTI;
};

class CDataInfectionParam : public CPacketDataBase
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
    explicit CDataInfectionParam();
    explicit CDataInfectionParam(u32, u8);
public:
    u32 m_unID;  // offset: 0x8
    u8 m_ucHornNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataNamedEnemyParamClient : public CPacketDataBase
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
    explicit CDataNamedEnemyParamClient();
    explicit CDataNamedEnemyParamClient(u32, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u8);
public:
    u32 m_unId;  // offset: 0x8
    u16 m_usRateHp;  // offset: 0xc
    u16 m_usRateHpPart;  // offset: 0xe
    u16 m_usRatePhyAttackBase;  // offset: 0x10
    u16 m_usRatePhyAttackEq;  // offset: 0x12
    u16 m_usRatePhyDefenceBase;  // offset: 0x14
    u16 m_usRatePhyDefenceEq;  // offset: 0x16
    u16 m_usRateMagAttackBase;  // offset: 0x18
    u16 m_usRateMagAttackEq;  // offset: 0x1a
    u16 m_usRateMagDefenceBase;  // offset: 0x1c
    u16 m_usRateMagDefenceEq;  // offset: 0x1e
    u16 m_usRateStr;  // offset: 0x20
    u16 m_usRateGuardAtk;  // offset: 0x22
    u16 m_usRateGuardDefBase;  // offset: 0x24
    u16 m_usRateGuardDefEq;  // offset: 0x26
    u16 m_usRateShrinkDef;  // offset: 0x28
    u16 m_usRateBlowDef;  // offset: 0x2a
    u16 m_usRateDownDef;  // offset: 0x2c
    u16 m_usRateShakeDef;  // offset: 0x2e
    u16 m_usRateShrinkDefPart;  // offset: 0x30
    u16 m_usRateBlowDefPart;  // offset: 0x32
    u16 m_usRateOcdDef;  // offset: 0x34
    u16 m_usRateOcdAtk;  // offset: 0x36
    u8 m_ucNameTypeId;  // offset: 0x38
    static MyDTI DTI;
};

class CDataSetEnemyData : public CPacketDataBase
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
    explicit CDataSetEnemyData();
    explicit CDataSetEnemyData(u8, u32);
public:
    u8 m_ucPositionIndex;  // offset: 0x8
    u32 m_unEnemyID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataTraningRoomEnemyHeader : public CPacketDataBase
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
    explicit CDataTraningRoomEnemyHeader();
    explicit CDataTraningRoomEnemyHeader(u32, const char*);
public:
    u32 m_unID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    static MyDTI DTI;
};

inline void* CDataDebugEnemySetPresetReq::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDebugEnemySetPresetReq::CDataDebugEnemySetPresetReq() {
    this->m_ulPresetId = 0;
    this->m_ulElementId = 0;
    this->m_ulStageId = 0;
    this->m_ulGroupId = 0;
}

inline void* CDataInfectionParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataInfectionParam::CDataInfectionParam() {
    this->m_unID = 0;
    this->m_ucHornNum = 0;
}

inline void* CDataNamedEnemyParamClient::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataNamedEnemyParamClient::CDataNamedEnemyParamClient() {
    this->m_ucNameTypeId = 0;
    this->m_usRateShrinkDefPart = 0;
    this->m_usRateBlowDefPart = 0;
    this->m_usRateOcdDef = 0;
    this->m_usRateOcdAtk = 0;
    this->m_usRateShrinkDef = 0;
    this->m_usRateBlowDef = 0;
    this->m_usRateDownDef = 0;
    this->m_usRateShakeDef = 0;
    this->m_usRateStr = 0;
    this->m_usRateGuardAtk = 0;
    this->m_usRateGuardDefBase = 0;
    this->m_usRateGuardDefEq = 0;
    this->m_usRateMagAttackBase = 0;
    this->m_usRateMagAttackEq = 0;
    this->m_usRateMagDefenceBase = 0;
    this->m_usRateMagDefenceEq = 0;
    this->m_usRatePhyAttackBase = 0;
    this->m_usRatePhyAttackEq = 0;
    this->m_usRatePhyDefenceBase = 0;
    this->m_usRatePhyDefenceEq = 0;
    this->m_unId = 0;
    this->m_usRateHp = 0;
    this->m_usRateHpPart = 0;
}

inline void* CDataSetEnemyData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetEnemyData::CDataSetEnemyData() {
    this->m_ucPositionIndex = 0;
    this->m_unEnemyID = 0;
}

inline void* CDataTraningRoomEnemyHeader::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataTraningRoomEnemyHeader::CDataTraningRoomEnemyHeader() : m_unID(0u) {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline void* CDataDebugEnemySetPresetReq::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataDebugEnemySetPresetReq::DTI)->memAlloc(sz, align, ::CDataDebugEnemySetPresetReq::DTI.::MtDTI::getID());
}

inline void CDataDebugEnemySetPresetReq::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataDebugEnemySetPresetReq::DTI)->memFree(p_addr);
}

inline void* CDataInfectionParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataInfectionParam::DTI)->memAlloc(sz, align, ::CDataInfectionParam::DTI.::MtDTI::getID());
}

inline void CDataInfectionParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataInfectionParam::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataNamedEnemyParamClient::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataNamedEnemyParamClient::DTI);
}

inline void* CDataSetEnemyData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataSetEnemyData::DTI)->memAlloc(sz, align, ::CDataSetEnemyData::DTI.::MtDTI::getID());
}

inline void CDataSetEnemyData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataSetEnemyData::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataTraningRoomEnemyHeader::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataTraningRoomEnemyHeader::DTI);
}

template <>
inline int nPacket::Read<CDataNamedEnemyParamClient>(CPacket& packet, CDataNamedEnemyParamClient& d) {
    if (::nPacket::Read(packet, d.m_unId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateHp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateHpPart) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRatePhyAttackBase) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRatePhyAttackEq) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRatePhyDefenceBase) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRatePhyDefenceEq) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateMagAttackBase) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateMagAttackEq) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateMagDefenceBase) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateMagDefenceEq) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateStr) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateGuardAtk) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateGuardDefBase) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateGuardDefEq) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateShrinkDef) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateBlowDef) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateDownDef) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateShakeDef) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateShrinkDefPart) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateBlowDefPart) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateOcdDef) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usRateOcdAtk) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucNameTypeId) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataTraningRoomEnemyHeader>(CPacket& packet, CDataTraningRoomEnemyHeader& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        return ::nPacket::Read(packet, d.m_wstrName) != 0;
    }
    return 0;
}
