#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cpOmComponent.h"
#include "../../generated/shared/nDDOModel.h"
#include "sNetworkExt.h"

// Forward declarations
class CDataGatheringItemElement;
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtString;
class cGroupParam;
class sSetManager;
class uBaseModel;
class uDDOModel;
class uGUIPick01;

// Declarations
class ItemGetInfo;
class cGatherItemList;
class cpOmFell;
class cpOmGather;
class cpOmMine;
class cpOmOnDesk;
class cpOmPawnDrop;
class cpOmTreasureBox;

// Type aliases from DWARF
using GatheringItemElementVec = MtTypedArray<CDataGatheringItemElement>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class ItemGetInfo : public MtObject
{
    friend class cGatherItemList;
    friend class cpOmGather;
    friend class cpOmPawnDrop;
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
    ItemGetInfo();
    s32 getID() const;
    void setID(s32 NewValue);
    s32 getItemID() const;
    void setItemID(s32 NewValue);
    u32 getNum() const;
    void setNum(u32 NewValue);
private:
    s32 mID;  // offset: 0x8
    s32 mItemID;  // offset: 0xc
    u32 mNum;  // offset: 0x10
public:
    static MyDTI DTI;
};

class cGatherItemList : public MtObject
{
    friend class cGroupParam;
    friend class cpOmGather;
    friend class cpOmPawnDrop;
public:
    enum GATHER_TYPE
    {
        GATHER_SET = 0,
        GATHER_DROP = 1,
        GATHER_PAWN_EXPEDITION = 2,
    };
    enum
    {
        GATHER_IDLE = 0,
        GATHER_REQ = 1,
        GATHER_WAIT = 2,
        GATHER_END = 3,
    };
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
    cGatherItemList();
    virtual ~cGatherItemList();
    bool move();
    void reqGather(u32 groupId, u32 layerNo, u32 posId, u32 type);
    void reqGatherAgain();
    bool isItemGetListComplete();
    bool isError() const;
    bool isAppearEnemy() const;
    void clearItemGetInfo();
    u32 getItemGetInfoMax() const;
    u32 getItemGetInfoNum() const;
    ItemGetInfo* getItemGetInfo(u32 idx);
    bool addItemGetInfo(u32 id, u32 itemId, u32 num);
    void setItemGetList(const GatheringItemElementVec& list);
    u32 getGatherType() const;
    void setGatherType(u32);
    u32 getItemListGroupId();
    u32 getItemListLayerNo();
    u32 getItemListPosId();
    void setItemUID(MtString uid);
    void setAppearEnemy();
protected:
    sNetworkExt::NET_STAT getStatus();
    bool getItemList(u32 groupId, u32 layerNo, u32 posId, MT_CTSTR UID);
protected:
    u8 mRno;  // offset: 0x8
    bool mError;  // offset: 0x9
    bool mAppearEnemy;  // offset: 0xa
    u32 mGatherType;  // offset: 0xc
    u32 mGroupId;  // offset: 0x10
    u32 mLayerNo;  // offset: 0x14
    u32 mPosId;  // offset: 0x18
    MtString mItemUID;  // offset: 0x20
    ItemGetInfo mItemGetInfo[10];  // offset: 0x28
public:
    static MyDTI DTI;
    static const u32 ITEM_GET_INFO_NUM = 10;
};

class cpOmGather : public cpOmBase
{
    friend class cGroupParam;
    friend class sSetManager;
public:
    enum
    {
        OM_GATHER_WAIT = 0,
        OM_GATHER_LIST_WAIT = 1,
        OM_GATHER_GUI_SETUP = 2,
        OM_GATHER_GUI_WAIT = 3,
        OM_GATHER_END = 4,
        OM_GATHER_SUCCESS = 5,
        OM_GATHER_FAIL = 6,
        OM_GATHER_LEAVE = 7,
        OM_GATHER_LEAVE_WAIT = 8,
    };
    enum
    {
        OFF_PARTS_NO = 11,
    };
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
    cpOmGather();
    virtual ~cpOmGather();
    virtual void kill();  // vtable slot 8
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void updatePtr();  // vtable slot 9
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    uDDOModel* getTouchUnit() const;
    void setItemGetList(const GatheringItemElementVec& list);
    cGatherItemList* getGatherItemList();
    u32 getGatherStatus();
    void setGatherStatus(u32 status);
    void setGatherEmpty();
    void requestGatherAgain();
    void reqGatherEnd();
protected:
    u32 mRno;  // offset: 0xf0
    cGatherItemList mGatherItem;  // offset: 0xf8
    u32 mDetailBehavior;  // offset: 0x210
    uGUIPick01* mpGUIPick;  // offset: 0x218
    bool mIsRquestItemList;  // offset: 0x220
public:
    static MyDTI DTI;
};

