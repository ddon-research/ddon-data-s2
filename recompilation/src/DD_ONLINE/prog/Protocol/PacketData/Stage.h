#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataAdditionalDropItem;
class CDataAdditionalGatheringItem;
class CDataAdditionalSetItemCondition;
class CDataAdditionalSetItemElement;
class CDataAdditionalSetItemEvent;
class CDataDropItemSetInfo;
class CDataEncounterPawnInfo;
class CDataGatheringEnemyLinkData;
class CDataGatheringEnemySetData;
class CDataGatheringItemElement;
class CDataGatheringItemGetRequest;
class CDataLayoutEnemyData;
class CDataLayoutItemData;
class CDataOmData;
class CDataRandomStageGroupPreset;
class CDataRandomStageInfo;
class CDataRandomStageLayer;
class CDataRandomStageLayerElement;
class CDataRandomStagePart;
class CDataStageAttribute;
class CDataStageInfo;
class CDataStageLayoutEnemyGroup;
class CDataStageLayoutEnemyGroupPreset;
class CDataStageLayoutEnemyPoint;
class CDataStageLayoutEnemyPresetEnemyInfoClient;
class CDataStageLayoutID;
class CDataStageLayoutItemGroup;
class CDataStageLayoutItemPoint;
class CDataStageLayoutItemPreset;
class CDataStageLayoutItemPresetElement;

// Type aliases from DWARF
using CAdditionalSetItemCondition = CDataAdditionalSetItemCondition;
using CGatheringEnemyLinkData = CDataGatheringEnemyLinkData;
using CStageAttribute = CDataStageAttribute;
using CStageLayoutEnemyPresetEnemyInfoClient = CDataStageLayoutEnemyPresetEnemyInfoClient;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using StageLayoutEnemyGroupPresetVec = MtTypedArray<CDataStageLayoutEnemyGroupPreset>;
using StageLayoutEnemyPointVec = MtTypedArray<CDataStageLayoutEnemyPoint>;
using StageLayoutItemPointVec = MtTypedArray<CDataStageLayoutItemPoint>;
using StageLayoutItemPresetElementVec = MtTypedArray<CDataStageLayoutItemPresetElement>;
using _Sizet = long unsigned int;
using __int64_t = long int;
using b8 = bool;
using f32 = float;
using f64 = double;
using s64 = __int64_t;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataAdditionalSetItemCondition : public CPacketDataBase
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
    explicit CDataAdditionalSetItemCondition();
    explicit CDataAdditionalSetItemCondition(b8, u8, u32);
public:
    b8 m_bisLampLight;  // offset: 0x8
    u8 m_ucExclusiveGroup;  // offset: 0x9
    u32 m_unEquipItem;  // offset: 0xc
    static MyDTI DTI;
};

class CDataAdditionalSetItemElement : public CPacketDataBase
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
    explicit CDataAdditionalSetItemElement();
    explicit CDataAdditionalSetItemElement(u32, u32, u8);
public:
    u32 m_unItemId;  // offset: 0x8
    u32 m_unNum;  // offset: 0xc
    u8 m_ucProb;  // offset: 0x10
    static MyDTI DTI;
};

class CDataDropItemSetInfo : public CPacketDataBase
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
    explicit CDataDropItemSetInfo();
    explicit CDataDropItemSetInfo(u8, u8, f64, f32, f64);
public:
    u8 m_ucID;  // offset: 0x8
    u8 m_ucMdlType;  // offset: 0x9
    f64 m_dX;  // offset: 0x10
    f32 m_fY;  // offset: 0x18
    f64 m_dZ;  // offset: 0x20
    static MyDTI DTI;
};

class CDataEncounterPawnInfo : public CPacketDataBase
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
    explicit CDataEncounterPawnInfo();
    explicit CDataEncounterPawnInfo(u32, u32, u32);
public:
    u32 m_ulLv;  // offset: 0x8
    u32 m_ulLvBand;  // offset: 0xc
    u32 m_ulThinkID;  // offset: 0x10
    static MyDTI DTI;
};

class CDataGatheringEnemySetData : public CPacketDataBase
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
    explicit CDataGatheringEnemySetData();
    explicit CDataGatheringEnemySetData(u32, u32);
public:
    u32 m_unGatherGroupNo;  // offset: 0x8
    u32 m_unGatherSetID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataGatheringItemElement : public CPacketDataBase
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
    explicit CDataGatheringItemElement();
    explicit CDataGatheringItemElement(u32, u32, u32);
public:
    u32 m_ulID;  // offset: 0x8
    u32 m_ulItemId;  // offset: 0xc
    u32 m_ulNum;  // offset: 0x10
    static MyDTI DTI;
};

class CDataGatheringItemGetRequest : public CPacketDataBase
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
    explicit CDataGatheringItemGetRequest();
    explicit CDataGatheringItemGetRequest(u32, u32);
