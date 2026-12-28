#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cOcdBadStatus.h"
#include "cOcdBase.h"
#include "../../generated/shared/nHuman.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cHitNode;
class cHumanActEnemyClimbShakeDamageL;
class uDDOModel;

// Declarations
class cOcdBadDarkDefHuman;
class cOcdBadElectricDefHuman;
class cOcdBadErosionBase;
class cOcdBadErosionLv1;
class cOcdBadErosionLv2;
class cOcdBadErosionLv3;
class cOcdBadErosionLvMAX;
class cOcdBadFireDefHuman;
class cOcdBadHolyDefHuman;
class cOcdBadIceDefHuman;
class cOcdBadMgcAtkHuman;
class cOcdBadMgcDefHuman;
class cOcdBadOilHuman;
class cOcdBadPhysAtkHuman;
class cOcdBadPhysDefHuman;
class cOcdBadWeakening;
class cOcdBlindHuman;
class cOcdCurseHuman;
class cOcdElectricHuman;
class cOcdFreezeHuman;
class cOcdGoldHuman;
class cOcdPoisonHuman;
class cOcdSealHuman;
class cOcdSleepHuman;
class cOcdSlowHuman;
class cOcdSoftBodyHuman;
class cOcdSpreadHuman;
class cOcdStoneHuman;
class cOcdStunHuman;
class cOcdWetHuman;
namespace nOcdHumanUtil { class cLeverGachaChecker; }
namespace nOcdHumanUtil { class cMotSpeedCtrl; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cOcdBadDarkDefHuman : public cOcdBadDarkDef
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
    cOcdBadDarkDefHuman();
    virtual ~cOcdBadDarkDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadElectricDefHuman : public cOcdBadElectricDef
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
    cOcdBadElectricDefHuman();
    virtual ~cOcdBadElectricDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadErosionBase : public cOcdSlipDamage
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
    cOcdBadErosionBase();
    virtual ~cOcdBadErosionBase() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
protected:
    virtual void callSlipDamageEffect();  // vtable slot 30
    virtual f32 getSlowRate();  // vtable slot 31
protected:
    f32 mSlowRate;  // offset: 0x1e8
    s32 mErosionEffectNo;  // offset: 0x1ec
    s32 mErosionCureEffectNo;  // offset: 0x1f0
    s32 mErosionCureSeNo;  // offset: 0x1f4
public:
    static MyDTI DTI;
};

class cOcdBadErosionLv1 : public cOcdBadErosionBase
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
    cOcdBadErosionLv1();
    virtual ~cOcdBadErosionLv1() {}
    virtual void init(bool initFlag);  // vtable slot 9
protected:
    virtual f32 getSlowRate();  // vtable slot 31
public:
    static MyDTI DTI;
};

class cOcdBadErosionLv2 : public cOcdBadErosionBase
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
    cOcdBadErosionLv2();
    virtual ~cOcdBadErosionLv2() {}
protected:
    virtual f32 getSlowRate();  // vtable slot 31
public:
    static MyDTI DTI;
};

class cOcdBadErosionLv3 : public cOcdBadErosionBase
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
    cOcdBadErosionLv3();
    virtual ~cOcdBadErosionLv3() {}
    virtual void move();  // vtable slot 10
protected:
    virtual f32 getSlowRate();  // vtable slot 31
protected:
    bool IsTimerStoped;  // offset: 0x1f8
public:
    static MyDTI DTI;
};

class cOcdBadErosionLvMAX : public cOcdBase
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
    cOcdBadErosionLvMAX();
    virtual ~cOcdBadErosionLvMAX() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
    u32 getBeforeUpMot();
    f32 getBeforeUpMotFrame();
    nHuman::CUSTOM_SKILL_ENUM getBeforeActCustomId();
private:
    f32 getInitSlowRate();
protected:
    u32 mRno;  // offset: 0x1e0
    f32 mSlowRate;  // offset: 0x1e4
    f32 mTimer;  // offset: 0x1e8
    f32 mMaxTimer;  // offset: 0x1ec
    bool mFlgAir;  // offset: 0x1f0
    u32 mBeforeUpMot;  // offset: 0x1f4
    f32 mBeforeUpMotFrame;  // offset: 0x1f8
    nHuman::CUSTOM_SKILL_ENUM mBeforeActCustomId;  // offset: 0x1fc
public:
    static MyDTI DTI;
};

