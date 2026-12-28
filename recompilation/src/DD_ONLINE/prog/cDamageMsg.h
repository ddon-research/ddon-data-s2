#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cHitInfoAfterLocal.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtVector3;
class cHitInfo;
class cHitInfoAfterCommon;
class cHitInfoAfterLocal;

// Declarations
class cDamageMsg;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;

class cDamageMsg : public MtObject
{
    friend class cHitInfoAfterCommon;
public:
    class MyDTI;
    struct GuardData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct GuardData
    {
    public:
        u64 mAttackerUID;  // offset: 0x0
        u64 mAttackParamUID;  // offset: 0x8
        u64 mDfdNodeUID;  // offset: 0x10
        MtVector3 mDamageDir;  // offset: 0x20
        u16 mAtkAdjustUniqueId;  // offset: 0x30
        bool mIsAttackerShl;  // offset: 0x32
        u32 mShlOwnerID;  // offset: 0x34
        bool mIsReceiveInfo;  // offset: 0x38
        u32 mAttackAttr;  // offset: 0x3c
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
    cDamageMsg();
    void copy(const cDamageMsg& msg);
    void makeInfoFromHitNode(const cHitInfo* pHitInfo);
    void setAttackerUID(u32 uID);
    u32 getAttackerUID() const;
    void setAttackParamUID(u64 uID);
    u64 getAttackParamUID() const;
    void setDfdNodeUID(u64 uID);
    u64 getDfdNodeUID() const;
    void setAtkAdjustUniqueId(u16 uID);
    u16 getAtkAdjustUniqueId() const;
    void setDamageDir(const MtVector3& damage_dir);
    const MtVector3& getDamageDir() const;
    void setIsAttackerShl(bool);
    bool isAttackerShl(bool) const;
    void setShlOwnerUID(u64 uID);
    u32 getShlOwnerUID() const;
    bool isReceiveInfo() const;
    void onReceiveFlag();
    u32 getAttackAttr() const;
    void setAttackAttr(u32 attr);
private:
    u64 getAttackerUIDPrivate() const;
    void setAttackerUIDPrivate(u64 NewValue);
    u64 getAttackParamUIDPrivate() const;
    void setAttackParamUIDPrivate(u64 NewValue);
    u64 getDfdNodeUIDPrivate() const;
    void setDfdNodeUIDPrivate(u64 NewValue);
    const MtVector3& getDamageDirPrivate() const;
    void setDamageDirPrivate(const MtVector3& NewValue);
    u16 getAtkAdjustUniqueIdPrivate() const;
    void setAtkAdjustUniqueIdPrivate(u16 NewValue);
    bool isAttackerShlPrivate() const;
    void setAttackerShlPrivate(bool NewValue);
    u32 getShlOwnerIDPrivate() const;
    void setShlOwnerIDPrivate(u32 NewValue);
    bool isReceiveInfoPrivate() const;
    void setReceiveInfoPrivate(bool NewValue);
    u32 getAttackAttrPrivate() const;
    void setAttackAttrPrivate(u32 NewValue);
private:
    GuardData mData;  // offset: 0x10
public:
    cHitInfoAfterLocal mLocalInfo;  // offset: 0x50
    static MyDTI DTI;
};

inline void* cDamageMsg::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cDamageMsg::setAttackerUID(u32 uID) {
    this->mData.mAttackerUID = uID;
}

inline void cDamageMsg::setAttackParamUID(u64 uID) {
    this->mData.mAttackParamUID = uID;
}

inline u64 cDamageMsg::getAttackParamUID() const {
    return this->mData.mAttackParamUID;
}

inline void cDamageMsg::setDfdNodeUID(u64 uID) {
    this->mData.mDfdNodeUID = uID;
}

inline void cDamageMsg::setAtkAdjustUniqueId(u16 uID) {
    this->mData.mAtkAdjustUniqueId = uID;
}

inline u32 cDamageMsg::getShlOwnerUID() const {
    return this->mData.mShlOwnerID;
}

inline bool cDamageMsg::isReceiveInfo() const {
    return this->mData.mIsReceiveInfo;
}

inline void cDamageMsg::setAttackAttr(u32 attr) {
    this->mData.mAttackAttr = attr;
}

inline void cDamageMsg::setAttackerUIDPrivate(u64 NewValue) {
    this->mData.mAttackerUID = NewValue;
}

inline u64 cDamageMsg::getAttackParamUIDPrivate() const {
    return this->mData.mAttackParamUID;
}

inline u32 cDamageMsg::getShlOwnerIDPrivate() const {
    return this->mData.mShlOwnerID;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtMemoryAllocator.h"

inline cDamageMsg::cDamageMsg() {
    setAttackerUIDPrivate(0u);
    setAttackParamUIDPrivate(0u);
    setDfdNodeUIDPrivate(0u);
    setAtkAdjustUniqueIdPrivate(0u);
    setDamageDirPrivate(MtVector3::Zero);
    setAttackerShlPrivate(false);
    setShlOwnerIDPrivate(0u);
    setReceiveInfoPrivate(false);
    setAttackAttrPrivate(0u);
}

inline void cDamageMsg::copy(const cDamageMsg& msg) {
    setAttackerUIDPrivate(msg.getAttackerUIDPrivate());
    setAttackParamUIDPrivate(msg.getAttackParamUIDPrivate());
    setDfdNodeUIDPrivate(msg.getDfdNodeUIDPrivate());
    setAtkAdjustUniqueIdPrivate(msg.getAtkAdjustUniqueIdPrivate());
    setDamageDirPrivate(msg.getDamageDirPrivate());
    setAttackerShlPrivate(msg.isAttackerShlPrivate());
    setShlOwnerIDPrivate(msg.getShlOwnerIDPrivate());
    setReceiveInfoPrivate(msg.isReceiveInfoPrivate());
    setAttackAttrPrivate(msg.getAttackAttrPrivate());
    mLocalInfo.copy(msg.mLocalInfo);
}

inline u16 cDamageMsg::getAtkAdjustUniqueId() const {
    // unproven
    return getAtkAdjustUniqueIdPrivate();
}

inline u16 cDamageMsg::getAtkAdjustUniqueIdPrivate() const {
    // unproven
    return mData.mAtkAdjustUniqueId;
}

inline u32 cDamageMsg::getAttackAttr() const {
    return getAttackAttrPrivate();
}

inline u32 cDamageMsg::getAttackAttrPrivate() const {
    return mData.mAttackAttr;
}

inline u32 cDamageMsg::getAttackerUID() const {
    return static_cast<u32>(getAttackerUIDPrivate());
}

inline u64 cDamageMsg::getAttackerUIDPrivate() const {
    return mData.mAttackerUID;
}

inline const MtVector3& cDamageMsg::getDamageDir() const {
    return getDamageDirPrivate();
}

inline const MtVector3& cDamageMsg::getDamageDirPrivate() const {
    // unproven
    return mData.mDamageDir;
}

inline u64 cDamageMsg::getDfdNodeUID() const {
    return getDfdNodeUIDPrivate();
}

inline u64 cDamageMsg::getDfdNodeUIDPrivate() const {
    return mData.mDfdNodeUID;
}

inline bool cDamageMsg::isAttackerShlPrivate() const {
    return mData.mIsAttackerShl;
}

inline bool cDamageMsg::isReceiveInfoPrivate() const {
    // unproven
    return mData.mIsReceiveInfo;
}

inline void cDamageMsg::onReceiveFlag() {
    setReceiveInfoPrivate(true);
}

inline void cDamageMsg::setAtkAdjustUniqueIdPrivate(u16 NewValue) {
    mData.mAtkAdjustUniqueId = NewValue;
}

inline void cDamageMsg::setAttackAttrPrivate(u32 NewValue) {
    mData.mAttackAttr = NewValue;
}

inline void cDamageMsg::setAttackParamUIDPrivate(u64 NewValue) {
    // unproven
    mData.mAttackParamUID = NewValue;
}

inline void cDamageMsg::setAttackerShlPrivate(bool NewValue) {
    mData.mIsAttackerShl = NewValue;
}

inline void cDamageMsg::setDamageDir(const MtVector3& damage_dir) {
    setDamageDirPrivate(damage_dir);
}

inline void cDamageMsg::setDamageDirPrivate(const MtVector3& NewValue) {
    mData.mDamageDir = NewValue;
}

inline void cDamageMsg::setDfdNodeUIDPrivate(u64 NewValue) {
    // unproven
    mData.mDfdNodeUID = NewValue;
}

inline void cDamageMsg::setReceiveInfoPrivate(bool NewValue) {
    mData.mIsReceiveInfo = NewValue;
}

inline void cDamageMsg::setShlOwnerIDPrivate(u32 NewValue) {
    mData.mShlOwnerID = NewValue;
}

inline void cDamageMsg::setShlOwnerUID(u64 uID) {
    setShlOwnerIDPrivate(static_cast<u32>(uID));
}

inline MtAllocator* cDamageMsg::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cDamageMsg::DTI);
}