public:
    u32 m_ulID;  // offset: 0x8
    u32 m_ulNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataLayoutItemData : public CPacketDataBase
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
    explicit CDataLayoutItemData();
    explicit CDataLayoutItemData(u8, b8, b8, b8, b8);
public:
    u8 m_ucPosID;  // offset: 0x8
    b8 m_bIsEmpty;  // offset: 0x9
    b8 m_bIsGathered;  // offset: 0xa
    b8 m_bIsAppearEnemy;  // offset: 0xb
    b8 m_bIsTreasurePoint;  // offset: 0xc
    static MyDTI DTI;
};

class CDataOmData : public CPacketDataBase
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
    explicit CDataOmData();
    explicit CDataOmData(u32, u32);
public:
    u32 m_ulKey;  // offset: 0x8
    u32 m_ulValue;  // offset: 0xc
    static MyDTI DTI;
};

class CDataRandomStageGroupPreset : public CPacketDataBase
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
    explicit CDataRandomStageGroupPreset();
    explicit CDataRandomStageGroupPreset(u32, u32, u32, u32);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unElementID;  // offset: 0xc
    u32 m_unGroupID;  // offset: 0x10
    u32 m_unPresetID;  // offset: 0x14
    static MyDTI DTI;
};

class CDataRandomStageInfo : public CPacketDataBase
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
    explicit CDataRandomStageInfo();
    explicit CDataRandomStageInfo(u32, u32);
public:
    u32 m_unLayerNo;  // offset: 0x8
    u32 m_unPartNo;  // offset: 0xc
    static MyDTI DTI;
};

class CDataRandomStageLayer : public CPacketDataBase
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
    explicit CDataRandomStageLayer();
    explicit CDataRandomStageLayer(u32, u32, u32);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unStageID;  // offset: 0xc
    u32 m_unLayerNo;  // offset: 0x10
    static MyDTI DTI;
};

class CDataRandomStageLayerElement : public CPacketDataBase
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
    explicit CDataRandomStageLayerElement();
    explicit CDataRandomStageLayerElement(u32, u32, u32, u32, u32);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unLayerID;  // offset: 0xc
    u32 m_unPartNo;  // offset: 0x10
    u32 m_unQuestLayoutFlagID;  // offset: 0x14
    u32 m_unProb;  // offset: 0x18
    static MyDTI DTI;
};

class CDataRandomStagePart : public CPacketDataBase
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
    explicit CDataRandomStagePart();
    explicit CDataRandomStagePart(u32, u32, u32);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unAreaNo;  // offset: 0xc
    u32 m_unStageID;  // offset: 0x10
    static MyDTI DTI;
};

class CDataStageAttribute : public CPacketDataBase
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
    explicit CDataStageAttribute();
    explicit CDataStageAttribute(b8, b8, b8, b8, b8, b8, b8, b8, b8);
public:
    b8 m_bIsSolo;  // offset: 0x8
    b8 m_bIsEnablePartyFunc;  // offset: 0x9
    b8 m_bIsAdventureCountKeep;  // offset: 0xa
    b8 m_bIsEnableCraft;  // offset: 0xb
    b8 m_bIsEnableStorage;  // offset: 0xc
    b8 m_bIsEnableStorageInCharge;  // offset: 0xd
    b8 m_bIsNotSessionReturn;  // offset: 0xe
    b8 m_bIsEnableBaggage;  // offset: 0xf
    b8 m_bIsClanBase;  // offset: 0x10
    static MyDTI DTI;
};

class CDataStageInfo : public CPacketDataBase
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
    explicit CDataStageInfo();
    explicit CDataStageInfo(u32, u32, u32, u32, const CStageAttribute&, b8);
public:
    u32 m_ulID;  // offset: 0x8
    u32 m_ulStageNo;  // offset: 0xc
    u32 m_ulRandomStageGroupID;  // offset: 0x10
    u32 m_unType;  // offset: 0x14
    CStageAttribute m_StageAttribute;  // offset: 0x18
    b8 m_bIsAutoSetBloodEnemy;  // offset: 0x30
    static MyDTI DTI;
};

class CDataStageLayoutEnemyGroupPreset : public CPacketDataBase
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
    explicit CDataStageLayoutEnemyGroupPreset();
    explicit CDataStageLayoutEnemyGroupPreset(u32, u32, u32, u32, u32, u32, u32, u32, u32);
public:
    u32 m_ulID;  // offset: 0x8
    u32 m_ulPresetID;  // offset: 0xc
    u32 m_ulQuestLayoutFlagID;  // offset: 0x10
    u32 m_ulQuestID;  // offset: 0x14
    u32 m_ulSetConditionTimesId;  // offset: 0x18
    u32 m_ulSetConditionWeathersId;  // offset: 0x1c
    u32 m_ulSetConditionMoonsId;  // offset: 0x20
    u32 m_ulSetConditionMinAreaRank;  // offset: 0x24
    u32 m_ulProb;  // offset: 0x28
    static MyDTI DTI;
};