class cOcdBadFireDefHuman : public cOcdBadFireDef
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
    cOcdBadFireDefHuman();
    virtual ~cOcdBadFireDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadHolyDefHuman : public cOcdBadHolyDef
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
    cOcdBadHolyDefHuman();
    virtual ~cOcdBadHolyDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadIceDefHuman : public cOcdBadIceDef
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
    cOcdBadIceDefHuman();
    virtual ~cOcdBadIceDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadMgcAtkHuman : public cOcdBadMgcAtk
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
    cOcdBadMgcAtkHuman();
    virtual ~cOcdBadMgcAtkHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadMgcDefHuman : public cOcdBadMgcDef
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
    cOcdBadMgcDefHuman();
    virtual ~cOcdBadMgcDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadOilHuman : public cOcdBadOil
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
    cOcdBadOilHuman();
    virtual ~cOcdBadOilHuman() {}
    virtual void multiInit(bool initFlag);  // vtable slot 12
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadPhysAtkHuman : public cOcdBadPhysAtk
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
    cOcdBadPhysAtkHuman();
    virtual ~cOcdBadPhysAtkHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadPhysDefHuman : public cOcdBadPhysDef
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
    cOcdBadPhysDefHuman();
    virtual ~cOcdBadPhysDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBadWeakening : public cOcdBase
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
    cOcdBadWeakening();
    virtual ~cOcdBadWeakening() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdBlindHuman : public cOcdBlind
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
    cOcdBlindHuman();
    virtual ~cOcdBlindHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdCurseHuman : public cOcdCurse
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
    cOcdCurseHuman();
    virtual ~cOcdCurseHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdElectricHuman : public cOcdElectric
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
    cOcdElectricHuman();
    virtual ~cOcdElectricHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
protected:
    virtual void shotElectricShl();  // vtable slot 30
    void damageToShrinkEndurance();
public:
    static MyDTI DTI;
protected:
    static const u32 SHL_JOINT_NO = 0;
    static const u32 SHL_INDEX_NO = 0;
    static const u32 SHL_INDEX_VISUAL_NO = 0;
    static const u32 SHL_INDEX_SHRINK_NO = 1;
};

class cOcdGoldHuman : public cOcdGold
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
    cOcdGoldHuman();
    virtual ~cOcdGoldHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
private:
    f32 mGoldTime;  // offset: 0x1e0
    f32 mTimer;  // offset: 0x1e4
    f32 mDeadGoldTimer;  // offset: 0x1e8
    u32 mRno;  // offset: 0x1ec
    u32 mMotNo;  // offset: 0x1f0
    bool mIsFirstFrame;  // offset: 0x1f4
public:
    static MyDTI DTI;
};

class cOcdPoisonHuman : public cOcdPoison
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
    cOcdPoisonHuman();
    virtual ~cOcdPoisonHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
protected:
    virtual void callSlipDamageEffect();  // vtable slot 30
public:
    static MyDTI DTI;
};

class cOcdSealHuman : public cOcdSeal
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
    cOcdSealHuman();
    virtual ~cOcdSealHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdSleepHuman : public cOcdSleep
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
    cOcdSleepHuman();
    virtual ~cOcdSleepHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    cHitNode* mpNode;  // offset: 0x1e8
    bool mIsFirstEnd;  // offset: 0x1f0
    static MyDTI DTI;
};

class cOcdSlowHuman : public cOcdSlow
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
    cOcdSlowHuman();
    virtual ~cOcdSlowHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdSoftBodyHuman : public cOcdSoftBody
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
    cOcdSoftBodyHuman();
    virtual ~cOcdSoftBodyHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdStoneHuman : public cOcdStone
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
    cOcdStoneHuman();
    virtual ~cOcdStoneHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
private:
    f32 mStoneTime;  // offset: 0x1e0
    f32 mTimer;  // offset: 0x1e4
    f32 mDeadStoneTimer;  // offset: 0x1e8
    u32 mRno;  // offset: 0x1ec
    u32 mMotNo;  // offset: 0x1f0
    bool mIsFirstFrame;  // offset: 0x1f4
public:
    static MyDTI DTI;
};

class cOcdWetHuman : public cOcdWet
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
    cOcdWetHuman();
    virtual ~cOcdWetHuman() {}
    virtual void multiInit(bool initFlag);  // vtable slot 12
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

