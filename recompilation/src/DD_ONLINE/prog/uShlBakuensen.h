#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uShlBase.h"
#include "uShlKeepOwnerLog.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cDraw;
class cEfcHandle;
class cShlParamBase;

namespace nShlBakuensen {
    enum BAKUENSEN_PHASE
    {
        MODE_BAKUEN_INVALID = 0,
        MODE_BAKUEN_TRACE = 1,
        MODE_BAKUEN_SET_UP_REVERSE = 2,
        MODE_BAKUEN_REVERSE = 3,
        MODE_BAKUEN_SHOT_WAIT = 4,
        MODE_BAKUEN_SHOT = 5,
        MODE_BAKUEN_END = 6,
        MODE_BAKUEN_NUM = 7,
    };
}  // namespace nShlBakuensen

// Declarations
class cShlBakuensenLogNode;
class cShlParamBakuensen;
class cShlParamBakuensenSpark;
class uBakuenseSpark;
class uShlBakuensen;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cShlBakuensenLogNode : public cShlLogNode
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
    cShlBakuensenLogNode();
    virtual ~cShlBakuensenLogNode();
    virtual void keepLog();  // vtable slot 11
private:
    void adjustGround();
public:
    static MyDTI DTI;
};

class cShlParamBakuensen : public cShlParamKeepLog
{
    friend class uShlBakuensen;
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
    virtual MtDTI& getShlDTI() const;  // vtable slot 6
    cShlParamBakuensen();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void copy(const cShlParamBase* pParamBase);  // vtable slot 11
private:
    f32 mLimitDistance;  // offset: 0x180
    f32 mLimitTime;  // offset: 0x184
    f32 mReverseSpeed;  // offset: 0x188
    f32 mShotWaitTime;  // offset: 0x18c
public:
    static MyDTI DTI;
};

class cShlParamBakuensenSpark : public cShlParamBase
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
    virtual MtDTI& getShlDTI() const;  // vtable slot 6
public:
    static MyDTI DTI;
};

class uBakuenseSpark : public uShlBase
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
    uBakuenseSpark();
    virtual ~uBakuenseSpark();
    virtual void setup();  // vtable slot 6
    virtual void update();  // vtable slot 174
    virtual void after();  // vtable slot 176
    virtual void updateMatrix();  // vtable slot 71
    virtual void updatePtr();  // vtable slot 17
    virtual void createComponent();  // vtable slot 43
    void setOwner(uShlBakuensen*);
    void requesetSetCollision();
protected:
    uShlBakuensen* mpOwner;  // offset: 0x2ab0
    bool mRequestSetCollision;  // offset: 0x2ab8
public:
    static MyDTI DTI;
};

class uShlBakuensen : public uShlKeepOwnerLog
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
    const cShlParamBakuensen* getShlParam() const;
    virtual const MtDTI* getLogNodeDTI();  // vtable slot 186
    uShlBakuensen();
    virtual ~uShlBakuensen();
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    virtual void updateEfcHandle();  // vtable slot 58
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void initSub();  // vtable slot 177
    virtual void updateSub();  // vtable slot 175
    void requestIgnite();
protected:
    void traceWait();
    bool setupReverse();
    void updateReverse();
    void waitShot();
    void requestShotBakuen();
    void shotBakuensen();
    void missFire();
    void killFireUnitDummy();
protected:
    nShlBakuensen::BAKUENSEN_PHASE mBakuenPhase;  // offset: 0x2af4
    f32 mLimitTimer;  // offset: 0x2af8
    f32 mReverseSpeed;  // offset: 0x2afc
    f32 mGoalRange;  // offset: 0x2b00
    f32 mShotWaitTimer;  // offset: 0x2b04
    cEfcHandle* mpBakuenEfcHandle;  // offset: 0x2b08
    uBakuenseSpark* mpFireUnitDummy;  // offset: 0x2b10
public:
    static MyDTI DTI;
};

inline void* cShlBakuensenLogNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cShlBakuensenLogNode::cShlBakuensenLogNode() {
}

inline void* cShlParamBakuensen::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cShlParamBakuensen::cShlParamBakuensen() {
    this->mReverseSpeed = 0.0f;
    this->mShotWaitTime = 0.0f;
    this->mLimitDistance = 0.0f;
    this->mLimitTime = 0.0f;
}

inline void* cShlParamBakuensenSpark::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uBakuenseSpark::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uBakuenseSpark::uBakuenseSpark() {
    this->mpOwner = nullptr;
    this->mRequestSetCollision = false;
}

inline void* uShlBakuensen::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uShlBakuensen::waitShot() {
    this->mShotWaitTimer = this->mShotWaitTimer - this->::cUnit::mDeltaTime;
    if (0.0f > this->mShotWaitTimer) {
        this->mBakuenPhase = static_cast<nShlBakuensen::BAKUENSEN_PHASE>(5);
    }
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uShlBakuensen::killFireUnitDummy() {
    if (mpFireUnitDummy != nullptr) {
        mpFireUnitDummy->requestKill();
    }
}

inline void* uShlBakuensen::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uShlBakuensen::DTI)->memAlloc(sz, align, ::uShlBakuensen::DTI.::MtDTI::getID());
}

inline void uShlBakuensen::requestShotBakuen() {
    mBakuenPhase = nShlBakuensen::MODE_BAKUEN_SHOT_WAIT;
    mShotWaitTimer = getShlParam()->mShotWaitTime;
    killFireUnitDummy();
}

inline uShlBakuensen::uShlBakuensen() : mBakuenPhase(), mLimitTimer(0.0f), mReverseSpeed(10.0f), mGoalRange(50.0f), mShotWaitTimer(0.0f), mpBakuenEfcHandle(nullptr), mpFireUnitDummy(nullptr) {
}

inline void* cShlBakuensenLogNode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cShlBakuensenLogNode::DTI)->memAlloc(sz, align, ::cShlBakuensenLogNode::DTI.::MtDTI::getID());
}

inline void cShlBakuensenLogNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cShlBakuensenLogNode::DTI)->memFree(p_addr);
}

inline void* cShlParamBakuensen::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cShlParamBakuensen::DTI)->memAlloc(sz, align, ::cShlParamBakuensen::DTI.::MtDTI::getID());
}

inline void* cShlParamBakuensenSpark::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cShlParamBakuensenSpark::DTI)->memAlloc(sz, align, ::cShlParamBakuensenSpark::DTI.::MtDTI::getID());
}

inline void* uBakuenseSpark::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uBakuenseSpark::DTI)->memAlloc(sz, align, ::uBakuenseSpark::DTI.::MtDTI::getID());
}

inline void uBakuenseSpark::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uBakuenseSpark::DTI)->memFree(p_addr);
}

inline void uShlBakuensen::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uShlBakuensen::DTI)->memFree(p_addr);
}

inline const cShlParamBakuensen* uShlBakuensen::getShlParam() const {
    return static_cast<const cShlParamBakuensen*>(this->::uShlBase::mpShlParam2);
}