class CDataStageLayoutEnemyPoint : public CPacketDataBase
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
    explicit CDataStageLayoutEnemyPoint();
    explicit CDataStageLayoutEnemyPoint(u32, u8, u8);
public:
    u32 m_ulID;  // offset: 0x8
    u8 m_ucType;  // offset: 0xc
    u8 m_ucSubGroupID;  // offset: 0xd
    static MyDTI DTI;
};

class CDataStageLayoutEnemyPresetEnemyInfoClient : public CPacketDataBase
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
    explicit CDataStageLayoutEnemyPresetEnemyInfoClient();
    explicit CDataStageLayoutEnemyPresetEnemyInfoClient(u32, u32, u32, u16, u16, u16, u8, u8, u8, u8, u8, u8, u8, b8, b8, b8, b8, b8);
public:
    u32 m_unEnemyID;  // offset: 0x8
    u32 m_unNamedEnemyParamsId;  // offset: 0xc
    u32 m_unRaidBossID;  // offset: 0x10
    u16 m_usScale;  // offset: 0x14
    u16 m_usLv;  // offset: 0x16
    u16 m_usHmPresetNo;  // offset: 0x18
    u8 m_ucStartThinkTblNo;  // offset: 0x1a
    u8 m_ucRepopNum;  // offset: 0x1b
    u8 m_ucRepopCount;  // offset: 0x1c
    u8 m_ucEnemyTargetTypesId;  // offset: 0x1d
    u8 m_ucMontageFixNo;  // offset: 0x1e
    u8 m_ucSetType;  // offset: 0x1f
    u8 m_ucInfectionType;  // offset: 0x20
    b8 m_bIsBossGauge;  // offset: 0x21
    b8 m_bIsBossBGM;  // offset: 0x22
    b8 m_bIsManualSet;  // offset: 0x23
    b8 m_bIsAreaBoss;  // offset: 0x24
    b8 m_bIsBloodEnemy;  // offset: 0x25
    static MyDTI DTI;
};

class CDataStageLayoutID : public CPacketDataBase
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
    explicit CDataStageLayoutID();
    explicit CDataStageLayoutID(u32 in_StageID, u8 in_LayerNo, u32 in_GroupID);
public:
    u32 m_unStageID;  // offset: 0x8
    u8 m_ucLayerNo;  // offset: 0xc
    u32 m_unGroupID;  // offset: 0x10
    static MyDTI DTI;
};

class CDataStageLayoutItemPoint : public CPacketDataBase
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
    explicit CDataStageLayoutItemPoint();
    explicit CDataStageLayoutItemPoint(u32, u32, u32, u32, u32);
public:
    u32 m_ulID;  // offset: 0x8
    u32 m_ulPresetID;  // offset: 0xc
    u32 m_ulQuestLayoutFlagID;  // offset: 0x10
    u32 m_ulProb;  // offset: 0x14
    u32 m_ulType;  // offset: 0x18
    static MyDTI DTI;
};

class CDataStageLayoutItemPresetElement : public CPacketDataBase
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
    explicit CDataStageLayoutItemPresetElement();
    explicit CDataStageLayoutItemPresetElement(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u8);
public:
    u32 m_ulID;  // offset: 0x8
    u32 m_ulItemId;  // offset: 0xc
    u32 m_ulSetConditionTimesId;  // offset: 0x10
    u32 m_ulSetConditionWeathersId;  // offset: 0x14
    u32 m_ulSetConditionMoonsId;  // offset: 0x18
    u32 m_ulSetConditionMinAreaRank;  // offset: 0x1c
    u32 m_ulQuestLayoutFlagID;  // offset: 0x20
    u32 m_ulNum;  // offset: 0x24
    u32 m_ulNumBand;  // offset: 0x28
    u32 m_ulProb;  // offset: 0x2c
    u8 m_ucExclusiveGroup;  // offset: 0x30
    static MyDTI DTI;
};

class CDataAdditionalDropItem : public CPacketDataBase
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
    explicit CDataAdditionalDropItem();
    explicit CDataAdditionalDropItem(const CAdditionalSetItemCondition&, const MtTypedArray<CDataAdditionalSetItemElement>&);
public:
    CAdditionalSetItemCondition m_Condition;  // offset: 0x8
    MtTypedArray<CDataAdditionalSetItemElement> m_Items;  // offset: 0x18
    static MyDTI DTI;
};

