#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cJumpParamCtrl;
class uDDOModel;

// Declarations
class cJob08ClimbAttack;
class cJob08Custom12;
class cJob08Custom12End;
class cJob08MyHeal;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cJob08ClimbAttack : public cHumanActEnemyClimbBase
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
private:
    bool mIsOnce;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class cJob08Custom12 : public cHumanCustomBase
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
    virtual void updatePtr();  // vtable slot 11
private:
    f32 mTimer;  // offset: 0x44
    f32 mEndWait;  // offset: 0x48
    bool mIsEnd;  // offset: 0x4c
    uDDOModel* mpShl;  // offset: 0x50
    MtVector3 mBowVec;  // offset: 0x60
    MtVector3 mResultVec;  // offset: 0x70
    f32 mBowUpperTime;  // offset: 0x80
public:
    static MyDTI DTI;
};

class cJob08Custom12End : public cHumanCustomBase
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

class cJob08MyHeal : public cHumanActBase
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
private:
    bool mIsOnce;  // offset: 0x41
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

inline void* cJob08ClimbAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob08Custom12::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob08Custom12End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob08MyHeal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cJob08ClimbAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob08ClimbAttack::DTI)->memAlloc(sz, align, ::cJob08ClimbAttack::DTI.::MtDTI::getID());
}

inline void cJob08ClimbAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob08ClimbAttack::DTI)->memFree(p_addr);
}

inline void* cJob08Custom12::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob08Custom12::DTI)->memAlloc(sz, align, ::cJob08Custom12::DTI.::MtDTI::getID());
}

inline void cJob08Custom12::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob08Custom12::DTI)->memFree(p_addr);
}

inline void* cJob08Custom12End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob08Custom12End::DTI)->memAlloc(sz, align, ::cJob08Custom12End::DTI.::MtDTI::getID());
}

inline void cJob08Custom12End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob08Custom12End::DTI)->memFree(p_addr);
}

inline void* cJob08MyHeal::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob08MyHeal::DTI)->memAlloc(sz, align, ::cJob08MyHeal::DTI.::MtDTI::getID());
}

inline void cJob08MyHeal::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob08MyHeal::DTI)->memFree(p_addr);
}
