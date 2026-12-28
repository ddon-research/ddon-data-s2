#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "cpComponent.h"
#include "../../generated/shared/nCatch.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cAttackParam;
class cCatchInfoParam;
class cCaughtInfoParam;
class cHitInfo;
class cHmActBringOMLoop;
class cHmActBringOMSuccess;
class cHumanActGraspedLoop;
class cStateActCaught;
class cStateActClutch;
class rCatchInfoParam;
class rCaughtInfoParam;
class uDDOModel;
class uOmModel;

// Declarations
class cCatchInfo;
class cCaughtInfo;
class cpCatchCtrl;
struct stCatchParam;
struct stCaughtParam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cCatchInfo : public MtObject
{
    friend class cpCatchCtrl;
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
    cCatchInfo();
    cCatchInfo(u8 type, u32 uid);
    virtual ~cCatchInfo();
    void reset();
    u8 getCatchType();
    void setCatchType(u8 type);
    u32 getCatchUid();
    void setCatchUid(u32 uid);
    u8 getCatchJointNo();
    void setCatchJointNo(u8 no);
    u8 getReleaseType();
    void setReleaseType(nCatch::RELEASE_TYPE type);
    MtVector3 getCatchHitPos();
    void setCatchHitPos(const MtVector3& vec);
private:
    u8 mCatchType;  // offset: 0x8
    u8 mJointNo;  // offset: 0x9
    u8 mReleaseType;  // offset: 0xa
    u32 mCatchUid;  // offset: 0xc
    MtVector3 mHitPos;  // offset: 0x10
public:
    static MyDTI DTI;
};

class cCaughtInfo : public MtObject
{
    friend class cpCatchCtrl;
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
    cCaughtInfo();
    cCaughtInfo(u8 type, u32 uid);
    virtual ~cCaughtInfo();
    void reset();
    u8 getCatchType();
    void setCatchType(u8 type);
    u32 getCatchUid();
    void setCatchUid(u32 uid);
    u8 getCatchJointNo();
    void setCatchJointNo(u8 no);
    u8 getEscapeType();
    void setEscapeType(nCatch::ESCAPE_TYPE type);
    MtVector3 getCatchHitPos();
    void setCatchHitPos(const MtVector3&);
private:
    u8 mCatchType;  // offset: 0x8
    u8 mJointNo;  // offset: 0x9
    u8 mEscapeType;  // offset: 0xa
    u32 mCatchUid;  // offset: 0xc
    MtVector3 mHitPos;  // offset: 0x10
public:
    static MyDTI DTI;
};

