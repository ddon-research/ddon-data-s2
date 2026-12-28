#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "CharacterCommon.h"
#include "CharacterEdit.h"
#include "Common.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "Pawn.h"
#include "../../cPacket.h"

// Forward declarations
class CDataCommonU32;
class CDataContextAcquirementData;
class CDataContextNormalSkillData;
class CDataEditInfo;
class CDataPawnReaction;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataAllContextPlayer;
class CDataContextBase;
class CDataContextCrestData;
class CDataContextEquipData;
class CDataContextEquipJobItemData;
class CDataContextJobData;
class CDataContextPawnInfo;
class CDataContextPlayerInfo;
class CDataContextResist;
class CDataContextSetAdditional;
class CDataContextSetBase;
class CDataContextSetInfo;
class CDataLobbyContextPlayer;
class CDataNetPos;
class CDataOcdActive;
class CDataOcdImmuneLv;
class CDataPartyContextPawn;
class CDataPartyContextPlayer;
class CDataVector3;

// Type aliases from DWARF
using CContextBase = CDataContextBase;
using CContextPawnInfo = CDataContextPawnInfo;
using CContextPlayerInfo = CDataContextPlayerInfo;
using CContextResist = CDataContextResist;
using CContextSetAdditional = CDataContextSetAdditional;
using CContextSetBase = CDataContextSetBase;
using CEditInfo = CDataEditInfo;
using CNetPos = CDataNetPos;
using CVector3 = CDataVector3;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using b8 = bool;
using f32 = float;
using f64 = double;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class CDataContextCrestData : public CPacketDataBase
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
    explicit CDataContextCrestData();
    explicit CDataContextCrestData(u16);
public:
    u16 m_usItemID;  // offset: 0x8
    static MyDTI DTI;
};

class CDataContextEquipData : public CPacketDataBase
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
    explicit CDataContextEquipData();
    explicit CDataContextEquipData(u16, u8, u32, const MtTypedArray<CDataContextCrestData>&);
public:
    u16 m_usItemID;  // offset: 0x8
    u8 m_ucColorNo;  // offset: 0xa
    u32 m_unQualityParam;  // offset: 0xc
    MtTypedArray<CDataContextCrestData> m_CrestDataList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataContextEquipJobItemData : public CPacketDataBase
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
    explicit CDataContextEquipJobItemData();
    explicit CDataContextEquipJobItemData(u16, u8);
public:
    u16 m_usItemID;  // offset: 0x8
    u8 m_ucSlotNo;  // offset: 0xa
    static MyDTI DTI;
};

class CDataContextJobData : public CPacketDataBase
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
    explicit CDataContextJobData();
    explicit CDataContextJobData(u8, u16, u64, u64);
public:
    u8 m_ucJob;  // offset: 0x8
    u16 m_usLv;  // offset: 0xa
    u64 m_ullExp;  // offset: 0x10
    u64 m_ullJobPoint;  // offset: 0x18
    static MyDTI DTI;
};

class CDataContextPawnInfo : public CPacketDataBase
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
    explicit CDataContextPawnInfo();
    explicit CDataContextPawnInfo(const MtTypedArray<CDataPawnReaction>&);
public:
    MtTypedArray<CDataPawnReaction> m_PawnReactionList;  // offset: 0x8
    static MyDTI DTI;
};

class CDataContextResist : public CPacketDataBase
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
    explicit CDataContextResist();
    explicit CDataContextResist(u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
public:
    u8 m_ucFireResist;  // offset: 0x8
    u8 m_ucIceResist;  // offset: 0x9
    u8 m_ucThunderResist;  // offset: 0xa
    u8 m_ucHolyResist;  // offset: 0xb
    u8 m_ucDarkResist;  // offset: 0xc
    u8 m_ucSpreadResist;  // offset: 0xd
    u8 m_ucFreezeResist;  // offset: 0xe
    u8 m_ucShockResist;  // offset: 0xf
    u8 m_ucAbsorbResist;  // offset: 0x10
    u8 m_ucDarkElmResist;  // offset: 0x11
    u8 m_ucPoisonResist;  // offset: 0x12
    u8 m_ucSlowResist;  // offset: 0x13
    u8 m_ucSleepResist;  // offset: 0x14
    u8 m_ucStunResist;  // offset: 0x15
    u8 m_ucWetResist;  // offset: 0x16
    u8 m_ucOilResist;  // offset: 0x17
    u8 m_ucSealResist;  // offset: 0x18
    u8 m_ucCurseResist;  // offset: 0x19
    u8 m_ucSoftResist;  // offset: 0x1a
    u8 m_ucStoneResist;  // offset: 0x1b
    u8 m_ucGoldResist;  // offset: 0x1c
    u8 m_ucFireReduceResist;  // offset: 0x1d
    u8 m_ucIceReduceResist;  // offset: 0x1e
    u8 m_ucThunderReduceResist;  // offset: 0x1f
    u8 m_ucHolyReduceResist;  // offset: 0x20
    u8 m_ucDarkReduceResist;  // offset: 0x21
    u8 m_ucAtkDownResist;  // offset: 0x22
    u8 m_ucDefDownResist;  // offset: 0x23
    u8 m_ucMAtkDownResist;  // offset: 0x24
    u8 m_ucMDefDownResist;  // offset: 0x25
    static MyDTI DTI;
};