namespace nOcdHumanUtil {
    class cLeverGachaChecker
    {
        friend class ::cHumanActEnemyClimbShakeDamageL;
        friend class ::cOcdFreezeHuman;
        friend class ::cOcdSpreadHuman;
        friend class ::cOcdStunHuman;
    public:
        using LEVER_GACHA_NOTICE = void(MtObject::*)();
    public:
        cLeverGachaChecker();
        ~cLeverGachaChecker();
        void startupLeverGacha(s32 count, uDDOModel& Owner);
        bool checkSuccess(uDDOModel& Owner);
        template <typename T> void setLeverGachaNoticeCallback(MtObject* pCallbackOwner, T callback);
    private:
        MtObject* mpCallbackOwner;  // offset: 0x0
        LEVER_GACHA_NOTICE mpCallback;  // offset: 0x8
    };
}  // namespace nOcdHumanUtil

namespace nOcdHumanUtil {
    class cMotSpeedCtrl
    {
        friend class ::cOcdSpreadHuman;
        friend class ::cOcdStunHuman;
    public:
        cMotSpeedCtrl();
        void update(uDDOModel& Owner);
        void reset(uDDOModel& Owner);
        void leverGacha(uDDOModel& Owner);
    private:
        bool mIsSpeedUp;  // offset: 0x0
        s32 mGachaCount;  // offset: 0x4
        f32 mSpeedUpTimer;  // offset: 0x8
        f32 mMotSpeed;  // offset: 0xc
    };
}  // namespace nOcdHumanUtil

class cOcdFreezeHuman : public cOcdFreeze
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
    cOcdFreezeHuman();
    virtual ~cOcdFreezeHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
    void callReleaseEffect();
    u32 getBeforeUpMot();
    f32 getBeforeUpMotFrame();
    nHuman::CUSTOM_SKILL_ENUM getBeforeActCustomId();
private:
    u32 mRno;  // offset: 0x1e0
    nOcdHumanUtil::cLeverGachaChecker mLeverGachaChecker;  // offset: 0x1e8
    u32 mBeforeUpMot;  // offset: 0x200
    f32 mBeforeUpMotFrame;  // offset: 0x204
    nHuman::CUSTOM_SKILL_ENUM mBeforeActCustomId;  // offset: 0x208
    f32 mReleaseEffectInterval;  // offset: 0x20c
    f32 mEffectTimer;  // offset: 0x210
public:
    static MyDTI DTI;
};

class cOcdSpreadHuman : public cOcdSpread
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
    cOcdSpreadHuman();
    virtual ~cOcdSpreadHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
private:
    void callLeverGacha();
private:
    u32 mRno;  // offset: 0x1e8
    nOcdHumanUtil::cLeverGachaChecker mLeverGachaChecker;  // offset: 0x1f0
    nOcdHumanUtil::cMotSpeedCtrl mMotSpeedCtrl;  // offset: 0x208
    bool mIsFirstEnd;  // offset: 0x218
public:
    static MyDTI DTI;
};

class cOcdStunHuman : public cOcdStun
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
    cOcdStunHuman();
    virtual ~cOcdStunHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
private:
    void callLeverGacha();
private:
    u32 mRno;  // offset: 0x1e0
    nOcdHumanUtil::cLeverGachaChecker mLeverGachaChecker;  // offset: 0x1e8
    nOcdHumanUtil::cMotSpeedCtrl mMotSpeedCtrl;  // offset: 0x200
    bool mIsFirstEnd;  // offset: 0x210
public:
    static MyDTI DTI;
};

inline void* cOcdBadDarkDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadDarkDefHuman::cOcdBadDarkDefHuman() {
}

inline void* cOcdBadElectricDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadElectricDefHuman::cOcdBadElectricDefHuman() {
}

inline void* cOcdBadErosionBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadErosionBase::cOcdBadErosionBase() {
    this->mSlowRate = 1.0f;
    this->mErosionEffectNo = -1;
    this->mErosionCureEffectNo = -1;
    this->mErosionCureSeNo = -1;
    this->::cOcdBase::mFlgCallInitFinishlEffect = false;
}

inline void* cOcdBadErosionLv1::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cOcdBadErosionLv2::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadErosionLv2::cOcdBadErosionLv2() {
    this->::cOcdBadErosionBase::mErosionEffectNo = 33;
    this->::cOcdBadErosionBase::mErosionCureEffectNo = 36;
    this->::cOcdBadErosionBase::mErosionCureSeNo = 360;
}

