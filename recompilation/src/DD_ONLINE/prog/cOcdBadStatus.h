#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cOcdBase.h"
#include "nObjCollision.h"
#include "nObjCondition.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cHitInfoAfter;
namespace nObjCondition { struct stHolyAbsorpReqMsg; }
class uDDOModel;

// Declarations
class cOcdBadDarkDef;
class cOcdBadElectricDef;
class cOcdBadFireDef;
class cOcdBadHolyDef;
class cOcdBadIceDef;
class cOcdBadMgcAtk;
class cOcdBadMgcDef;
class cOcdBadOil;
class cOcdBadPhysAtk;
class cOcdBadPhysDef;
class cOcdBlind;
class cOcdCurse;
class cOcdElectric;
class cOcdFreeze;
class cOcdGold;
class cOcdHolyAbsorp;
class cOcdPoison;
class cOcdSeal;
class cOcdSleep;
class cOcdSleepChanceTime;
class cOcdSlipDamage;
class cOcdSlow;
class cOcdSoftBody;
class cOcdSpread;
class cOcdStone;
class cOcdStun;
class cOcdWet;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cOcdBadDarkDef : public cOcdBase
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
    cOcdBadDarkDef();
    virtual ~cOcdBadDarkDef() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdBadElectricDef : public cOcdBase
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
    cOcdBadElectricDef();
    virtual ~cOcdBadElectricDef() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdBadFireDef : public cOcdBase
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
    cOcdBadFireDef();
    virtual ~cOcdBadFireDef() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdBadHolyDef : public cOcdBase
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
    cOcdBadHolyDef();
    virtual ~cOcdBadHolyDef() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdBadIceDef : public cOcdBase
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
    cOcdBadIceDef();
    virtual ~cOcdBadIceDef() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdBadMgcAtk : public cOcdBase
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
    cOcdBadMgcAtk();
    virtual ~cOcdBadMgcAtk() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdBadMgcDef : public cOcdBase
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
    cOcdBadMgcDef();
    virtual ~cOcdBadMgcDef() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdBadOil : public cOcdBase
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
    cOcdBadOil();
    virtual ~cOcdBadOil() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
    virtual void callbackDamage(cHitInfoAfter* pHitInfo);  // vtable slot 21
public:
    static MyDTI DTI;
};

class cOcdBadPhysAtk : public cOcdBase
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
    cOcdBadPhysAtk();
    virtual ~cOcdBadPhysAtk() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdBadPhysDef : public cOcdBase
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
    cOcdBadPhysDef();
    virtual ~cOcdBadPhysDef() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdBlind : public cOcdBase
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
    cOcdBlind();
    virtual ~cOcdBlind() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdCurse : public cOcdBase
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
    cOcdCurse();
    virtual ~cOcdCurse() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdElectric : public cOcdBase
{
public:
    enum ROUTINE_NO
    {
        ROUTINE_WAIT = 0,
        ROUTINE_DAMAGE = 1,
    };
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
    cOcdElectric();
    virtual ~cOcdElectric() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
    virtual void multiInit(bool initFlag);  // vtable slot 12
protected:
    virtual void shotElectricShl();  // vtable slot 30
    void overWriteActiveTime(f32 time);
    void changeShrinkCureRate(f32 rate);
protected:
    ROUTINE_NO mRoNo;  // offset: 0x1e0
    f32 mDamageRate;  // offset: 0x1e4
    f32 mTimer;  // offset: 0x1e8
    f32 mTimerMax;  // offset: 0x1ec
    f32 mActiveTimeMax;  // offset: 0x1f0
    u32 mShlJointNo;  // offset: 0x1f4
    u32 mShlGroupNo;  // offset: 0x1f8
    u32 mShlIndexNo;  // offset: 0x1fc
public:
    static MyDTI DTI;
protected:
    static const u32 SHL_OFFSET_LEN = 100;
};