class CDataContextSetBase : public CPacketDataBase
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
    explicit CDataContextSetBase();
    explicit CDataContextSetBase(u32, u32, s32, s32, s32);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unUniqueID;  // offset: 0xc
    s32 m_nStageNo;  // offset: 0x10
    s32 m_nEncountArea;  // offset: 0x14
    s32 m_nMasterIndex;  // offset: 0x18
    static MyDTI DTI;
};

class CDataNetPos : public CPacketDataBase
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
    explicit CDataNetPos();
    explicit CDataNetPos(f64, f32, f64);
public:
    f64 m_dx;  // offset: 0x8
    f32 m_fy;  // offset: 0x10
    f64 m_dz;  // offset: 0x18
    static MyDTI DTI;
};

class CDataOcdActive : public CPacketDataBase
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
    explicit CDataOcdActive();
    explicit CDataOcdActive(u8, u8);
public:
    u8 m_ucOcdUID;  // offset: 0x8
    u8 m_ucOcdActiveLv;  // offset: 0x9
    static MyDTI DTI;
};

class CDataOcdImmuneLv : public CPacketDataBase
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
    explicit CDataOcdImmuneLv();
    explicit CDataOcdImmuneLv(u8, u8);
public:
    u8 m_ucIndex;  // offset: 0x8
    u8 m_ucImmuneLv;  // offset: 0x9
    static MyDTI DTI;
};

class CDataVector3 : public CPacketDataBase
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
    explicit CDataVector3();
    explicit CDataVector3(f32, f32, f32);
public:
    f32 m_fx;  // offset: 0x8
    f32 m_fy;  // offset: 0xc
    f32 m_fz;  // offset: 0x10
    static MyDTI DTI;
};

class CDataContextBase : public CPacketDataBase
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
    explicit CDataContextBase();
    explicit CDataContextBase(int, u32, int, int, const CNetPos&, f32, u8, u8, const char*, const char*, const MtTypedArray<CDataContextEquipData>&, const MtTypedArray<CDataContextEquipData>&, const MtTypedArray<CDataContextEquipJobItemData>&, b8, b8, u8, u8, u32, b8, const MtTypedArray<CDataContextNormalSkillData>&, const MtTypedArray<CDataContextAcquirementData>&, const MtTypedArray<CDataContextAcquirementData>&, u32, u32);
public:
    int m_nMemberIndex;  // offset: 0x8
    u32 m_unPawnId;  // offset: 0xc
    int m_nStageNo;  // offset: 0x10
    int m_nStartPosNo;  // offset: 0x14
    CNetPos m_Pos;  // offset: 0x18
    f32 m_fAngleY;  // offset: 0x38
    u8 m_ucSex;  // offset: 0x3c
    u8 m_ucColor;  // offset: 0x3d
    MtString m_wstrFirstName;  // offset: 0x40
    MtString m_wstrLastName;  // offset: 0x48
    MtTypedArray<CDataContextEquipData> m_ContextEquipPerformanceList;  // offset: 0x50
    MtTypedArray<CDataContextEquipData> m_ContextEquipVisualList;  // offset: 0x70
    MtTypedArray<CDataContextEquipJobItemData> m_ContextEquipJobItemList;  // offset: 0x90
    b8 m_bHideEquipHead;  // offset: 0xb0
    b8 m_bHideEquipLantern;  // offset: 0xb1
    u8 m_ucHmType;  // offset: 0xb2
    u8 m_ucPawnType;  // offset: 0xb3
    u32 m_unCharacterId;  // offset: 0xb4
    b8 m_bSetWaitFlag;  // offset: 0xb8
    MtTypedArray<CDataContextNormalSkillData> m_ContextNormalSkillList;  // offset: 0xc0
    MtTypedArray<CDataContextAcquirementData> m_ContextSkillList;  // offset: 0xe0
    MtTypedArray<CDataContextAcquirementData> m_ContextAbilityList;  // offset: 0x100
    u32 m_unAbilityCostSum;  // offset: 0x120
    u32 m_unAbilityCostMax;  // offset: 0x124
    static MyDTI DTI;
};

class CDataContextPlayerInfo : public CPacketDataBase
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
    explicit CDataContextPlayerInfo();
    explicit CDataContextPlayerInfo(u8, f32, f32, f32, f32, f32, f32, u16, u64, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u64, u32, u32, u32, u32, u32, u32, u32, u8, u8, const MtTypedArray<CDataContextJobData>&, const MtTypedArray<CDataCommonU32>&, const MtTypedArray<CDataOcdActive>&, const CNetPos&, const CVector3&, const CNetPos&, const CNetPos&, u8, u8, u32, u16);
