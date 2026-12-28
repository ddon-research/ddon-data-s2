#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Stage.h"
#include "cAreaHit.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "nLayout.h"
#include "rLayout.h"

// Forward declarations
class AreaHitShape;
class CDataDropItemSetInfo;
class CDataLayoutEnemyData;
class CDataLayoutItemData;
class CDataNamedEnemyParamClient;
class CDataStageLayoutEnemyPresetEnemyInfoClient;
class CDataStageLayoutID;
class MtAllocator;
class MtArray;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtSphere;
class MtStream;
class MtString;
class MtVector3;
class cAreaHit;
class cLayoutSetEnemy;
class cLayoutSetOm;
class cOmControl;
class cpOmMine;
class cpOmTreasureBox;
namespace nLayout { struct stLayoutID; }
namespace nLayout { struct stSplitID; }
class sSetManager;
class uControlEnemy;

// Declarations
class cGroupParam;
namespace nLayoutGroupParam { struct NativeAllocInfo; }
namespace nLayoutGroupParam { struct NeedAllocCountInfo; }
class rLayoutGroupParam;
class rLayoutGroupParamList;

// Type aliases from DWARF
using CLayoutEnemyData = CDataLayoutEnemyData;
using DropItemSetInfoVec = MtTypedArray<CDataDropItemSetInfo>;
using LayoutEnemyDataVec = MtTypedArray<CDataLayoutEnemyData>;
using LayoutItemDataVec = MtTypedArray<CDataLayoutItemData>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cGroupParam : public MtObject
{
    friend class cLayoutSetEnemy;
    friend class cLayoutSetOm;
    friend class cpOmMine;
    friend class cpOmTreasureBox;
    friend class rLayoutGroupParam;
    friend class sSetManager;
    friend class uControlEnemy;
public:
    enum KILL_AREA_TYPE
    {
        KILL_AREA_ALL = 0,
        KILL_AREA_SHAPE = 1,
    };
    enum
    {
        INVALID_NONE = 0,
        INVALID_DEMO_LOT = 1,
        INVALID_KILL_AREA = 2,
        INVALID_SIMPLE_EV = 4,
        INVALID_RESET = 8,
        INVALID_LAYOUT = 16,
        INVALID_RAND = 32,
        INVALID_STAGE = 64,
        INVALID_VERSION = 128,
        INVALID_OMIT = 256,
    };
    enum
    {
        OM_DRIFT_NONE = 0,
        OM_DRIFT_EXIST = 1,
        OM_DRIFT_NOT_EXIST = 2,
    };
    enum DROP_TYPE
    {
        SET_TYPE_DROP = 0,
        SET_TYPE_AREA = 1,
    };
public:
    class MyDTI;
    struct stLoadCondition;
    struct GuardData;
    struct stSetCondition;
    struct stDeleteCondition;
    class cLifeArea;
    class cID;
    class EmSetInfo;
    class OmSetInfo;
    class DropItemInfo;
    class cUnitData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stLoadCondition
    {
    public:
        stLoadCondition();
    public:
        union
        {
        public:
            struct
            {
            public:
                u32 mLotFlag : 1;  // offset: 0x0
                u32 mLayoutFlag : 1;  // offset: 0x0
                u32 mRandomOnly : 1;  // offset: 0x0
                u32 mStage : 1;  // offset: 0x0
                u32 mVersion : 1;  // offset: 0x0
                u32 mOmit : 1;  // offset: 0x0
            };  // offset: 0x0
            u32 mLoadCondition;  // offset: 0x0
        };  // offset: 0x0
    };
public:
    struct GuardData
    {
    public:
        u32 mQuestNo;  // offset: 0x0
        u32 mLayoutFlagNo;  // offset: 0x4
    };
public:
    struct stSetCondition
    {
    public:
        stSetCondition();
    public:
        union
        {
        public:
            struct
            {
            public:
                u32 mAreaHit : 1;  // offset: 0x0
                u32 mSimpleEv : 1;  // offset: 0x0
                u32 mSetMax : 8;  // offset: 0x0
            };  // offset: 0x0
            u32 mSetCondition;  // offset: 0x0
        };  // offset: 0x0
    };
public:
    struct stDeleteCondition
    {
    public:
        stDeleteCondition();
    public:
        union
        {
        public:
            struct
            {
            public:
                u32 mLotFlag : 1;  // offset: 0x0
                u32 mLayoutFlag : 1;  // offset: 0x0
            };  // offset: 0x0
            u32 mDeleteCondition;  // offset: 0x0
        };  // offset: 0x0
    };
public:
    class cLifeArea : public MtObject
    {
        friend class cGroupParam;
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
        void copy(const cGroupParam::cLifeArea* pParam);
        cLifeArea();
        virtual ~cLifeArea();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool load(MtDataReader& r, nLayoutGroupParam::NativeAllocInfo& buffer);  // vtable slot 6
        virtual bool save(MtDataWriter& w);  // vtable slot 7
        void traceForIOCheck();
        void registerNeedElemntNum(nLayoutGroupParam::NeedAllocCountInfo& info);
        void setAutoDeleteInternalArray(bool IsNewAutoDelete);
        const AreaHitShape* getNode(u32 index) const;
        u32 getNodeNum() const;
        AreaHitShape* getShape(u32 index) const;
    private:
        MtTypedArray<AreaHitShape> mShapeList;  // offset: 0x8
    public:
        static MyDTI DTI;
    };
public:
    class cID : public MtObject
    {
        friend class cGroupParam;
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
        cID();
        cID(const nLayout::stLayoutID&, const nLayout::stSplitID&);
        virtual ~cID() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool load(MtDataReader& r);  // vtable slot 6
        virtual bool save(MtDataWriter& w);  // vtable slot 7
        void traceForIOCheck();
        void copy(const cGroupParam::cID& id);
        const nLayout::stLayoutID& getLayoutID() const;
        u32 getArea() const;
        u32 getGroup() const;
        void setLayoutID(const nLayout::stLayoutID&);
        void setArea(u32 area);
        void setGroup(u32 group);
        const nLayout::stSplitID& getSplitID() const;
        s32 getSplitX() const;
        s32 getSplitZ() const;
        void setSplitID(const nLayout::stSplitID&);
        void setSplitX(u32 x);
        void setSplitZ(u32 z);
    private:
        nLayout::stLayoutID mLayoutID;  // offset: 0x8
        nLayout::stSplitID mSplitID;  // offset: 0xc
    public:
        static MyDTI DTI;
    };
public:
    class EmSetInfo : public MtObject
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
        EmSetInfo();
        u32 getUnitID() const;
    public:
        u32 mID;  // offset: 0x8
        CDataStageLayoutEnemyPresetEnemyInfoClient mPresetInfo;  // offset: 0x10
        u32 mHmRandom;  // offset: 0x38
        u32 mMontageRandom;  // offset: 0x3c
        f32 mRepopTimer;  // offset: 0x40
        u32 mSubGroupId;  // offset: 0x44
        u32 mLayerNo;  // offset: 0x48
        s32 mTblIndex;  // offset: 0x4c
        bool mIsWaitGather;  // offset: 0x50
        u32 mOmUID;  // offset: 0x54
        static MyDTI DTI;
    };