class CDataAdditionalGatheringItem : public CPacketDataBase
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
    explicit CDataAdditionalGatheringItem();
    explicit CDataAdditionalGatheringItem(const CAdditionalSetItemCondition&, const MtTypedArray<CDataAdditionalSetItemElement>&);
public:
    CAdditionalSetItemCondition m_Condition;  // offset: 0x8
    MtTypedArray<CDataAdditionalSetItemElement> m_Items;  // offset: 0x18
    static MyDTI DTI;
};

class CDataAdditionalSetItemEvent : public CPacketDataBase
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
    explicit CDataAdditionalSetItemEvent();
    explicit CDataAdditionalSetItemEvent(u32, s64, s64, const MtTypedArray<CDataAdditionalDropItem>&, const MtTypedArray<CDataAdditionalGatheringItem>&);
public:
    u32 m_unID;  // offset: 0x8
    s64 m_llStartTime;  // offset: 0x10
    s64 m_llEndTime;  // offset: 0x18
    MtTypedArray<CDataAdditionalDropItem> m_DropItems;  // offset: 0x20
    MtTypedArray<CDataAdditionalGatheringItem> m_GatheringItems;  // offset: 0x40
    static MyDTI DTI;
};

class CDataGatheringEnemyLinkData : public CPacketDataBase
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
    explicit CDataGatheringEnemyLinkData();
    explicit CDataGatheringEnemyLinkData(u32, const MtTypedArray<CDataGatheringEnemySetData>&);
public:
    u32 m_unEnemyGroupID;  // offset: 0x8
    MtTypedArray<CDataGatheringEnemySetData> m_SetDatas;  // offset: 0x10
    static MyDTI DTI;
};

class CDataLayoutEnemyData : public CPacketDataBase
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
    explicit CDataLayoutEnemyData();
    explicit CDataLayoutEnemyData(u8, const CStageLayoutEnemyPresetEnemyInfoClient&);
public:
    u8 m_ucPositionIndex;  // offset: 0x8
    CStageLayoutEnemyPresetEnemyInfoClient m_EnemyInfo;  // offset: 0x10
    static MyDTI DTI;
};

class CDataStageLayoutEnemyGroup : public CPacketDataBase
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
    explicit CDataStageLayoutEnemyGroup();
    explicit CDataStageLayoutEnemyGroup(u32, u32, u32, const StageLayoutEnemyPointVec&, const StageLayoutEnemyGroupPresetVec&, const CGatheringEnemyLinkData&, b8);
public:
    u32 m_ulID;  // offset: 0x8
    u32 m_ulGroupID;  // offset: 0xc
    u32 m_ulAreaID;  // offset: 0x10
    StageLayoutEnemyPointVec m_PointList;  // offset: 0x18
    StageLayoutEnemyGroupPresetVec m_PresetList;  // offset: 0x38
    CGatheringEnemyLinkData m_GatherLink;  // offset: 0x58
    b8 m_bIsTraningGroup;  // offset: 0x88
    static MyDTI DTI;
};

class CDataStageLayoutItemGroup : public CPacketDataBase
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
    explicit CDataStageLayoutItemGroup();
    explicit CDataStageLayoutItemGroup(u32, u32, u32, const StageLayoutItemPointVec&);
public:
    u32 m_ulID;  // offset: 0x8
    u32 m_ulGroupID;  // offset: 0xc
    u32 m_ulAreaID;  // offset: 0x10
    StageLayoutItemPointVec m_PointList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataStageLayoutItemPreset : public CPacketDataBase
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
    explicit CDataStageLayoutItemPreset();
    explicit CDataStageLayoutItemPreset(u32, const StageLayoutItemPresetElementVec&);
public:
    u32 m_ulID;  // offset: 0x8
    StageLayoutItemPresetElementVec m_ElementList;  // offset: 0x10
    static MyDTI DTI;
};

inline void* CDataAdditionalDropItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAdditionalDropItem::CDataAdditionalDropItem() {
}

inline void* CDataAdditionalGatheringItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAdditionalGatheringItem::CDataAdditionalGatheringItem() {
}

inline void* CDataAdditionalSetItemCondition::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAdditionalSetItemCondition::CDataAdditionalSetItemCondition() {
    this->m_bisLampLight = false;
    this->m_ucExclusiveGroup = 0;
    this->m_unEquipItem = 0;
}

inline void* CDataAdditionalSetItemElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAdditionalSetItemElement::CDataAdditionalSetItemElement() {
    this->m_unItemId = 0;
    this->m_unNum = 0;
    this->m_ucProb = 0;
}

inline void* CDataAdditionalSetItemEvent::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAdditionalSetItemEvent::CDataAdditionalSetItemEvent() : m_unID(0u), m_llEndTime(0l), m_llStartTime(0l) {
}

