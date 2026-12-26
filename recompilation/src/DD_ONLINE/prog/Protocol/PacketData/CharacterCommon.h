#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Achievement.h"
#include "Item.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class CDataAchievementIdentifier;
class CDataEquipItemInfo;
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataArisenProfile;
class CDataCharacterEquipData;
class CDataCharacterJobData;
class CDataContextAcquirementData;
class CDataContextNormalSkillData;
class CDataOrbCategoryStatus;
class CDataOrbElement;
class CDataOrbElementGroup;
class CDataOrbGainExtendParam;
class CDataOrbPageStatus;
class CDataReleaseOrbElement;
class CDataStatusInfo;

// Type aliases from DWARF
using CAchievementIdentifier = CDataAchievementIdentifier;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using OrbCategoryStatusVec = MtTypedArray<CDataOrbCategoryStatus>;
using OrbElementVec = MtTypedArray<CDataOrbElement>;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataArisenProfile : public CPacketDataBase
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
    explicit CDataArisenProfile();
    explicit CDataArisenProfile(u8, const CAchievementIdentifier&, u16, u32);
public:
    u8 m_ucBackgroundID;  // offset: 0x8
    CAchievementIdentifier m_Title;  // offset: 0x10
    u16 m_usMotionID;  // offset: 0x20
    u32 m_unMotionFrameNo;  // offset: 0x24
    static MyDTI DTI;
};

class CDataCharacterEquipData : public CPacketDataBase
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
    explicit CDataCharacterEquipData();
    explicit CDataCharacterEquipData(const MtTypedArray<CDataEquipItemInfo>&);
public:
    MtTypedArray<CDataEquipItemInfo> m_EquipList;  // offset: 0x8
    static MyDTI DTI;
};

class CDataCharacterJobData : public CPacketDataBase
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
    explicit CDataCharacterJobData();
    explicit CDataCharacterJobData(u8, u32, u32, u32, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
public:
    u8 m_ucJob;  // offset: 0x8
    u32 m_unExp;  // offset: 0xc
    u32 m_unJobPoint;  // offset: 0x10
    u32 m_unLv;  // offset: 0x14
    u16 m_usAtk;  // offset: 0x18
    u16 m_usDef;  // offset: 0x1a
    u16 m_usMAtk;  // offset: 0x1c
    u16 m_usMDef;  // offset: 0x1e
    u16 m_usStrength;  // offset: 0x20
    u16 m_usDownPower;  // offset: 0x22
    u16 m_usShakePower;  // offset: 0x24
    u16 m_usStunPower;  // offset: 0x26
    u16 m_usConstitution;  // offset: 0x28
    u16 m_usGuts;  // offset: 0x2a
    u8 m_ucFireResist;  // offset: 0x2c
    u8 m_ucIceResist;  // offset: 0x2d
    u8 m_ucThunderResist;  // offset: 0x2e
    u8 m_ucHolyResist;  // offset: 0x2f
    u8 m_ucDarkResist;  // offset: 0x30
    u8 m_ucSpreadResist;  // offset: 0x31
    u8 m_ucFreezeResist;  // offset: 0x32
    u8 m_ucShockResist;  // offset: 0x33
    u8 m_ucAbsorbResist;  // offset: 0x34
    u8 m_ucDarkElmResist;  // offset: 0x35
    u8 m_ucPoisonResist;  // offset: 0x36
    u8 m_ucSlowResist;  // offset: 0x37
    u8 m_ucSleepResist;  // offset: 0x38
    u8 m_ucStunResist;  // offset: 0x39
    u8 m_ucWetResist;  // offset: 0x3a
    u8 m_ucOilResist;  // offset: 0x3b
    u8 m_ucSealResist;  // offset: 0x3c
    u8 m_ucCurseResist;  // offset: 0x3d
    u8 m_ucSoftResist;  // offset: 0x3e
    u8 m_ucStoneResist;  // offset: 0x3f
    u8 m_ucGoldResist;  // offset: 0x40
    u8 m_ucFireReduceResist;  // offset: 0x41
    u8 m_ucIceReduceResist;  // offset: 0x42
    u8 m_ucThunderReduceResist;  // offset: 0x43
    u8 m_ucHolyReduceResist;  // offset: 0x44
    u8 m_ucDarkReduceResist;  // offset: 0x45
    u8 m_ucAtkDownResist;  // offset: 0x46
    u8 m_ucDefDownResist;  // offset: 0x47
    u8 m_ucMAtkDownResist;  // offset: 0x48
    u8 m_ucMDefDownResist;  // offset: 0x49
    static MyDTI DTI;
};