public:
    class OmSetInfo : public MtObject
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
        OmSetInfo();
    public:
        u32 mID;  // offset: 0x8
        u32 mStatus;  // offset: 0xc
        static MyDTI DTI;
    };
public:
    class DropItemInfo : public MtObject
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
        DropItemInfo();
        virtual ~DropItemInfo();
    public:
        u16 mSetType;  // offset: 0x8
        u16 mID;  // offset: 0xa
        u32 mStatus;  // offset: 0xc
        u32 mDropId;  // offset: 0x10
        u8 mMdlType;  // offset: 0x14
        MtVector3 mDropPos;  // offset: 0x20
        cOmControl* mpOmControl;  // offset: 0x30
        static MyDTI DTI;
    };
public:
    class cUnitData : public MtObject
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
        cUnitData();
        virtual ~cUnitData();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual bool load(MtDataReader& r);  // vtable slot 6
        virtual bool save(MtDataWriter& w);  // vtable slot 7
        void traceForIOCheck();
    public:
        MtString name;  // offset: 0x8
        bool isBelong;  // offset: 0x10
        const MtDTI* pDti;  // offset: 0x18
        static MyDTI DTI;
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
    cGroupParam();
    virtual ~cGroupParam();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createPropertyCmn(MtPropertyList& s);  // vtable slot 6
    virtual void createPropertySet(MtPropertyList& s);  // vtable slot 7
    virtual void createPropertyLife(MtPropertyList& s);  // vtable slot 8
    virtual void createPropertyKill(MtPropertyList& s);  // vtable slot 9
    void final();
    virtual bool load(MtDataReader& r, nLayoutGroupParam::NativeAllocInfo& buffer);  // vtable slot 10
