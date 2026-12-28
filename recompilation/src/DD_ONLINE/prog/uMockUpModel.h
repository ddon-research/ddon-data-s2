#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtSynchronize.h"
#include "cAction.h"
#include "cCharacterData.h"
#include "cEquipData.h"
#include "uDDOModel.h"

// Forward declarations
class MtAllocator;
class MtCriticalSection;
class MtDTI;
class MtObject;
class cArcLoaderBase;
class cCharacterData;
class cContextInstHm;
class cEquipData;
class cItemParam;
class cWeaponResTable;
class cpCharacterEdit;
class cpEquip;
class cpIKCtrl;
class cpJointEx2;
class cpMotionFilter;
class cpTinyChain;
namespace nCharacterData { struct stEquipData; }
class rCharacterEdit;
class rMotionParam;

// Declarations
class cMockActPauseStop;
class cMockActWait;
class uMockUpModel;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using TICKET = cArcLoaderBase*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using s8 = signed char;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cMockActPauseStop : public cAction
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
    cMockActPauseStop();
    virtual ~cMockActPauseStop() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cMockActWait : public cAction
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
    cMockActWait();
    virtual ~cMockActWait();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    bool mWaitMotionEnd;  // offset: 0x24
    static MyDTI DTI;
};

class uMockUpModel : public uDDOModel
{
    friend class cpCharacterEdit;
public:
    class MyDTI;
    struct stRequest;
    struct stItemData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stItemData
    {
    public:
        stItemData();
        stItemData(u32 id, s32 color, const cItemParam* pParam);
        stItemData(const uMockUpModel::stItemData& data);
        void init();
        void setData(u32 id, s32 color, const cItemParam* pParam);
        void copy(const uMockUpModel::stItemData& data);
        bool isDifference(const uMockUpModel::stItemData& comp) const;
        bool isInvalidUID() const;
        void clearUID();
    public:
        MT_CHAR mUID[64];  // offset: 0x0
        u32 mCraftElementItemNo[4];  // offset: 0x40
        u32 mId;  // offset: 0x50
        s32 mColor;  // offset: 0x54
        u8 mSex;  // offset: 0x58
    };
public:
    struct stRequest
    {
    public:
        TICKET mTicket;  // offset: 0x0
        uMockUpModel::stItemData mNowItem;  // offset: 0x8
        uMockUpModel::stItemData mLoadingItem;  // offset: 0x64
        uMockUpModel::stItemData mNextItem;  // offset: 0xc0
        bool mIsLoading;  // offset: 0x11c
        bool mIsOff;  // offset: 0x11d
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
    uMockUpModel();
    virtual ~uMockUpModel();
    virtual void createComponent();  // vtable slot 43
    virtual void setupComponentPtr();  // vtable slot 44
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void after();  // vtable slot 173
    void updateBody(bool SetInitAction);
    void updateBodyReq();
    void updateMotion();
    virtual void updateMatrix();  // vtable slot 71
    void updateArmIK();
    void setArmorVisible(bool visible);
    void initEquipData();
    void setEquipData(const cEquipData& equip_data);
    void setupEdit(rCharacterEdit* pRes);
    void setupEdit(cCharacterData::stCharacterEdit* pStCharacterEdit);
    void requestLoadEquip(u32 itemId, s32 color, const cItemParam* pItemParam);
    void requestLoadEquip(const stItemData& itemData);
    void requestLoadEquipCore(const stItemData& itemData);
    void removeEquip(u8 category);
    bool resetEquipReq(u8 category);
    bool isComplete();
    void setDisp(bool isDisp);
    void setMannequinEquip(u32 itemId, s32 color, cItemParam* pParam);
    void endManneuquinMode();
    void resetSimulation();
    void setMotionParam(rMotionParam* pMotParam);
    bool setEmotionList();
    void setAction(u32 ActNo, bool isInit);
    void setStopPauseAction(u32 motNo, f32 frame, f32 hokan);
    void reserveStartPause(u32 motNo, f32 frame, f32 hokan);
    f32 getMotionMaxFrame(u32 motNo) const;
    void setEquipFromEquipData(const cEquipData& equipData);
    void setEquipFromCharaData(cCharacterData& charaData);
    void setFingerMotion();
    void setGrassWind(bool isGrassWind);
    cpIKCtrl* getIKCtrlPtr() const;
private:
    void setEquip(const stItemData& itemData);
public:
    void changeWeapon(u32 index, cWeaponResTable* pWepResData, u32 wepCategory, u8 partsPatern, s8 colorPatern, u8 partsPatern2, s8 colorPatern2);
    void changeArmor(u32 index, cWeaponResTable* pWepResData, u8 partsPatern, s8 colorPatern);
    void changeLantan(cWeaponResTable* pWepResData, u8 partsPatern, s8 colorPatern);
    void changeEquipFromContext(const cContextInstHm* pContext, u32 option);
    void changeEquipFromCharaData(const nCharacterData::stEquipData& charaData, u32 option);
    void changeEquipFromEquipData(const cEquipData& equipData, u32 option);
    void removeEquipAll();
    void resetEquipReqAll();
    void updateEquipLoad();
public:
    cpCharacterEdit* mpCharacterEdit;  // offset: 0x2470
    cpTinyChain* mpTinyChain;  // offset: 0x2478
    cpMotionFilter* mpMotionFilter;  // offset: 0x2480
    cpJointEx2* mpJointEx2;  // offset: 0x2488
    cpEquip* mpEquip;  // offset: 0x2490
    rMotionParam* mpMotionParam;  // offset: 0x2498
private:
    stRequest mReq[15];  // offset: 0x24a0
    cEquipData mEquipData;  // offset: 0x3580
    bool mIsMannequinMode;  // offset: 0x47e8
    rCharacterEdit* mpResource;  // offset: 0x47f0
    u32 mSex;  // offset: 0x47f8
    bool mSetInitAction;  // offset: 0x47fc
    bool mIsGrassWind;  // offset: 0x47fd
    bool mSimResetReq;  // offset: 0x47fe
    bool mUpdateBodyReq;  // offset: 0x47ff
    cpIKCtrl* mpIKCtrl;  // offset: 0x4800
    bool mIsStartPause;  // offset: 0x4808
    u32 mStartPauseMotNo;  // offset: 0x480c
    f32 mStartPauseMotFrame;  // offset: 0x4810
    f32 mStartPauseMotHokan;  // offset: 0x4814
    u32 mFrameCount;  // offset: 0x4818
    MtCriticalSection mCS;  // offset: 0x4820
public:
    static MyDTI DTI;
};

inline void* cMockActPauseStop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cMockActPauseStop::cMockActPauseStop() {
}

inline void* cMockActWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cMockActWait::cMockActWait() {
    this->mWaitMotionEnd = false;
}

inline void* uMockUpModel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uMockUpModel::updateBodyReq() {
    this->mUpdateBodyReq = true;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

#include <stdio.h>
#include <string.h>
inline MtAllocator* uMockUpModel::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uMockUpModel::DTI);
}