inline void* cOcdBadErosionLv3::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadErosionLv3::cOcdBadErosionLv3() {
    this->::cOcdBadErosionBase::mErosionEffectNo = 34;
    this->::cOcdBadErosionBase::mErosionCureEffectNo = 37;
    this->::cOcdBadErosionBase::mErosionCureSeNo = 361;
    this->IsTimerStoped = false;
}

inline void* cOcdBadErosionLvMAX::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadErosionLvMAX::cOcdBadErosionLvMAX() {
    this->mRno = 0;
    this->mSlowRate = 1.0f;
    this->mTimer = 0.0f;
    this->mMaxTimer = 0.0f;
    this->mFlgAir = false;
    this->mBeforeUpMotFrame = 0.0f;
    this->mBeforeUpMot = 0;
    this->mBeforeActCustomId = static_cast<nHuman::CUSTOM_SKILL_ENUM>(255);
    this->::cOcdBase::mFlgCallInitFinishlEffect = false;
}

inline void* cOcdBadFireDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadFireDefHuman::cOcdBadFireDefHuman() {
}

inline void* cOcdBadHolyDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadHolyDefHuman::cOcdBadHolyDefHuman() {
}

inline void* cOcdBadIceDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadIceDefHuman::cOcdBadIceDefHuman() {
}

inline void* cOcdBadMgcAtkHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadMgcAtkHuman::cOcdBadMgcAtkHuman() {
}

inline void* cOcdBadMgcDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadMgcDefHuman::cOcdBadMgcDefHuman() {
}

inline void* cOcdBadOilHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadOilHuman::cOcdBadOilHuman() {
}

inline void* cOcdBadPhysAtkHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadPhysAtkHuman::cOcdBadPhysAtkHuman() {
}

inline void* cOcdBadPhysDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadPhysDefHuman::cOcdBadPhysDefHuman() {
}

inline void* cOcdBadWeakening::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBadWeakening::cOcdBadWeakening() {
}

inline void* cOcdBlindHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdBlindHuman::cOcdBlindHuman() {
}

inline void* cOcdCurseHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdCurseHuman::cOcdCurseHuman() {
}

inline void* cOcdElectricHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdElectricHuman::cOcdElectricHuman() {
}

inline void* cOcdFreezeHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cOcdGoldHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoldHuman::cOcdGoldHuman() {
}

inline void* cOcdPoisonHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdPoisonHuman::cOcdPoisonHuman() {
}

inline void* cOcdSealHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSealHuman::cOcdSealHuman() {
}

inline void* cOcdSleepHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSleepHuman::cOcdSleepHuman() {
}

inline void* cOcdSlowHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSlowHuman::cOcdSlowHuman() {
}

inline void* cOcdSoftBodyHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdSoftBodyHuman::cOcdSoftBodyHuman() {
}

inline void* cOcdSpreadHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cOcdStoneHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdStoneHuman::cOcdStoneHuman() {
    this->mStoneTime = 0.0f;
    this->mRno = 0;
    this->mMotNo = 0;
}

inline void* cOcdStunHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cOcdWetHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdWetHuman::cOcdWetHuman() {
}

inline nOcdHumanUtil::cLeverGachaChecker::~cLeverGachaChecker() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpWorkRate.h"
#include "uDDOModel.h"
#include "uHuman.h"

template <typename T>
void nOcdHumanUtil::cLeverGachaChecker::setLeverGachaNoticeCallback(MtObject* pCallbackOwner, T callback) {
    mpCallbackOwner = pCallbackOwner;
    mpCallback = static_cast<LEVER_GACHA_NOTICE>(callback);
}

inline cOcdBadErosionLv1::cOcdBadErosionLv1() {
    addOcdBadNonDamageList(nObjCondition::OCD_BAD_EROSION_LV2);
    addOcdBadNonDamageList(nObjCondition::OCD_BAD_EROSION_LV3);
    addOcdBadNonDamageList(nObjCondition::OCD_BAD_EROSION_LVMAX);
}

inline MtAllocator* cOcdBadErosionLv1::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadErosionLv1::DTI);
}

inline void* cOcdBadErosionLv1::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cOcdBadErosionLv1::DTI.::MtDTI::getID());
}

inline f32 cOcdBadErosionLvMAX::getInitSlowRate() {
    f32 rate = 0.3f;
    if (mpModel && mpModel->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpModel);
        rate = pHuman->getComAdjustParam(148);
    }
    return rate;
}