private:
    u32 getDataCommon() const;
    void setDataCommon(u32 data);
    u32 getDataLotFlag() const;
    void setDataLotFlag(u32 data);
    u32 getQuestNoPrivate() const;
    void setQuestNoPrivate(u32 NewValue);
    u32 getLayoutFlagNoPrivate() const;
    void setLayoutFlagNoPrivate(u32 NewValue);
    u32 getDataPriority() const;
    void setDataPriority(u32);
public:
    void clearWork();
    void setAreaOffset(MtVector3& ofs);
    void copy(const cGroupParam& r);
    cGroupParam& operator=(const cGroupParam&);
    u32 getGroup() const;
    u32 getPriority() const;
    bool isDisableSplit() const;
    bool isParts() const;
    bool hasMarkerPos() const;
    bool isLoadLotFlag() const;
    bool isLoadLayoutFlag() const;
    bool isLoadRandomOnly() const;
    u32 getLotFlagNo() const;
    u32 getQuestNo() const;
    u32 getLayoutFlagNo() const;
    bool isLoadStage() const;
    u32 getLoadStageNo() const;
    bool isLoadVersion() const;
    u32 getLoadVersionNo() const;
    bool isLoadOmit() const;
    bool isSetAreaHit() const;
    bool isSetSimpleEv() const;
    s32 getSetMax() const;
    bool isDeleteLotFlag() const;
    bool isDeleteLayoutFlag() const;
    u32 getDataNum() const;
    void setGroup(u32 group);
    void setDummy(u32 d);
    void setIsDisableSplit(bool b);
    void setIsParts(bool b);
    void setSetMax(s32 no);
    void setHasMarkerPos(bool b);
    void initAreaHit();
    u32 getDetectedAreaHit();
    void deleteAreaHit();
    MtVector3 getMarkerPos() const;
    void setMarkerPos(MtVector3& pos);
    MtVector3 getPartsOffset() const;
    void setPartsOffset(MtVector3& ofs);
    u32 getLayer() const;
    void setLayer(u32);
    bool getIsLoadLotRes() const;
    void setIsLoadLotRes(const bool load);
    u32 getAlivePriority() const;
    void setAlivePriority(u32);
    u32 getAlivePriorityCnt() const;
    void setAlivePriorityCnt(u32);
    const cLifeArea* getLifeArea(u32 index) const;
    KILL_AREA_TYPE getKillAreaType() const;
    void setKillAreaType(KILL_AREA_TYPE);
    const MtTypedArray<AreaHitShape>& getKillArea() const;
    bool isKillAreaInside(const MtVector3& pos) const;
    MtVector3 getKillAreaCenter() const;
    bool isLifeAreaInside(const MtVector3& pos) const;
    u32 getLifeAreaNum() const;
    f32 distNearLifeAreaCenter(const MtVector3& pos) const;
    bool isLoadAreaInside(const MtVector3& pos);
    void clearID();
    void addID(const nLayout::stLayoutID&, const nLayout::stSplitID&);
    u32 getLayoutIDNum() const;
    const nLayout::stLayoutID& getLayoutID(u32);
    const nLayout::stSplitID& getSplitID(u32);
    u32 getSplitX(u32) const;
    u32 getSplitZ(u32) const;
    const nLayout::stLayoutID* searchLayoutID(u32 splitX, u32 splitZ) const;
    u32 update(bool isCheckKillArea);
    void updatePtr();
    bool isValidGroup() const;
    bool isWaitRepop(u32 posId) const;
    u32 getInvalidFlag() const;
    void setAutoDeleteInternalArray(bool IsNewAutoDelete);
    bool isQuestLayoutFlag() const;
    bool isDieStageBoss() const;
    void setIsDieStageBossFlag();
private:
    void setLoadLotFlag(bool b);
    void setLoadLayoutFlag(bool b);
    void setLoadRandomOnly(bool b);
    void setLoadStage(bool b);
    void setLoadVersion(bool b);
    void setLoadOmit(bool b);
    void setLotFlagNo(u32 no);
    void setQuestNo(u32 no);
    void setLayoutFlagNo(u32 no);
    void setLoadStageNo(u32 no);
    void setLoadVersionNo(u32 no);
    void setPriority(u32 prio);
    void setSetAreaHit(bool b);
    void setSetSimpleEv(bool b);
    void setDeleteLotFlag(bool b);
    void setDeleteLayoutFlag(bool b);