inline void* CDataDropItemSetInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDropItemSetInfo::CDataDropItemSetInfo() {
    this->m_ucID = 0;
    this->m_ucMdlType = 0;
    this->m_dX = 0.0;
    this->m_fY = 0.0f;
    this->m_dZ = 0.0;
}

inline void* CDataEncounterPawnInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEncounterPawnInfo::CDataEncounterPawnInfo() {
    this->m_ulLv = 0;
    this->m_ulLvBand = 0;
    this->m_ulThinkID = 0;
}

inline void* CDataGatheringEnemyLinkData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGatheringEnemyLinkData::CDataGatheringEnemyLinkData() : m_unEnemyGroupID(0u) {
}

inline void* CDataGatheringEnemySetData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGatheringEnemySetData::CDataGatheringEnemySetData() {
    this->m_unGatherGroupNo = 0;
    this->m_unGatherSetID = 0;
}

inline void* CDataGatheringItemElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGatheringItemElement::CDataGatheringItemElement() {
    this->m_ulID = 0;
    this->m_ulItemId = 0;
    this->m_ulNum = 0;
}

inline void* CDataGatheringItemGetRequest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGatheringItemGetRequest::CDataGatheringItemGetRequest() {
    this->m_ulID = 0;
    this->m_ulNum = 0;
}

inline void* CDataLayoutEnemyData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLayoutEnemyData::CDataLayoutEnemyData() : m_ucPositionIndex(static_cast<u8>(0)) {
}

inline void* CDataLayoutItemData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLayoutItemData::CDataLayoutItemData() {
    this->m_bIsTreasurePoint = false;
    this->m_ucPosID = 0;
    this->m_bIsEmpty = false;
    this->m_bIsGathered = false;
    this->m_bIsAppearEnemy = false;
}

inline void* CDataOmData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOmData::CDataOmData() {
    this->m_ulKey = 0;
    this->m_ulValue = 0;
}

inline void* CDataRandomStageGroupPreset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRandomStageGroupPreset::CDataRandomStageGroupPreset() {
    this->m_unGroupID = 0;
    this->m_unPresetID = 0;
    this->m_unID = 0;
    this->m_unElementID = 0;
}

inline void* CDataRandomStageInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRandomStageInfo::CDataRandomStageInfo() {
    this->m_unLayerNo = 0;
    this->m_unPartNo = 0;
}

inline void* CDataRandomStageLayer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRandomStageLayer::CDataRandomStageLayer() {
    this->m_unID = 0;
    this->m_unStageID = 0;
    this->m_unLayerNo = 0;
}

inline void* CDataRandomStageLayerElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRandomStageLayerElement::CDataRandomStageLayerElement() {
    this->m_unProb = 0;
    this->m_unPartNo = 0;
    this->m_unQuestLayoutFlagID = 0;
    this->m_unID = 0;
    this->m_unLayerID = 0;
}

inline void* CDataRandomStagePart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRandomStagePart::CDataRandomStagePart() {
    this->m_unID = 0;
    this->m_unAreaNo = 0;
    this->m_unStageID = 0;
}

inline void* CDataStageAttribute::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageAttribute::CDataStageAttribute() {
    this->m_bIsClanBase = false;
    this->m_bIsSolo = false;
    this->m_bIsEnablePartyFunc = false;
    this->m_bIsAdventureCountKeep = false;
    this->m_bIsEnableCraft = false;
    this->m_bIsEnableStorage = false;
    this->m_bIsEnableStorageInCharge = false;
    this->m_bIsNotSessionReturn = false;
    this->m_bIsEnableBaggage = false;
}

inline void* CDataStageInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageInfo::CDataStageInfo() : m_ulRandomStageGroupID(0u), m_unType(0u), m_ulID(0u), m_ulStageNo(0u) {
    this->m_bIsAutoSetBloodEnemy = false;
}

inline void* CDataStageLayoutEnemyGroup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageLayoutEnemyGroup::CDataStageLayoutEnemyGroup() : m_ulID(0u), m_ulGroupID(0u), m_ulAreaID(0u) {
    this->m_bIsTraningGroup = false;
}

inline void* CDataStageLayoutEnemyGroupPreset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageLayoutEnemyGroupPreset::CDataStageLayoutEnemyGroupPreset() {
    this->m_ulProb = 0;
    this->m_ulSetConditionMoonsId = 0;
    this->m_ulSetConditionMinAreaRank = 0;
    this->m_ulSetConditionTimesId = 0;
    this->m_ulSetConditionWeathersId = 0;
    this->m_ulQuestLayoutFlagID = 0;
    this->m_ulQuestID = 0;
    this->m_ulID = 0;
    this->m_ulPresetID = 0;
}

inline void* CDataStageLayoutEnemyPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageLayoutEnemyPoint::CDataStageLayoutEnemyPoint() {
    this->m_ulID = 0;
    this->m_ucType = 0;
    this->m_ucSubGroupID = 0;
}