inline cOcdFreezeHuman::cOcdFreezeHuman() {
    mRno = 0;
    mBeforeUpMot = 0;
    mBeforeUpMotFrame = 0.0f;
    mReleaseEffectInterval = 0.0f;
    mEffectTimer = 0.0f;
    mBeforeActCustomId = nHuman::CUSTOM_SKILL_ID_NONE;
}

inline MtAllocator* cOcdFreezeHuman::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cOcdFreezeHuman::DTI);
}

inline cOcdSpreadHuman::cOcdSpreadHuman() {
    // unproven
}

inline MtAllocator* cOcdSpreadHuman::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cOcdSpreadHuman::DTI);
}

inline void* cOcdSpreadHuman::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cOcdSpreadHuman::DTI.::MtDTI::getID());
}

inline cOcdStunHuman::cOcdStunHuman() {
    // unproven
}

inline MtAllocator* cOcdStunHuman::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cOcdStunHuman::DTI);
}

inline nOcdHumanUtil::cLeverGachaChecker::cLeverGachaChecker() : mpCallbackOwner(nullptr), mpCallback(nullptr) {
}

inline nOcdHumanUtil::cMotSpeedCtrl::cMotSpeedCtrl() : mIsSpeedUp(false), mGachaCount(0), mSpeedUpTimer(0.0f), mMotSpeed(1.0f) {
}

inline void nOcdHumanUtil::cMotSpeedCtrl::reset(uDDOModel& Owner) {
    mIsSpeedUp = false;
    mGachaCount = 0;
    mSpeedUpTimer = 0.0f;
    mMotSpeed = 1.0f;
    Owner.getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
    Owner.getWorkRatePtr()->reUpdateRate();
}

inline void nOcdHumanUtil::cMotSpeedCtrl::update(uDDOModel& Owner) {
    if (mIsSpeedUp) {
        Owner.getWorkRatePtr()->setSpeed(mMotSpeed, cpWorkRate::RATE_OCD_SLOW);
        if (mSpeedUpTimer < 0.0f) {
            mIsSpeedUp = false;
            mGachaCount = 0;
            mMotSpeed = 1.0f;
        }
        mSpeedUpTimer -= Owner.getDeltaTime();
    } else {
        Owner.getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
    }
    Owner.getWorkRatePtr()->reUpdateRate();
}

inline void* cOcdBadDarkDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadDarkDefHuman::DTI)->memAlloc(sz, align, ::cOcdBadDarkDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadDarkDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadDarkDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadElectricDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadElectricDefHuman::DTI)->memAlloc(sz, align, ::cOcdBadElectricDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadElectricDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadElectricDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadErosionBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadErosionBase::DTI)->memAlloc(sz, align, ::cOcdBadErosionBase::DTI.::MtDTI::getID());
}

inline void cOcdBadErosionBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadErosionBase::DTI)->memFree(p_addr);
}

inline void cOcdBadErosionLv1::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadErosionLv1::DTI)->memFree(p_addr);
}

inline void* cOcdBadErosionLv2::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadErosionLv2::DTI)->memAlloc(sz, align, ::cOcdBadErosionLv2::DTI.::MtDTI::getID());
}

inline void cOcdBadErosionLv2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadErosionLv2::DTI)->memFree(p_addr);
}

inline void* cOcdBadErosionLv3::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadErosionLv3::DTI)->memAlloc(sz, align, ::cOcdBadErosionLv3::DTI.::MtDTI::getID());
}

inline void cOcdBadErosionLv3::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadErosionLv3::DTI)->memFree(p_addr);
}

inline void* cOcdBadErosionLvMAX::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadErosionLvMAX::DTI)->memAlloc(sz, align, ::cOcdBadErosionLvMAX::DTI.::MtDTI::getID());
}

inline void cOcdBadErosionLvMAX::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadErosionLvMAX::DTI)->memFree(p_addr);
}