public:
    EmSetInfo* getEmSetInfo(u32 posId);
    EmSetInfo* addEmSetInfo(u32 posID, CDataStageLayoutEnemyPresetEnemyInfoClient data);
    void deleteEmSetInfo(u32 posID);
    void setEnemySetList(const u32 subGroupId, const u32 layerNo, u32 seed, u32 questId, const LayoutEnemyDataVec& list);
    void repopEnemySet(const CLayoutEnemyData data, u32 wait_sec);
    void setGatherEnemyList(const u32 posId, CDataStageLayoutID GatheringLayoutId, const u32 GatheringPosId);
    OmSetInfo* getOmSetInfo(u32 id);
    OmSetInfo* addOmSetInfo(u32 id, u32 stat);
    void setOmSetList(const LayoutItemDataVec& list);
    DropItemInfo* getDropItemSetInfo(u32 id);
    DropItemInfo* addDropItemSetInfo(u32 id, u8 mdlType, MtVector3& pos, u32 setType);
    void setDropItemSetList(const DropItemSetInfoVec& list);
    bool deleteDropItemSetInfo(u32 id);
    void clearSetInfo();
    u32 getSetInfoNum() const;
    u32 getSetGatherNum() const;
    void setRequestList(bool f);
    bool isRequestList() const;
    void setSetupList(bool);
    bool isSetupList() const;
    void setResetList(bool f = false);
    bool isResetList() const;
    void setRequestSubList(u32 no, bool f);
    bool isRequestSubList(u32 no) const;
    void setSetupSubList(u32 no, bool f);
    bool isSetupSubList(u32 no) const;
    void setDriftType(u8 type);
    u8 getDriftType() const;
    MtArray& getResetContextList();
    void clearResetContextList();
    void clearDropItem();
    u32 getDropItemNum() const;
    DropItemInfo* getDropItem(u32) const;
    MtArray& getDropItem();
    void setRequestDrop(bool);
    bool isRequestDrop() const;
    void setSetupDrop(bool);
    bool isSetupDrop() const;
    void resetEnemySetList(f32 frame);
    f32 getTransparency() const;
    bool isDestroy() const;
    void destroyEnemySetList();
    u32 getGroupQuestId() const;
public:
    MtArray mLayoutDataList;  // offset: 0x8
    rLayout::TYPE mLotType;  // offset: 0x28
    union
    {
    public:
        struct
        {
        public:
            u32 mGroup : 9;  // offset: 0x0
            u32 mPriority : 18;  // offset: 0x0
            u32 mIsDisableSplit : 1;  // offset: 0x0
            u32 mIsParts : 1;  // offset: 0x0
            u32 mHasMarkerPos : 1;  // offset: 0x0
        };  // offset: 0x0
        u32 mDataCommon;  // offset: 0x0
    };  // offset: 0x2c
private:
    stLoadCondition mLoadCondition;  // offset: 0x30
    union
    {
    public:
        struct
        {
        public:
            u32 mLotFlagNo : 16;  // offset: 0x0
        };  // offset: 0x0
        u32 mDataLotFlag;  // offset: 0x0
    };  // offset: 0x34
    GuardData mGuardData;  // offset: 0x38
    u32 mLoadStageNo;  // offset: 0x40
    u32 mLoadVersionNo;  // offset: 0x44
    stSetCondition mSetCondition;  // offset: 0x48
    MtTypedArray<AreaHitShape> mAreaHitShapeList;  // offset: 0x50
    MtVector3 mMarkerPos;  // offset: 0x70
    MtVector3 mPartsOffset;  // offset: 0x80
    u32 mLayer;  // offset: 0x90
    MtSphere mLoadArea;  // offset: 0xa0
    bool mIsLoadLotRes;  // offset: 0xb0
    bool mIsKillAreaInside;  // offset: 0xb1
    stDeleteCondition mDeleteCondition;  // offset: 0xb4
    MtTypedArray<cLifeArea> mLifeAreaArray;  // offset: 0xb8
    KILL_AREA_TYPE mKillAreaType;  // offset: 0xd8
    MtTypedArray<AreaHitShape> mKillAreaList;  // offset: 0xe0
    MtTypedArray<cAreaHit> mAreaHitList;  // offset: 0x100
    union
    {
    public:
        struct
        {
        public:
            u32 mInvalidFlag : 16;  // offset: 0x0
            u32 mAlivePriority : 8;  // offset: 0x0
        };  // offset: 0x0
        u32 mDataPriority;  // offset: 0x0
    };  // offset: 0x120
    u32 mAlivePriorityCnt;  // offset: 0x124
    u32 mAreaHitUseCount;  // offset: 0x128
    bool mIsDieStageBoss;  // offset: 0x12c
    MtTypedArray<cID> mLayoutIDArray;  // offset: 0x130