inline void* uMockUpModel::operator new(size_t sz, u32 align) {
    return uMockUpModel::getAllocator()->memAlloc(sz, align, uMockUpModel::DTI.getID());
}

inline void uMockUpModel::stItemData::copy(const uMockUpModel::stItemData& data) {
    init();
    mId = data.mId;
    mColor = data.mColor;
    mSex = data.mSex;
    memcpy(mUID, data.mUID, sizeof(mUID));
    for (u32 i = 0; i < 4; ++i) {
        mCraftElementItemNo[i] = data.mCraftElementItemNo[i];
    }
}

inline void uMockUpModel::stItemData::init() {
    memset(this->mUID, 0, sizeof(this->mUID));
    memset(this->mCraftElementItemNo, 0, sizeof(this->mCraftElementItemNo));
    this->mId = 0;
    this->mColor = -1;
    this->mSex = 255;
}

inline bool uMockUpModel::stItemData::isDifference(const uMockUpModel::stItemData& comp) const {
    if (mId != comp.mId || mColor != comp.mColor || mSex != comp.mSex) {
        return true;
    }
    if (isInvalidUID() != comp.isInvalidUID()) {
        return true;
    }
    for (u32 i = 0; i < 4; ++i) {
        if (mCraftElementItemNo[i] != comp.mCraftElementItemNo[i]) {
            return true;
        }
    }
    return false;
}

inline bool uMockUpModel::stItemData::isInvalidUID() const {
    return mUID[0] == '\0';
}

inline void uMockUpModel::stItemData::setData(u32 id, s32 color, const cItemParam* pParam) {
    this->init();
    this->mId = id;
    this->mColor = color;
    if (pParam != nullptr) {
        snprintf(this->mUID, 64, "%s", pParam->getUID());
        for (u32 i = 0; i < 4u; i++) {
            this->mCraftElementItemNo[i] = pParam->getCraftParam()->getElementItemNo(i);
        }
    }
}

inline uMockUpModel::stItemData::stItemData() {
    init();
}

inline uMockUpModel::stItemData::stItemData(u32 id, s32 color, const cItemParam* pParam) {
    this->setData(id, color, pParam);
}

inline uMockUpModel::stItemData::stItemData(const uMockUpModel::stItemData& data) {
    copy(data);
}

inline void* cMockActPauseStop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cMockActPauseStop::DTI)->memAlloc(sz, align, ::cMockActPauseStop::DTI.::MtDTI::getID());
}

inline void cMockActPauseStop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cMockActPauseStop::DTI)->memFree(p_addr);
}

inline void* cMockActWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cMockActWait::DTI)->memAlloc(sz, align, ::cMockActWait::DTI.::MtDTI::getID());
}

inline void cMockActWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cMockActWait::DTI)->memFree(p_addr);
}

inline void uMockUpModel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMockUpModel::DTI)->memFree(p_addr);
}

inline void uMockUpModel::initEquipData() {
    this->mEquipData.::cEquipData::init();
}

inline void uMockUpModel::setEquipData(const cEquipData& equip_data) {
    this->mEquipData = equip_data;
}
