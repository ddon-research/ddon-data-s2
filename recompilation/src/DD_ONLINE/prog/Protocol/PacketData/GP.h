#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Common.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class CDataCommonU32;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataCAPtoGPChangeElement;
class CDataGPCourseAvailable;
class CDataGPCourseEffect;
class CDataGPCourseEffectParam;
class CDataGPCourseEffectSet;
class CDataGPCourseInfo;
class CDataGPCourseValid;
class CDataGPDetail;
class CDataGPEditVoiceBuyHistory;
class CDataGPGetHistroy;
class CDataGPPeriod;
class CDataGPShopBuyHistoryElement;
class CDataGPShopDisplayLineup;
class CDataGPShopDisplayType;
class CDataGPShopLineupElementBase;
class CDataGPShopLineupElementCourse;
class CDataGPShopLineupElementItem;
class CDataGPShopLineupElementPawn;
class CDataGPShopLineupElementPawnVoice;
class CDataGPShopPickupElement;

// Type aliases from DWARF
using CGPShopLineupElementBase = CDataGPShopLineupElementBase;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class CDataCAPtoGPChangeElement : public CPacketDataBase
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
    explicit CDataCAPtoGPChangeElement();
    explicit CDataCAPtoGPChangeElement(u32, u32, u32, const char*, u32, u32);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unCAP;  // offset: 0xc
    u32 m_unGP;  // offset: 0x10
    MtString m_wstrComment;  // offset: 0x18
    u32 m_unBackIconID;  // offset: 0x20
    u32 m_unFrameIconID;  // offset: 0x24
    static MyDTI DTI;
};

class CDataGPCourseAvailable : public CPacketDataBase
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
    explicit CDataGPCourseAvailable();
    explicit CDataGPCourseAvailable(u32, const char*, u64, u32, u32, u32, u32);
public:
    u32 m_unID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    u64 m_ullUseLimitTime;  // offset: 0x18
    u32 m_unCourseID;  // offset: 0x20
    u32 m_unLineupID;  // offset: 0x24
    u32 m_unBackIconID;  // offset: 0x28
    u32 m_unFrameIconID;  // offset: 0x2c
    static MyDTI DTI;
};

class CDataGPCourseEffect : public CPacketDataBase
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
    explicit CDataGPCourseEffect();
    explicit CDataGPCourseEffect(u32, const char*);
public:
    u32 m_unID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    static MyDTI DTI;
};

class CDataGPCourseEffectParam : public CPacketDataBase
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
    explicit CDataGPCourseEffectParam();
    explicit CDataGPCourseEffectParam(u32, u32, u32, u32);
public:
    u32 m_unEffectUID;  // offset: 0x8
    u32 m_unEffectID;  // offset: 0xc
    u32 m_unParam0;  // offset: 0x10
    u32 m_unParam1;  // offset: 0x14
    static MyDTI DTI;
};

class CDataGPCourseEffectSet : public CPacketDataBase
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
    explicit CDataGPCourseEffectSet();
    explicit CDataGPCourseEffectSet(u32, u32, u32, u32);
public:
    u32 m_unCourseID;  // offset: 0x8
    u32 m_unEffectID;  // offset: 0xc
    u32 m_unParam0;  // offset: 0x10
    u32 m_unParam1;  // offset: 0x14
    static MyDTI DTI;
};

class CDataGPCourseInfo : public CPacketDataBase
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
    explicit CDataGPCourseInfo();
    explicit CDataGPCourseInfo(u32, const char*, b8, u8, u8, u8, const MtTypedArray<CDataCommonU32>&);
public:
    u32 m_unCourseID;  // offset: 0x8
    MtString m_wstrCourseName;  // offset: 0x10
    b8 m_bDoubleCourseTarget;  // offset: 0x18
    u8 m_ucPrioGroup;  // offset: 0x19
    u8 m_ucPrioSameTime;  // offset: 0x1a
    u8 m_ucAnnounceType;  // offset: 0x1b
    MtTypedArray<CDataCommonU32> m_EffectUIDList;  // offset: 0x20
    static MyDTI DTI;
};