class CDataContextAcquirementData : public CPacketDataBase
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
    explicit CDataContextAcquirementData();
    explicit CDataContextAcquirementData(u8, u32, u8);
public:
    u8 m_ucSlotNo;  // offset: 0x8
    u32 m_unAcquirementNo;  // offset: 0xc
    u8 m_ucAcquirementLv;  // offset: 0x10
    static MyDTI DTI;
};

class CDataContextNormalSkillData : public CPacketDataBase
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
    explicit CDataContextNormalSkillData();
    explicit CDataContextNormalSkillData(u8);
public:
    u8 m_ucSkillNo;  // offset: 0x8
    static MyDTI DTI;
};

class CDataOrbCategoryStatus : public CPacketDataBase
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
    explicit CDataOrbCategoryStatus();
    explicit CDataOrbCategoryStatus(u8, u8);
public:
    u8 m_ucCategoryID;  // offset: 0x8
    u8 m_ucReleaseNum;  // offset: 0x9
    static MyDTI DTI;
};

class CDataOrbElement : public CPacketDataBase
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
    explicit CDataOrbElement();
    explicit CDataOrbElement(u32, u32, u32, u32, u32, u32);
public:
    u32 m_unElementID;  // offset: 0x8
    u32 m_unParamType;  // offset: 0xc
    u32 m_unParamID;  // offset: 0x10
    u32 m_unParamValue;  // offset: 0x14
    u32 m_unRequireOrb;  // offset: 0x18
    u32 m_unIconNo;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataOrbElementGroup : public CPacketDataBase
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
    explicit CDataOrbElementGroup();
    explicit CDataOrbElementGroup(u32, const OrbElementVec&);
public:
    u32 m_unGroupNo;  // offset: 0x8
    OrbElementVec m_OrbElementList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataOrbGainExtendParam : public CPacketDataBase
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
    explicit CDataOrbGainExtendParam();
    explicit CDataOrbGainExtendParam(u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16);
public:
    u16 m_usHpMax;  // offset: 0x8
    u16 m_usStaminaMax;  // offset: 0xa
    u16 m_usAttack;  // offset: 0xc
    u16 m_usDefence;  // offset: 0xe
    u16 m_usMagicAttack;  // offset: 0x10
    u16 m_usMagicDefence;  // offset: 0x12
    u16 m_usAbilityCost;  // offset: 0x14
    u16 m_usJewerlySlot;  // offset: 0x16
    u16 m_usUseItemSlot;  // offset: 0x18
    u16 m_usMaterialItemSlot;  // offset: 0x1a
    u16 m_usEquipItemSlot;  // offset: 0x1c
    u16 m_usMainPawnSlot;  // offset: 0x1e
    u16 m_usSupportPawnSlot;  // offset: 0x20
    static MyDTI DTI;
};

class CDataOrbPageStatus : public CPacketDataBase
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
    explicit CDataOrbPageStatus();
    explicit CDataOrbPageStatus(u8, const OrbCategoryStatusVec&);
public:
    u8 m_ucPageNo;  // offset: 0x8
    OrbCategoryStatusVec m_CategoryStatusList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataReleaseOrbElement : public CPacketDataBase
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
    explicit CDataReleaseOrbElement();
    explicit CDataReleaseOrbElement(u32, u8, u8, u8);
public:
    u32 m_unElementID;  // offset: 0x8
    u8 m_ucPageNo;  // offset: 0xc
    u8 m_ucGroupNo;  // offset: 0xd
    u8 m_ucIndex;  // offset: 0xe
    static MyDTI DTI;
};

class CDataStatusInfo : public CPacketDataBase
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
    explicit CDataStatusInfo();
    explicit CDataStatusInfo(u32 in_Hp, u32 in_Stamina, u8 in_RevivePoint, u32 in_MaxHp, u32 in_MaxStamina, u32 in_WhiteHp, u32 in_GainHp, u32 in_GainStamina, u32 in_GainAttack, u32 in_GainDefense, u32 in_GainMagicAttack, u32 in_GainMagicDefense);