class cOcdFreeze : public cOcdBase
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
    cOcdFreeze();
    virtual ~cOcdFreeze() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGold : public cOcdBase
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
    cOcdGold();
    virtual ~cOcdGold() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdHolyAbsorp : public cOcdBase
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
    cOcdHolyAbsorp();
    virtual ~cOcdHolyAbsorp() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
    virtual void update();  // vtable slot 14
    virtual void callbackDamage(cHitInfoAfter* pHitInfo);  // vtable slot 21
    static bool isWhiteHpDamage(uDDOModel* pModel);
    static bool isHpAbsorpAble(uDDOModel* pModel);
private:
    void checkHolyAbsorp(cHitInfoAfter* pHitInfo);
    bool createAbsorpReqMsg(nObjCondition::stHolyAbsorpReqMsg& outMsg, cHitInfoAfter* pHitInfo) const;
    u16 calcHealVal(cHitInfoAfter* pHitInfo) const;
public:
    static MyDTI DTI;
};

class cOcdSeal : public cOcdBase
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
    cOcdSeal();
    virtual ~cOcdSeal() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdSleep : public cOcdBase
{
public:
    enum ROUTINE_NO
    {
        ROUTINE_NO_NOT_WAKEABLE = 0,
        ROUTINE_NO_WAKEABLE = 1,
    };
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
    cOcdSleep();
    virtual ~cOcdSleep() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
    virtual void callbackDamage(cHitInfoAfter* pHitInfo);  // vtable slot 21
    virtual void callbackSetCaught();  // vtable slot 27
protected:
    void startChangeTimeMode(cHitInfoAfter* pHitInfo);
protected:
    ROUTINE_NO mRoutineNo;  // offset: 0x1e0
    bool mIsEffect;  // offset: 0x1e4
    u8 mInSleepShakeCnt;  // offset: 0x1e5
public:
    static MyDTI DTI;
};

class cOcdSleepChanceTime : public cOcdBase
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
    cOcdSleepChanceTime();
    virtual ~cOcdSleepChanceTime() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
protected:
    f32 mSendNetTimer;  // offset: 0x1e0
    f32 mSendNetSpan;  // offset: 0x1e4
public:
    static MyDTI DTI;
};

class cOcdSlipDamage : public cOcdBase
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
    cOcdSlipDamage();
    virtual ~cOcdSlipDamage() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
protected:
    virtual void callSlipDamageEffect() {}  // vtable slot 30
protected:
    f32 mSlipTimerMax;  // offset: 0x1e0
    f32 mSlipTimer;  // offset: 0x1e4
public:
    static MyDTI DTI;
};

class cOcdSlow : public cOcdBase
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
    cOcdSlow();
    virtual ~cOcdSlow() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdSoftBody : public cOcdBase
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
    cOcdSoftBody();
    virtual ~cOcdSoftBody() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdSpread : public cOcdSlipDamage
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
    cOcdSpread();
    virtual ~cOcdSpread() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
protected:
    virtual void callSlipDamageEffect() {}  // vtable slot 30
public:
    static MyDTI DTI;
};

class cOcdStone : public cOcdBase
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
    cOcdStone();
    virtual ~cOcdStone() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdStun : public cOcdBase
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
    cOcdStun();
    virtual ~cOcdStun();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setup();  // vtable slot 6
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
    virtual void multiInit(bool initFlag);  // vtable slot 12
    virtual void resetParam();  // vtable slot 13
    virtual void update();  // vtable slot 14
    virtual bool isEnableInit() const;  // vtable slot 15
    virtual bool isEnableMove() const;  // vtable slot 16
    virtual bool isEnableFinal() const;  // vtable slot 17
    virtual bool isEnableMoveAfter() const;  // vtable slot 18
    virtual bool isEnableMultiInit() const;  // vtable slot 19
    virtual bool isEnableEndAction() const;  // vtable slot 20
    virtual void updatePtr();  // vtable slot 7
    virtual void callbackDamage(cHitInfoAfter* pHitInfo);  // vtable slot 21
    virtual void callbackSetCaught();  // vtable slot 27
    virtual void addOcdDamage(f32 damage, nObjCondition::OCD_REASON reason, f32 cacheTime, bool isAddAccumulation, nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType);  // vtable slot 23