inline void* CDataStageLayoutEnemyPresetEnemyInfoClient::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageLayoutEnemyPresetEnemyInfoClient::CDataStageLayoutEnemyPresetEnemyInfoClient() {
    this->m_bIsAreaBoss = false;
    this->m_bIsBloodEnemy = false;
    this->m_ucInfectionType = 0;
    this->m_bIsBossGauge = false;
    this->m_bIsBossBGM = false;
    this->m_bIsManualSet = false;
    this->m_usHmPresetNo = 0;
    this->m_ucStartThinkTblNo = 0;
    this->m_ucRepopNum = 0;
    this->m_ucRepopCount = 0;
    this->m_ucEnemyTargetTypesId = 0;
    this->m_ucMontageFixNo = 0;
    this->m_ucSetType = 0;
    this->m_unRaidBossID = 0;
    this->m_usScale = 0;
    this->m_usLv = 0;
    this->m_unEnemyID = 0;
    this->m_unNamedEnemyParamsId = 0;
}

inline void* CDataStageLayoutID::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageLayoutID::CDataStageLayoutID() {
    this->m_unStageID = 0;
    this->m_ucLayerNo = 0;
    this->m_unGroupID = 0;
}

inline void* CDataStageLayoutItemGroup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageLayoutItemGroup::CDataStageLayoutItemGroup() : m_ulID(0u), m_ulGroupID(0u), m_ulAreaID(0u) {
}

inline void* CDataStageLayoutItemPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageLayoutItemPoint::CDataStageLayoutItemPoint() {
    this->m_ulType = 0;
    this->m_ulQuestLayoutFlagID = 0;
    this->m_ulProb = 0;
    this->m_ulID = 0;
    this->m_ulPresetID = 0;
}

inline void* CDataStageLayoutItemPreset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageLayoutItemPreset::CDataStageLayoutItemPreset() : m_ulID(0u) {
}

inline void* CDataStageLayoutItemPresetElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStageLayoutItemPresetElement::CDataStageLayoutItemPresetElement() {
    this->m_ucExclusiveGroup = 0;
    this->m_ulNumBand = 0;
    this->m_ulProb = 0;
    this->m_ulQuestLayoutFlagID = 0;
    this->m_ulNum = 0;
    this->m_ulSetConditionMoonsId = 0;
    this->m_ulSetConditionMinAreaRank = 0;
    this->m_ulSetConditionTimesId = 0;
    this->m_ulSetConditionWeathersId = 0;
    this->m_ulID = 0;
    this->m_ulItemId = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataStageLayoutID::CDataStageLayoutID(u32 in_StageID, u8 in_LayerNo, u32 in_GroupID) : m_unStageID(in_StageID), m_ucLayerNo(in_LayerNo), m_unGroupID(in_GroupID) {
}

inline void* CDataAdditionalDropItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAdditionalDropItem::DTI)->memAlloc(sz, align, ::CDataAdditionalDropItem::DTI.::MtDTI::getID());
}

inline void CDataAdditionalDropItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataAdditionalDropItem::DTI)->memFree(p_addr);
}

inline void* CDataAdditionalGatheringItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAdditionalGatheringItem::DTI)->memAlloc(sz, align, ::CDataAdditionalGatheringItem::DTI.::MtDTI::getID());
}

inline void CDataAdditionalGatheringItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataAdditionalGatheringItem::DTI)->memFree(p_addr);
}

inline void* CDataAdditionalSetItemCondition::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAdditionalSetItemCondition::DTI)->memAlloc(sz, align, ::CDataAdditionalSetItemCondition::DTI.::MtDTI::getID());
}

inline void CDataAdditionalSetItemCondition::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataAdditionalSetItemCondition::DTI)->memFree(p_addr);
}

inline void* CDataAdditionalSetItemElement::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAdditionalSetItemElement::DTI)->memAlloc(sz, align, ::CDataAdditionalSetItemElement::DTI.::MtDTI::getID());
}

inline void CDataAdditionalSetItemElement::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataAdditionalSetItemElement::DTI)->memFree(p_addr);
}

inline void* CDataAdditionalSetItemEvent::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAdditionalSetItemEvent::DTI)->memAlloc(sz, align, ::CDataAdditionalSetItemEvent::DTI.::MtDTI::getID());
}

inline void CDataAdditionalSetItemEvent::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataAdditionalSetItemEvent::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataDropItemSetInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDropItemSetInfo::DTI);
}

inline MtAllocator* CDataEncounterPawnInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEncounterPawnInfo::DTI);
}

inline void* CDataEncounterPawnInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataEncounterPawnInfo::DTI)->memAlloc(sz, align, ::CDataEncounterPawnInfo::DTI.::MtDTI::getID());
}