public:
    u32 m_unHp;  // offset: 0x8
    u32 m_unStamina;  // offset: 0xc
    u8 m_ucRevivePoint;  // offset: 0x10
    u32 m_unMaxHp;  // offset: 0x14
    u32 m_unMaxStamina;  // offset: 0x18
    u32 m_unWhiteHp;  // offset: 0x1c
    u32 m_unGainHp;  // offset: 0x20
    u32 m_unGainStamina;  // offset: 0x24
    u32 m_unGainAttack;  // offset: 0x28
    u32 m_unGainDefense;  // offset: 0x2c
    u32 m_unGainMagicAttack;  // offset: 0x30
    u32 m_unGainMagicDefense;  // offset: 0x34
    static MyDTI DTI;
};

inline void* CDataArisenProfile::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataArisenProfile::CDataArisenProfile() : m_ucBackgroundID(static_cast<u8>(0)) {
    this->m_usMotionID = 0;
    this->m_unMotionFrameNo = 0;
}

inline void* CDataCharacterEquipData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterEquipData::CDataCharacterEquipData() {
}

inline void* CDataCharacterJobData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterJobData::CDataCharacterJobData() {
    this->m_ucJob = 0;
    this->m_ucMAtkDownResist = 0;
    this->m_ucMDefDownResist = 0;
    this->m_ucHolyReduceResist = 0;
    this->m_ucDarkReduceResist = 0;
    this->m_ucAtkDownResist = 0;
    this->m_ucDefDownResist = 0;
    this->m_ucSealResist = 0;
    this->m_ucCurseResist = 0;
    this->m_ucSoftResist = 0;
    this->m_ucStoneResist = 0;
    this->m_ucGoldResist = 0;
    this->m_ucFireReduceResist = 0;
    this->m_ucIceReduceResist = 0;
    this->m_ucThunderReduceResist = 0;
    this->m_ucAbsorbResist = 0;
    this->m_ucDarkElmResist = 0;
    this->m_ucPoisonResist = 0;
    this->m_ucSlowResist = 0;
    this->m_ucSleepResist = 0;
    this->m_ucStunResist = 0;
    this->m_ucWetResist = 0;
    this->m_ucOilResist = 0;
    this->m_ucFireResist = 0;
    this->m_ucIceResist = 0;
    this->m_ucThunderResist = 0;
    this->m_ucHolyResist = 0;
    this->m_ucDarkResist = 0;
    this->m_ucSpreadResist = 0;
    this->m_ucFreezeResist = 0;
    this->m_ucShockResist = 0;
    this->m_usShakePower = 0;
    this->m_usStunPower = 0;
    this->m_usConstitution = 0;
    this->m_usGuts = 0;
    this->m_usMAtk = 0;
    this->m_usMDef = 0;
    this->m_usStrength = 0;
    this->m_usDownPower = 0;
    this->m_unLv = 0;
    this->m_usAtk = 0;
    this->m_usDef = 0;
    this->m_unExp = 0;
    this->m_unJobPoint = 0;
}

inline void* CDataContextAcquirementData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContextAcquirementData::CDataContextAcquirementData() {
    this->m_ucSlotNo = 0;
    this->m_unAcquirementNo = 0;
    this->m_ucAcquirementLv = 0;
}

inline void* CDataContextNormalSkillData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContextNormalSkillData::CDataContextNormalSkillData() {
    this->m_ucSkillNo = 0;
}

inline void* CDataOrbCategoryStatus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOrbCategoryStatus::CDataOrbCategoryStatus() {
    this->m_ucCategoryID = 0;
    this->m_ucReleaseNum = 0;
}

inline void* CDataOrbElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOrbElement::CDataOrbElement() {
    this->m_unRequireOrb = 0;
    this->m_unIconNo = 0;
    this->m_unParamID = 0;
    this->m_unParamValue = 0;
    this->m_unElementID = 0;
    this->m_unParamType = 0;
}

inline void* CDataOrbElementGroup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOrbElementGroup::CDataOrbElementGroup() : m_unGroupNo(0u) {
}

inline void* CDataOrbGainExtendParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOrbGainExtendParam::CDataOrbGainExtendParam() {
    this->m_usSupportPawnSlot = 0;
    this->m_usUseItemSlot = 0;
    this->m_usMaterialItemSlot = 0;
    this->m_usEquipItemSlot = 0;
    this->m_usMainPawnSlot = 0;
    this->m_usMagicAttack = 0;
    this->m_usMagicDefence = 0;
    this->m_usAbilityCost = 0;
    this->m_usJewerlySlot = 0;
    this->m_usHpMax = 0;
    this->m_usStaminaMax = 0;
    this->m_usAttack = 0;
    this->m_usDefence = 0;
}