public:
    static MyDTI DTI;
};

class cOcdWet : public cOcdBase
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
    cOcdWet();
    virtual ~cOcdWet() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
    virtual void callbackDamage(cHitInfoAfter* pHitInfo);  // vtable slot 21
public:
    static MyDTI DTI;
};

class cOcdPoison : public cOcdSlipDamage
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
    cOcdPoison();
    virtual ~cOcdPoison() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
protected:
    virtual void callSlipDamageEffect();  // vtable slot 30
public:
    static MyDTI DTI;
};

inline void* cOcdBadDarkDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadDarkDef::cOcdBadDarkDef() {
}

inline void* cOcdBadElectricDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadElectricDef::cOcdBadElectricDef() {
}

inline void* cOcdBadFireDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadFireDef::cOcdBadFireDef() {
}

inline void* cOcdBadHolyDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadHolyDef::cOcdBadHolyDef() {
}

inline void* cOcdBadIceDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadIceDef::cOcdBadIceDef() {
}

inline void* cOcdBadMgcAtk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadMgcAtk::cOcdBadMgcAtk() {
}

inline void* cOcdBadMgcDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadMgcDef::cOcdBadMgcDef() {
}

inline void* cOcdBadOil::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadOil::cOcdBadOil() {
}

inline void* cOcdBadPhysAtk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadPhysAtk::cOcdBadPhysAtk() {
}

inline void* cOcdBadPhysDef::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadPhysDef::cOcdBadPhysDef() {
}

inline void* cOcdBlind::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBlind::cOcdBlind() {
}

inline void* cOcdCurse::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdCurse::cOcdCurse() {
}

inline void* cOcdElectric::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdElectric::cOcdElectric() {
}

inline void* cOcdFreeze::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cOcdGold::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGold::cOcdGold() {
}

inline void* cOcdHolyAbsorp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdHolyAbsorp::cOcdHolyAbsorp() {
}

inline void* cOcdPoison::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdPoison::cOcdPoison() {
}

inline void* cOcdSeal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSeal::cOcdSeal() {
}

inline void* cOcdSleep::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cOcdSleepChanceTime::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSleepChanceTime::cOcdSleepChanceTime() {
    this->mSendNetTimer = 0.0f;
    this->mSendNetSpan = 0.0f;
}

inline void* cOcdSlipDamage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSlipDamage::cOcdSlipDamage() {
    this->mSlipTimerMax = 0.0f;
    this->mSlipTimer = 0.0f;
}

inline void* cOcdSlow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSlow::cOcdSlow() {
}

inline void* cOcdSoftBody::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSoftBody::cOcdSoftBody() {
}

inline void* cOcdSpread::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSpread::cOcdSpread() {
}

inline void* cOcdStone::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdStone::cOcdStone() {
}

inline void* cOcdStun::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cOcdWet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdWet::cOcdWet() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cHitInfoAfter.h"
#include "cpOcdCtrl.h"
#include "rAttackParam.h"
#include "uDDOModel.h"

#include <string.h>
inline u16 cOcdHolyAbsorp::calcHealVal(cHitInfoAfter* pHitInfo) const {
    const uDDOModel* pDfdModel = pHitInfo->mCommonInfo.mpDfdModel;
    if (pDfdModel == nullptr || pDfdModel->getOcdCtrlPtr() == nullptr) {
        return 0;
    }
    f32 damage = pHitInfo->mHpDamageInfo.mDamage;
    f32 adjust = pDfdModel->getOcdCtrlPtr()->getOcdFreeParam(nObjCondition::OCD_BAD_HOLY_ABSORP, 0) * 0.01f;
    return static_cast<u16>(damage * adjust);
}

inline bool cOcdHolyAbsorp::createAbsorpReqMsg(nObjCondition::stHolyAbsorpReqMsg& outMsg, cHitInfoAfter* pHitInfo) const {
    const uDDOModel* pAtkModel = pHitInfo->mCommonInfo.getAttckerPtr();
    const uDDOModel* pDfdModel = pHitInfo->mCommonInfo.mpDfdModel;
    u16 healVal = calcHealVal(pHitInfo);
    outMsg.setAtkUID(pAtkModel->getUnitParam());
    outMsg.setDfdUID(pDfdModel->getUnitParam());
    outMsg.setHealVal(healVal);
    return true;
}