class CDataGPCourseValid : public CPacketDataBase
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
    explicit CDataGPCourseValid();
    explicit CDataGPCourseValid(u32, u32, const char*, u32, u64, u64);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unCourseID;  // offset: 0xc
    MtString m_wstrName;  // offset: 0x10
    u32 m_unIconID;  // offset: 0x18
    u64 m_ullStartTime;  // offset: 0x20
    u64 m_ullEndTime;  // offset: 0x28
    static MyDTI DTI;
};

class CDataGPDetail : public CPacketDataBase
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
    explicit CDataGPDetail();
    explicit CDataGPDetail(u32, u32, b8, u32, u64, u64);
public:
    u32 m_unGP;  // offset: 0x8
    u32 m_unMax;  // offset: 0xc
    b8 m_bIsFree;  // offset: 0x10
    u32 m_unGetType;  // offset: 0x14
    u64 m_ullExpire;  // offset: 0x18
    u64 m_ullCreated;  // offset: 0x20
    static MyDTI DTI;
};

class CDataGPEditVoiceBuyHistory : public CPacketDataBase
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
    explicit CDataGPEditVoiceBuyHistory();
    explicit CDataGPEditVoiceBuyHistory(u32, const char*, u64);
public:
    u32 m_unVoiceID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    u64 m_ullAcquisitionTime;  // offset: 0x18
    static MyDTI DTI;
};

class CDataGPGetHistroy : public CPacketDataBase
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
    explicit CDataGPGetHistroy();
    explicit CDataGPGetHistroy(u32, const char*);
public:
    u32 m_unID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    static MyDTI DTI;
};

class CDataGPPeriod : public CPacketDataBase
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
    explicit CDataGPPeriod();
    explicit CDataGPPeriod(u32, b8, u64);
public:
    u32 m_unGP;  // offset: 0x8
    b8 m_bIsFreeGP;  // offset: 0xc
    u64 m_ullPeriod;  // offset: 0x10
    static MyDTI DTI;
};

class CDataGPShopBuyHistoryElement : public CPacketDataBase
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
    explicit CDataGPShopBuyHistoryElement();
    explicit CDataGPShopBuyHistoryElement(u32, const char*, u32, u64);
public:
    u32 m_unID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    u32 m_unPrice;  // offset: 0x18
    u64 m_ullAcquisitionTime;  // offset: 0x20
    static MyDTI DTI;
};

class CDataGPShopDisplayLineup : public CPacketDataBase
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
    explicit CDataGPShopDisplayLineup();
    explicit CDataGPShopDisplayLineup(u32 in_ID, u32 in_Category, u8 in_IconId, u32 in_GP, u32 in_DiscountType, u32 in_DiscountGP, const char* in_strName, const char* in_strComment, u32 in_LineupID, u32 in_BackIconID, u32 in_FrameIconID, u32 in_BehaviorAfterBuyingType);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unCategory;  // offset: 0xc
    u8 m_ucIconId;  // offset: 0x10
    u32 m_unGP;  // offset: 0x14
    u32 m_unDiscountType;  // offset: 0x18
    u32 m_unDiscountGP;  // offset: 0x1c
    MtString m_wstrName;  // offset: 0x20
    MtString m_wstrComment;  // offset: 0x28
    u32 m_unLineupID;  // offset: 0x30
    u32 m_unBackIconID;  // offset: 0x34
    u32 m_unFrameIconID;  // offset: 0x38
    u32 m_unBehaviorAfterBuyingType;  // offset: 0x3c
    static MyDTI DTI;
};

class CDataGPShopDisplayType : public CPacketDataBase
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
    explicit CDataGPShopDisplayType();
    explicit CDataGPShopDisplayType(u32, const char*, u32);
public:
    u32 m_unID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    u32 m_unInGameUrlID;  // offset: 0x18
    static MyDTI DTI;
};

