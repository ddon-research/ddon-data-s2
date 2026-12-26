#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cOcdBase.h"
#include "cOcdGoodStatus.h"
#include "../../generated/shared/nDDOGame.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cShlConditionInfo;
class uLantern;

// Declarations
class cOcdElementCover;
class cOcdExplosiveArrowHuman;
class cOcdGoodDarkDefHuman;
class cOcdGoodElectricDefHuman;
class cOcdGoodEnduranceHuman;
class cOcdGoodExpLuckHuman;
class cOcdGoodFireDefHuman;
class cOcdGoodGutsHuman;
class cOcdGoodHitPointHuman;
class cOcdGoodHolyDefHuman;
class cOcdGoodIceDefHuman;
class cOcdGoodMgcAtkHuman;
class cOcdGoodMgcDefHuman;
class cOcdGoodMoneyLuckHuman;
class cOcdGoodPhysAtkHuman;
class cOcdGoodPhysDefHuman;
class cOcdGoodPowerHuman;
class cOcdGoodStaminaHuman;
class cOcdGoodStatusHuman;
class cOcdHumanAttackFeild;
class cOcdHumanDefenceFeild;
class cOcdHumanErosionEndurance;
class cOcdHumanGoldStoneBuff;
class cOcdHumanIronFeild;
class cOcdHumanSolaceFeild;
class cOcdLanthanumHuman;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cOcdElementCover : public cOcdGoodStatusBase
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
    cOcdElementCover();
    virtual ~cOcdElementCover();
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
    nDDOGame::ELEMENT_TYPE getElemnentType() const;
    f32 getAdjsutRate() const;
    f32 getAdjustDamageRate() const;
    virtual void callbackHitShlCondition_Catch(const cShlConditionInfo* pShlInfo);  // vtable slot 24
public:
    static MyDTI DTI;
};

class cOcdExplosiveArrowHuman : public cOcdGoodStatusBase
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
    cOcdExplosiveArrowHuman();
    virtual ~cOcdExplosiveArrowHuman();
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodDarkDefHuman : public cOcdGoodDarkDef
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
    cOcdGoodDarkDefHuman();
    virtual ~cOcdGoodDarkDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodElectricDefHuman : public cOcdGoodElectricDef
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
    cOcdGoodElectricDefHuman();
    virtual ~cOcdGoodElectricDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodEnduranceHuman : public cOcdGoodEndurance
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
    cOcdGoodEnduranceHuman();
    virtual ~cOcdGoodEnduranceHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodExpLuckHuman : public cOcdGoodExpLuck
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
    cOcdGoodExpLuckHuman();
    virtual ~cOcdGoodExpLuckHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodFireDefHuman : public cOcdGoodFireDef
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
    cOcdGoodFireDefHuman();
    virtual ~cOcdGoodFireDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodGutsHuman : public cOcdGoodGuts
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
    cOcdGoodGutsHuman();
    virtual ~cOcdGoodGutsHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodHitPointHuman : public cOcdGoodHitPoint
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
    cOcdGoodHitPointHuman();
    virtual ~cOcdGoodHitPointHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodHolyDefHuman : public cOcdGoodHolyDef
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
    cOcdGoodHolyDefHuman();
    virtual ~cOcdGoodHolyDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodIceDefHuman : public cOcdGoodIceDef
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
    cOcdGoodIceDefHuman();
    virtual ~cOcdGoodIceDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodMgcAtkHuman : public cOcdGoodMgcAtk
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
    cOcdGoodMgcAtkHuman();
    virtual ~cOcdGoodMgcAtkHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodMgcDefHuman : public cOcdGoodMgcDef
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
    cOcdGoodMgcDefHuman();
    virtual ~cOcdGoodMgcDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodMoneyLuckHuman : public cOcdGoodMoneyLuck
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
    cOcdGoodMoneyLuckHuman();
    virtual ~cOcdGoodMoneyLuckHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodPhysAtkHuman : public cOcdGoodPhysAtk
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
    cOcdGoodPhysAtkHuman();
    virtual ~cOcdGoodPhysAtkHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodPhysDefHuman : public cOcdGoodPhysDef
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
    cOcdGoodPhysDefHuman();
    virtual ~cOcdGoodPhysDefHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodPowerHuman : public cOcdGoodPower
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
    cOcdGoodPowerHuman();
    virtual ~cOcdGoodPowerHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodStaminaHuman : public cOcdGoodStamina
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
    cOcdGoodStaminaHuman();
    virtual ~cOcdGoodStaminaHuman() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdGoodStatusHuman : public cOcdGoodStatusBase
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
    cOcdGoodStatusHuman();
    virtual ~cOcdGoodStatusHuman();
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    u32 mCountForEffect;  // offset: 0x1e0
    static MyDTI DTI;
};

class cOcdHumanAttackFeild : public cOcdGoodStatusBase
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
    cOcdHumanAttackFeild();
    virtual ~cOcdHumanAttackFeild() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdHumanDefenceFeild : public cOcdGoodStatusBase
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
    cOcdHumanDefenceFeild();
    virtual ~cOcdHumanDefenceFeild() {}
    virtual void init(bool initFlag);  // vtable slot 9