class cpCatchCtrl : public cpComponent
{
    friend class cHmActBringOMLoop;
    friend class cHmActBringOMSuccess;
    friend class cHumanActGraspedLoop;
    friend class cStateActCaught;
    friend class cStateActClutch;
    friend class uDDOModel;
    friend class uOmModel;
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
    cpCatchCtrl();
    virtual ~cpCatchCtrl();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    void setResource(rCatchInfoParam* pRes);
    void setResource(rCaughtInfoParam* pRes);
    virtual void setup();  // vtable slot 6
    virtual void updatePtr();  // vtable slot 9
    void setupContextCatchCtrl(bool recvFlag);
    void callbackCatchHit(cHitInfo* pHitInfo);
    bool isCatch(u8 catchType);
    f32 getCatchLoopTimer();
    nCatch::BEARDOWN_EFFECTIVE getBeardownEffective();
    bool isBeardownEffective();
    void setBeardownEffectiveTimer();
    void updateBeardownEffectiveTimer();
    u32 getLeverGachaPoint();
    bool isLeverGachaSuccess();
    void setLeverGachaPoint();
    void updateLeverGacha();
    bool checkCatch(u8 catchType, u32 uniqId);
    void setCatch(u8 catchType, u32 uniqId);
    void setFailed();
    u32 getActNoRelease();
    bool checkCancel();
    void setCancel();
    void forceCancel();
    bool checkClutched(u8 catchType, uDDOModel& Catcher, MtVector3& hitPos);
    void setClutched(u8 catchType, u32 uniqId, u8 jointNo);
    bool checkCaught();
    void setCaught();
    bool checkEscape();
    void setEscape();
    void forceEscape();
    void disconnectEscape();
    void setDispCheck();
    void setConstrain();
    void releaseConstrain();
    void throwOm();
    void putOm();
    void setThrowOm();
    void setPutOm();
    u32 callbackGetCatchAction();
    void cancelCatchActionReq();
    void cancelCaughtActionReq();
private:
    cCatchInfo& getCatchInfo();
    cCaughtInfo& getCaughtInfo();
    bool catchHitGroupPlayer(cHitInfo* pHitInfo, uDDOModel* pAtk, const cAttackParam* pAtkParam);
    bool catchHitGroupOther(cHitInfo* pHitInfo, uDDOModel* pAtk, const cAttackParam* pAtkParam);
public:
    u8 getCatchType();
    void setCatchType(u8 type);
    u32 getCatchUid();
    u32 getCaughtUid();
private:
    cCatchInfoParam* getCatchInfoParam(u8 catchType);
    cCaughtInfoParam* getCaughtInfoParam(u8 catchType);
public:
    bool isOwnerBeaDown() const;
public:
    cDelegate_0<void> callbackSetCaught;  // offset: 0x50
    cDelegate_0<bool> checkCatchEscape;  // offset: 0x68
    uDDOModel* mpModel;  // offset: 0x80
private:
    u8 mCatchType;  // offset: 0x88
    cCatchInfo mCatchInfo;  // offset: 0x90
    rCatchInfoParam* mpCatchInfoParam;  // offset: 0xb0
    u32 mCatchActionReq;  // offset: 0xb8
    cCaughtInfo mCaughtInfo;  // offset: 0xc0
    rCaughtInfoParam* mpCaughtInfoParam;  // offset: 0xe0
    u32 mCaughtActionReq;  // offset: 0xe8
    f32 mBeardownEffectiveTimer;  // offset: 0xec
public:
    static MyDTI DTI;
};

struct stCatchParam
{
public:
    u32 getActNoSuccess() const;
    u32 getActNoAttack() const;
    u32 getActNoRelease() const;
    u32 getActNoCancel() const;
    u32 getActNoTgtDead() const;
public:
    u32 mActNoSuccess;  // offset: 0x0
    u32 mActNoAttack;  // offset: 0x4
    u32 mActNoRelease;  // offset: 0x8
    u32 mActNoCancel;  // offset: 0xc
    u32 mActNoTgtDead;  // offset: 0x10
};

struct stCaughtParam
{
public:
    u32 getActNoStart() const;
    u32 getActNoStartAir() const;
    u32 getActNoSuccess() const;
    u32 getActNoEscape() const;
    u32 getActNoCancel() const;
public:
    u32 mActNoStart;  // offset: 0x0
    u32 mActNoStartAir;  // offset: 0x4
    u32 mActNoSuccess;  // offset: 0x8
    u32 mActNoEscape;  // offset: 0xc
    u32 mActNoCancel;  // offset: 0x10
};

inline void* cCatchInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cCatchInfo::getCatchUid() {
    return this->mCatchUid;
}

inline u8 cCatchInfo::getReleaseType() {
    return this->mReleaseType;
}

inline void* cCaughtInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cCaughtInfo::getCatchUid() {
    return this->mCatchUid;
}

inline void* cpCatchCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cpCatchCtrl::cancelCaughtActionReq() {
    this->mCaughtActionReq = 0xFFFFFFFF;
}

inline void cpCatchCtrl::setCatchType(u8 type) {
    this->mCatchType = type;
}

inline u32 cpCatchCtrl::getCatchUid() {
    return this->mCatchInfo.mCatchUid;
}

inline u32 cpCatchCtrl::getCaughtUid() {
    return this->mCaughtInfo.mCatchUid;
}

inline u32 stCatchParam::getActNoRelease() const {
    return this->mActNoRelease;
}

inline u32 stCatchParam::getActNoCancel() const {
    return this->mActNoCancel;
}