inline void* CDataOrbPageStatus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOrbPageStatus::CDataOrbPageStatus() : m_ucPageNo(static_cast<u8>(0)) {
}

inline void* CDataReleaseOrbElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataReleaseOrbElement::CDataReleaseOrbElement() {
    this->m_ucIndex = 0;
    this->m_ucPageNo = 0;
    this->m_ucGroupNo = 0;
    this->m_unElementID = 0;
}

inline void* CDataStatusInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStatusInfo::CDataStatusInfo() {
    this->m_unHp = 0;
    this->m_unStamina = 0;
    this->m_ucRevivePoint = 0;
    this->m_unGainMagicDefense = 0;
    this->m_unGainDefense = 0;
    this->m_unGainMagicAttack = 0;
    this->m_unGainStamina = 0;
    this->m_unGainAttack = 0;
    this->m_unWhiteHp = 0;
    this->m_unGainHp = 0;
    this->m_unMaxHp = 0;
    this->m_unMaxStamina = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataArisenProfile::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataArisenProfile::DTI);
}

inline void* CDataArisenProfile::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataArisenProfile::DTI)->memAlloc(sz, align, ::CDataArisenProfile::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataCharacterEquipData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterEquipData::DTI);
}

inline MtAllocator* CDataCharacterJobData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterJobData::DTI);
}

inline MtAllocator* CDataContextAcquirementData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextAcquirementData::DTI);
}

inline MtAllocator* CDataContextNormalSkillData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextNormalSkillData::DTI);
}

inline MtAllocator* CDataOrbCategoryStatus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataOrbCategoryStatus::DTI);
}

inline MtAllocator* CDataOrbElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataOrbElement::DTI);
}

inline MtAllocator* CDataOrbElementGroup::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataOrbElementGroup::DTI);
}

inline MtAllocator* CDataOrbGainExtendParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataOrbGainExtendParam::DTI);
}

inline void* CDataOrbGainExtendParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataOrbGainExtendParam::DTI)->memAlloc(sz, align, ::CDataOrbGainExtendParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataOrbPageStatus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataOrbPageStatus::DTI);
}

inline MtAllocator* CDataReleaseOrbElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataReleaseOrbElement::DTI);
}

inline MtAllocator* CDataStatusInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataStatusInfo::DTI);
}

inline void* CDataStatusInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStatusInfo::DTI)->memAlloc(sz, align, ::CDataStatusInfo::DTI.::MtDTI::getID());
}

template <> inline int nPacket::Write<CDataOrbCategoryStatus>(CPacket& packet, const MtTypedArray<CDataOrbCategoryStatus>& mtar);

