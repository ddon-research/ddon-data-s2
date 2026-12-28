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

namespace nCraft {
    enum E_CRAFT_RECIPE_CATEGORY_TYPE
    {
        CRAFT_RECIPE_CATEGORY_TYPE_NONE = 0,
        CRAFT_RECIPE_CATEGORY_TYPE_TOP = 1,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_SWORD = 1,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_SHIELD = 2,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_BOW = 3,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_WAND = 4,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_SHIELD_L = 5,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_MACE = 6,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_DAGGER = 7,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_WAND_DX = 8,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_BOW_MG = 9,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_GSWORD = 10,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_GUN = 11,
        CRAFT_RECIPE_CATEGORY_TYPE_WEP_LANCE = 12,
        CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_HELM = 13,
        CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_BODY = 14,
        CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_ARM = 15,
        CRAFT_RECIPE_CATEGORY_TYPE_ARMOR_LEG = 16,
        CRAFT_RECIPE_CATEGORY_TYPE_WEAR_BODY = 17,
        CRAFT_RECIPE_CATEGORY_TYPE_WEAR_LEG = 18,
        CRAFT_RECIPE_CATEGORY_TYPE_OVER_WEAR = 19,
        CRAFT_RECIPE_CATEGORY_TYPE_JEWELRY = 20,
        CRAFT_RECIPE_CATEGORY_TYPE_LANTERN = 21,
        CRAFT_RECIPE_CATEGORY_TYPE_COSTUME = 22,
        CRAFT_RECIPE_CATEGORY_TYPE_USE = 23,
        CRAFT_RECIPE_CATEGORY_TYPE_JOB = 24,
        CRAFT_RECIPE_CATEGORY_TYPE_MATERIAL = 25,
        CRAFT_RECIPE_CATEGORY_TYPE_LIMIT_BREAK = 26,
        CRAFT_RECIPE_CATEGORY_TYPE_FURNITURE = 27,
        CRAFT_RECIPE_CATEGORY_TYPE_MAX = 28,
        CRAFT_RECIPE_CATEGORY_TYPE_NUM = 27,
    };
}  // namespace nCraft

namespace nCraft {
    enum E_CRAFT_TYPE
    {
        CRAFT_TYPE_CREATE = 1,
        CRAFT_TYPE_UPGRADE = 2,
        CRAFT_TYPE_ELEMENT = 3,
        CRAFT_TYPE_COLOR = 4,
    };
}  // namespace nCraft

// Declarations
class CDataCraftColorant;
class CDataCraftElement;
class CDataCraftMaterial;
class CDataCraftPawnInfo;
class CDataCraftPawnList;
class CDataCraftProduct;
class CDataCraftProductInfo;
class CDataCraftProgress;
class CDataCraftRankLimitBreakRecipe;
class CDataCraftSkillAnalyzeResult;
class CDataCraftSkillRate;
class CDataCraftSupportPawnID;
class CDataCraftTimeSaveCost;
class CDataCurrentEquipInfo;
class CDataEquipSlot;
class CDataMDataCraftGradeupRecipe;
class CDataMDataCraftMaterial;
class CDataMDataCraftRecipe;

// Type aliases from DWARF
using CCraftPawnInfo = CDataCraftPawnInfo;
using CEquipSlot = CDataEquipSlot;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataCraftColorant : public CPacketDataBase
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
    explicit CDataCraftColorant();
    explicit CDataCraftColorant(const char* in_strItemUID, u8 in_ItemNum);
public:
    MtString m_wstrItemUID;  // offset: 0x8
    u8 m_ucItemNum;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCraftElement : public CPacketDataBase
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
    explicit CDataCraftElement();
    explicit CDataCraftElement(const char* in_strItemUID, u8 in_SlotNo);
public:
    MtString m_wstrItemUID;  // offset: 0x8
    u8 m_ucSlotNo;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCraftMaterial : public CPacketDataBase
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
    explicit CDataCraftMaterial();
    explicit CDataCraftMaterial(const char* in_strItemUID, u32 in_ItemNum);