inline void* CDataGatheringEnemyLinkData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGatheringEnemyLinkData::DTI)->memAlloc(sz, align, ::CDataGatheringEnemyLinkData::DTI.::MtDTI::getID());
}

inline void CDataGatheringEnemyLinkData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataGatheringEnemyLinkData::DTI)->memFree(p_addr);
}

inline void* CDataGatheringEnemySetData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGatheringEnemySetData::DTI)->memAlloc(sz, align, ::CDataGatheringEnemySetData::DTI.::MtDTI::getID());
}

inline void CDataGatheringEnemySetData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataGatheringEnemySetData::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataGatheringItemElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGatheringItemElement::DTI);
}

inline MtAllocator* CDataGatheringItemGetRequest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGatheringItemGetRequest::DTI);
}

inline MtAllocator* CDataLayoutEnemyData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLayoutEnemyData::DTI);
}

inline MtAllocator* CDataLayoutItemData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLayoutItemData::DTI);
}

inline MtAllocator* CDataOmData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataOmData::DTI);
}

inline void* CDataRandomStageGroupPreset::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataRandomStageGroupPreset::DTI)->memAlloc(sz, align, ::CDataRandomStageGroupPreset::DTI.::MtDTI::getID());
}

inline void CDataRandomStageGroupPreset::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataRandomStageGroupPreset::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataRandomStageInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRandomStageInfo::DTI);
}

inline void* CDataRandomStageLayer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataRandomStageLayer::DTI)->memAlloc(sz, align, ::CDataRandomStageLayer::DTI.::MtDTI::getID());
}

inline void CDataRandomStageLayer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataRandomStageLayer::DTI)->memFree(p_addr);
}

inline void* CDataRandomStageLayerElement::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataRandomStageLayerElement::DTI)->memAlloc(sz, align, ::CDataRandomStageLayerElement::DTI.::MtDTI::getID());
}

inline void CDataRandomStageLayerElement::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataRandomStageLayerElement::DTI)->memFree(p_addr);
}

inline void* CDataRandomStagePart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataRandomStagePart::DTI)->memAlloc(sz, align, ::CDataRandomStagePart::DTI.::MtDTI::getID());
}

inline void CDataRandomStagePart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataRandomStagePart::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataStageAttribute::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataStageAttribute::DTI);
}

inline void* CDataStageAttribute::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageAttribute::DTI)->memAlloc(sz, align, ::CDataStageAttribute::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataStageInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataStageInfo::DTI);
}

inline void* CDataStageLayoutEnemyGroup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutEnemyGroup::DTI)->memAlloc(sz, align, ::CDataStageLayoutEnemyGroup::DTI.::MtDTI::getID());
}

inline void CDataStageLayoutEnemyGroup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataStageLayoutEnemyGroup::DTI)->memFree(p_addr);
}

inline void* CDataStageLayoutEnemyGroupPreset::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutEnemyGroupPreset::DTI)->memAlloc(sz, align, ::CDataStageLayoutEnemyGroupPreset::DTI.::MtDTI::getID());
}

inline void CDataStageLayoutEnemyGroupPreset::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataStageLayoutEnemyGroupPreset::DTI)->memFree(p_addr);
}

inline void* CDataStageLayoutEnemyPoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutEnemyPoint::DTI)->memAlloc(sz, align, ::CDataStageLayoutEnemyPoint::DTI.::MtDTI::getID());
}

inline void CDataStageLayoutEnemyPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataStageLayoutEnemyPoint::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataStageLayoutEnemyPresetEnemyInfoClient::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutEnemyPresetEnemyInfoClient::DTI);
}

inline void* CDataStageLayoutEnemyPresetEnemyInfoClient::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutEnemyPresetEnemyInfoClient::DTI)->memAlloc(sz, align, ::CDataStageLayoutEnemyPresetEnemyInfoClient::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataStageLayoutID::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutID::DTI);
}

inline void* CDataStageLayoutID::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutID::DTI)->memAlloc(sz, align, ::CDataStageLayoutID::DTI.::MtDTI::getID());
}

inline void* CDataStageLayoutItemGroup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutItemGroup::DTI)->memAlloc(sz, align, ::CDataStageLayoutItemGroup::DTI.::MtDTI::getID());
}

inline void CDataStageLayoutItemGroup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataStageLayoutItemGroup::DTI)->memFree(p_addr);
}

inline void* CDataStageLayoutItemPoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutItemPoint::DTI)->memAlloc(sz, align, ::CDataStageLayoutItemPoint::DTI.::MtDTI::getID());
}

inline void CDataStageLayoutItemPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataStageLayoutItemPoint::DTI)->memFree(p_addr);
}