public:
    u8 m_ucJob;  // offset: 0x8
    f32 m_fHP;  // offset: 0xc
    f32 m_fMaxHP;  // offset: 0x10
    f32 m_fWhiteHP;  // offset: 0x14
    f32 m_fStamina;  // offset: 0x18
    f32 m_fMaxStamina;  // offset: 0x1c
    f32 m_fWeight;  // offset: 0x20
    u16 m_usLv;  // offset: 0x24
    u64 m_ullExp;  // offset: 0x28
    u32 m_unAtk;  // offset: 0x30
    u32 m_unDef;  // offset: 0x34
    u32 m_unMAtk;  // offset: 0x38
    u32 m_unMDef;  // offset: 0x3c
    u32 m_unStrength;  // offset: 0x40
    u32 m_unDownPower;  // offset: 0x44
    u32 m_unShakePower;  // offset: 0x48
    u32 m_unStanPower;  // offset: 0x4c
    u32 m_unConstitution;  // offset: 0x50
    u32 m_unGuts;  // offset: 0x54
    u64 m_ullJobPoint;  // offset: 0x58
    u32 m_unGainHp;  // offset: 0x60
    u32 m_unGainStamina;  // offset: 0x64
    u32 m_unGainAttack;  // offset: 0x68
    u32 m_unGainDefense;  // offset: 0x6c
    u32 m_unGainMagicAttack;  // offset: 0x70
    u32 m_unGainMagicDefense;  // offset: 0x74
    u32 m_unActNo;  // offset: 0x78
    u8 m_ucRevivePoint;  // offset: 0x7c
    u8 m_ucCustomSkillGroup;  // offset: 0x7d
    MtTypedArray<CDataContextJobData> m_JobList;  // offset: 0x80
    MtTypedArray<CDataCommonU32> m_ChargeEffectList;  // offset: 0xa0
    MtTypedArray<CDataOcdActive> m_OcdActiveList;  // offset: 0xc0
    CNetPos m_CliffPos;  // offset: 0xe0
    CVector3 m_CliffNormal;  // offset: 0x100
    CNetPos m_CliffStartPos;  // offset: 0x118
    CNetPos m_CliffStartOldPos;  // offset: 0x138
    u8 m_ucCatchType;  // offset: 0x158
    u8 m_ucCatchJointNo;  // offset: 0x159
    u32 m_unCatchTargetUID;  // offset: 0x15c
    u16 m_usCustomWork;  // offset: 0x160
    static MyDTI DTI;
};

class CDataContextSetAdditional : public CPacketDataBase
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
    explicit CDataContextSetAdditional();
    explicit CDataContextSetAdditional(s32, b8, const CNetPos&, f32, f32, f32, u32, u8, u16, u32, u16, u64, u16, u16, const MtTypedArray<CDataOcdActive>&, const MtTypedArray<CDataOcdImmuneLv>&, f32, f32, const CNetPos&, const CVector3&, const CNetPos&, const CNetPos&, u32, s32, const CVector3&, u16, u16, u32, const CNetPos&, u32, u64, u8, u64, u64, u64, u64, u32, b8, b8, u64, const CNetPos&, const CVector3&, const CNetPos&, u32, u8, u8, u32, u32);