public:
    MtString m_wstrItemUID;  // offset: 0x8
    u32 m_unItemNum;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCraftPawnInfo : public CPacketDataBase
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
    explicit CDataCraftPawnInfo();
    explicit CDataCraftPawnInfo(u32, const char*);
public:
    u32 m_unPawnID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCraftPawnList : public CPacketDataBase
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
    explicit CDataCraftPawnList();
    explicit CDataCraftPawnList(u32, u32, u32, u32);
public:
    u32 m_unPawnID;  // offset: 0x8
    u32 m_unCraftExp;  // offset: 0xc
    u32 m_unCraftPoint;  // offset: 0x10
    u32 m_unCraftRankLimit;  // offset: 0x14
    static MyDTI DTI;
};

class CDataCraftProduct : public CPacketDataBase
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
    explicit CDataCraftProduct();
    explicit CDataCraftProduct(u32, u32, u8);
public:
    u32 m_unItemID;  // offset: 0x8
    u32 m_unItemNum;  // offset: 0xc
    u8 m_ucPlusValue;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCraftProductInfo : public CPacketDataBase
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
    explicit CDataCraftProductInfo();
    explicit CDataCraftProductInfo(u32, u32, u8, u32, u32, b8);
public:
    u32 m_unItemID;  // offset: 0x8
    u32 m_unItemNum;  // offset: 0xc
    u8 m_ucPlusValue;  // offset: 0x10
    u32 m_unExp;  // offset: 0x14
    u32 m_unExtraBonus;  // offset: 0x18
    b8 m_bIsGreatSuccess;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataCraftProgress : public CPacketDataBase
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
    explicit CDataCraftProgress();
    explicit CDataCraftProgress(const CCraftPawnInfo&, const MtTypedArray<CDataCraftPawnInfo>&, u32, u32, s32, u32, u32, u32, b8, u32);
public:
    CCraftPawnInfo m_CraftMainPawnInfo;  // offset: 0x8
    MtTypedArray<CDataCraftPawnInfo> m_CraftSupportPawnInfoList;  // offset: 0x20
    u32 m_unRecipeID;  // offset: 0x40
    u32 m_unExp;  // offset: 0x44
    s32 m_nNpcActionID;  // offset: 0x48
    u32 m_unItemID;  // offset: 0x4c
    u32 m_unToppingID;  // offset: 0x50
    u32 m_unRemainTime;  // offset: 0x54
    b8 m_bExpBonus;  // offset: 0x58
    u32 m_unCreateCount;  // offset: 0x5c
    static MyDTI DTI;
};

class CDataCraftRankLimitBreakRecipe : public CPacketDataBase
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
    explicit CDataCraftRankLimitBreakRecipe();
    explicit CDataCraftRankLimitBreakRecipe(u32, u32, u32);
public:
    u32 m_unRankLimit;  // offset: 0x8
    u32 m_unNextLimit;  // offset: 0xc
    u32 m_unRecipeID;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCraftSkillAnalyzeResult : public CPacketDataBase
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
    explicit CDataCraftSkillAnalyzeResult();
    explicit CDataCraftSkillAnalyzeResult(u8, u8, u32, u32);
public:
    u8 m_ucSkillType;  // offset: 0x8
    u8 m_ucRate;  // offset: 0x9
    u32 m_unValue;  // offset: 0xc
    u32 m_unValue2;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCraftSkillRate : public CPacketDataBase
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
    explicit CDataCraftSkillRate();
    explicit CDataCraftSkillRate(u8, u8, u8);
public:
    u8 m_ucPawnType;  // offset: 0x8
    u8 m_ucSkillType;  // offset: 0x9
    u8 m_ucRate;  // offset: 0xa
    static MyDTI DTI;
};

class CDataCraftSupportPawnID : public CPacketDataBase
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
    explicit CDataCraftSupportPawnID();
    explicit CDataCraftSupportPawnID(u32 in_PawnID);
public:
    u32 m_unPawnID;  // offset: 0x8
    static MyDTI DTI;
};