inline void cOcdSleep::startChangeTimeMode(cHitInfoAfter* pHitInfo) {
    if (mpOcdCtrl->isOcdActive(nObjCondition::OCD_BAD_SLEEP_CHANCE_TIME)) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    bool isStart = true;
    if (pHitInfo->mHpDamageInfo.mIsRelustNoDamage) {
        if (pAttackParam->mAttackID != 8) {
            isStart = false;
        }
    }
    if (!(mpModel->mObjStatus & nDDOModel::SEQ_OST_FREE04) && !mpModel->isObjStatusOld(nDDOModel::SEQ_OST_FREE04)) {
        isStart = false;
    }
    if (isStart) {
        mpOcdCtrl->reqOcdApplyForce(nObjCondition::OCD_BAD_SLEEP_CHANCE_TIME, nObjCondition::OCD_REASON_HIT, -1.0f);
        resetActiveTimer();
    }
}

inline void* cOcdBadDarkDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadDarkDef::DTI)->memAlloc(sz, align, ::cOcdBadDarkDef::DTI.::MtDTI::getID());
}

inline void cOcdBadDarkDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadDarkDef::DTI)->memFree(p_addr);
}

inline void* cOcdBadElectricDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadElectricDef::DTI)->memAlloc(sz, align, ::cOcdBadElectricDef::DTI.::MtDTI::getID());
}

inline void cOcdBadElectricDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadElectricDef::DTI)->memFree(p_addr);
}

inline void* cOcdBadFireDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadFireDef::DTI)->memAlloc(sz, align, ::cOcdBadFireDef::DTI.::MtDTI::getID());
}

inline void cOcdBadFireDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadFireDef::DTI)->memFree(p_addr);
}

inline void* cOcdBadHolyDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadHolyDef::DTI)->memAlloc(sz, align, ::cOcdBadHolyDef::DTI.::MtDTI::getID());
}

inline void cOcdBadHolyDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadHolyDef::DTI)->memFree(p_addr);
}

inline void* cOcdBadIceDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadIceDef::DTI)->memAlloc(sz, align, ::cOcdBadIceDef::DTI.::MtDTI::getID());
}

inline void cOcdBadIceDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadIceDef::DTI)->memFree(p_addr);
}

inline void* cOcdBadMgcAtk::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadMgcAtk::DTI)->memAlloc(sz, align, ::cOcdBadMgcAtk::DTI.::MtDTI::getID());
}

inline void cOcdBadMgcAtk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadMgcAtk::DTI)->memFree(p_addr);
}

inline void* cOcdBadMgcDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadMgcDef::DTI)->memAlloc(sz, align, ::cOcdBadMgcDef::DTI.::MtDTI::getID());
}

inline void cOcdBadMgcDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadMgcDef::DTI)->memFree(p_addr);
}

inline void* cOcdBadOil::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadOil::DTI)->memAlloc(sz, align, ::cOcdBadOil::DTI.::MtDTI::getID());
}

inline void cOcdBadOil::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadOil::DTI)->memFree(p_addr);
}

inline void* cOcdBadPhysAtk::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadPhysAtk::DTI)->memAlloc(sz, align, ::cOcdBadPhysAtk::DTI.::MtDTI::getID());
}

inline void cOcdBadPhysAtk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadPhysAtk::DTI)->memFree(p_addr);
}

inline void* cOcdBadPhysDef::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadPhysDef::DTI)->memAlloc(sz, align, ::cOcdBadPhysDef::DTI.::MtDTI::getID());
}

inline void cOcdBadPhysDef::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadPhysDef::DTI)->memFree(p_addr);
}

inline void* cOcdBlind::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBlind::DTI)->memAlloc(sz, align, ::cOcdBlind::DTI.::MtDTI::getID());
}

