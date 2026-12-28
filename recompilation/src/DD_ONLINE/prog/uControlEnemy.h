#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "uControl.h"

// Forward declarations
class CDataNamedEnemyParamClient;
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtString;
class cpErosionEnemySmall;
class cpLayout;
class uCharacter;
class uDDOModel;

// Declarations
class uControlEnemy;

// Type aliases from DWARF
using CNamedEnemyParamClient = CDataNamedEnemyParamClient;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uControlEnemy : public uControl
{
    friend class cpErosionEnemySmall;
    friend class cpLayout;
    friend class uCharacter;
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
    uControlEnemy();
    virtual ~uControlEnemy();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
    virtual void updatePtr();  // vtable slot 17
    virtual void setup();  // vtable slot 6
    void setOwner(uDDOModel* pOwner);
    bool isHumanEnemy();
    bool isWeakEnemy();
    u32 getTargetType();
    void setTargetType(u32 type);
    bool isAreaBoss();
    void setAreaBoss(bool f);
    bool isBigUI() const;
    void setBigUI(bool f);
    bool isWaitting() const;
    void setWaitting(bool f);
    u32 getStartThinkTbl();
    void setStartThinkTbl(u32 ThinkTbl);
    s32 getLifeAreaGroup() const;
    void setLifeAreaGroup(s32 val);
    f32 getSetScale() const;
    void setSetScale(f32 scl);
    u32 getLv() const;
    void setLv(u32 lv);
    u32 getEmReactNo() const;
    void setEmReactNo(u32 no);
    void setIsDieStageBossDispOff();
    bool isDieStageBossDispOff();
    u32 getRaidBossID() const;
    void setRaidBossID(u32 id);
    bool isRaidBoss();
    u32 getErosionMode() const;
    void setErosionMode(u32 lv);
    bool isReturnPoint2nd() const;
    void setReturnPoint2nd(bool f);
    bool isKillOneself() const;
    void setKillOneself(bool f);
    virtual MT_CTSTR getName();  // vtable slot 14
    void setFsmPath(MT_CTSTR path);
    MT_CTSTR getFsmPath() const;
    bool isSetFsm() const;
    void setFsmEvent(bool f);
    bool isFsmEvent() const;
    const CNamedEnemyParamClient getNamedEnemyParam() const;
    void setNamedEnemyParam(const CNamedEnemyParamClient&);
protected:
    bool mIsBigUI;  // offset: 0x288
    bool mIsWaitting;  // offset: 0x289
    bool mIsFsmEvent;  // offset: 0x28a
    bool mIsAreaBoss;  // offset: 0x28b
    u32 mTargetType;  // offset: 0x28c
    u32 mThinkTbl_Select;  // offset: 0x290
    s32 mLifeAreaGroup;  // offset: 0x294
    f32 mSetScale;  // offset: 0x298
    u32 mLv;  // offset: 0x29c
    u32 mEmReactNo;  // offset: 0x2a0
    bool mIsDieStageBossDispOff;  // offset: 0x2a4
    u32 mRaidBossID;  // offset: 0x2a8
    u32 mErosionMode;  // offset: 0x2ac
    bool mReturnPoint2nd;  // offset: 0x2b0
    bool mKillOneself;  // offset: 0x2b1
    MtString mUnitName;  // offset: 0x2b8
    MtString mFsmPath;  // offset: 0x2c0
    CNamedEnemyParamClient mNamedEnemyParam;  // offset: 0x2c8
public:
    static MyDTI DTI;
};

inline void* uControlEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uControlEnemy::uControlEnemy() {
    this->mIsBigUI = false;
    this->mIsWaitting = false;
    this->mIsFsmEvent = false;
    this->mIsAreaBoss = false;
    this->mTargetType = 1;
    this->mThinkTbl_Select = 0;
    this->mLifeAreaGroup = -1;
    this->mSetScale = 1.0f;
    this->mLv = 1;
    this->mEmReactNo = 2;
    this->mIsDieStageBossDispOff = false;
    this->mReturnPoint2nd = false;
    this->mKillOneself = false;
    this->mRaidBossID = 0;
    this->mErosionMode = 0;
}

inline u32 uControlEnemy::getTargetType() {
    return this->mTargetType;
}

inline bool uControlEnemy::isAreaBoss() {
    return this->mIsAreaBoss;
}

inline bool uControlEnemy::isBigUI() const {
    return this->mIsBigUI;
}

inline u32 uControlEnemy::getStartThinkTbl() {
    return this->mThinkTbl_Select;
}

inline s32 uControlEnemy::getLifeAreaGroup() const {
    return this->mLifeAreaGroup;
}

inline f32 uControlEnemy::getSetScale() const {
    return this->mSetScale;
}

inline void uControlEnemy::setSetScale(f32 scl) {
    this->mSetScale = scl;
}

inline void uControlEnemy::setLv(u32 lv) {
    this->mLv = lv;
}

inline u32 uControlEnemy::getEmReactNo() const {
    return this->mEmReactNo;
}

inline u32 uControlEnemy::getRaidBossID() const {
    return this->mRaidBossID;
}

inline void uControlEnemy::setRaidBossID(u32 id) {
    this->mRaidBossID = id;
}

inline u32 uControlEnemy::getErosionMode() const {
    return this->mErosionMode;
}

inline bool uControlEnemy::isFsmEvent() const {
    return this->mIsFsmEvent;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MT_CTSTR uControlEnemy::getFsmPath() const {
    return mFsmPath.ptr();
}

inline u32 uControlEnemy::getLv() const {
    return mLv;
}

inline bool uControlEnemy::isReturnPoint2nd() const {
    return mReturnPoint2nd;
}

inline bool uControlEnemy::isSetFsm() const {
    return mFsmPath.length() != 0;
}

inline bool uControlEnemy::isWaitting() const {
    return mIsWaitting;
}

inline void uControlEnemy::setAreaBoss(bool f) {
    mIsAreaBoss = f;
}

inline void uControlEnemy::setBigUI(bool f) {
    mIsBigUI = f;
}

inline void uControlEnemy::setEmReactNo(u32 no) {
    mEmReactNo = no;
}

inline void uControlEnemy::setErosionMode(u32 lv) {
    mErosionMode = lv;
}

inline void uControlEnemy::setFsmEvent(bool f) {
    mIsFsmEvent = f;
}

inline void uControlEnemy::setFsmPath(MT_CTSTR path) {
    mFsmPath = path;
}

inline void uControlEnemy::setKillOneself(bool f) {
    mKillOneself = f;
}

inline void uControlEnemy::setLifeAreaGroup(s32 val) {
    mLifeAreaGroup = val;
}

inline void uControlEnemy::setReturnPoint2nd(bool f) {
    mReturnPoint2nd = f;
}

inline void uControlEnemy::setStartThinkTbl(u32 ThinkTbl) {
    mThinkTbl_Select = ThinkTbl;
}

inline void uControlEnemy::setTargetType(u32 type) {
    mTargetType = type;
}

inline void uControlEnemy::setWaitting(bool f) {
    mIsWaitting = f;
}

inline void* uControlEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uControlEnemy::DTI)->memAlloc(sz, align, ::uControlEnemy::DTI.::MtDTI::getID());
}

inline void uControlEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uControlEnemy::DTI)->memFree(p_addr);
}