class CDataCraftTimeSaveCost : public CPacketDataBase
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
    explicit CDataCraftTimeSaveCost();
    explicit CDataCraftTimeSaveCost(u8, u8, u32, u32);
public:
    u8 m_ucID;  // offset: 0x8
    u8 m_ucType;  // offset: 0x9
    u32 m_unPrice;  // offset: 0xc
    u32 m_unSec;  // offset: 0x10
    static MyDTI DTI;
};

class CDataEquipSlot : public CPacketDataBase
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
    explicit CDataEquipSlot();
    explicit CDataEquipSlot(u32, u32, u8, u8);
public:
    u32 m_unCharacterId;  // offset: 0x8
    u32 m_unPawnId;  // offset: 0xc
    u8 m_ucEquipType;  // offset: 0x10
    u8 m_ucEquipSlotNo;  // offset: 0x11
    static MyDTI DTI;
};

class CDataMDataCraftMaterial : public CPacketDataBase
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
    explicit CDataMDataCraftMaterial();
    explicit CDataMDataCraftMaterial(u32, u32, u32);
public:
    u32 m_unItemID;  // offset: 0x8
    u32 m_unNum;  // offset: 0xc
    u32 m_unSortNo;  // offset: 0x10
    static MyDTI DTI;
};

class CDataMDataCraftRecipe : public CPacketDataBase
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
    explicit CDataMDataCraftRecipe();
    explicit CDataMDataCraftRecipe(u32, u32, u32, u32, u32, u32, u32, s32, b8, const MtTypedArray<CDataMDataCraftMaterial>&);
public:
    u32 m_unRecipeID;  // offset: 0x8
    u32 m_unItemID;  // offset: 0xc
    u32 m_unTime;  // offset: 0x10
    u32 m_unNum;  // offset: 0x14
    u32 m_unCost;  // offset: 0x18
    u32 m_unExp;  // offset: 0x1c
    u32 m_unNeedRank;  // offset: 0x20
    s32 m_nNpcAct;  // offset: 0x24
    b8 m_bIsHide;  // offset: 0x28
    MtTypedArray<CDataMDataCraftMaterial> m_CraftMaterialList;  // offset: 0x30
    static MyDTI DTI;
};

class CDataCurrentEquipInfo : public CPacketDataBase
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
    explicit CDataCurrentEquipInfo();
    explicit CDataCurrentEquipInfo(const char*, const CEquipSlot&);
public:
    MtString m_wstrItemUID;  // offset: 0x8
    CEquipSlot m_EquipSlot;  // offset: 0x10
    static MyDTI DTI;
};

class CDataMDataCraftGradeupRecipe : public CPacketDataBase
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
    explicit CDataMDataCraftGradeupRecipe();
    explicit CDataMDataCraftGradeupRecipe(u32, u32, u32, u32, u32, const MtTypedArray<CDataMDataCraftMaterial>&);
public:
    u32 m_unRecipeID;  // offset: 0x8
    u32 m_unItemID;  // offset: 0xc
    u32 m_unGradeupItemID;  // offset: 0x10
    u32 m_unCost;  // offset: 0x14
    u32 m_unExp;  // offset: 0x18
    MtTypedArray<CDataMDataCraftMaterial> m_CraftMaterialList;  // offset: 0x20
    static MyDTI DTI;
};

inline void* CDataCraftColorant::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftColorant::CDataCraftColorant() {
    this->m_ucItemNum = 0;
}

inline void* CDataCraftElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftElement::CDataCraftElement() {
    this->m_ucSlotNo = 0;
}

inline void* CDataCraftMaterial::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftMaterial::CDataCraftMaterial() {
    this->m_unItemNum = 0;
}

inline void* CDataCraftPawnInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftPawnInfo::CDataCraftPawnInfo() : m_unPawnID(0u) {
}

inline void* CDataCraftPawnList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftPawnList::CDataCraftPawnList() {
    this->m_unCraftPoint = 0;
    this->m_unCraftRankLimit = 0;
    this->m_unPawnID = 0;
    this->m_unCraftExp = 0;
}