public:
    s32 m_nMasterIndex;  // offset: 0x8
    b8 m_bMasterChangeFlag;  // offset: 0xc
    CNetPos m_Pos;  // offset: 0x10
    f32 m_fMoveSpeed;  // offset: 0x30
    f32 m_fMoveAngle;  // offset: 0x34
    f32 m_fAngleY;  // offset: 0x38
    u32 m_unActNo;  // offset: 0x3c
    u8 m_ucActReqPrio;  // offset: 0x40
    u16 m_usActAtkAdjustUniqueID;  // offset: 0x42
    u32 m_unActFreeWork;  // offset: 0x44
    u64 m_ullHp[10];  // offset: 0x48
    u16 m_usUseRegionBit;  // offset: 0x98
    u64 m_ullHpWhite;  // offset: 0xa0
    u16 m_usCommonWork;  // offset: 0xa8
    u16 m_usCustomWork;  // offset: 0xaa
    MtTypedArray<CDataOcdActive> m_OcdActiveList;  // offset: 0xb0
    MtTypedArray<CDataOcdImmuneLv> m_OcdImmuneLvList;  // offset: 0xd0
    f32 m_fEnchantRate;  // offset: 0xf0
    f32 m_fAilmentDamage;  // offset: 0xf4
    CNetPos m_CliffPos;  // offset: 0xf8
    CVector3 m_CliffNormal;  // offset: 0x118
    CNetPos m_CliffStartPos;  // offset: 0x130
    CNetPos m_CliffStartOldPos;  // offset: 0x150
    u32 m_unClimbEnemyID;  // offset: 0x170
    s32 m_nJointNo;  // offset: 0x174
    CVector3 m_JointOffset;  // offset: 0x178
    u16 m_usNodeIndex;  // offset: 0x190
    u16 m_usGeomIndex;  // offset: 0x192
    u32 m_unTargetUID;  // offset: 0x194
    CNetPos m_TargetPos;  // offset: 0x198
    s32 m_nEncountAreaBuff[3];  // offset: 0x1b8
    u32 m_unEnemyStatusGroupNoNum;  // offset: 0x1c4
    u32 m_unEnemyStatusGroupNo[16];  // offset: 0x1c8
    u32 m_unEnemyStatusSubGroupNo[16];  // offset: 0x208
    u64 m_ullEnemyBitCtrlCollision;  // offset: 0x248
    u8 m_ucEnemyCtrlRegionSelectNo;  // offset: 0x250
    u64 m_ullEnemyBitCtrlParts;  // offset: 0x258
    u64 m_ullEnemyBitCtrlWorkRate;  // offset: 0x260
    u64 m_ullEnemyBitCtrlScale;  // offset: 0x268
    u64 m_ullEnemyBitCtrlMontage;  // offset: 0x270
    u32 m_unEnemyBitCtrlSyncBit;  // offset: 0x278
    b8 m_bIsEnemyWaitting;  // offset: 0x27c
    b8 m_bIsEnemyStartWait;  // offset: 0x27d
    u64 m_ullAttackParamUIDForDmVec;  // offset: 0x280
    CNetPos m_WallClimbPos;  // offset: 0x288
    CVector3 m_WallClimbNormal;  // offset: 0x2a8
    CNetPos m_WallClimbLandPos;  // offset: 0x2c0
    u32 m_unStateLive;  // offset: 0x2e0
    u8 m_ucCatchType;  // offset: 0x2e4
    u8 m_ucCatchJointNo;  // offset: 0x2e5
    u32 m_unCatchTargetUID;  // offset: 0x2e8
    u32 m_unQuestID;  // offset: 0x2ec
    static MyDTI DTI;
};

class CDataContextSetInfo : public CPacketDataBase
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
    explicit CDataContextSetInfo();
    explicit CDataContextSetInfo(const CContextSetBase&, const CContextSetAdditional&);
public:
    CContextSetBase m_Base;  // offset: 0x8
    CContextSetAdditional m_Additional;  // offset: 0x28
    static MyDTI DTI;
};

class CDataLobbyContextPlayer : public CPacketDataBase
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
    explicit CDataLobbyContextPlayer();
    explicit CDataLobbyContextPlayer(const CContextBase&, const CContextPlayerInfo&, const CEditInfo&);
public:
    CContextBase m_Base;  // offset: 0x8
    CContextPlayerInfo m_PlayerInfo;  // offset: 0x130
    CEditInfo m_EditInfo;  // offset: 0x298
    static MyDTI DTI;
};

class CDataPartyContextPawn : public CPacketDataBase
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
    explicit CDataPartyContextPawn();
    explicit CDataPartyContextPawn(const CContextBase&, const CContextPlayerInfo&, const CContextPawnInfo&, const CContextResist&, const CEditInfo&);
public:
    CContextBase m_Base;  // offset: 0x8
    CContextPlayerInfo m_PlayerInfo;  // offset: 0x130
    CContextPawnInfo m_PawnInfo;  // offset: 0x298
    CContextResist m_ResistInfo;  // offset: 0x2c0
    CEditInfo m_EditInfo;  // offset: 0x2e8
    static MyDTI DTI;
};

class CDataPartyContextPlayer : public CPacketDataBase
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
    explicit CDataPartyContextPlayer();
    explicit CDataPartyContextPlayer(const CContextBase&, const CContextPlayerInfo&, const CContextResist&, const CEditInfo&);
public:
    CContextBase m_Base;  // offset: 0x8
    CContextPlayerInfo m_PlayerInfo;  // offset: 0x130
    CContextResist m_ResistInfo;  // offset: 0x298
    CEditInfo m_EditInfo;  // offset: 0x2c0
    static MyDTI DTI;
};

class CDataAllContextPlayer : public CPacketDataBase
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
    explicit CDataAllContextPlayer();
    explicit CDataAllContextPlayer(const CContextBase&, const CContextPlayerInfo&, const CContextResist&, const CEditInfo&);
public:
    CContextBase m_Base;  // offset: 0x8
    CContextPlayerInfo m_PlayerInfo;  // offset: 0x130
    CContextResist m_ResistInfo;  // offset: 0x298
    CEditInfo m_EditInfo;  // offset: 0x2c0
    static MyDTI DTI;
};

inline void* CDataAllContextPlayer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataContextBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataContextCrestData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContextCrestData::CDataContextCrestData() {
    this->m_usItemID = 0;
}

inline void* CDataContextEquipData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataContextEquipJobItemData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContextEquipJobItemData::CDataContextEquipJobItemData() {
    this->m_usItemID = 0;
    this->m_ucSlotNo = 0;
}