class CDataGPShopLineupElementBase : public CPacketDataBase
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
    explicit CDataGPShopLineupElementBase();
    explicit CDataGPShopLineupElementBase(u32, u32, u32, u32, u8, const char*, const char*, b8);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unGP;  // offset: 0xc
    u32 m_unInitialGP;  // offset: 0x10
    u32 m_unDiscountGP;  // offset: 0x14
    u8 m_ucIconId;  // offset: 0x18
    MtString m_wstrName;  // offset: 0x20
    MtString m_wstrComment;  // offset: 0x28
    b8 m_bIsInitialPrice;  // offset: 0x30
    static MyDTI DTI;
};

class CDataGPShopLineupElementCourse : public CPacketDataBase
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
    explicit CDataGPShopLineupElementCourse();
    explicit CDataGPShopLineupElementCourse(const CGPShopLineupElementBase&);
public:
    CGPShopLineupElementBase m_Base;  // offset: 0x8
    static MyDTI DTI;
};

class CDataGPShopLineupElementItem : public CPacketDataBase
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
    explicit CDataGPShopLineupElementItem();
    explicit CDataGPShopLineupElementItem(const CGPShopLineupElementBase&);
public:
    CGPShopLineupElementBase m_Base;  // offset: 0x8
    static MyDTI DTI;
};

class CDataGPShopLineupElementPawn : public CPacketDataBase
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
    explicit CDataGPShopLineupElementPawn();
    explicit CDataGPShopLineupElementPawn(const CGPShopLineupElementBase&);
public:
    CGPShopLineupElementBase m_Base;  // offset: 0x8
    static MyDTI DTI;
};

class CDataGPShopLineupElementPawnVoice : public CPacketDataBase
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
    explicit CDataGPShopLineupElementPawnVoice();
    explicit CDataGPShopLineupElementPawnVoice(const CGPShopLineupElementBase&);
public:
    CGPShopLineupElementBase m_Base;  // offset: 0x8
    static MyDTI DTI;
};

class CDataGPShopPickupElement : public CPacketDataBase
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
    explicit CDataGPShopPickupElement();
    explicit CDataGPShopPickupElement(u32, u32, u32, u32, u32, u8, const char*, const char*, b8);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unCategory;  // offset: 0xc
    u32 m_unGP;  // offset: 0x10
    u32 m_unInitialGP;  // offset: 0x14
    u32 m_unDiscountGP;  // offset: 0x18
    u8 m_ucIconId;  // offset: 0x1c
    MtString m_wstrName;  // offset: 0x20
    MtString m_wstrComment;  // offset: 0x28
    b8 m_bCanBuy;  // offset: 0x30
    static MyDTI DTI;
};

inline void* CDataCAPtoGPChangeElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCAPtoGPChangeElement::CDataCAPtoGPChangeElement() : m_unID(0u), m_unCAP(0u), m_unGP(0u) {
    this->m_unBackIconID = 0;
    this->m_unFrameIconID = 0;
}

inline void* CDataGPCourseAvailable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPCourseAvailable::CDataGPCourseAvailable() : m_unID(0u) {
    this->m_unBackIconID = 0;
    this->m_unFrameIconID = 0;
    this->m_unCourseID = 0;
    this->m_unLineupID = 0;
    this->m_ullUseLimitTime = 0;
}

inline void* CDataGPCourseEffect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPCourseEffect::CDataGPCourseEffect() : m_unID(0u) {
}

inline void* CDataGPCourseEffectParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPCourseEffectParam::CDataGPCourseEffectParam() {
    this->m_unParam0 = 0;
    this->m_unParam1 = 0;
    this->m_unEffectUID = 0;
    this->m_unEffectID = 0;
}

inline void* CDataGPCourseEffectSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPCourseEffectSet::CDataGPCourseEffectSet() {
    this->m_unParam0 = 0;
    this->m_unParam1 = 0;
    this->m_unCourseID = 0;
    this->m_unEffectID = 0;
}

inline void* CDataGPCourseInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataGPCourseValid::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPCourseValid::CDataGPCourseValid() {
    this->m_unIconID = 0;
    this->m_unID = 0;
    this->m_unCourseID = 0;
    this->m_ullEndTime = 0;
    this->m_ullStartTime = 0;
}