inline void* CDataCraftProduct::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftProduct::CDataCraftProduct() {
    this->m_unItemID = 0;
    this->m_unItemNum = 0;
    this->m_ucPlusValue = 0;
}

inline void* CDataCraftProductInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftProductInfo::CDataCraftProductInfo() {
    this->m_unItemID = 0;
    this->m_unItemNum = 0;
    this->m_ucPlusValue = 0;
    this->m_unExp = 0;
    this->m_unExtraBonus = 0;
    this->m_bIsGreatSuccess = false;
}

inline void* CDataCraftProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftProgress::CDataCraftProgress() {
    this->m_unCreateCount = 0;
    this->m_bExpBonus = false;
    this->m_unToppingID = 0;
    this->m_unRemainTime = 0;
    this->m_nNpcActionID = 0;
    this->m_unItemID = 0;
    this->m_unRecipeID = 0;
    this->m_unExp = 0;
}

inline void* CDataCraftRankLimitBreakRecipe::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftRankLimitBreakRecipe::CDataCraftRankLimitBreakRecipe() {
    this->m_unRankLimit = 0;
    this->m_unNextLimit = 0;
    this->m_unRecipeID = 0;
}

inline void* CDataCraftSkillAnalyzeResult::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftSkillAnalyzeResult::CDataCraftSkillAnalyzeResult() {
    this->m_ucSkillType = 0;
    this->m_ucRate = 0;
    this->m_unValue = 0;
    this->m_unValue2 = 0;
}

inline void* CDataCraftSkillRate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftSkillRate::CDataCraftSkillRate() {
    this->m_ucPawnType = 0;
    this->m_ucSkillType = 0;
    this->m_ucRate = 0;
}

inline void* CDataCraftSupportPawnID::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftSupportPawnID::CDataCraftSupportPawnID() {
    this->m_unPawnID = 0;
}

inline void* CDataCraftTimeSaveCost::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCraftTimeSaveCost::CDataCraftTimeSaveCost() {
    this->m_ucID = 0;
    this->m_ucType = 0;
    this->m_unPrice = 0;
    this->m_unSec = 0;
}

inline void* CDataCurrentEquipInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCurrentEquipInfo::CDataCurrentEquipInfo() {
}

inline void* CDataEquipSlot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEquipSlot::CDataEquipSlot() {
    this->m_ucEquipType = 0;
    this->m_ucEquipSlotNo = 0;
    this->m_unCharacterId = 0;
    this->m_unPawnId = 0;
}

inline void* CDataMDataCraftGradeupRecipe::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMDataCraftGradeupRecipe::CDataMDataCraftGradeupRecipe() : m_unExp(0u), m_unGradeupItemID(0u), m_unCost(0u), m_unRecipeID(0u), m_unItemID(0u) {
}

inline void* CDataMDataCraftMaterial::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMDataCraftMaterial::CDataMDataCraftMaterial() {
    this->m_unItemID = 0;
    this->m_unNum = 0;
    this->m_unSortNo = 0;
}

inline void* CDataMDataCraftRecipe::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMDataCraftRecipe::CDataMDataCraftRecipe() : m_bIsHide(false), m_unNeedRank(0u), m_nNpcAct(0), m_unCost(0u), m_unExp(0u), m_unTime(0u), m_unNum(0u), m_unRecipeID(0u), m_unItemID(0u) {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataCraftColorant::CDataCraftColorant(const char* in_strItemUID, u8 in_ItemNum) : m_wstrItemUID(in_strItemUID) {
    m_ucItemNum = in_ItemNum;
}

inline CDataCraftElement::CDataCraftElement(const char* in_strItemUID, u8 in_SlotNo) {
    m_ucSlotNo = in_SlotNo;
}

inline CDataCraftSupportPawnID::CDataCraftSupportPawnID(u32 in_PawnID) {
    m_unPawnID = in_PawnID;
}

inline MtAllocator* CDataCraftColorant::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftColorant::DTI);
}