inline void* CDataContextJobData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContextJobData::CDataContextJobData() {
    this->m_ucJob = 0;
    this->m_usLv = 0;
    this->m_ullJobPoint = 0;
    this->m_ullExp = 0;
}

inline void* CDataContextPawnInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContextPawnInfo::CDataContextPawnInfo() {
}

inline void* CDataContextPlayerInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataContextResist::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContextResist::CDataContextResist() {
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
}

inline void* CDataContextSetAdditional::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataContextSetBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContextSetBase::CDataContextSetBase() {
    this->m_nMasterIndex = 0;
    this->m_nStageNo = 0;
    this->m_nEncountArea = 0;
    this->m_unID = 0;
    this->m_unUniqueID = 0;
}

inline void* CDataContextSetInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContextSetInfo::CDataContextSetInfo() {
}

inline void* CDataLobbyContextPlayer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLobbyContextPlayer::CDataLobbyContextPlayer() {
}

inline void* CDataNetPos::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataNetPos::CDataNetPos() {
    this->m_dx = 0.0;
    this->m_fy = 0.0f;
    this->m_dz = 0.0;
}

inline void* CDataOcdActive::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOcdActive::CDataOcdActive() {
    this->m_ucOcdUID = 0;
    this->m_ucOcdActiveLv = 0;
}

inline void* CDataOcdImmuneLv::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOcdImmuneLv::CDataOcdImmuneLv() {
    this->m_ucIndex = 0;
    this->m_ucImmuneLv = 0;
}

inline void* CDataPartyContextPawn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataPartyContextPlayer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataVector3::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataVector3::CDataVector3() {
    this->m_fx = 0.0f;
    this->m_fy = 0.0f;
    this->m_fz = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataContextBase::CDataContextBase() : m_nMemberIndex(0), m_unPawnId(0), m_nStageNo(0), m_nStartPosNo(0), m_Pos(), m_fAngleY(0.0f), m_ucSex(0), m_ucColor(0), m_wstrFirstName(), m_wstrLastName(), m_ContextEquipPerformanceList(), m_ContextEquipVisualList(), m_ContextEquipJobItemList(), m_bHideEquipHead(false), m_bHideEquipLantern(false), m_ucHmType(0), m_ucPawnType(0), m_unCharacterId(0), m_bSetWaitFlag(false), m_ContextNormalSkillList(), m_ContextSkillList(), m_ContextAbilityList(), m_unAbilityCostSum(0), m_unAbilityCostMax(0) {
}

inline void* CDataContextBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContextBase::DTI)->memAlloc(sz, align, ::CDataContextBase::DTI.::MtDTI::getID());
}

inline CDataContextEquipData::CDataContextEquipData() : m_usItemID(0u), m_ucColorNo(0u), m_unQualityParam(0u), m_CrestDataList(0) {
}

inline CDataContextPlayerInfo::CDataContextPlayerInfo() : m_ucJob(0), m_fHP(0.0f), m_fMaxHP(0.0f), m_fWhiteHP(0.0f), m_fStamina(0.0f), m_fMaxStamina(0.0f), m_fWeight(0.0f), m_usLv(0), m_ullExp(0), m_unAtk(0), m_unDef(0), m_unMAtk(0), m_unMDef(0), m_unStrength(0), m_unDownPower(0), m_unShakePower(0), m_unStanPower(0), m_unConstitution(0), m_unGuts(0), m_ullJobPoint(0), m_unGainHp(0), m_unGainStamina(0), m_unGainAttack(0), m_unGainDefense(0), m_unGainMagicAttack(0), m_unGainMagicDefense(0), m_unActNo(0), m_ucRevivePoint(0), m_ucCustomSkillGroup(0), m_JobList(), m_ChargeEffectList(), m_OcdActiveList(), m_CliffPos(), m_CliffNormal(), m_CliffStartPos(), m_CliffStartOldPos(), m_ucCatchType(0), m_ucCatchJointNo(0), m_unCatchTargetUID(0), m_usCustomWork(0) {
}

inline void* CDataContextPlayerInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContextPlayerInfo::DTI)->memAlloc(sz, align, ::CDataContextPlayerInfo::DTI.::MtDTI::getID());
}