inline void* cOcdBadFireDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadFireDefHuman::DTI)->memAlloc(sz, align, ::cOcdBadFireDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadFireDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadFireDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadHolyDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadHolyDefHuman::DTI)->memAlloc(sz, align, ::cOcdBadHolyDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadHolyDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadHolyDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadIceDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadIceDefHuman::DTI)->memAlloc(sz, align, ::cOcdBadIceDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadIceDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadIceDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadMgcAtkHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadMgcAtkHuman::DTI)->memAlloc(sz, align, ::cOcdBadMgcAtkHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadMgcAtkHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadMgcAtkHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadMgcDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadMgcDefHuman::DTI)->memAlloc(sz, align, ::cOcdBadMgcDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadMgcDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadMgcDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadOilHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadOilHuman::DTI)->memAlloc(sz, align, ::cOcdBadOilHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadOilHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadOilHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadPhysAtkHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadPhysAtkHuman::DTI)->memAlloc(sz, align, ::cOcdBadPhysAtkHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadPhysAtkHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadPhysAtkHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadPhysDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadPhysDefHuman::DTI)->memAlloc(sz, align, ::cOcdBadPhysDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdBadPhysDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadPhysDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdBadWeakening::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBadWeakening::DTI)->memAlloc(sz, align, ::cOcdBadWeakening::DTI.::MtDTI::getID());
}

inline void cOcdBadWeakening::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBadWeakening::DTI)->memFree(p_addr);
}

inline void* cOcdBlindHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdBlindHuman::DTI)->memAlloc(sz, align, ::cOcdBlindHuman::DTI.::MtDTI::getID());
}

inline void cOcdBlindHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdBlindHuman::DTI)->memFree(p_addr);
}

inline void* cOcdCurseHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdCurseHuman::DTI)->memAlloc(sz, align, ::cOcdCurseHuman::DTI.::MtDTI::getID());
}

inline void cOcdCurseHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdCurseHuman::DTI)->memFree(p_addr);
}

inline void* cOcdElectricHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdElectricHuman::DTI)->memAlloc(sz, align, ::cOcdElectricHuman::DTI.::MtDTI::getID());
}

inline void cOcdElectricHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdElectricHuman::DTI)->memFree(p_addr);
}

inline void* cOcdFreezeHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdFreezeHuman::DTI)->memAlloc(sz, align, ::cOcdFreezeHuman::DTI.::MtDTI::getID());
}

inline void cOcdFreezeHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdFreezeHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoldHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoldHuman::DTI)->memAlloc(sz, align, ::cOcdGoldHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoldHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoldHuman::DTI)->memFree(p_addr);
}

inline void* cOcdPoisonHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdPoisonHuman::DTI)->memAlloc(sz, align, ::cOcdPoisonHuman::DTI.::MtDTI::getID());
}

inline void cOcdPoisonHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdPoisonHuman::DTI)->memFree(p_addr);
}

inline void* cOcdSealHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSealHuman::DTI)->memAlloc(sz, align, ::cOcdSealHuman::DTI.::MtDTI::getID());
}

inline void cOcdSealHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSealHuman::DTI)->memFree(p_addr);
}

inline void* cOcdSleepHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSleepHuman::DTI)->memAlloc(sz, align, ::cOcdSleepHuman::DTI.::MtDTI::getID());
}

inline void cOcdSleepHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSleepHuman::DTI)->memFree(p_addr);
}

inline void* cOcdSlowHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSlowHuman::DTI)->memAlloc(sz, align, ::cOcdSlowHuman::DTI.::MtDTI::getID());
}

inline void cOcdSlowHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSlowHuman::DTI)->memFree(p_addr);
}

inline void* cOcdSoftBodyHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdSoftBodyHuman::DTI)->memAlloc(sz, align, ::cOcdSoftBodyHuman::DTI.::MtDTI::getID());
}

inline void cOcdSoftBodyHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSoftBodyHuman::DTI)->memFree(p_addr);
}

inline void cOcdSpreadHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdSpreadHuman::DTI)->memFree(p_addr);
}

inline void* cOcdStoneHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdStoneHuman::DTI)->memAlloc(sz, align, ::cOcdStoneHuman::DTI.::MtDTI::getID());
}

inline void cOcdStoneHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdStoneHuman::DTI)->memFree(p_addr);
}

inline void* cOcdStunHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdStunHuman::DTI)->memAlloc(sz, align, ::cOcdStunHuman::DTI.::MtDTI::getID());
}

inline void cOcdStunHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdStunHuman::DTI)->memFree(p_addr);
}

inline void* cOcdWetHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdWetHuman::DTI)->memAlloc(sz, align, ::cOcdWetHuman::DTI.::MtDTI::getID());
}

inline void cOcdWetHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdWetHuman::DTI)->memFree(p_addr);
}