inline void CDataCraftColorant::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCraftColorant::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCraftElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftElement::DTI);
}

inline void CDataCraftElement::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCraftElement::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCraftMaterial::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftMaterial::DTI);
}

inline void CDataCraftMaterial::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCraftMaterial::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCraftPawnInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftPawnInfo::DTI);
}

inline MtAllocator* CDataCraftPawnList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftPawnList::DTI);
}

inline MtAllocator* CDataCraftProduct::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftProduct::DTI);
}

inline void* CDataCraftProduct::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftProduct::DTI)->memAlloc(sz, align, ::CDataCraftProduct::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataCraftProductInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftProductInfo::DTI);
}

inline void* CDataCraftProductInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftProductInfo::DTI)->memAlloc(sz, align, ::CDataCraftProductInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataCraftProgress::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftProgress::DTI);
}

inline void* CDataCraftRankLimitBreakRecipe::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftRankLimitBreakRecipe::DTI)->memAlloc(sz, align, ::CDataCraftRankLimitBreakRecipe::DTI.::MtDTI::getID());
}

inline void CDataCraftRankLimitBreakRecipe::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCraftRankLimitBreakRecipe::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCraftSkillAnalyzeResult::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftSkillAnalyzeResult::DTI);
}

inline MtAllocator* CDataCraftSkillRate::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftSkillRate::DTI);
}

inline MtAllocator* CDataCraftSupportPawnID::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftSupportPawnID::DTI);
}

inline void CDataCraftSupportPawnID::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCraftSupportPawnID::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCraftTimeSaveCost::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCraftTimeSaveCost::DTI);
}

inline MtAllocator* CDataCurrentEquipInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCurrentEquipInfo::DTI);
}

inline void* CDataCurrentEquipInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCurrentEquipInfo::DTI)->memAlloc(sz, align, ::CDataCurrentEquipInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataEquipSlot::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEquipSlot::DTI);
}

inline void* CDataEquipSlot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataEquipSlot::DTI)->memAlloc(sz, align, ::CDataEquipSlot::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataMDataCraftGradeupRecipe::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMDataCraftGradeupRecipe::DTI);
}

inline MtAllocator* CDataMDataCraftMaterial::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMDataCraftMaterial::DTI);
}

inline MtAllocator* CDataMDataCraftRecipe::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMDataCraftRecipe::DTI);
}