inline void cOcdBlind::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBlind::DTI)->memFree(p_addr);
}

inline void* cOcdCurse::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdCurse::DTI)->memAlloc(sz, align, ::cOcdCurse::DTI.::MtDTI::getID());
}

inline void cOcdCurse::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdCurse::DTI)->memFree(p_addr);
}

inline void* cOcdElectric::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdElectric::DTI)->memAlloc(sz, align, ::cOcdElectric::DTI.::MtDTI::getID());
}

inline void cOcdElectric::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdElectric::DTI)->memFree(p_addr);
}

inline void* cOcdFreeze::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdFreeze::DTI)->memAlloc(sz, align, ::cOcdFreeze::DTI.::MtDTI::getID());
}

inline void cOcdFreeze::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdFreeze::DTI)->memFree(p_addr);
}

inline void* cOcdGold::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGold::DTI)->memAlloc(sz, align, ::cOcdGold::DTI.::MtDTI::getID());
}

inline void cOcdGold::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGold::DTI)->memFree(p_addr);
}

inline void* cOcdHolyAbsorp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdHolyAbsorp::DTI)->memAlloc(sz, align, ::cOcdHolyAbsorp::DTI.::MtDTI::getID());
}

inline void cOcdHolyAbsorp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdHolyAbsorp::DTI)->memFree(p_addr);
}

inline void* cOcdPoison::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdPoison::DTI)->memAlloc(sz, align, ::cOcdPoison::DTI.::MtDTI::getID());
}

inline void cOcdPoison::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdPoison::DTI)->memFree(p_addr);
}

inline void* cOcdSeal::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSeal::DTI)->memAlloc(sz, align, ::cOcdSeal::DTI.::MtDTI::getID());
}

inline void cOcdSeal::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSeal::DTI)->memFree(p_addr);
}

inline void* cOcdSleep::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSleep::DTI)->memAlloc(sz, align, ::cOcdSleep::DTI.::MtDTI::getID());
}

inline void cOcdSleep::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSleep::DTI)->memFree(p_addr);
}

inline void* cOcdSleepChanceTime::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSleepChanceTime::DTI)->memAlloc(sz, align, ::cOcdSleepChanceTime::DTI.::MtDTI::getID());
}

inline void cOcdSleepChanceTime::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSleepChanceTime::DTI)->memFree(p_addr);
}

inline void* cOcdSlipDamage::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSlipDamage::DTI)->memAlloc(sz, align, ::cOcdSlipDamage::DTI.::MtDTI::getID());
}

inline void cOcdSlipDamage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSlipDamage::DTI)->memFree(p_addr);
}

inline void* cOcdSlow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSlow::DTI)->memAlloc(sz, align, ::cOcdSlow::DTI.::MtDTI::getID());
}

inline void cOcdSlow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSlow::DTI)->memFree(p_addr);
}

inline void* cOcdSoftBody::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSoftBody::DTI)->memAlloc(sz, align, ::cOcdSoftBody::DTI.::MtDTI::getID());
}

inline void cOcdSoftBody::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSoftBody::DTI)->memFree(p_addr);
}

inline void* cOcdSpread::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSpread::DTI)->memAlloc(sz, align, ::cOcdSpread::DTI.::MtDTI::getID());
}

inline void cOcdSpread::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSpread::DTI)->memFree(p_addr);
}

inline void* cOcdStone::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdStone::DTI)->memAlloc(sz, align, ::cOcdStone::DTI.::MtDTI::getID());
}

inline void cOcdStone::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdStone::DTI)->memFree(p_addr);
}

inline void* cOcdStun::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdStun::DTI)->memAlloc(sz, align, ::cOcdStun::DTI.::MtDTI::getID());
}

inline void cOcdStun::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdStun::DTI)->memFree(p_addr);
}

inline void* cOcdWet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdWet::DTI)->memAlloc(sz, align, ::cOcdWet::DTI.::MtDTI::getID());
}

inline void cOcdWet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdWet::DTI)->memFree(p_addr);
}