protected:
    MtArray mSetInfoList;  // offset: 0x150
    u32 mRandomSeed;  // offset: 0x170
    bool mIsRequestList;  // offset: 0x174
    bool mIsSetupList;  // offset: 0x175
    bool mIsResetList;  // offset: 0x176
    MtArray mResetContextList;  // offset: 0x178
    u8 mDriftType;  // offset: 0x198
    u32 mSubGroupRequestBit;  // offset: 0x19c
    u32 mSubGroupSetupBit;  // offset: 0x1a0
    MtArray mDropItemList;  // offset: 0x1a8
    bool mIsRequestDrop;  // offset: 0x1c8
    bool mIsSetupDrop;  // offset: 0x1c9
    nDDOUtility::cArray<CDataNamedEnemyParamClient, 5> mNameEnemyParams;  // offset: 0x1d0
    f32 mResetTimer;  // offset: 0x310
    bool mIsDestroy;  // offset: 0x314
    u32 mGroupQuestId;  // offset: 0x318
public:
    static MyDTI DTI;
protected:
    static const u32 MAX_NAMED_ENEMY_PARAM_NUM = 5;
public:
    static const f32 SET_RESET_TIMER;
};

namespace nLayoutGroupParam {
    struct NativeAllocInfo
    {
    public:
        cGroupParam::cID* pIdArray;  // offset: 0x0
        u32 IdUseNum;  // offset: 0x8
        u32 IdMaxNum;  // offset: 0xc
        cGroupParam::cLifeArea* pLifeAreaArray;  // offset: 0x10
        u32 LifeAreaUseNum;  // offset: 0x18
        u32 LifeAreaMaxNum;  // offset: 0x1c
        AreaHitShape* pAreaHitShapeArray;  // offset: 0x20
        u32 AreaHitShapeUseNum;  // offset: 0x28
        u32 AreaHitShapeMaxNum;  // offset: 0x2c
        AreaHitShape::NativeAllocInfo ShapeAllocInfo;  // offset: 0x30
    };
}  // namespace nLayoutGroupParam

namespace nLayoutGroupParam {
    struct NeedAllocCountInfo
    {
    public:
        u32 IdTotalNum;  // offset: 0x0
        u32 LifeAreaTotalNum;  // offset: 0x4
        u32 AreaHitShapeTotalNum;  // offset: 0x8
        u32 ShapeInfoAreaTotalNum;  // offset: 0xc
        u32 ShapeInfoSphereTotalNum;  // offset: 0x10
        u32 ShapeInfoCylinderTotalNum;  // offset: 0x14
        u32 ShapeInfoConeTotalNum;  // offset: 0x18
        u32 ShapeInfoAABBTotalNum;  // offset: 0x1c
        u32 ShapeInfoOBBTotalNum;  // offset: 0x20
    };
}  // namespace nLayoutGroupParam

class rLayoutGroupParam : public cResource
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
    rLayoutGroupParam();
    virtual ~rLayoutGroupParam();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void clear();  // vtable slot 15
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    cGroupParam* getGroupParam();
    void setGroupParam(const cGroupParam*);
protected:
    cGroupParam mGroupParam;  // offset: 0x70
public:
    static MyDTI DTI;
protected:
    static const u8 DATA_VERSION;
};

class rLayoutGroupParamList : public cResource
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
    rLayoutGroupParamList();
    virtual ~rLayoutGroupParamList();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void destruct();
    virtual void clear();  // vtable slot 15
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getGroupListData(u32 index);
    void setGroupListData(u32, u32);
    cGroupParam* getGroupParam(u32 index);
    u32 getGroupParamNum();
protected:
    u32 getDataVersion() const;
    u32 getMagicHeader() const;