inline void* CDataGPDetail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPDetail::CDataGPDetail() {
    this->m_unGP = 0;
    this->m_unMax = 0;
    this->m_bIsFree = false;
    this->m_unGetType = 0;
    this->m_ullExpire = 0;
    this->m_ullCreated = 0;
}

inline void* CDataGPEditVoiceBuyHistory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPEditVoiceBuyHistory::CDataGPEditVoiceBuyHistory() : m_unVoiceID(0u) {
    this->m_ullAcquisitionTime = 0;
}

inline void* CDataGPGetHistroy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPGetHistroy::CDataGPGetHistroy() : m_unID(0u) {
}

inline void* CDataGPPeriod::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPPeriod::CDataGPPeriod() {
    this->m_unGP = 0;
    this->m_bIsFreeGP = false;
    this->m_ullPeriod = 0;
}

inline void* CDataGPShopBuyHistoryElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPShopBuyHistoryElement::CDataGPShopBuyHistoryElement() : m_unID(0u) {
    this->m_unPrice = 0;
    this->m_ullAcquisitionTime = 0;
}

inline void* CDataGPShopDisplayLineup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPShopDisplayLineup::CDataGPShopDisplayLineup() {
    this->m_unID = 0;
    this->m_unCategory = 0;
    this->m_ucIconId = 0;
    this->m_unBehaviorAfterBuyingType = 0;
    this->m_unBackIconID = 0;
    this->m_unFrameIconID = 0;
    this->m_unLineupID = 0;
    this->m_unDiscountGP = 0;
    this->m_unGP = 0;
    this->m_unDiscountType = 0;
}

inline void* CDataGPShopDisplayType::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPShopDisplayType::CDataGPShopDisplayType() : m_unID(0u) {
    this->m_unInGameUrlID = 0;
}

inline void* CDataGPShopLineupElementBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPShopLineupElementBase::CDataGPShopLineupElementBase() {
    this->m_ucIconId = 0;
    this->m_unInitialGP = 0;
    this->m_unDiscountGP = 0;
    this->m_unID = 0;
    this->m_unGP = 0;
    this->m_bIsInitialPrice = true;
}

inline void* CDataGPShopLineupElementCourse::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPShopLineupElementCourse::CDataGPShopLineupElementCourse() {
}

inline void* CDataGPShopLineupElementItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPShopLineupElementItem::CDataGPShopLineupElementItem() {
}

inline void* CDataGPShopLineupElementPawn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPShopLineupElementPawn::CDataGPShopLineupElementPawn() {
}

inline void* CDataGPShopLineupElementPawnVoice::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPShopLineupElementPawnVoice::CDataGPShopLineupElementPawnVoice() {
}

inline void* CDataGPShopPickupElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGPShopPickupElement::CDataGPShopPickupElement() {
    this->m_ucIconId = 0;
    this->m_unDiscountGP = 0;
    this->m_unGP = 0;
    this->m_unInitialGP = 0;
    this->m_unID = 0;
    this->m_unCategory = 0;
    this->m_bCanBuy = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataGPCourseInfo::CDataGPCourseInfo() : m_unCourseID(0), m_bDoubleCourseTarget(false), m_ucPrioGroup(0), m_ucPrioSameTime(0), m_ucAnnounceType(0) {
}

inline MtAllocator* CDataCAPtoGPChangeElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCAPtoGPChangeElement::DTI);
}

inline MtAllocator* CDataGPCourseAvailable::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPCourseAvailable::DTI);
}

inline void* CDataGPCourseEffect::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGPCourseEffect::DTI)->memAlloc(sz, align, ::CDataGPCourseEffect::DTI.::MtDTI::getID());
}

inline void CDataGPCourseEffect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataGPCourseEffect::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataGPCourseEffectParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPCourseEffectParam::DTI);
}

inline void* CDataGPCourseEffectSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGPCourseEffectSet::DTI)->memAlloc(sz, align, ::CDataGPCourseEffectSet::DTI.::MtDTI::getID());
}

inline void CDataGPCourseEffectSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataGPCourseEffectSet::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataGPCourseInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPCourseInfo::DTI);
}