inline CDataContextSetAdditional::CDataContextSetAdditional() : m_nMasterIndex(0), m_bMasterChangeFlag(false), m_fMoveSpeed(0.0f), m_fMoveAngle(0.0f), m_fAngleY(0.0f), m_unActNo(0u), m_ucActReqPrio(static_cast<u8>(0)), m_usActAtkAdjustUniqueID(static_cast<u16>(0)), m_unActFreeWork(0u), m_usUseRegionBit(static_cast<u16>(0)), m_ullHpWhite(static_cast<u64>(0)), m_usCommonWork(static_cast<u16>(0)), m_usCustomWork(static_cast<u16>(0)), m_fEnchantRate(0.0f), m_fAilmentDamage(0.0f), m_unClimbEnemyID(0u), m_nJointNo(0), m_usNodeIndex(static_cast<u16>(0)), m_usGeomIndex(static_cast<u16>(0)), m_unTargetUID(0u), m_unEnemyStatusGroupNoNum(0u), m_ullEnemyBitCtrlCollision(static_cast<u64>(0)), m_ucEnemyCtrlRegionSelectNo(static_cast<u8>(0)), m_ullEnemyBitCtrlParts(static_cast<u64>(0)), m_ullEnemyBitCtrlWorkRate(static_cast<u64>(0)), m_ullEnemyBitCtrlScale(static_cast<u64>(0)), m_ullEnemyBitCtrlMontage(static_cast<u64>(0)), m_unEnemyBitCtrlSyncBit(0u), m_bIsEnemyWaitting(false), m_bIsEnemyStartWait(false), m_ullAttackParamUIDForDmVec(static_cast<u64>(0)), m_unStateLive(0u), m_ucCatchType(static_cast<u8>(0)), m_ucCatchJointNo(static_cast<u8>(0)), m_unCatchTargetUID(0u), m_unQuestID(0u) {
}

inline MtAllocator* CDataAllContextPlayer::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAllContextPlayer::DTI);
}

inline void* CDataAllContextPlayer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAllContextPlayer::DTI)->memAlloc(sz, align, ::CDataAllContextPlayer::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataContextBase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextBase::DTI);
}

inline MtAllocator* CDataContextCrestData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextCrestData::DTI);
}

inline MtAllocator* CDataContextEquipData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextEquipData::DTI);
}

inline MtAllocator* CDataContextEquipJobItemData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextEquipJobItemData::DTI);
}

inline MtAllocator* CDataContextJobData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextJobData::DTI);
}

inline MtAllocator* CDataContextPawnInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextPawnInfo::DTI);
}

inline void* CDataContextPawnInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContextPawnInfo::DTI)->memAlloc(sz, align, ::CDataContextPawnInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataContextPlayerInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextPlayerInfo::DTI);
}

inline MtAllocator* CDataContextResist::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextResist::DTI);
}

inline void* CDataContextResist::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContextResist::DTI)->memAlloc(sz, align, ::CDataContextResist::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataContextSetAdditional::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextSetAdditional::DTI);
}

inline void* CDataContextSetAdditional::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContextSetAdditional::DTI)->memAlloc(sz, align, ::CDataContextSetAdditional::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataContextSetBase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextSetBase::DTI);
}

inline void* CDataContextSetBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContextSetBase::DTI)->memAlloc(sz, align, ::CDataContextSetBase::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataContextSetInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContextSetInfo::DTI);
}

inline void* CDataContextSetInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContextSetInfo::DTI)->memAlloc(sz, align, ::CDataContextSetInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataLobbyContextPlayer::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLobbyContextPlayer::DTI);
}

inline void* CDataLobbyContextPlayer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataLobbyContextPlayer::DTI)->memAlloc(sz, align, ::CDataLobbyContextPlayer::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataNetPos::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataNetPos::DTI);
}

inline void* CDataNetPos::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataNetPos::DTI)->memAlloc(sz, align, ::CDataNetPos::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataOcdActive::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataOcdActive::DTI);
}

inline MtAllocator* CDataOcdImmuneLv::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataOcdImmuneLv::DTI);
}

inline MtAllocator* CDataPartyContextPawn::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyContextPawn::DTI);
}

inline void* CDataPartyContextPawn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyContextPawn::DTI)->memAlloc(sz, align, ::CDataPartyContextPawn::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPartyContextPlayer::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyContextPlayer::DTI);
}

inline void* CDataPartyContextPlayer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyContextPlayer::DTI)->memAlloc(sz, align, ::CDataPartyContextPlayer::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataVector3::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataVector3::DTI);
}

inline void* CDataVector3::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataVector3::DTI)->memAlloc(sz, align, ::CDataVector3::DTI.::MtDTI::getID());
}

template <> inline int nPacket::Write<CDataOcdActive>(CPacket& packet, const MtTypedArray<CDataOcdActive>& mtar);

template <> inline int nPacket::Write<CDataOcdImmuneLv>(CPacket& packet, const MtTypedArray<CDataOcdImmuneLv>& mtar);

template <> inline int nPacket::Write<CDataVector3>(CPacket& packet, const CDataVector3& d) {
    if (::nPacket::Write(packet, d.m_fx) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_fy) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_fz) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataVector3>(CPacket& packet, CDataVector3& d) {
    if (::nPacket::Read(packet, d.m_fx) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fy) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fz) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataNetPos>(CPacket& packet, const CDataNetPos& d) {
    if (::nPacket::Write(packet, d.m_dx) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_fy) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_dz) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataNetPos>(CPacket& packet, CDataNetPos& d) {
    if (::nPacket::Read(packet, d.m_dx) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fy) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_dz) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataContextCrestData>(CPacket& packet, CDataContextCrestData& d) {
    return ::nPacket::Read(packet, d.m_usItemID) != 0;
}