template <>
inline int nPacket::Write<CDataStatusInfo>(CPacket& packet, const CDataStatusInfo& d) {
    if (::nPacket::Write(packet, d.m_unHp) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unStamina) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucRevivePoint) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unMaxHp) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unMaxStamina) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unWhiteHp) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unGainHp) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unGainStamina) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unGainAttack) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unGainDefense) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unGainMagicAttack) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unGainMagicDefense) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataStatusInfo>(CPacket& packet, CDataStatusInfo& d) {
    if (::nPacket::Read(packet, d.m_unHp) != 0) {
        if (::nPacket::Read(packet, d.m_unStamina) != 0) {
            if (::nPacket::Read(packet, d.m_ucRevivePoint) != 0) {
                if (::nPacket::Read(packet, d.m_unMaxHp) != 0) {
                    if (::nPacket::Read(packet, d.m_unMaxStamina) != 0) {
                        if (::nPacket::Read(packet, d.m_unWhiteHp) != 0) {
                            if (::nPacket::Read(packet, d.m_unGainHp) != 0) {
                                if (::nPacket::Read(packet, d.m_unGainStamina) != 0) {
                                    if (::nPacket::Read(packet, d.m_unGainAttack) != 0) {
                                        if (::nPacket::Read(packet, d.m_unGainDefense) != 0) {
                                            if (::nPacket::Read(packet, d.m_unGainMagicAttack) != 0) {
                                                return ::nPacket::Read(packet, d.m_unGainMagicDefense) != 0;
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
inline int nPacket::Write<CDataCharacterJobData>(CPacket& packet, const CDataCharacterJobData& d) {
    if (::nPacket::Write(packet, d.m_ucJob) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unExp) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unJobPoint) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unLv) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usAtk) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usDef) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMAtk) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMDef) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usStrength) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usDownPower) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usShakePower) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usStunPower) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usConstitution) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usGuts) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucFireResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucIceResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucThunderResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucHolyResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucDarkResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucSpreadResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucFreezeResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucShockResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucAbsorbResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucDarkElmResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucPoisonResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucSlowResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucSleepResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucStunResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucWetResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucOilResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucSealResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucCurseResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucSoftResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucStoneResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucGoldResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucFireReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucIceReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucThunderReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucHolyReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucDarkReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucAtkDownResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucDefDownResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucMAtkDownResist) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucMDefDownResist) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataCharacterJobData>(CPacket& packet, CDataCharacterJobData& d) {
    if (::nPacket::Read(packet, d.m_ucJob) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unExp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unJobPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unLv) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usAtk) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usDef) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMAtk) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMDef) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usStrength) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usDownPower) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usShakePower) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usStunPower) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usConstitution) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usGuts) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucFireResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucIceResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucThunderResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucHolyResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucDarkResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucSpreadResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucFreezeResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucShockResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucAbsorbResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucDarkElmResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucPoisonResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucSlowResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucSleepResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucStunResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucWetResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucOilResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucSealResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucCurseResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucSoftResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucStoneResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucGoldResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucFireReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucIceReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucThunderReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucHolyReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucDarkReduceResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucAtkDownResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucDefDownResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucMAtkDownResist) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucMDefDownResist) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataCharacterEquipData>(CPacket& packet, const CDataCharacterEquipData& d) {
    if (::nPacket::Write(packet, d.m_EquipList) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataCharacterEquipData>(CPacket& packet, CDataCharacterEquipData& d) {
    return ::nPacket::Read(packet, d.m_EquipList) != 0;
}

template <>
inline int nPacket::Write<CDataOrbGainExtendParam>(CPacket& packet, const CDataOrbGainExtendParam& d) {
    if (::nPacket::Write(packet, d.m_usHpMax) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usStaminaMax) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usAttack) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usDefence) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMagicAttack) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMagicDefence) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usAbilityCost) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usJewerlySlot) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usUseItemSlot) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMaterialItemSlot) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usEquipItemSlot) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMainPawnSlot) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usSupportPawnSlot) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataOrbGainExtendParam>(CPacket& packet, CDataOrbGainExtendParam& d) {
    if (::nPacket::Read(packet, d.m_usHpMax) != 0) {
        if (::nPacket::Read(packet, d.m_usStaminaMax) != 0) {
            if (::nPacket::Read(packet, d.m_usAttack) != 0) {
                if (::nPacket::Read(packet, d.m_usDefence) != 0) {
                    if (::nPacket::Read(packet, d.m_usMagicAttack) != 0) {
                        if (::nPacket::Read(packet, d.m_usMagicDefence) != 0) {
                            if (::nPacket::Read(packet, d.m_usAbilityCost) != 0) {
                                if (::nPacket::Read(packet, d.m_usJewerlySlot) != 0) {
                                    if (::nPacket::Read(packet, d.m_usUseItemSlot) != 0) {
                                        if (::nPacket::Read(packet, d.m_usMaterialItemSlot) != 0) {
                                            if (::nPacket::Read(packet, d.m_usEquipItemSlot) != 0) {
                                                if (::nPacket::Read(packet, d.m_usMainPawnSlot) != 0) {
                                                    return ::nPacket::Read(packet, d.m_usSupportPawnSlot) != 0;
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

template <> inline int nPacket::Write<CDataOrbCategoryStatus>(CPacket& packet, const CDataOrbCategoryStatus& d) {
    if (::nPacket::Write(packet, d.m_ucCategoryID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucReleaseNum) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataOrbCategoryStatus>(CPacket& packet, CDataOrbCategoryStatus& d) {
    if (::nPacket::Read(packet, d.m_ucCategoryID) != 0) {
        return ::nPacket::Read(packet, d.m_ucReleaseNum) != 0;
    }
    return 0;
}

template <> inline int nPacket::Write<CDataOrbPageStatus>(CPacket& packet, const CDataOrbPageStatus& d) {
    if (::nPacket::Write(packet, d.m_ucPageNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CategoryStatusList) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataOrbPageStatus>(CPacket& packet, CDataOrbPageStatus& d) {
    if (::nPacket::Read(packet, d.m_ucPageNo) != 0) {
        return ::nPacket::Read(packet, d.m_CategoryStatusList) != 0;
    }
    return 0;
}

template <> inline int nPacket::Write<CDataArisenProfile>(CPacket& packet, const CDataArisenProfile& d) {
    if (::nPacket::Write(packet, d.m_ucBackgroundID) != 0) {
        if (::nPacket::Write(packet, d.m_Title) != 0) {
            if (::nPacket::Write(packet, d.m_usMotionID) != 0) {
                if (::nPacket::Write(packet, d.m_unMotionFrameNo) != 0) {
                    *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataArisenProfile>(CPacket& packet, CDataArisenProfile& d) {
    if (::nPacket::Read(packet, d.m_ucBackgroundID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Title) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMotionID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unMotionFrameNo) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataContextNormalSkillData>(CPacket& packet, const CDataContextNormalSkillData& d) {
    if (::nPacket::Write(packet, d.m_ucSkillNo) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataContextNormalSkillData>(CPacket& packet, CDataContextNormalSkillData& d) {
    return ::nPacket::Read(packet, d.m_ucSkillNo) != 0;
}

template <> inline int nPacket::Write<CDataContextAcquirementData>(CPacket& packet, const CDataContextAcquirementData& d) {
    if (::nPacket::Write(packet, d.m_ucSlotNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unAcquirementNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucAcquirementLv) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataContextAcquirementData>(CPacket& packet, CDataContextAcquirementData& d) {
    if (::nPacket::Read(packet, d.m_ucSlotNo) != 0) {
        if (::nPacket::Read(packet, d.m_unAcquirementNo) != 0) {
            return ::nPacket::Read(packet, d.m_ucAcquirementLv) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataReleaseOrbElement>(CPacket& packet, CDataReleaseOrbElement& d) {
    if (::nPacket::Read(packet, d.m_unElementID) != 0) {
        if (::nPacket::Read(packet, d.m_ucPageNo) != 0) {
            if (::nPacket::Read(packet, d.m_ucGroupNo) != 0) {
                return ::nPacket::Read(packet, d.m_ucIndex) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataOrbElement>(CPacket& packet, CDataOrbElement& d) {
    if (::nPacket::Read(packet, d.m_unElementID) != 0) {
        if (::nPacket::Read(packet, d.m_unParamType) != 0) {
            if (::nPacket::Read(packet, d.m_unParamID) != 0) {
                if (::nPacket::Read(packet, d.m_unParamValue) != 0) {
                    if (::nPacket::Read(packet, d.m_unRequireOrb) != 0) {
                        return ::nPacket::Read(packet, d.m_unIconNo) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataOrbElementGroup>(CPacket& packet, CDataOrbElementGroup& d) {
    if (::nPacket::Read(packet, d.m_unGroupNo) != 0) {
        return ::nPacket::Read(packet, d.m_OrbElementList) != 0;
    }
    return 0;
}

template <> inline int nPacket::Write<CDataCharacterJobData>(CPacket& packet, const MtTypedArray<CDataCharacterJobData>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataCharacterJobData& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataContextNormalSkillData>(CPacket& packet, const MtTypedArray<CDataContextNormalSkillData>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataContextNormalSkillData& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataOrbCategoryStatus>(CPacket& packet, const MtTypedArray<CDataOrbCategoryStatus>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataOrbCategoryStatus& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> int nPacket::Write<CDataCharacterEquipData>(CPacket& packet, const MtTypedArray<CDataCharacterEquipData>& mtar);

template <> int nPacket::Write<CDataContextAcquirementData>(CPacket& packet, const MtTypedArray<CDataContextAcquirementData>& mtar);

template <> int nPacket::Write<CDataOrbPageStatus>(CPacket& packet, const MtTypedArray<CDataOrbPageStatus>& mtar);