inline MtAllocator* CDataGPCourseValid::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPCourseValid::DTI);
}

inline MtAllocator* CDataGPDetail::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPDetail::DTI);
}

inline MtAllocator* CDataGPEditVoiceBuyHistory::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPEditVoiceBuyHistory::DTI);
}

inline void* CDataGPGetHistroy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGPGetHistroy::DTI)->memAlloc(sz, align, ::CDataGPGetHistroy::DTI.::MtDTI::getID());
}

inline void CDataGPGetHistroy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataGPGetHistroy::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataGPPeriod::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPPeriod::DTI);
}

inline MtAllocator* CDataGPShopBuyHistoryElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopBuyHistoryElement::DTI);
}

inline MtAllocator* CDataGPShopDisplayLineup::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopDisplayLineup::DTI);
}

inline MtAllocator* CDataGPShopDisplayType::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopDisplayType::DTI);
}

inline MtAllocator* CDataGPShopLineupElementBase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopLineupElementBase::DTI);
}

inline void* CDataGPShopLineupElementBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopLineupElementBase::DTI)->memAlloc(sz, align, ::CDataGPShopLineupElementBase::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataGPShopLineupElementCourse::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopLineupElementCourse::DTI);
}

inline MtAllocator* CDataGPShopLineupElementItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopLineupElementItem::DTI);
}

inline MtAllocator* CDataGPShopLineupElementPawn::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopLineupElementPawn::DTI);
}

inline void* CDataGPShopLineupElementPawnVoice::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopLineupElementPawnVoice::DTI)->memAlloc(sz, align, ::CDataGPShopLineupElementPawnVoice::DTI.::MtDTI::getID());
}

inline void CDataGPShopLineupElementPawnVoice::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataGPShopLineupElementPawnVoice::DTI)->memFree(p_addr);
}

inline void* CDataGPShopPickupElement::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataGPShopPickupElement::DTI)->memAlloc(sz, align, ::CDataGPShopPickupElement::DTI.::MtDTI::getID());
}

inline void CDataGPShopPickupElement::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataGPShopPickupElement::DTI)->memFree(p_addr);
}

