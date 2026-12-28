#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat2;
class MtProperty;
class MtPropertyList;
class MtRect;
class MtUI;
class MtVector3;
class rGUIMapSetting;

// Declarations
class cGUIFloorManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cGUIFloorManager : public MtObject
{
public:
    class MyDTI;
    class cParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cParam : public MtObject
    {
        friend class cGUIFloorManager;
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
        cParam();
        virtual ~cParam();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void setResource(rGUIMapSetting* pRes);
        rGUIMapSetting* getResource();
        void setFloorBaseIdOfs(s32 sFloorBaseIdOfs);
        s32 getFloorBaseIdOfs();
        void setFloorGroupNo(s32 id);
        s32 getFloorGroupNo();
    private:
        rGUIMapSetting* mpRes;  // offset: 0x8
        s32 mFloorBaseIdOfs;  // offset: 0x10
        s32 mFloorGroupNo;  // offset: 0x14
    public:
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
    cGUIFloorManager();
    virtual ~cGUIFloorManager();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setPartsIndex(u32 index);
    void release();
    void add(rGUIMapSetting* pRes, s32 gropuNo);
    void clear();
    bool isEnableFloor();
    rGUIMapSetting* getCurrentRes();
    s32 getFloorId();
    void setFloorId(s32 sFloorId);
    const MtFloat2& getCenter(u32 idx);
    u32 getTextureNumX(u32 idx);
    u32 getTextureNumY(u32 idx);
    f32 getFoundationScale(u32 idx);
    f32 getOffsetPosX(u32 idx);
    f32 getOffsetPosY(u32 idx);
    s32 getFloorBaseId(u32 idx, bool bOfs);
    u32 getFloorBaseSizeId(u32 idx);
    u32 getPartsLength();
    u32 getHouseTopNum(u32 idx);
    const MtRect& getMapSize(u32 idx);
    s32 getFloorGroupNo(u32 idx);
    s32 getHitPartsIdx();
    s32 getHitFloorGroupNo();
    virtual void update();  // vtable slot 6
    void execHitCheck();
    void execHitPartyCheck();
    void execHitNpcCheck();
    s32 getFloorIdFromPos(const MtVector3& vPos, u32& uHitPartsIdx, u32& uHitIdx, s32& uHitGroupNo, s32 sPartsIdx);
    void setFloorBaseIdOfs(u32 idx, s32 sFloorBaseIdOfs);
    bool isWarpDungeon();
private:
    rGUIMapSetting* getResPrivate(u32 idx);
private:
    MtTypedArray<cParam> mParamArray;  // offset: 0x8
    u32 mPartsIndex;  // offset: 0x28
    rGUIMapSetting* mpCurrentRes;  // offset: 0x30
    s32 mFloorId;  // offset: 0x38
    u32 mHitPartsIdx;  // offset: 0x3c
    u32 mHitIdx;  // offset: 0x40
    s32 mHitGroupNo;  // offset: 0x44
    bool mIsWarpDungeon;  // offset: 0x48
public:
    static MyDTI DTI;
    static const u32 BIT_SIZE = 256;
    static const s32 DISABLE_FLOOR;
    static const s32 DISABLE_GROUP;
    static const u32 DISABLE_FLOORIDX = 4294967295;
    static const u32 DISABLE_INDEX = 4294967295;
};

inline void* cGUIFloorManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cGUIFloorManager::cParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGUIFloorManager::cParam::cParam() {
    this->mpRes = nullptr;
    this->mFloorBaseIdOfs = 0;
    this->mFloorGroupNo = -1;
}

inline rGUIMapSetting* cGUIFloorManager::cParam::getResource() {
    return this->mpRes;
}

inline s32 cGUIFloorManager::cParam::getFloorGroupNo() {
    return this->mFloorGroupNo;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sPlayerManager.h"
#include "uPlayer.h"

inline void cGUIFloorManager::execHitCheck() {
    // unproven
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer == nullptr) {
        return;
    }
    MtVector3 vPosPlayer = pPlayer->getWorldPos();
    s32 sFloorId = getFloorIdFromPos(vPosPlayer, mHitPartsIdx, mHitIdx, mHitGroupNo, -1);
    if (sFloorId == DISABLE_FLOOR) {
        mpCurrentRes = nullptr;
        mFloorId = DISABLE_FLOOR;
        mPartsIndex = 0;
        mHitPartsIdx = DISABLE_INDEX;
        mHitIdx = DISABLE_INDEX;
    } else {
        if (mHitPartsIdx < mParamArray.length()) {
            mpCurrentRes = mParamArray[mHitPartsIdx]->getResource();
        }
        mFloorId = sFloorId;
        mPartsIndex = mHitPartsIdx;
    }
}

inline s32 cGUIFloorManager::getFloorId() {
    return mFloorId;
}

inline s32 cGUIFloorManager::getHitFloorGroupNo() {
    return mHitGroupNo;
}

inline u32 cGUIFloorManager::getPartsLength() {
    return mParamArray.length();
}

inline rGUIMapSetting* cGUIFloorManager::getResPrivate(u32 idx) {
    if (idx == DISABLE_FLOORIDX) {
        if (mParamArray.length() == 0) {
            return nullptr;
        }
        return mpCurrentRes;
    }
    if (idx >= mParamArray.length()) {
        return nullptr;
    }
    return mParamArray[idx] != nullptr ? mParamArray[idx]->getResource() : nullptr;
}

inline void cGUIFloorManager::setFloorId(s32 sFloorId) {
    mFloorId = sFloorId;
}

inline s32 cGUIFloorManager::cParam::getFloorBaseIdOfs() {
    return mFloorBaseIdOfs;
}

inline MtAllocator* cGUIFloorManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGUIFloorManager::DTI);
}

inline void cGUIFloorManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIFloorManager::DTI)->memFree(p_addr);
}

inline void* cGUIFloorManager::cParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIFloorManager::cParam::DTI)->memAlloc(sz, align, ::cGUIFloorManager::cParam::DTI.::MtDTI::getID());
}

inline void cGUIFloorManager::cParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIFloorManager::cParam::DTI)->memFree(p_addr);
}
