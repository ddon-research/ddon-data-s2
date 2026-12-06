#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cGeneralPointPtr.h"
#include "cState.h"
#include "nDDOUtility.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cGeneralPoint;
class cGeneralPointPtr;
class cpJob07;
class cpKeyCommand;
namespace nKeyCommand { struct stKeyCommand; }
class uHuman;

// Declarations
class cStateActCliff;
class cStateActDodgeAction;
class cStateActEnemyClimb;
class cStateHumanBase;
class cStateWallClimb;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cStateHumanBase : public cStateAction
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
    cStateHumanBase();
    virtual ~cStateHumanBase() {}
    virtual void init();  // vtable slot 6
public:
    uHuman* mpHuman;  // offset: 0x30
    static MyDTI DTI;
};

class cStateWallClimb : public cStateHumanBase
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
    cStateWallClimb();
    virtual ~cStateWallClimb() {}
    virtual void init();  // vtable slot 6
    virtual void final();  // vtable slot 8
    void updateIK();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
public:
    static MyDTI DTI;
};

class cStateActCliff : public cStateHumanBase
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
    cStateActCliff();
    virtual ~cStateActCliff() {}
    virtual void init();  // vtable slot 6
    virtual void final();  // vtable slot 8
    void updateIK();
    void calcIKPos();
    bool checkIkEnable(bool isRight);
public:
    MtVector3 mIKPos[2];  // offset: 0x40
    static MyDTI DTI;
};

class cStateActDodgeAction : public cStateHumanBase
{
    friend class cpJob07;
    friend class uHuman;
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
    cStateActDodgeAction();
    virtual ~cStateActDodgeAction();
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void resetInfo();
    void setDodgeLockOnTarget(cGeneralPoint* ptr);
    MtVector3 getDodgeLockOnTargetPos();
    void setDodgeTargetUID(u32 id);
    u32 getDodgeTargetUID();
    void noticeDodgeSuccess();
    bool isDodgeSuccess();
private:
    cGeneralPointPtr mDodgeLockOnTarget;  // offset: 0x38
    u32 mDodgeTargetUID;  // offset: 0x48
    bool mIsDodgeSuccess;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cStateActEnemyClimb : public cStateHumanBase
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
    cStateActEnemyClimb();
    virtual ~cStateActEnemyClimb() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void updateIK();
private:
    void checkShakeDamage();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
    f32 mJoltTimer;  // offset: 0x60
    f32 mAttackTimer;  // offset: 0x64
    MtVector3 mOldPos;  // offset: 0x70
public:
    static MyDTI DTI;
};

inline void* cStateActCliff::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActCliff::cStateActCliff() {
}

inline void* cStateActDodgeAction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cStateActDodgeAction::setDodgeLockOnTarget(cGeneralPoint* ptr) {
    if (this->mDodgeLockOnTarget.mRefIdx > -1) {
        this->mDodgeLockOnTarget.mpPtr = ptr;
    }
}

inline u32 cStateActDodgeAction::getDodgeTargetUID() {
    return this->mDodgeTargetUID;
}

inline void* cStateActEnemyClimb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActEnemyClimb::cStateActEnemyClimb() {
    this->::cStateAction::mDefaultEndAction = 38;
}

inline void* cStateHumanBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateHumanBase::cStateHumanBase() {
    this->::cStateAction::mDefaultEndAction = 0;
    this->::cStateAction::mDefaultLandAction = 14;
    this->::cStateAction::mDefaultFallAction = 25;
}

inline void* cStateWallClimb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateWallClimb::cStateWallClimb() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cStateActCliff::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActCliff::DTI)->memAlloc(sz, align, ::cStateActCliff::DTI.::MtDTI::getID());
}

inline void cStateActCliff::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActCliff::DTI)->memFree(p_addr);
}

inline void cStateActDodgeAction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActDodgeAction::DTI)->memFree(p_addr);
}

inline void* cStateActEnemyClimb::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActEnemyClimb::DTI)->memAlloc(sz, align, ::cStateActEnemyClimb::DTI.::MtDTI::getID());
}

inline void cStateActEnemyClimb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActEnemyClimb::DTI)->memFree(p_addr);
}

inline void* cStateHumanBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateHumanBase::DTI)->memAlloc(sz, align, ::cStateHumanBase::DTI.::MtDTI::getID());
}

inline void cStateHumanBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateHumanBase::DTI)->memFree(p_addr);
}

inline void* cStateWallClimb::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateWallClimb::DTI)->memAlloc(sz, align, ::cStateWallClimb::DTI.::MtDTI::getID());
}

inline void cStateWallClimb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateWallClimb::DTI)->memFree(p_addr);
}