template <> inline int nPacket::Read<CDataCAPtoGPChangeElement>(CPacket& packet, CDataCAPtoGPChangeElement& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_unCAP) != 0) {
            if (::nPacket::Read(packet, d.m_unGP) != 0) {
                if (::nPacket::Read(packet, d.m_wstrComment) != 0) {
                    if (::nPacket::Read(packet, d.m_unBackIconID) != 0) {
                        return ::nPacket::Read(packet, d.m_unFrameIconID) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataGPDetail>(CPacket& packet, CDataGPDetail& d) {
    if (::nPacket::Read(packet, d.m_unGP) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unMax) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsFree) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGetType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullExpire) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullCreated) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataGPPeriod>(CPacket& packet, CDataGPPeriod& d) {
    if (::nPacket::Read(packet, d.m_unGP) != 0) {
        if (::nPacket::Read(packet, d.m_bIsFreeGP) != 0) {
            return ::nPacket::Read(packet, d.m_ullPeriod) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataGPShopDisplayType>(CPacket& packet, CDataGPShopDisplayType& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            return ::nPacket::Read(packet, d.m_unInGameUrlID) != 0;
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataGPShopLineupElementBase>(CPacket& packet, CDataGPShopLineupElementBase& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_unGP) != 0) {
            if (::nPacket::Read(packet, d.m_unInitialGP) != 0) {
                if (::nPacket::Read(packet, d.m_unDiscountGP) != 0) {
                    if (::nPacket::Read(packet, d.m_ucIconId) != 0) {
                        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
                            if (::nPacket::Read(packet, d.m_wstrComment) != 0) {
                                return ::nPacket::Read(packet, d.m_bIsInitialPrice) != 0;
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
inline int nPacket::Read<CDataGPShopDisplayLineup>(CPacket& packet, CDataGPShopDisplayLineup& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_unCategory) != 0) {
            if (::nPacket::Read(packet, d.m_ucIconId) != 0) {
                if (::nPacket::Read(packet, d.m_unGP) != 0) {
                    if (::nPacket::Read(packet, d.m_unDiscountType) != 0) {
                        if (::nPacket::Read(packet, d.m_unDiscountGP) != 0) {
                            if (::nPacket::Read(packet, d.m_wstrName) != 0) {
                                if (::nPacket::Read(packet, d.m_wstrComment) != 0) {
                                    if (::nPacket::Read(packet, d.m_unLineupID) != 0) {
                                        if (::nPacket::Read(packet, d.m_unBackIconID) != 0) {
                                            if (::nPacket::Read(packet, d.m_unFrameIconID) != 0) {
                                                return ::nPacket::Read(packet, d.m_unBehaviorAfterBuyingType) != 0;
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

template <> inline int nPacket::Read<CDataGPShopLineupElementCourse>(CPacket& packet, CDataGPShopLineupElementCourse& d) {
    return ::nPacket::Read(packet, d.m_Base) != 0;
}

template <> inline int nPacket::Read<CDataGPShopLineupElementItem>(CPacket& packet, CDataGPShopLineupElementItem& d) {
    return ::nPacket::Read(packet, d.m_Base) != 0;
}

template <> inline int nPacket::Read<CDataGPShopLineupElementPawn>(CPacket& packet, CDataGPShopLineupElementPawn& d) {
    return ::nPacket::Read(packet, d.m_Base) != 0;
}

template <> inline int nPacket::Read<CDataGPShopBuyHistoryElement>(CPacket& packet, CDataGPShopBuyHistoryElement& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            if (::nPacket::Read(packet, d.m_unPrice) != 0) {
                return ::nPacket::Read(packet, d.m_ullAcquisitionTime) != 0;
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataGPCourseAvailable>(CPacket& packet, CDataGPCourseAvailable& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            if (::nPacket::Read(packet, d.m_ullUseLimitTime) != 0) {
                if (::nPacket::Read(packet, d.m_unCourseID) != 0) {
                    if (::nPacket::Read(packet, d.m_unLineupID) != 0) {
                        if (::nPacket::Read(packet, d.m_unBackIconID) != 0) {
                            return ::nPacket::Read(packet, d.m_unFrameIconID) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataGPCourseValid>(CPacket& packet, CDataGPCourseValid& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_unCourseID) != 0) {
            if (::nPacket::Read(packet, d.m_wstrName) != 0) {
                if (::nPacket::Read(packet, d.m_unIconID) != 0) {
                    if (::nPacket::Read(packet, d.m_ullStartTime) != 0) {
                        return ::nPacket::Read(packet, d.m_ullEndTime) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataGPEditVoiceBuyHistory>(CPacket& packet, CDataGPEditVoiceBuyHistory& d) {
    if (::nPacket::Read(packet, d.m_unVoiceID) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            return ::nPacket::Read(packet, d.m_ullAcquisitionTime) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataGPCourseEffectParam>(CPacket& packet, CDataGPCourseEffectParam& d) {
    if (::nPacket::Read(packet, d.m_unEffectUID) != 0) {
        if (::nPacket::Read(packet, d.m_unEffectID) != 0) {
            if (::nPacket::Read(packet, d.m_unParam0) != 0) {
                return ::nPacket::Read(packet, d.m_unParam1) != 0;
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataGPCourseInfo>(CPacket& packet, CDataGPCourseInfo& d) {
    if (::nPacket::Read(packet, d.m_unCourseID) != 0) {
        if (::nPacket::Read(packet, d.m_wstrCourseName) != 0) {
            if (::nPacket::Read(packet, d.m_bDoubleCourseTarget) != 0) {
                if (::nPacket::Read(packet, d.m_ucPrioGroup) != 0) {
                    if (::nPacket::Read(packet, d.m_ucPrioSameTime) != 0) {
                        if (::nPacket::Read(packet, d.m_ucAnnounceType) != 0) {
                            return ::nPacket::Read(packet, d.m_EffectUIDList) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