template <> inline int nPacket::Read<CDataContextEquipJobItemData>(CPacket& packet, CDataContextEquipJobItemData& d) {
    if (::nPacket::Read(packet, d.m_usItemID) != 0) {
        return ::nPacket::Read(packet, d.m_ucSlotNo) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataContextJobData>(CPacket& packet, CDataContextJobData& d) {
    if (::nPacket::Read(packet, d.m_ucJob) != 0) {
        if (::nPacket::Read(packet, d.m_usLv) != 0) {
            if (::nPacket::Read(packet, d.m_ullExp) != 0) {
                return ::nPacket::Read(packet, d.m_ullJobPoint) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataOcdActive>(CPacket& packet, const CDataOcdActive& d) {
    if (::nPacket::Write(packet, d.m_ucOcdUID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucOcdActiveLv) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataOcdActive>(CPacket& packet, CDataOcdActive& d) {
    if (::nPacket::Read(packet, d.m_ucOcdUID) != 0) {
        return ::nPacket::Read(packet, d.m_ucOcdActiveLv) != 0;
    }
    return 0;
}

template <> inline int nPacket::Write<CDataOcdImmuneLv>(CPacket& packet, const CDataOcdImmuneLv& d) {
    if (::nPacket::Write(packet, d.m_ucIndex) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucImmuneLv) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataOcdImmuneLv>(CPacket& packet, CDataOcdImmuneLv& d) {
    if (::nPacket::Read(packet, d.m_ucIndex) != 0) {
        return ::nPacket::Read(packet, d.m_ucImmuneLv) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataContextBase>(CPacket& packet, CDataContextBase& d) {
    if (::nPacket::Read(packet, d.m_nMemberIndex) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unPawnId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nStageNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nStartPosNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Pos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fAngleY) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucSex) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucColor) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_wstrFirstName) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_wstrLastName) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ContextEquipPerformanceList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ContextEquipVisualList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ContextEquipJobItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bHideEquipHead) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bHideEquipLantern) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucHmType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucPawnType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unCharacterId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bSetWaitFlag) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ContextNormalSkillList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ContextSkillList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ContextAbilityList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unAbilityCostSum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unAbilityCostMax) == 0) {
        return 0;
    }
    return 1;
}

template <>
inline int nPacket::Read<CDataContextPlayerInfo>(CPacket& packet, CDataContextPlayerInfo& d) {
    if (::nPacket::Read(packet, d.m_ucJob) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fHP) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fMaxHP) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fWhiteHP) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fStamina) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fMaxStamina) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fWeight) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usLv) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullExp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unAtk) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unDef) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unMAtk) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unMDef) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unStrength) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unDownPower) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unShakePower) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unStanPower) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unConstitution) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGuts) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullJobPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGainHp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGainStamina) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGainAttack) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGainDefense) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGainMagicAttack) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGainMagicDefense) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unActNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucRevivePoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucCustomSkillGroup) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_JobList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ChargeEffectList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_OcdActiveList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CliffPos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CliffNormal) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CliffStartPos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CliffStartOldPos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucCatchType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucCatchJointNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unCatchTargetUID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usCustomWork) == 0) {
        return 0;
    }
    return 1;
}