template <> inline int nPacket::Read<CDataCraftPawnInfo>(CPacket& packet, CDataCraftPawnInfo& d) {
    if (::nPacket::Read(packet, d.m_unPawnID) != 0) {
        return ::nPacket::Read(packet, d.m_wstrName) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataCraftPawnList>(CPacket& packet, CDataCraftPawnList& d) {
    if (::nPacket::Read(packet, d.m_unPawnID) != 0) {
        if (::nPacket::Read(packet, d.m_unCraftExp) != 0) {
            if (::nPacket::Read(packet, d.m_unCraftPoint) != 0) {
                return ::nPacket::Read(packet, d.m_unCraftRankLimit) != 0;
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataCraftProgress>(CPacket& packet, CDataCraftProgress& d) {
    if (::nPacket::Read(packet, d.m_CraftMainPawnInfo.m_unPawnID) != 0) {
        if (::nPacket::Read(packet, d.m_CraftMainPawnInfo.m_wstrName) != 0) {
            if (::nPacket::Read(packet, d.m_CraftSupportPawnInfoList) != 0) {
                if (::nPacket::Read(packet, d.m_unRecipeID) != 0) {
                    if (::nPacket::Read(packet, d.m_unExp) != 0) {
                        if (::nPacket::Read(packet, d.m_nNpcActionID) != 0) {
                            if (::nPacket::Read(packet, d.m_unItemID) != 0) {
                                if (::nPacket::Read(packet, d.m_unToppingID) != 0) {
                                    if (::nPacket::Read(packet, d.m_unRemainTime) != 0) {
                                        if (::nPacket::Read(packet, d.m_bExpBonus) != 0) {
                                            return ::nPacket::Read(packet, d.m_unCreateCount) != 0;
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

template <> inline int nPacket::Read<CDataCraftProductInfo>(CPacket& packet, CDataCraftProductInfo& d) {
    if (::nPacket::Read(packet, d.m_unItemID) != 0) {
        if (::nPacket::Read(packet, d.m_unItemNum) != 0) {
            if (::nPacket::Read(packet, d.m_ucPlusValue) != 0) {
                if (::nPacket::Read(packet, d.m_unExp) != 0) {
                    if (::nPacket::Read(packet, d.m_unExtraBonus) != 0) {
                        return ::nPacket::Read(packet, d.m_bIsGreatSuccess) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataMDataCraftMaterial>(CPacket& packet, CDataMDataCraftMaterial& d) {
    if (::nPacket::Read(packet, d.m_unItemID) != 0) {
        if (::nPacket::Read(packet, d.m_unNum) != 0) {
            return ::nPacket::Read(packet, d.m_unSortNo) != 0;
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataMDataCraftRecipe>(CPacket& packet, CDataMDataCraftRecipe& d) {
    if (::nPacket::Read(packet, d.m_unRecipeID) != 0) {
        if (::nPacket::Read(packet, d.m_unItemID) != 0) {
            if (::nPacket::Read(packet, d.m_unTime) != 0) {
                if (::nPacket::Read(packet, d.m_unNum) != 0) {
                    if (::nPacket::Read(packet, d.m_unCost) != 0) {
                        if (::nPacket::Read(packet, d.m_unExp) != 0) {
                            if (::nPacket::Read(packet, d.m_unNeedRank) != 0) {
                                if (::nPacket::Read(packet, d.m_nNpcAct) != 0) {
                                    if (::nPacket::Read(packet, d.m_bIsHide) != 0) {
                                        return ::nPacket::Read(packet, d.m_CraftMaterialList) != 0;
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

template <> inline int nPacket::Read<CDataMDataCraftGradeupRecipe>(CPacket& packet, CDataMDataCraftGradeupRecipe& d) {
    if (::nPacket::Read(packet, d.m_unRecipeID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unItemID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGradeupItemID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unCost) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unExp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CraftMaterialList) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataCraftSkillRate>(CPacket& packet, CDataCraftSkillRate& d) {
    if (::nPacket::Read(packet, d.m_ucPawnType) != 0) {
        if (::nPacket::Read(packet, d.m_ucSkillType) != 0) {
            return ::nPacket::Read(packet, d.m_ucRate) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataCraftTimeSaveCost>(CPacket& packet, CDataCraftTimeSaveCost& d) {
    if (::nPacket::Read(packet, d.m_ucID) != 0) {
        if (::nPacket::Read(packet, d.m_ucType) != 0) {
            if (::nPacket::Read(packet, d.m_unPrice) != 0) {
                return ::nPacket::Read(packet, d.m_unSec) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataCraftSkillAnalyzeResult>(CPacket& packet, CDataCraftSkillAnalyzeResult& d) {
    if (::nPacket::Read(packet, d.m_ucSkillType) != 0) {
        if (::nPacket::Read(packet, d.m_ucRate) != 0) {
            if (::nPacket::Read(packet, d.m_unValue) != 0) {
                return ::nPacket::Read(packet, d.m_unValue2) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataEquipSlot>(CPacket& packet, CDataEquipSlot& d) {
    if (::nPacket::Read(packet, d.m_unCharacterId) != 0) {
        if (::nPacket::Read(packet, d.m_unPawnId) != 0) {
            if (::nPacket::Read(packet, d.m_ucEquipType) != 0) {
                return ::nPacket::Read(packet, d.m_ucEquipSlotNo) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataCurrentEquipInfo>(CPacket& packet, CDataCurrentEquipInfo& d) {
    if (::nPacket::Read(packet, d.m_wstrItemUID) != 0) {
        return ::nPacket::Read(packet, d.m_EquipSlot) != 0;
    }
    return 0;
}