protected:
    u32 mGroupList[512];  // offset: 0x70
    u32 mGroupNum;  // offset: 0x870
    cGroupParam* mpGroupParamBuff;  // offset: 0x878
    nLayoutGroupParam::NativeAllocInfo mAllocInfo;  // offset: 0x880
public:
    static MyDTI DTI;
    static const u32 GROUP_NUM = 512;
protected:
    static const u8 DATA_VERSION;
};

inline void* cGroupParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cGroupParam::setDataCommon(u32 data) {
    this->mDataCommon = data;
}

inline void cGroupParam::setDataLotFlag(u32 data) {
    this->mDataLotFlag = data;
}

inline u32 cGroupParam::getQuestNoPrivate() const {
    return this->mGuardData.mQuestNo;
}

inline void cGroupParam::setQuestNoPrivate(u32 NewValue) {
    this->mGuardData.mQuestNo = NewValue;
}

inline void cGroupParam::setLayoutFlagNoPrivate(u32 NewValue) {
    this->mGuardData.mLayoutFlagNo = NewValue;
}

inline u32 cGroupParam::getGroup() const {
    return this->mDataCommon & 511u;
}

inline u32 cGroupParam::getPriority() const {
    return (this->mDataCommon >> 9) & 0x3FFFFu;
}

inline u32 cGroupParam::getLotFlagNo() const {
    return this->mLotFlagNo;
}

inline u32 cGroupParam::getQuestNo() const {
    return this->mGuardData.mQuestNo;
}

inline u32 cGroupParam::getLayoutFlagNo() const {
    return this->mGuardData.mLayoutFlagNo;
}

inline u32 cGroupParam::getLoadStageNo() const {
    return this->mLoadStageNo;
}

inline u32 cGroupParam::getLoadVersionNo() const {
    return this->mLoadVersionNo;
}

inline s32 cGroupParam::getSetMax() const {
    return static_cast<s32>((this->mSetCondition.mSetCondition >> 2) & 255u);
}

inline u32 cGroupParam::getDataNum() const {
    return this->mLayoutDataList.mLength;
}

inline void cGroupParam::setGroup(u32 group) {
    this->mDataCommon = (group & 511u) | (this->mDataCommon & 0xFFFFFE00u);
}

inline void cGroupParam::setIsDisableSplit(bool b) {
    this->mDataCommon = static_cast<int>(static_cast<unsigned int>(b) * 0x8000000) | (this->mDataCommon & 0xF7FFFFFFu);
}

inline void cGroupParam::setSetMax(s32 no) {
    this->mSetCondition.mSetCondition = (this->mSetCondition.mSetCondition & 0xFFFFFC03u) | (static_cast<s32>(static_cast<unsigned int>(no) * 4) & 0x3FC);
}

inline void cGroupParam::setHasMarkerPos(bool b) {
    this->mDataCommon = static_cast<int>(static_cast<unsigned int>(b) * 0x20000000) | (this->mDataCommon & 0xDFFFFFFFu);
}

inline MtVector3 cGroupParam::getMarkerPos() const {
    return this->mMarkerPos;
}

inline u32 cGroupParam::getLayer() const {
    return this->mLayer;
}

inline bool cGroupParam::getIsLoadLotRes() const {
    return this->mIsLoadLotRes;
}

inline u32 cGroupParam::getInvalidFlag() const {
    return this->mDataPriority;
}

inline bool cGroupParam::isDieStageBoss() const {
    return this->mIsDieStageBoss;
}

inline void cGroupParam::setResetList(bool f) {
    this->mIsResetList = false;
}

inline bool cGroupParam::isResetList() const {
    return this->mIsResetList;
}

inline MtArray& cGroupParam::getResetContextList() {
    return this->mResetContextList;
}

inline bool cGroupParam::isDestroy() const {
    return this->mIsDestroy;
}

inline cGroupParam::stLoadCondition::stLoadCondition() {
    this->mLoadCondition = 0;
}

inline cGroupParam::stSetCondition::stSetCondition() {
    this->mSetCondition = 0;
}

inline cGroupParam::stDeleteCondition::stDeleteCondition() {
    this->mDeleteCondition = 0;
}

inline void* cGroupParam::cLifeArea::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGroupParam::cLifeArea::cLifeArea() {
    this->mShapeList.::MtArray::mAutoDelete = true;
}

inline void* cGroupParam::cID::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline const nLayout::stLayoutID& cGroupParam::cID::getLayoutID() const {
    return this->mLayoutID;
}