template <>
inline int nPacket::Read<CDataContextResist>(CPacket& packet, CDataContextResist& d) {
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

template <> inline int nPacket::Read<CDataContextPawnInfo>(CPacket& packet, CDataContextPawnInfo& d) {
    return ::nPacket::Read(packet, d.m_PawnReactionList) != 0;
}

template <> inline int nPacket::Read<CDataLobbyContextPlayer>(CPacket& packet, CDataLobbyContextPlayer& d) {
    if (::nPacket::Read(packet, d.m_Base) != 0) {
        if (::nPacket::Read(packet, d.m_PlayerInfo) != 0) {
            return ::nPacket::Read(packet, d.m_EditInfo) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataPartyContextPlayer>(CPacket& packet, CDataPartyContextPlayer& d) {
    if (::nPacket::Read(packet, d.m_Base) != 0) {
        if (::nPacket::Read(packet, d.m_PlayerInfo) != 0) {
            if (::nPacket::Read(packet, d.m_ResistInfo) != 0) {
                return ::nPacket::Read(packet, d.m_EditInfo) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAllContextPlayer>(CPacket& packet, CDataAllContextPlayer& d) {
    if (::nPacket::Read(packet, d.m_Base) != 0) {
        if (::nPacket::Read(packet, d.m_PlayerInfo) != 0) {
            if (::nPacket::Read(packet, d.m_ResistInfo) != 0) {
                return ::nPacket::Read(packet, d.m_EditInfo) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataPartyContextPawn>(CPacket& packet, CDataPartyContextPawn& d) {
    if (::nPacket::Read(packet, d.m_Base) != 0) {
        if (::nPacket::Read(packet, d.m_PlayerInfo) != 0) {
            if (::nPacket::Read(packet, d.m_PawnInfo) != 0) {
                if (::nPacket::Read(packet, d.m_ResistInfo) != 0) {
                    return ::nPacket::Read(packet, d.m_EditInfo) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataContextSetBase>(CPacket& packet, const CDataContextSetBase& d) {
    if (::nPacket::Write(packet, d.m_unID) != 0) {
        if (::nPacket::Write(packet, d.m_unUniqueID) != 0) {
            if (::nPacket::Write(packet, d.m_nStageNo) != 0) {
                if (::nPacket::Write(packet, d.m_nEncountArea) != 0) {
                    if (::nPacket::Write(packet, d.m_nMasterIndex) != 0) {
                        *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataContextSetBase>(CPacket& packet, CDataContextSetBase& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_unUniqueID) != 0) {
            if (::nPacket::Read(packet, d.m_nStageNo) != 0) {
                if (::nPacket::Read(packet, d.m_nEncountArea) != 0) {
                    return ::nPacket::Read(packet, d.m_nMasterIndex) != 0;
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataContextSetAdditional>(CPacket& packet, const CDataContextSetAdditional& d) {
    if (::nPacket::Write(packet, d.m_nMasterIndex) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bMasterChangeFlag) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_Pos) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_fMoveSpeed) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_fMoveAngle) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_fAngleY) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unActNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucActReqPrio) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usActAtkAdjustUniqueID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unActFreeWork) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ullHp) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usUseRegionBit) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ullHpWhite) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usCommonWork) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usCustomWork) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_OcdActiveList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_OcdImmuneLvList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_fEnchantRate) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_fAilmentDamage) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CliffPos) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CliffNormal) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CliffStartPos) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CliffStartOldPos) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unClimbEnemyID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_nJointNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_JointOffset) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usNodeIndex) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usGeomIndex) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unTargetUID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_TargetPos) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_nEncountAreaBuff) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unEnemyStatusGroupNoNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unEnemyStatusGroupNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unEnemyStatusSubGroupNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ullEnemyBitCtrlCollision) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEnemyCtrlRegionSelectNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ullEnemyBitCtrlParts) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ullEnemyBitCtrlWorkRate) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ullEnemyBitCtrlScale) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ullEnemyBitCtrlMontage) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unEnemyBitCtrlSyncBit) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bIsEnemyWaitting) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bIsEnemyStartWait) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ullAttackParamUIDForDmVec) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_WallClimbPos) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_WallClimbNormal) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_WallClimbLandPos) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unStateLive) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucCatchType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucCatchJointNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unCatchTargetUID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unQuestID) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataContextSetAdditional>(CPacket& packet, CDataContextSetAdditional& d) {
    if (::nPacket::Read(packet, d.m_nMasterIndex) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bMasterChangeFlag) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Pos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fMoveSpeed) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fMoveAngle) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fAngleY) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unActNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucActReqPrio) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usActAtkAdjustUniqueID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unActFreeWork) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullHp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usUseRegionBit) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullHpWhite) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usCommonWork) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usCustomWork) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_OcdActiveList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_OcdImmuneLvList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fEnchantRate) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_fAilmentDamage) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CliffPos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CliffNormal) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CliffStartPos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CliffStartOldPos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unClimbEnemyID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nJointNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_JointOffset) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usNodeIndex) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usGeomIndex) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unTargetUID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_TargetPos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nEncountAreaBuff) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unEnemyStatusGroupNoNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unEnemyStatusGroupNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unEnemyStatusSubGroupNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullEnemyBitCtrlCollision) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucEnemyCtrlRegionSelectNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullEnemyBitCtrlParts) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullEnemyBitCtrlWorkRate) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullEnemyBitCtrlScale) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullEnemyBitCtrlMontage) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unEnemyBitCtrlSyncBit) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsEnemyWaitting) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsEnemyStartWait) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullAttackParamUIDForDmVec) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_WallClimbPos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_WallClimbNormal) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_WallClimbLandPos) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unStateLive) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucCatchType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucCatchJointNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unCatchTargetUID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuestID) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataContextSetInfo>(CPacket& packet, CDataContextSetInfo& d) {
    if (::nPacket::Read(packet, d.m_Base) != 0) {
        return ::nPacket::Read(packet, d.m_Additional) != 0;
    }
    return 0;
}

template <> inline int nPacket::Write<CDataOcdActive>(CPacket& packet, const MtTypedArray<CDataOcdActive>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataOcdActive& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataOcdImmuneLv>(CPacket& packet, const MtTypedArray<CDataOcdImmuneLv>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataOcdImmuneLv& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}