inline u32 stCatchParam::getActNoTgtDead() const {
    return this->mActNoTgtDead;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "rCatchInfoParam.h"
#include "rCaughtInfoParam.h"

inline void cCatchInfo::reset() {
    mCatchType = 0;
    mReleaseType = 0;
    mCatchUid = 0;
    mJointNo = 0xff;
    mHitPos = MtVector3::Zero;
}

inline void cCatchInfo::setCatchJointNo(u8 no) {
    mJointNo = no;
}

inline void cCatchInfo::setCatchType(u8 type) {
    mCatchType = type;
}

inline void cCatchInfo::setCatchUid(u32 uid) {
    mCatchUid = uid;
}

inline void cCatchInfo::setReleaseType(nCatch::RELEASE_TYPE type) {
    mReleaseType = type;
}

inline u8 cCaughtInfo::getCatchJointNo() {
    return mJointNo;
}

inline u8 cCaughtInfo::getCatchType() {
    return mCatchType;
}

inline u8 cCaughtInfo::getEscapeType() {
    return this->mEscapeType;
}

inline void cCaughtInfo::reset() {
    this->mCatchType = 0;
    this->mEscapeType = 0;
    this->mCatchUid = 0;
    this->mJointNo = 0xFF;
    this->mHitPos = ::MtVector3::Zero;
}

inline void cCaughtInfo::setCatchJointNo(u8 no) {
    this->mJointNo = no;
}

inline void cCaughtInfo::setCatchType(u8 type) {
    this->mCatchType = type;
}

inline void cCaughtInfo::setCatchUid(u32 uid) {
    this->mCatchUid = uid;
}

inline cCatchInfoParam* cpCatchCtrl::getCatchInfoParam(u8 catchType) {
    if (this->mpCatchInfoParam != nullptr) {
        u32 num = this->mpCatchInfoParam->getDataNum();
        for (u32 i = 0u; i < num; ++i) {
            cCatchInfoParam* pParam = this->mpCatchInfoParam->getData(i);
            if (pParam != nullptr && pParam->mCatchType == catchType) {
                return pParam;
            }
        }
    }
    return nullptr;
}

inline cCaughtInfoParam* cpCatchCtrl::getCaughtInfoParam(u8 catchType) {
    if (mpCaughtInfoParam != nullptr) {
        u32 num = mpCaughtInfoParam->getDataNum();
        for (u32 i = 0; i < num; i++) {
            cCaughtInfoParam* pCaip = mpCaughtInfoParam->getData(i);
            if (pCaip != nullptr && pCaip->mCatchType == catchType) {
                return pCaip;
            }
        }
    }
    return nullptr;
}

inline u32 stCatchParam::getActNoSuccess() const {
    return mActNoSuccess;
}

inline u32 stCaughtParam::getActNoCancel() const {
    return this->mActNoCancel;
}

inline u32 stCaughtParam::getActNoEscape() const {
    return this->mActNoEscape;
}

inline u32 stCaughtParam::getActNoStart() const {
    return this->mActNoStart;
}

inline u32 stCaughtParam::getActNoSuccess() const {
    return mActNoSuccess;
}

inline void* cCatchInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCatchInfo::DTI)->memAlloc(sz, align, ::cCatchInfo::DTI.::MtDTI::getID());
}

inline void cCatchInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCatchInfo::DTI)->memFree(p_addr);
}

inline cCatchInfo::cCatchInfo() {
    this->mCatchType = 0;
    this->mReleaseType = 0;
    this->mCatchUid = 0;
    this->mJointNo = 0xFF;
    this->mHitPos = ::MtVector3::Zero;
}

inline void* cCaughtInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCaughtInfo::DTI)->memAlloc(sz, align, ::cCaughtInfo::DTI.::MtDTI::getID());
}

inline void cCaughtInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCaughtInfo::DTI)->memFree(p_addr);
}

inline cCaughtInfo::cCaughtInfo() {
    this->mCatchType = 0;
    this->mEscapeType = 0;
    this->mCatchUid = 0;
    this->mJointNo = 0xFF;
    this->mHitPos = ::MtVector3::Zero;
}

inline MtAllocator* cpCatchCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpCatchCtrl::DTI);
}

inline void cpCatchCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpCatchCtrl::DTI)->memFree(p_addr);
}
