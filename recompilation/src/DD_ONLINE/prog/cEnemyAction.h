#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cAction.h"
#include "cEmRandomCtrl.h"
#include "../../generated/shared/nEnemy.h"
#include "nObjCollision.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
class cActParam;
class cEmDamageDirInfo;
class cEmRandomCtrl;
class cpEnemyThink;
class cpPathFinding;
class cpRotateCtrl;
namespace nObjCollision { struct stDmageVecInfo; }
class uEnemy;

// Declarations
class cEmActAttackBase;
class cEmActBase;
class cEmActCatchBase;
class cEmActCaughtBase;
class cEmActDamageBase;
class cEmActDeadBase;
class cEmActFlyBase;
class cEmActHoverBase;
class cEmActMotPlay;
class cEmActNormalBase;
class cEmActTraceBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmActBase : public cAction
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
    cEmActBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    virtual void updatePtr();  // vtable slot 11
    virtual bool checkInit();  // vtable slot 14
    virtual bool checkMove();  // vtable slot 15
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    void setMotion(u32 motNo, bool isForce, u32 attr, f32 hokan, f32 frame, f32 speed);
    bool isMotionAttrContinue(u32 motNo);
    void endAction();
    void endDamageAction();
    void endDamageActionNoSend();
    cpEnemyThink* getcpEnemyThink() const;
    cpPathFinding* getcpPathFinding() const;
    cpRotateCtrl* getRotateCtrl() const;
    f32 moveFloatSlowdown(f32 nowPoint, f32 goalPoint, f32 vel) const;
    f32 moveAngleSlowdown(f32 nowAngle, f32 goalAngle, f32 limit, f32 div) const;
protected:
    uEnemy* mpEnemy;  // offset: 0x28
    const cActParam* mpParam;  // offset: 0x30
    u32 mSafeMotionNo;  // offset: 0x38
public:
    f32 mRotateY;  // offset: 0x3c
    MtVector3 mSequenceTurnTargetPos;  // offset: 0x40
    static MyDTI DTI;
};

class cEmActCatchBase : public cEmActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCaughtBase : public cEmActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
protected:
    void ajustDirToCatchUnit(f32 frame);
public:
    static MyDTI DTI;
};

class cEmActDamageBase : public cEmActBase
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
protected:
    bool isAdjustDmDir(nObjCollision::REACTION_TYPE reactionType, u32 detailType);
    bool setShrinkVelocity();
    bool setBlowVelocity();
    bool setVelocityFromDamageVec(nObjCollision::REACTION_TYPE reactionType, u32 detailType);
    bool setVelocityFromDamageVecByAtkParam(nObjCollision::REACTION_TYPE reactionType);
    void setVelocityDefault(nObjCollision::REACTION_TYPE reactionType);
    bool setVelocityFromDamageVec(nObjCollision::stDmageVecInfo& vecInfo, const cEmDamageDirInfo* pDmDirInfo, u32 dirType);
    void setRotInterFrameZero();
    void setDownTimer(nEnemy::DMG_TIMER_TYPE type);
    void setSwayTimer(nEnemy::DMG_TIMER_TYPE type);
protected:
    f32 mDamping;  // offset: 0x50
    cEmRandomCtrl mBlowRandomCtrl;  // offset: 0x54
    bool mIsUseDmColParam;  // offset: 0x64
public:
    static MyDTI DTI;
};

class cEmActDeadBase : public cEmActDamageBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActFlyBase : public cEmActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActHoverBase : public cEmActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActMotPlay : public cEmActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActNormalBase : public cEmActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActTraceBase : public cEmActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActAttackBase : public cEmActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

inline void* cEmActAttackBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActCatchBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActCaughtBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActDamageBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActDeadBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActFlyBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActHoverBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActMotPlay::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNormalBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActTraceBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "rMotionParam.h"
#include "uEnemy.h"

inline bool cEmActBase::isMotionAttrContinue(u32 motNo) {
    bool result = false;
    const u32 bank = (motNo >> 8) & 0xF;
    rMotionParam* prMotParam = mpEnemy->getMotionParam(bank);
    if (prMotParam != nullptr) {
        cMotionParam* pParam = prMotParam->getData(motNo & 0xFF);
        if (pParam != nullptr) {
            result = pParam->mIsContinue;
        }
    }
    return result;
}

inline void* cEmActAttackBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAttackBase::DTI)->memAlloc(sz, align, ::cEmActAttackBase::DTI.::MtDTI::getID());
}

inline void cEmActAttackBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAttackBase::DTI)->memFree(p_addr);
}

inline void* cEmActBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActBase::DTI)->memAlloc(sz, align, ::cEmActBase::DTI.::MtDTI::getID());
}

inline void cEmActBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActBase::DTI)->memFree(p_addr);
}

inline void* cEmActCatchBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchBase::DTI)->memAlloc(sz, align, ::cEmActCatchBase::DTI.::MtDTI::getID());
}

inline void cEmActCatchBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchBase::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBase::DTI)->memAlloc(sz, align, ::cEmActCaughtBase::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBase::DTI)->memFree(p_addr);
}

inline void* cEmActDamageBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActDamageBase::DTI)->memAlloc(sz, align, ::cEmActDamageBase::DTI.::MtDTI::getID());
}

inline void cEmActDamageBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActDamageBase::DTI)->memFree(p_addr);
}

inline void* cEmActDeadBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActDeadBase::DTI)->memAlloc(sz, align, ::cEmActDeadBase::DTI.::MtDTI::getID());
}

inline void cEmActDeadBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActDeadBase::DTI)->memFree(p_addr);
}

inline void* cEmActFlyBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActFlyBase::DTI)->memAlloc(sz, align, ::cEmActFlyBase::DTI.::MtDTI::getID());
}

inline void cEmActFlyBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActFlyBase::DTI)->memFree(p_addr);
}

inline void* cEmActHoverBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActHoverBase::DTI)->memAlloc(sz, align, ::cEmActHoverBase::DTI.::MtDTI::getID());
}

inline void cEmActHoverBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActHoverBase::DTI)->memFree(p_addr);
}

inline void* cEmActMotPlay::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActMotPlay::DTI)->memAlloc(sz, align, ::cEmActMotPlay::DTI.::MtDTI::getID());
}

inline void cEmActMotPlay::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActMotPlay::DTI)->memFree(p_addr);
}

inline void* cEmActNormalBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNormalBase::DTI)->memAlloc(sz, align, ::cEmActNormalBase::DTI.::MtDTI::getID());
}

inline void cEmActNormalBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNormalBase::DTI)->memFree(p_addr);
}

inline void* cEmActTraceBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActTraceBase::DTI)->memAlloc(sz, align, ::cEmActTraceBase::DTI.::MtDTI::getID());
}

inline void cEmActTraceBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActTraceBase::DTI)->memFree(p_addr);
}
