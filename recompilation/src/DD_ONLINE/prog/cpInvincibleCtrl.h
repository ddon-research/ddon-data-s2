#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "nObjCollision.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cHitInfoAfter;
class cpObjCollisionBase;
class uDDOModel;

// Declarations
class cpInvincibleCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpInvincibleCtrl : public cpComponent
{
public:
    enum DAMAGE_ATTR
    {
        DAMAGE_ATTR_NO_DAMAGE = 1,
        DAMAGE_ATTR_NO_DEATH = 2,
        DAMAGE_ATTR_NO_HP_INV = 4,
        DAMAGE_ATTR_NO_REGION_BREAK = 8,
        DAMAGE_ATTR_NO_HEAL = 16,
        DAMAGE_ATTR_NO_BLOW_INV = 32,
        DAMAGE_ATTR_NO_SHRINK_INV = 64,
        DAMAGE_ATTR_NO_DOWN_INV = 128,
        DAMAGE_ATTR_NO_SHAKE_INV = 256,
        DAMAGE_ATTR_NO_BLOW_REACT = 512,
        DAMAGE_ATTR_NO_SHRINK_REACT = 1024,
        DAMAGE_ATTR_NO_DOWN_REACT = 2048,
        DAMAGE_ATTR_NO_SHAKE_REACT = 4096,
        DAMAGE_ATTR_NO_OCD_INIT = 8192,
        DAMAGE_ATTR_NO_OCD_INIT_BAD = 16384,
        DAMAGE_ATTR_NO_OCD_INV = 32768,
        DAMAGE_ATTR_NO_OCD_EFFECT = 65536,
        DAMAGE_ATTR_OCD_TIMER_STOP = 131072,
        DAMAGE_ATTR_NO_OCD_ENDU_CURE = 262144,
        DAMAGE_ATTR_CURE_BAD_STATUS = 524288,
        DAMAGE_ATTR_NO_HIT_SE_EFF = 1048576,
        DAMAGE_ATTR_NO_HIT_STOP = 2097152,
        DAMAGE_ATTR_NO_DAMAGE_GUI = 4194304,
        DAMAGE_ATTR_NO_STORM_QUAKE = 8388608,
        DAMAGE_ATTR_NO_SHAKE = 16777216,
        DAMAGE_ATTR_NO_SHRINK_REACT_AIR = 33554432,
        DAMAGE_ATTR_NO_CATCH = 67108864,
        DAMAGE_ATTR_DAMAGE_INV_DAMAGE_UI = 134217728,
    };
public:
    class MyDTI;
    class cInvInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cInvInfo : public MtObject
    {
        friend class cpInvincibleCtrl;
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
        cInvInfo();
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
        void setAttr(u32 attr);
        u32 getAttr() const;
        u32 getAttrCheatCheack() const;
        void setPriority(u32 attr);
        u32 getPriority() const;
        u32 getPriorityCheatCheack() const;
    private:
        void setAttrCheatCheack(u32 attr);
        void setPriorityCheatCheack(u32 attr);
        u32 getAttrPrivate() const;
        void setAttrPrivate(u32 NewValue);
        u32 getAttrCheatCheackPrivate() const;
        void setAttrCheatCheackPrivate(u32 NewValue);
        u32 getPriorityPrivate() const;
        void setPriorityPrivate(u32 NewValue);
        u32 getPriorityCheatCheackPrivate() const;
        void setPriorityCheatCheackPrivate(u32 NewValue);
    private:
        u32 mAttr;  // offset: 0x8
        u32 mAttrCheatCheack;  // offset: 0xc
        u32 mPriority;  // offset: 0x10
        u32 mPriorityCheatCheack;  // offset: 0x14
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
    cpInvincibleCtrl();
    virtual ~cpInvincibleCtrl();
    virtual void setup();  // vtable slot 6
    void callbackMoveBegion();
    void before();
    void update();
    virtual void updatePtr();  // vtable slot 9
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    void clear();
    void setInvType(nObjCollision::UNIT_INV_TYPE type);
    void addInvType(nObjCollision::UNIT_INV_TYPE type);
    void removeInvType(nObjCollision::UNIT_INV_TYPE type);
    bool isInvTypeActive(nObjCollision::UNIT_INV_TYPE type) const;
    bool isDamageAttrActive(u32 attr) const;
    bool isDamageAttrOff(u32 attr) const;
    bool isDamageAttrOldActive(u32 attr) const;
    bool isDamageAttrOldOff(u32 attr) const;
    bool isDamageAttrActive_Through(nObjCollision::DAMAGE_ATTR_ENUM attrEnum, nObjCollision::UNIT_INV_THROUGH_TYPE type) const;
    bool isDamageAttrOldActive_Through(nObjCollision::DAMAGE_ATTR_ENUM attrEnum, nObjCollision::UNIT_INV_THROUGH_TYPE type) const;
    bool isInvThrough(nObjCollision::UNIT_INV_THROUGH_TYPE type, u32 attr) const;
    void callbackDamageAfter_calcEnd(cHitInfoAfter* pHitInfo);
private:
    cpObjCollisionBase* findCpObjCollision() const;
    void defineInvincible();
    u32 getInvTypeFlagPrivate() const;
    void setInvTypeFlagPrivate(u32 NewValue);
    u32 getInvTypeFlagOldPrivate() const;
    void setInvTypeFlagOldPrivate(u32 NewValue);
    u32 getInvTypeFlagCheatCheckPrivate() const;
    void setInvTypeFlagCheatCheckPrivate(u32 NewValue);
    u32 getInvTypeFlagOldCheatCheckPrivate() const;
    void setInvTypeFlagOldCheatCheckPrivate(u32 NewValue);
    void setInvFlag(u32 invFlag);
    u32 getInvFlag() const;
    void setInvFlagOld(u32 invFlag);
    u32 getInvFlagOld() const;
    void clearInvFlag();
    void checkCheatInvicible();
    void checkCheatInvTypeFlag(const u32 flag, const u32 checkWork);
    void checkCheatDamageAttr(const u32 attr, const u32 checkWork);
    void checkCheatDamageAttrDefine();
    void setInvFlagCheatCheck(u32 invFlag);
    u32 getInvFlagCheatCheck() const;
    void setInvFlagOldCheatCheck(u32 invFlag);
    u32 getInvFlagOldCheatCheck() const;
    u32 getDamageAttrPrivate() const;
    void setDamageAttrPrivate(u32 NewValue);
    u32 getDamageAttrOldPrivate() const;
    void setDamageAttrOldPrivate(u32 NewValue);
    u32 getDamageAttrCheatCheckPrivate() const;
    void setDamageAttrCheatCheckPrivate(u32 NewValue);
    u32 getDamageAttrOldCheatCheckPrivate() const;
    void setDamageAttrOldCheatCheckPrivate(u32 NewValue);
    void updateDamageAttr();
    void clearDamageAttr();
    void updateOtherAttr();
    void setDamageAttr(u32 attr);
    u32 getDamageAttr() const;
    void setDamageAttrOld(u32 attr);
    u32 getDamageAttrOld() const;
    void setDamageAttrCheatCheck(u32 invFlag);
    u32 getDamageAttrCheatCheck() const;
    void setDamageAttrOldCheatCheck(u32 invFlag);
    u32 getDamageAttrOldCheatCheck() const;
    void defineInvincibleThrough();
private:
    uDDOModel* mpModel;  // offset: 0x50
    cInvInfo mInvInfo[24];  // offset: 0x58
    u32 mInvTypeFlag;  // offset: 0x298
    u32 mInvTypeFlagOld;  // offset: 0x29c
    u32 mInvTypeFlagCheatCheak;  // offset: 0x2a0
    u32 mInvTypeFlagOldCheatCheak;  // offset: 0x2a4
    u32 mDamageAttr;  // offset: 0x2a8
    u32 mDamageAttrOld;  // offset: 0x2ac
    u32 mDamageAttrCheatCheck;  // offset: 0x2b0
    u32 mDamageAttrOldCheatCheck;  // offset: 0x2b4
    u32 mDamageAttrPriority[28];  // offset: 0x2b8
    u32 mDamageAttrPriorityOld[28];  // offset: 0x328
    cInvInfo mInvThroughInfo[3];  // offset: 0x398
public:
    static MyDTI DTI;
};

inline void* cpInvincibleCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cpInvincibleCtrl::getInvTypeFlagPrivate() const {
    return this->mInvTypeFlag;
}

inline void cpInvincibleCtrl::setInvTypeFlagPrivate(u32 NewValue) {
    this->mInvTypeFlag = NewValue;
}

inline void cpInvincibleCtrl::setInvTypeFlagOldPrivate(u32 NewValue) {
    this->mInvTypeFlagOld = NewValue;
}

inline void cpInvincibleCtrl::setInvTypeFlagCheatCheckPrivate(u32 NewValue) {
    this->mInvTypeFlagCheatCheak = NewValue;
}

inline void cpInvincibleCtrl::setInvTypeFlagOldCheatCheckPrivate(u32 NewValue) {
    this->mInvTypeFlagOldCheatCheak = NewValue;
}

inline void cpInvincibleCtrl::setInvFlagOld(u32 invFlag) {
    this->mInvTypeFlagOld = invFlag;
    this->mInvTypeFlagOldCheatCheak = ~invFlag;
}

inline void cpInvincibleCtrl::setInvFlagOldCheatCheck(u32 invFlag) {
    this->mInvTypeFlagOldCheatCheak = ~invFlag;
}

inline u32 cpInvincibleCtrl::getDamageAttrPrivate() const {
    return this->mDamageAttr;
}

inline void cpInvincibleCtrl::setDamageAttrPrivate(u32 NewValue) {
    this->mDamageAttr = NewValue;
}

inline void cpInvincibleCtrl::setDamageAttrOldPrivate(u32 NewValue) {
    this->mDamageAttrOld = NewValue;
}

inline void cpInvincibleCtrl::setDamageAttrCheatCheckPrivate(u32 NewValue) {
    this->mDamageAttrCheatCheck = NewValue;
}

inline void cpInvincibleCtrl::setDamageAttrOldCheatCheckPrivate(u32 NewValue) {
    this->mDamageAttrOldCheatCheck = NewValue;
}

inline void cpInvincibleCtrl::setDamageAttrOld(u32 attr) {
    this->mDamageAttrOld = attr;
    this->mDamageAttrOldCheatCheck = ~attr;
}

inline void cpInvincibleCtrl::setDamageAttrOldCheatCheck(u32 invFlag) {
    this->mDamageAttrOldCheatCheck = ~invFlag;
}

inline void cpInvincibleCtrl::defineInvincibleThrough() {
    this->mInvThroughInfo[1].mAttr = 0xFFFFFEC;
    this->mInvThroughInfo[1].mAttrCheatCheack = 0xF0000013;
    this->mInvThroughInfo[1].mPriority = 75;
    this->mInvThroughInfo[1].mPriorityCheatCheack = 0xFFFFFFB4;
    this->mInvThroughInfo[2].mAttr = 0x8001E00;
    this->mInvThroughInfo[2].mAttrCheatCheack = 0xF7FFE1FF;
    this->mInvThroughInfo[2].mPriority = 150;
    this->mInvThroughInfo[2].mPriorityCheatCheack = 0xFFFFFF69;
}

inline cpInvincibleCtrl::cInvInfo::cInvInfo() {
    this->mAttr = 0;
    this->mAttrCheatCheack = 0xFFFFFFFF;
    this->mPriority = 0;
    this->mPriorityCheatCheack = 0xFFFFFFFF;
}

inline void* cpInvincibleCtrl::cInvInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cpInvincibleCtrl::cInvInfo::getPriority() const {
    return this->mPriority;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpObjCollision.h"
#include "sObjCollision.h"
#include "uDDOModel.h"

inline void cpInvincibleCtrl::checkCheatDamageAttr(const u32 attr, const u32 checkWork) {
    if (mpModel == nullptr || !mpModel->isMaster()) {
        return;
    }
    if (attr == checkWork) {
        return;
    }
    for (u32 invIndex = 1; invIndex < 24; invIndex++) {
        const u32 invFlag = attr & (1 << invIndex);
        const u32 workFlag = checkWork & (1 << invIndex);
        if (invFlag == workFlag) {
            continue;
        }
        if (mpModel->isHuman() || mpModel->isPawn() || mpModel->isNpc()) {
            if (invFlag == 0) {
                sObjCollision* pCollision = sObjCollision::getInstance();
                pCollision->setCntCheatInvFlag_Other(pCollision->getCntCheatInvFlag_Other() + 1);
            } else {
                sObjCollision* pCollision = sObjCollision::getInstance();
                pCollision->setCntCheatInvFlag_PL(pCollision->getCntCheatInvFlag_PL() + 1);
            }
        } else {
            if (invFlag == 0) {
                sObjCollision* pCollision = sObjCollision::getInstance();
                pCollision->setCntCheatInvFlag_EM(pCollision->getCntCheatInvFlag_EM() + 1);
            } else {
                sObjCollision* pCollision = sObjCollision::getInstance();
                pCollision->setCntCheatInvFlag_Other(pCollision->getCntCheatInvFlag_Other() + 1);
            }
        }
    }
}

inline void cpInvincibleCtrl::checkCheatDamageAttrDefine() {
    for (u32 i = 1; i < 24; i++) {
        checkCheatDamageAttr(mInvInfo[i].getAttr(), mInvInfo[i].getAttrCheatCheack());
    }
}

inline void cpInvincibleCtrl::checkCheatInvTypeFlag(const u32 flag, const u32 checkWork) {
    if (mpModel == nullptr || !mpModel->isMaster()) {
        return;
    }
    if (flag == checkWork) {
        return;
    }
    for (u32 invIndex = 1; invIndex < 24; invIndex++) {
        const u32 invFlag = flag & (1 << invIndex);
        const u32 workFlag = checkWork & (1 << invIndex);
        if (invFlag == workFlag) {
            continue;
        }
        if (mpModel->isHuman() || mpModel->isPawn() || mpModel->isNpc()) {
            if (invFlag == 0) {
                sObjCollision* pCollision = sObjCollision::getInstance();
                pCollision->setCntCheatInvFlag_Other(pCollision->getCntCheatInvFlag_Other() + 1);
            } else if (invIndex == 13) {
                sObjCollision* pCollision = sObjCollision::getInstance();
                pCollision->setCntCheatInvFlagGold_PL(pCollision->getCntCheatInvFlagGold_PL() + 1);
            } else {
                sObjCollision* pCollision = sObjCollision::getInstance();
                pCollision->setCntCheatInvFlag_PL(pCollision->getCntCheatInvFlag_PL() + 1);
            }
        } else {
            if (invFlag == 0) {
                sObjCollision* pCollision = sObjCollision::getInstance();
                pCollision->setCntCheatInvFlag_EM(pCollision->getCntCheatInvFlag_EM() + 1);
            } else {
                sObjCollision* pCollision = sObjCollision::getInstance();
                pCollision->setCntCheatInvFlag_Other(pCollision->getCntCheatInvFlag_Other() + 1);
            }
        }
    }
}

inline void cpInvincibleCtrl::clearDamageAttr() {
    setDamageAttrOld(getDamageAttr());
    for (u32 i = 0; i < nObjCollision::DAMAGE_NO_NUM; i++) {
        mDamageAttrPriorityOld[i] = mDamageAttrPriority[i];
        mDamageAttrPriority[i] = 0;
    }
    setDamageAttr(0);
}

inline void cpInvincibleCtrl::clearInvFlag() {
    setInvFlagOld(getInvFlag());
    u32 clearFlag = 0;
    setInvFlag(clearFlag);
}

inline cpObjCollisionBase* cpInvincibleCtrl::findCpObjCollision() const {
    if (mpModel == nullptr) {
        return nullptr;
    }
    cpObjCollisionBase* ptr = mpModel->getObjCollisionPtr();
    return ptr;
}

inline u32 cpInvincibleCtrl::getDamageAttr() const {
    return getDamageAttrPrivate();
}

inline u32 cpInvincibleCtrl::getDamageAttrCheatCheck() const {
    u32 invFlag = getDamageAttrCheatCheckPrivate();
    return ~invFlag;
}

inline u32 cpInvincibleCtrl::getDamageAttrCheatCheckPrivate() const {
    return mDamageAttrCheatCheck;
}

inline u32 cpInvincibleCtrl::getDamageAttrOld() const {
    return getDamageAttrOldPrivate();
}

inline u32 cpInvincibleCtrl::getDamageAttrOldCheatCheck() const {
    u32 invFlag = getDamageAttrOldCheatCheckPrivate();
    return ~invFlag;
}

inline u32 cpInvincibleCtrl::getDamageAttrOldCheatCheckPrivate() const {
    return mDamageAttrOldCheatCheck;
}

inline u32 cpInvincibleCtrl::getDamageAttrOldPrivate() const {
    return mDamageAttrOld;
}

inline u32 cpInvincibleCtrl::getInvFlag() const {
    return getInvTypeFlagPrivate();
}

inline u32 cpInvincibleCtrl::getInvFlagCheatCheck() const {
    u32 invFlag = getInvTypeFlagCheatCheckPrivate();
    return ~invFlag;
}

inline u32 cpInvincibleCtrl::getInvFlagOld() const {
    return getInvTypeFlagOldPrivate();
}

inline u32 cpInvincibleCtrl::getInvFlagOldCheatCheck() const {
    u32 invFlag = getInvTypeFlagOldCheatCheckPrivate();
    return ~invFlag;
}

inline u32 cpInvincibleCtrl::getInvTypeFlagCheatCheckPrivate() const {
    return mInvTypeFlagCheatCheak;
}

inline u32 cpInvincibleCtrl::getInvTypeFlagOldCheatCheckPrivate() const {
    return mInvTypeFlagOldCheatCheak;
}

inline u32 cpInvincibleCtrl::getInvTypeFlagOldPrivate() const {
    return mInvTypeFlagOld;
}

inline void cpInvincibleCtrl::setDamageAttr(u32 attr) {
    setDamageAttrPrivate(attr);
    setDamageAttrCheatCheck(attr);
    updateOtherAttr();
}

inline void cpInvincibleCtrl::setDamageAttrCheatCheck(u32 invFlag) {
    setDamageAttrCheatCheckPrivate(~invFlag);
}

inline void cpInvincibleCtrl::setInvFlag(u32 invFlag) {
    setInvTypeFlagPrivate(invFlag);
    setInvFlagCheatCheck(invFlag);
    updateDamageAttr();
}

inline void cpInvincibleCtrl::setInvFlagCheatCheck(u32 invFlag) {
    setInvTypeFlagCheatCheckPrivate(~invFlag);
}

inline void cpInvincibleCtrl::updateDamageAttr() {
    u32 tempDamageAttr = 0;
    for (u32 i = 1; i < nObjCollision::INV_TYPE_NUM; i++) {
        if (isInvTypeActive(static_cast<nObjCollision::UNIT_INV_TYPE>(i))) {
            tempDamageAttr |= mInvInfo[i].getAttr();
            for (u32 j = 0; j < nObjCollision::DAMAGE_NO_NUM; j++) {
                if (mInvInfo[i].getAttr() & (1 << j)) {
                    if (mDamageAttrPriority[j] < mInvInfo[i].getPriority()) {
                        mDamageAttrPriority[j] = mInvInfo[i].getPriority();
                    }
                }
            }
        }
    }
    setDamageAttr(tempDamageAttr);
}

inline void cpInvincibleCtrl::updateOtherAttr() {
    cpObjCollisionBase* pCpCol = findCpObjCollision();
    if (pCpCol == nullptr) {
        return;
    }
    if (isDamageAttrActive(DAMAGE_ATTR_NO_DAMAGE)) {
        pCpCol->addFlag(2);
    } else {
        pCpCol->removeFlag(2);
    }
    if (isDamageAttrActive(DAMAGE_ATTR_NO_HEAL)) {
        pCpCol->addFlag(4);
    } else {
        pCpCol->removeFlag(4);
    }
}

inline u32 cpInvincibleCtrl::cInvInfo::getAttr() const {
    return getAttrPrivate();
}

inline u32 cpInvincibleCtrl::cInvInfo::getAttrCheatCheack() const {
    u32 attr = getAttrCheatCheackPrivate();
    return ~attr;
}

inline u32 cpInvincibleCtrl::cInvInfo::getAttrCheatCheackPrivate() const {
    return mAttrCheatCheack;
}

inline u32 cpInvincibleCtrl::cInvInfo::getAttrPrivate() const {
    return mAttr;
}

inline u32 cpInvincibleCtrl::cInvInfo::getPriorityPrivate() const {
    // unproven
    return mPriority;
}

inline MtAllocator* cpInvincibleCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpInvincibleCtrl::DTI);
}

inline void cpInvincibleCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpInvincibleCtrl::DTI)->memFree(p_addr);
}

inline void* cpInvincibleCtrl::cInvInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpInvincibleCtrl::cInvInfo::DTI)->memAlloc(sz, align, ::cpInvincibleCtrl::cInvInfo::DTI.::MtDTI::getID());
}

inline void cpInvincibleCtrl::cInvInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpInvincibleCtrl::cInvInfo::DTI)->memFree(p_addr);
}