public:
    static MyDTI DTI;
};

class cOcdHumanErosionEndurance : public cOcdGoodStatusHuman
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
    cOcdHumanErosionEndurance();
    virtual ~cOcdHumanErosionEndurance() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdHumanGoldStoneBuff : public cOcdBase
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
    cOcdHumanGoldStoneBuff();
    virtual ~cOcdHumanGoldStoneBuff() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
private:
    f32 mGoldEffTimer;  // offset: 0x1e0
public:
    static MyDTI DTI;
};

class cOcdHumanIronFeild : public cOcdGoodStatusBase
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
    cOcdHumanIronFeild();
    virtual ~cOcdHumanIronFeild() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdHumanSolaceFeild : public cOcdGoodStatusHuman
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
    cOcdHumanSolaceFeild();
    virtual ~cOcdHumanSolaceFeild() {}
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
public:
    static MyDTI DTI;
};

class cOcdLanthanumHuman : public cOcdGoodStatusBase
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
    cOcdLanthanumHuman();
    virtual ~cOcdLanthanumHuman();
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
private:
    uLantern* mpLantern;  // offset: 0x1e0
public:
    static MyDTI DTI;
};

inline void* cOcdElementCover::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdElementCover::cOcdElementCover() {
}

inline void* cOcdExplosiveArrowHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdExplosiveArrowHuman::cOcdExplosiveArrowHuman() {
}

inline void* cOcdGoodDarkDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodDarkDefHuman::cOcdGoodDarkDefHuman() {
}

inline void* cOcdGoodElectricDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodElectricDefHuman::cOcdGoodElectricDefHuman() {
}

inline void* cOcdGoodEnduranceHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodEnduranceHuman::cOcdGoodEnduranceHuman() {
}

inline void* cOcdGoodExpLuckHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodExpLuckHuman::cOcdGoodExpLuckHuman() {
}

inline void* cOcdGoodFireDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodFireDefHuman::cOcdGoodFireDefHuman() {
}

inline void* cOcdGoodGutsHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodGutsHuman::cOcdGoodGutsHuman() {
}

inline void* cOcdGoodHitPointHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodHitPointHuman::cOcdGoodHitPointHuman() {
}

inline void* cOcdGoodHolyDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodHolyDefHuman::cOcdGoodHolyDefHuman() {
}

inline void* cOcdGoodIceDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodIceDefHuman::cOcdGoodIceDefHuman() {
}

inline void* cOcdGoodMgcAtkHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodMgcAtkHuman::cOcdGoodMgcAtkHuman() {
}

inline void* cOcdGoodMgcDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodMgcDefHuman::cOcdGoodMgcDefHuman() {
}

inline void* cOcdGoodMoneyLuckHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodMoneyLuckHuman::cOcdGoodMoneyLuckHuman() {
}

inline void* cOcdGoodPhysAtkHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodPhysAtkHuman::cOcdGoodPhysAtkHuman() {
}

inline void* cOcdGoodPhysDefHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodPhysDefHuman::cOcdGoodPhysDefHuman() {
}

inline void* cOcdGoodPowerHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodPowerHuman::cOcdGoodPowerHuman() {
}

inline void* cOcdGoodStaminaHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodStaminaHuman::cOcdGoodStaminaHuman() {
}

inline void* cOcdGoodStatusHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdGoodStatusHuman::cOcdGoodStatusHuman() {
    this->mCountForEffect = 0;
}

inline void* cOcdHumanAttackFeild::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdHumanAttackFeild::cOcdHumanAttackFeild() {
}

inline void* cOcdHumanDefenceFeild::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdHumanDefenceFeild::cOcdHumanDefenceFeild() {
}

inline void* cOcdHumanErosionEndurance::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdHumanErosionEndurance::cOcdHumanErosionEndurance() {
}

inline void* cOcdHumanGoldStoneBuff::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdHumanGoldStoneBuff::cOcdHumanGoldStoneBuff() {
}

inline void* cOcdHumanIronFeild::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdHumanIronFeild::cOcdHumanIronFeild() {
}

inline void* cOcdHumanSolaceFeild::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdHumanSolaceFeild::cOcdHumanSolaceFeild() {
}

inline void* cOcdLanthanumHuman::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdLanthanumHuman::cOcdLanthanumHuman() {
    this->mpLantern = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cOcdElementCover::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdElementCover::DTI)->memAlloc(sz, align, ::cOcdElementCover::DTI.::MtDTI::getID());
}

inline void cOcdElementCover::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdElementCover::DTI)->memFree(p_addr);
}

inline void* cOcdExplosiveArrowHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdExplosiveArrowHuman::DTI)->memAlloc(sz, align, ::cOcdExplosiveArrowHuman::DTI.::MtDTI::getID());
}

inline void cOcdExplosiveArrowHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdExplosiveArrowHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodDarkDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodDarkDefHuman::DTI)->memAlloc(sz, align, ::cOcdGoodDarkDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodDarkDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodDarkDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodElectricDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodElectricDefHuman::DTI)->memAlloc(sz, align, ::cOcdGoodElectricDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodElectricDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodElectricDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodEnduranceHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodEnduranceHuman::DTI)->memAlloc(sz, align, ::cOcdGoodEnduranceHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodEnduranceHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodEnduranceHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodExpLuckHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodExpLuckHuman::DTI)->memAlloc(sz, align, ::cOcdGoodExpLuckHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodExpLuckHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodExpLuckHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodFireDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodFireDefHuman::DTI)->memAlloc(sz, align, ::cOcdGoodFireDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodFireDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodFireDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodGutsHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodGutsHuman::DTI)->memAlloc(sz, align, ::cOcdGoodGutsHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodGutsHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodGutsHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodHitPointHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodHitPointHuman::DTI)->memAlloc(sz, align, ::cOcdGoodHitPointHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodHitPointHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodHitPointHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodHolyDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodHolyDefHuman::DTI)->memAlloc(sz, align, ::cOcdGoodHolyDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodHolyDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodHolyDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodIceDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodIceDefHuman::DTI)->memAlloc(sz, align, ::cOcdGoodIceDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodIceDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodIceDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodMgcAtkHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodMgcAtkHuman::DTI)->memAlloc(sz, align, ::cOcdGoodMgcAtkHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodMgcAtkHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodMgcAtkHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodMgcDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodMgcDefHuman::DTI)->memAlloc(sz, align, ::cOcdGoodMgcDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodMgcDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodMgcDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodMoneyLuckHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodMoneyLuckHuman::DTI)->memAlloc(sz, align, ::cOcdGoodMoneyLuckHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodMoneyLuckHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodMoneyLuckHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodPhysAtkHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodPhysAtkHuman::DTI)->memAlloc(sz, align, ::cOcdGoodPhysAtkHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodPhysAtkHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodPhysAtkHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodPhysDefHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodPhysDefHuman::DTI)->memAlloc(sz, align, ::cOcdGoodPhysDefHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodPhysDefHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodPhysDefHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodPowerHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodPowerHuman::DTI)->memAlloc(sz, align, ::cOcdGoodPowerHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodPowerHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodPowerHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodStaminaHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodStaminaHuman::DTI)->memAlloc(sz, align, ::cOcdGoodStaminaHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodStaminaHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodStaminaHuman::DTI)->memFree(p_addr);
}

inline void* cOcdGoodStatusHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdGoodStatusHuman::DTI)->memAlloc(sz, align, ::cOcdGoodStatusHuman::DTI.::MtDTI::getID());
}

inline void cOcdGoodStatusHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdGoodStatusHuman::DTI)->memFree(p_addr);
}

inline void* cOcdHumanAttackFeild::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdHumanAttackFeild::DTI)->memAlloc(sz, align, ::cOcdHumanAttackFeild::DTI.::MtDTI::getID());
}

inline void cOcdHumanAttackFeild::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdHumanAttackFeild::DTI)->memFree(p_addr);
}

inline void* cOcdHumanDefenceFeild::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdHumanDefenceFeild::DTI)->memAlloc(sz, align, ::cOcdHumanDefenceFeild::DTI.::MtDTI::getID());
}

inline void cOcdHumanDefenceFeild::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdHumanDefenceFeild::DTI)->memFree(p_addr);
}

inline void* cOcdHumanErosionEndurance::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdHumanErosionEndurance::DTI)->memAlloc(sz, align, ::cOcdHumanErosionEndurance::DTI.::MtDTI::getID());
}

inline void cOcdHumanErosionEndurance::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdHumanErosionEndurance::DTI)->memFree(p_addr);
}

inline void* cOcdHumanGoldStoneBuff::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdHumanGoldStoneBuff::DTI)->memAlloc(sz, align, ::cOcdHumanGoldStoneBuff::DTI.::MtDTI::getID());
}

inline void cOcdHumanGoldStoneBuff::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdHumanGoldStoneBuff::DTI)->memFree(p_addr);
}

inline void* cOcdHumanIronFeild::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdHumanIronFeild::DTI)->memAlloc(sz, align, ::cOcdHumanIronFeild::DTI.::MtDTI::getID());
}

inline void cOcdHumanIronFeild::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdHumanIronFeild::DTI)->memFree(p_addr);
}

inline void* cOcdHumanSolaceFeild::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdHumanSolaceFeild::DTI)->memAlloc(sz, align, ::cOcdHumanSolaceFeild::DTI.::MtDTI::getID());
}

inline void cOcdHumanSolaceFeild::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdHumanSolaceFeild::DTI)->memFree(p_addr);
}

inline void* cOcdLanthanumHuman::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdLanthanumHuman::DTI)->memAlloc(sz, align, ::cOcdLanthanumHuman::DTI.::MtDTI::getID());
}

inline void cOcdLanthanumHuman::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdLanthanumHuman::DTI)->memFree(p_addr);
}