inline s32 cGroupParam::cID::getSplitX() const {
    return static_cast<s32>(this->mSplitID.mSplitX);
}

inline s32 cGroupParam::cID::getSplitZ() const {
    return static_cast<s32>(this->mSplitID.mSplitZ);
}

inline void cGroupParam::cID::setSplitX(u32 x) {
    this->mSplitID.mSplitX = x;
}

inline void cGroupParam::cID::setSplitZ(u32 z) {
    this->mSplitID.mSplitZ = z;
}

inline void* cGroupParam::EmSetInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGroupParam::EmSetInfo::EmSetInfo() : mID(0u) {
    this->mLayerNo = 0;
    this->mRepopTimer = 0.0f;
    this->mSubGroupId = 0;
    this->mHmRandom = 0;
    this->mMontageRandom = 0;
    this->mTblIndex = -1;
    this->mIsWaitGather = false;
    this->mOmUID = 0;
}

inline void* cGroupParam::OmSetInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGroupParam::OmSetInfo::OmSetInfo() {
    this->mID = 0;
    this->mStatus = 0;
}

inline void* cGroupParam::DropItemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cGroupParam::cUnitData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGroupParam::cUnitData::cUnitData() {
    this->isBelong = false;
    this->pDti = nullptr;
}

inline cGroupParam::cUnitData::~cUnitData() {
}

inline void* rLayoutGroupParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rLayoutGroupParamList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cGroupParam::clearSetInfo() {
    mSetInfoList.deleteAll(true);
}

inline void cGroupParam::deleteEmSetInfo(u32 posID) {
    for (u32 i = 0; i < mSetInfoList.length(); i++) {
        EmSetInfo* info = static_cast<EmSetInfo*>(mSetInfoList[i]);
        if (info && info->mID == posID) {
            mSetInfoList.erase(info);
            i--;
        }
    }
}

inline u8 cGroupParam::getDriftType() const {
    return mDriftType;
}

inline u32 cGroupParam::getDropItemNum() const {
    return mDropItemList.length();
}

inline u32 cGroupParam::getGroupQuestId() const {
    return mGroupQuestId;
}

inline MtVector3 cGroupParam::getKillAreaCenter() const {
    u32 len = mKillAreaList.length();
    if (len == 1) {
        return mKillAreaList[0]->getCenter();
    }
    if (len == 0) {
        return MtVector3(MtVector3::Zero);
    }
    MtVector3 pos(MtVector3::Zero);
    for (u32 i = 0; i < len; i++) {
        const AreaHitShape* pAHS = mKillAreaList[i];
        pos += pAHS->getCenter();
    }
    f32 lenF = static_cast<f32>(len);
    pos.x /= lenF;
    pos.y /= lenF;
    pos.z /= lenF;
    return pos;
}

inline const cGroupParam::cLifeArea* cGroupParam::getLifeArea(u32 index) const {
    if (index >= this->mLifeAreaArray.length()) {
        return nullptr;
    }
    return this->mLifeAreaArray[index];
}

inline MtVector3 cGroupParam::getPartsOffset() const {
    // unproven
    return mPartsOffset;
}

__attribute__((used)) inline bool cGroupParam::isLoadRandomOnly() const {
    return mLoadCondition.mRandomOnly;
}

inline bool cGroupParam::isParts() const {
    return this->mIsParts;
}

inline bool cGroupParam::isRequestList() const {
    return mIsRequestList;
}

inline bool cGroupParam::isRequestSubList(u32 no) const {
    if (no >= 32) {
        return false;
    }
    return (mSubGroupRequestBit & (1 << no)) != 0;
}

__attribute__((used)) inline bool cGroupParam::isSetAreaHit() const {
    // unproven
    return (mSetCondition.mSetCondition & 1u) != 0;
}

__attribute__((used)) inline bool cGroupParam::isSetSimpleEv() const {
    return this->mSetCondition.mSimpleEv;
}

inline bool cGroupParam::isSetupList() const {
    return mIsSetupList;
}

inline void cGroupParam::setDriftType(u8 type) {
    mDriftType = type;
}

inline void cGroupParam::setIsLoadLotRes(const bool load) {
    // unproven
    mIsLoadLotRes = load;
}

inline void cGroupParam::setPartsOffset(MtVector3& ofs) {
    mPartsOffset = ofs;
}