inline void* CDataStageLayoutItemPreset::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutItemPreset::DTI)->memAlloc(sz, align, ::CDataStageLayoutItemPreset::DTI.::MtDTI::getID());
}

inline void CDataStageLayoutItemPreset::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataStageLayoutItemPreset::DTI)->memFree(p_addr);
}

inline void* CDataStageLayoutItemPresetElement::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataStageLayoutItemPresetElement::DTI)->memAlloc(sz, align, ::CDataStageLayoutItemPresetElement::DTI.::MtDTI::getID());
}

inline void CDataStageLayoutItemPresetElement::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataStageLayoutItemPresetElement::DTI)->memFree(p_addr);
}

template <>
inline int nPacket::Read<CDataStageAttribute>(CPacket& packet, CDataStageAttribute& d) {
    if (::nPacket::Read(packet, d.m_bIsSolo) != 0) {
        if (::nPacket::Read(packet, d.m_bIsEnablePartyFunc) != 0) {
            if (::nPacket::Read(packet, d.m_bIsAdventureCountKeep) != 0) {
                if (::nPacket::Read(packet, d.m_bIsEnableCraft) != 0) {
                    if (::nPacket::Read(packet, d.m_bIsEnableStorage) != 0) {
                        if (::nPacket::Read(packet, d.m_bIsEnableStorageInCharge) != 0) {
                            if (::nPacket::Read(packet, d.m_bIsNotSessionReturn) != 0) {
                                if (::nPacket::Read(packet, d.m_bIsEnableBaggage) != 0) {
                                    return ::nPacket::Read(packet, d.m_bIsClanBase) != 0;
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

template <> inline int nPacket::Read<CDataStageInfo>(CPacket& packet, CDataStageInfo& d) {
    if (::nPacket::Read(packet, d.m_ulID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ulStageNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ulRandomStageGroupID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_StageAttribute) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsAutoSetBloodEnemy) == 0) {
        return 0;
    }
    return 1;
}

template <>
inline int nPacket::Read<CDataStageLayoutEnemyPresetEnemyInfoClient>(CPacket& packet, CDataStageLayoutEnemyPresetEnemyInfoClient& d) {
    if (::nPacket::Read(packet, d.m_unEnemyID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unNamedEnemyParamsId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unRaidBossID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usScale) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usLv) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usHmPresetNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucStartThinkTblNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucRepopNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucRepopCount) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucEnemyTargetTypesId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucMontageFixNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucSetType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucInfectionType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsBossGauge) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsBossBGM) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsManualSet) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsAreaBoss) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsBloodEnemy) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataLayoutEnemyData>(CPacket& packet, CDataLayoutEnemyData& d) {
    if (::nPacket::Read(packet, d.m_ucPositionIndex) != 0) {
        return ::nPacket::Read(packet, d.m_EnemyInfo) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataLayoutItemData>(CPacket& packet, CDataLayoutItemData& d) {
    if (::nPacket::Read(packet, d.m_ucPosID) != 0) {
        if (::nPacket::Read(packet, d.m_bIsEmpty) != 0) {
            if (::nPacket::Read(packet, d.m_bIsGathered) != 0) {
                if (::nPacket::Read(packet, d.m_bIsAppearEnemy) != 0) {
                    return ::nPacket::Read(packet, d.m_bIsTreasurePoint) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataGatheringItemElement>(CPacket& packet, CDataGatheringItemElement& d) {
    if (::nPacket::Read(packet, d.m_ulID) != 0) {
        if (::nPacket::Read(packet, d.m_ulItemId) != 0) {
            return ::nPacket::Read(packet, d.m_ulNum) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataGatheringItemGetRequest>(CPacket& packet, CDataGatheringItemGetRequest& d) {
    if (::nPacket::Read(packet, d.m_ulID) != 0) {
        return ::nPacket::Read(packet, d.m_ulNum) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataOmData>(CPacket& packet, CDataOmData& d) {
    if (::nPacket::Read(packet, d.m_ulKey) != 0) {
        return ::nPacket::Read(packet, d.m_ulValue) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataDropItemSetInfo>(CPacket& packet, CDataDropItemSetInfo& d) {
    if (::nPacket::Read(packet, d.m_ucID) != 0) {
        if (::nPacket::Read(packet, d.m_ucMdlType) != 0) {
            if (::nPacket::Read(packet, d.m_dX) != 0) {
                if (::nPacket::Read(packet, d.m_fY) != 0) {
                    return ::nPacket::Read(packet, d.m_dZ) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataRandomStageInfo>(CPacket& packet, CDataRandomStageInfo& d) {
    if (::nPacket::Read(packet, d.m_unLayerNo) != 0) {
        return ::nPacket::Read(packet, d.m_unPartNo) != 0;
    }
    return 0;
}
