#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cpOmComponent.h"
#include "cpOmGather.h"
#include "../../generated/shared/nDDOModel.h"

// Forward declarations
class CDataGatheringItemElement;
class MtAllocator;
class MtDTI;
class MtObject;
class cGatherItemList;
class uDDOModel;
class uGUIPick01;

// Declarations
class cpOmDropItem;

// Type aliases from DWARF
using GatheringItemElementVec = MtTypedArray<CDataGatheringItemElement>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpOmDropItem : public cpOmBase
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
    cpOmDropItem();
    virtual ~cpOmDropItem();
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
    u32 getDropStatus();
    void setDropStatus(u32 status);
protected:
    u32 mRno;  // offset: 0xf0
    cGatherItemList mGatherItem;  // offset: 0xf8
    s32 mDropGroupId;  // offset: 0x210
    s32 mDropLayerNo;  // offset: 0x214
    s32 mDropPosId;  // offset: 0x218
    f32 mGroundChkTimer;  // offset: 0x21c
    uGUIPick01* mpGUIPick;  // offset: 0x220
public:
    static MyDTI DTI;
};

inline void* cpOmDropItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sSetManager.h"

inline u32 cpOmDropItem::getDropStatus() {
    if (mpModel != nullptr) {
        return mpModel->mOmComp.mpOmControl->mLot.mListStat;
    }
    return 0;
}

inline cGatherItemList* cpOmDropItem::getGatherItemList() {
    return &mGatherItem;
}

inline void cpOmDropItem::setDropStatus(u32 status) {
    if (mpModel != nullptr) {
        mpModel->mOmComp.mpOmControl->mLot.mListStat = status;
    }
    sSetManager::getInstance()->setDropItemStatus(mDropGroupId, mDropPosId, status);
}

inline void cpOmDropItem::setItemGetList(const GatheringItemElementVec& list) {
    mGatherItem.setItemGetList(list);
}

inline MtAllocator* cpOmDropItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmDropItem::DTI);
}

inline void cpOmDropItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmDropItem::DTI)->memFree(p_addr);
}