class cpOmMine : public cpOmGather
{
public:
    enum
    {
        RNO_WAIT = 0,
        RNO_ITEM_SELECT = 1,
        RNO_FELL = 2,
        RNO_FELL_EXEC = 3,
        RNO_FELL_EXEC_WAIT = 4,
        RNO_LIST_WAIT = 5,
        RNO_FELL_WAIT = 6,
        RNO_GUI_SETUP = 7,
        RNO_GUI_WAIT = 8,
        RNO_GET_ITEM = 9,
        RNO_GET_NO_ITEM = 10,
        RNO_NO_ITEM = 11,
        RNO_END = 12,
        RNO_LEAVE = 13,
        RNO_LEAVE_WAIT = 14,
    };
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
    cpOmMine();
    virtual ~cpOmMine();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
public:
    bool mbFellOK;  // offset: 0x221
    static MyDTI DTI;
};

class cpOmOnDesk : public cpOmGather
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
    cpOmOnDesk();
    virtual ~cpOmOnDesk();
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
public:
    static MyDTI DTI;
};

class cpOmPawnDrop : public cpOmBase
{
public:
    enum
    {
        OM_GATHER_WAIT = 0,
        OM_GATHER_LIST_WAIT = 1,
        OM_GATHER_GUI_SETUP = 2,
        OM_GATHER_GUI_WAIT = 3,
        OM_GATHER_END = 4,
        OM_GATHER_LEAVE = 5,
        OM_GATHER_LEAVE_WAIT = 6,
    };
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
    cpOmPawnDrop();
    virtual ~cpOmPawnDrop();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void updatePtr();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setItemGetList(const GatheringItemElementVec& list);
    cGatherItemList* getGatherItemList();
    void setDropStatus(u32 status);
    u32 getDropStatus();
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
public:
    u32 mRno;  // offset: 0xf0
    cGatherItemList mGatherItem;  // offset: 0xf8
    s32 mDropGroupId;  // offset: 0x210
    s32 mDropLayerNo;  // offset: 0x214
    s32 mDropPosId;  // offset: 0x218
    u32 mDropBoxId;  // offset: 0x21c
    bool mAllItemsTaken;  // offset: 0x220
    uGUIPick01* mpGUIPick;  // offset: 0x228
    static MyDTI DTI;
};

class cpOmTreasureBox : public cpOmGather
{
public:
    enum
    {
        RNO_WAIT = 0,
        RNO_ITEM_SELECT = 1,
        RNO_FELL = 2,
        RNO_FELL_EXEC = 3,
        RNO_LIST_WAIT = 4,
        RNO_FELL_WAIT = 5,
        RNO_GUI_SETUP = 6,
        RNO_GUI_WAIT = 7,
        RNO_GET_ITEM = 8,
        RNO_GET_NO_ITEM = 9,
        RNO_NO_ITEM = 10,
        RNO_FELL_EXEC2 = 11,
        RNO_LIST_WAIT2 = 12,
        RNO_SQUAT_WAIT_OPEN = 13,
        RNO_KEY_SQUAT_WAIT_OPEN = 14,
        RNO_KEY_GUI = 15,
        RNO_GUI = 16,
        RNO_FELLED = 17,
        RNO_SQUAT_WAIT = 18,
        RNO_NYORO_WAIT = 19,
        RNO_NYORO = 20,
        RNO_END = 21,
        RNO_LEAVE = 22,
        RNO_LEAVE_WAIT = 23,
    };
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
    cpOmTreasureBox();
    virtual ~cpOmTreasureBox();
    virtual void kill();  // vtable slot 8
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
public:
    bool mbFellOK;  // offset: 0x221
    bool mbItemOK;  // offset: 0x222
    f32 mNyoroTimer;  // offset: 0x224
    bool mbMotOpen;  // offset: 0x228
    u32 mKeyItemNo;  // offset: 0x22c
    uBaseModel* mpuBaseModel;  // offset: 0x230
    static MyDTI DTI;
};