inline void cGroupParam::setRequestList(bool f) {
    mIsRequestList = f;
}

inline void cGroupParam::setRequestSubList(u32 no, bool f) {
    if (no < 32 && f) {
        mSubGroupRequestBit |= 1 << no;
    }
}

inline void cGroupParam::setSetupSubList(u32 no, bool f) {
    if (f) {
        mSubGroupSetupBit |= 1 << no;
    } else {
        mSubGroupSetupBit &= ~(1 << no);
    }
}

inline MtAllocator* cGroupParam::EmSetInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline cGroupParam::cID::cID() {
    // unproven
    mLayoutID.mLayoutID = 0;
    mSplitID.mSplitID = 0;
}

inline const AreaHitShape* cGroupParam::cLifeArea::getNode(u32 index) const {
    return mShapeList[index];
}

inline u32 cGroupParam::cLifeArea::getNodeNum() const {
    return this->mShapeList.length();
}

inline AreaHitShape* cGroupParam::cLifeArea::getShape(u32 index) const {
    return mShapeList[index];
}

inline MtAllocator* rLayoutGroupParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::rLayoutGroupParam::DTI);
}

inline void* rLayoutGroupParam::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::rLayoutGroupParam::DTI.::MtDTI::getID());
}

inline cGroupParam* rLayoutGroupParamList::getGroupParam(u32 index) {
    return &mpGroupParamBuff[index];
}

inline u32 rLayoutGroupParamList::getGroupParamNum() {
    return mGroupNum;
}

inline MtAllocator* cGroupParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGroupParam::DTI);
}

inline void cGroupParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGroupParam::DTI)->memFree(p_addr);
}

inline MtAllocator* cGroupParam::cLifeArea::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGroupParam::cLifeArea::DTI);
}

inline void cGroupParam::cLifeArea::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGroupParam::cLifeArea::DTI)->memFree(p_addr);
}

inline MtAllocator* cGroupParam::cID::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGroupParam::cID::DTI);
}

inline void cGroupParam::cID::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGroupParam::cID::DTI)->memFree(p_addr);
}

inline void* cGroupParam::EmSetInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGroupParam::EmSetInfo::DTI)->memAlloc(sz, align, ::cGroupParam::EmSetInfo::DTI.::MtDTI::getID());
}

inline void cGroupParam::EmSetInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGroupParam::EmSetInfo::DTI)->memFree(p_addr);
}

inline void* cGroupParam::OmSetInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGroupParam::OmSetInfo::DTI)->memAlloc(sz, align, ::cGroupParam::OmSetInfo::DTI.::MtDTI::getID());
}

inline void cGroupParam::OmSetInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGroupParam::OmSetInfo::DTI)->memFree(p_addr);
}

inline void* cGroupParam::DropItemInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGroupParam::DropItemInfo::DTI)->memAlloc(sz, align, ::cGroupParam::DropItemInfo::DTI.::MtDTI::getID());
}

inline void cGroupParam::DropItemInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGroupParam::DropItemInfo::DTI)->memFree(p_addr);
}

inline cGroupParam::DropItemInfo::DropItemInfo() {
    this->mMdlType = 0;
    this->mDropId = 0;
    this->mSetType = 0;
    this->mID = 0;
    this->mStatus = 0;
    this->mDropPos.x = ::MtVector3::Zero.x;
    this->mDropPos.y = ::MtVector3::Zero.y;
    this->mDropPos.z = ::MtVector3::Zero.z;
    this->mDropPos.pad_ = 0.0f;
    this->mpOmControl = nullptr;
}

inline void* cGroupParam::cUnitData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGroupParam::cUnitData::DTI)->memAlloc(sz, align, ::cGroupParam::cUnitData::DTI.::MtDTI::getID());
}

inline void cGroupParam::cUnitData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGroupParam::cUnitData::DTI)->memFree(p_addr);
}

inline void rLayoutGroupParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rLayoutGroupParam::DTI)->memFree(p_addr);
}

inline rLayoutGroupParam::rLayoutGroupParam() {
    this->::cResource::setAttribute(18u);
    this->clear();
}

inline void* rLayoutGroupParamList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rLayoutGroupParamList::DTI)->memAlloc(sz, align, ::rLayoutGroupParamList::DTI.::MtDTI::getID());
}

inline void rLayoutGroupParamList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rLayoutGroupParamList::DTI)->memFree(p_addr);
}