class cpOmFell : public cpOmGather
{
public:
    enum
    {
        RNO_WAIT = 0,
        RNO_FELL = 1,
        RNO_FELL_EXEC = 2,
        RNO_FELL_EXEC_WAIT = 3,
        RNO_LIST_WAIT = 4,
        RNO_FELL_WAIT = 5,
        RNO_GUI_SETUP = 6,
        RNO_GUI_WAIT = 7,
        RNO_GET_ITEM = 8,
        RNO_GET_NO_ITEM = 9,
        RNO_NO_ITEM = 10,
        RNO_END = 11,
        RNO_LEAVE = 12,
        RNO_LEAVE_WAIT = 13,
    };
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
    cpOmFell();
    virtual ~cpOmFell();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
public:
    bool mbFellOK;  // offset: 0x221
    static MyDTI DTI;
};

inline void* ItemGetInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline ItemGetInfo::ItemGetInfo() {
    this->mID = 0;
    this->mItemID = 0;
    this->mNum = 0;
}

inline s32 ItemGetInfo::getID() const {
    return this->mID;
}

inline s32 ItemGetInfo::getItemID() const {
    return this->mItemID;
}

inline u32 ItemGetInfo::getNum() const {
    return this->mNum;
}

inline void* cGatherItemList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGatherItemList::~cGatherItemList() {
}

inline void* cpOmFell::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmGather::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmMine::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmOnDesk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmPawnDrop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmTreasureBox::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "uOmModel.h"

inline void ItemGetInfo::setID(s32 NewValue) {
    mID = NewValue;
}

inline void ItemGetInfo::setItemID(s32 NewValue) {
    mItemID = NewValue;
}

inline void ItemGetInfo::setNum(u32 NewValue) {
    mNum = NewValue;
}

inline bool cGatherItemList::addItemGetInfo(u32 id, u32 itemId, u32 num) {
    for (u32 i = 0; i < ITEM_GET_INFO_NUM; i++) {
        if (mItemGetInfo[i].getItemID() == 0) {
            mItemGetInfo[i].setID(id);
            mItemGetInfo[i].setItemID(itemId);
            mItemGetInfo[i].setNum(num);
            return true;
        }
    }
    return false;
}

inline void cGatherItemList::clearItemGetInfo() {
    for (u32 i = 0; i < 10; i++) {
        mItemGetInfo[i].setID(0);
        mItemGetInfo[i].setItemID(0);
        mItemGetInfo[i].setNum(0);
    }
}

inline sNetworkExt::NET_STAT cGatherItemList::getStatus() {
    switch (mGatherType) {
    case GATHER_SET:
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->getStatus(179);
    case GATHER_DROP:
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->getStatus(191);
    case GATHER_PAWN_EXPEDITION:
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->getStatus(551);
    default:
        return sNetworkExt::NET_STAT_ERROR;
    }
}

inline void cGatherItemList::setItemUID(MtString uid) {
    mItemUID = uid;
}

inline cGatherItemList* cpOmGather::getGatherItemList() {
    return &mGatherItem;
}

inline u32 cpOmPawnDrop::getDropStatus() {
    return mpModel->mOmComp.mpOmControl->mLot.mListStat;
}

inline cGatherItemList* cpOmPawnDrop::getGatherItemList() {
    return &mGatherItem;
}

inline void* ItemGetInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::ItemGetInfo::DTI)->memAlloc(sz, align, ::ItemGetInfo::DTI.::MtDTI::getID());
}

inline void ItemGetInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::ItemGetInfo::DTI)->memFree(p_addr);
}

inline MtAllocator* cGatherItemList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGatherItemList::DTI);
}

inline void* cGatherItemList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGatherItemList::DTI)->memAlloc(sz, align, ::cGatherItemList::DTI.::MtDTI::getID());
}

inline MtAllocator* cpOmFell::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmFell::DTI);
}

inline void cpOmFell::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmFell::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmGather::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmGather::DTI);
}

inline void cpOmGather::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmGather::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmMine::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmMine::DTI);
}

inline void cpOmMine::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmMine::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmOnDesk::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmOnDesk::DTI);
}

inline void cpOmOnDesk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmOnDesk::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmPawnDrop::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmPawnDrop::DTI);
}

inline void cpOmPawnDrop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmPawnDrop::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmTreasureBox::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmTreasureBox::DTI);
}

inline void cpOmTreasureBox::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmTreasureBox::DTI)->memFree(p_addr);
}
