#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtGeomOBB.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtString.h"
#include "cAction.h"
#include "cGeneralPointPtr.h"
#include "cpComponent.h"
#include "../../generated/shared/nDDOModel.h"
#include "../../XFramework/sCollision.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtGeomOBB;
class MtObject;
class MtPropertyList;
class MtString;
class MtVector3;
class cArcLoaderBase;
class cDraw;
class cEfcHandle;
class cGeneralPointPtr;
class cHitNode;
class cPhysicsContactInfo;
class cTalkMsgData;
class rGUIMessage;
class rModel;
class uBaseModel;
class uDDOModel;
class uDayNightInfiniteLight;
class uGUIBase;
class uGUIDogmaOrb;
class uGUIGaugeNpc;
class uGUISystemMsg;
class uModel;
class uOmModel;

// Declarations
class cpOmAloneWarp;
class cpOmBadStatus;
class cpOmBase;
class cpOmBaseEx;
class cpOmBath;
class cpOmBowlOfLife;
class cpOmBreak;
class cpOmBreakTarget;
class cpOmCarrying;
class cpOmClanQuestBoard;
class cpOmDelivery;
class cpOmDoor;
class cpOmEXM;
class cpOmElfSW;
class cpOmErosionBlock;
class cpOmEventBoard;
class cpOmFall;
class cpOmFeed;
class cpOmFxBlock;
class cpOmGate;
class cpOmHakuryuu;
class cpOmHeal;
class cpOmJukeBox;
class cpOmKeep;
class cpOmLadder;
class cpOmLadderEx;
class cpOmLever;
class cpOmMapErase;
class cpOmMelgoda;
class cpOmMotionSet;
class cpOmMoveFloor;
class cpOmMoveWall;
class cpOmNav;
class cpOmNoticeBorad;
class cpOmOldDoor;
class cpOmOldSw;
class cpOmOneWay;
class cpOmPlPowerUp;
class cpOmRange;
class cpOmRanking;
class cpOmRim;
class cpOmShip;
class cpOmSpa;
class cpOmTegakariChk;
class cpOmText;
class cpOmWall;
class cpOmWarehouse;
class cpOmWarp;
class cpOmWeatherNews;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using TICKET = cArcLoaderBase*;
using _Sizet = long unsigned int;
using f32 = float;
using u32 = unsigned int;
namespace nCollision { using SBC_HANDLE = u32; }
using s32 = int;
using size_t = _Sizet;
using u8 = unsigned char;

class cpOmBase : public cpComponent
{
    friend class cpOmEventBoard;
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
    cpOmBase();
    virtual ~cpOmBase();
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void updatePtr();  // vtable slot 9
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    bool isCanTouch(uDDOModel* pu);
    bool isUIOpen();
    bool reqDialog(s32 dialogType, MT_CTSTR mainMsg, s32 defPos, MT_CTSTR choice1, MT_CTSTR choice2, MT_CTSTR choice3, MT_CTSTR choice4);
    bool reqDialogEx(MT_CTSTR title, s32 defPos, MT_CTSTR* pselect, u32 selectNum);
    bool reqText(u32 textType, u32 textNo, u32 questNo);
    cTalkMsgData* getMsgData(u32 textType, u32 textNo, u32 questNo);
    void createGUISingleton(const MtDTI* pDTI);
    void createGUISingleton(MT_CTSTR name);
    void deleteGUISingleton();
    bool isMoveGUISingleton();
    bool isEndGUISingleton();
private:
    void reqTextDialog(cTalkMsgData* pMsgData);
    void reqTextAnnounce(cTalkMsgData* pMsgData, u32 color);
public:
    virtual void initAction(uOmModel* puom);  // vtable slot 18
    bool isAreaMaster();
    bool hasKeyNo(u32 keyNo, bool isUse);
    void setPLAct(u32 actNo, bool isLoop);
    bool getLinkNav();
    void setLinkNav(bool islink);
    void setLinkNavEnd(bool islink);
    void setLinkNavExt(bool islink, bool update_obb, bool force_update);
    bool getUseItem();
    void setUseItem(bool isUsed);
    void setUseItemRno(bool isUsed, u32 rno);
    void setRno(u32 rno);
    void setRnoGimmick(u32 rno);
    void setGimmick(bool isUsed);
public:
    uOmModel* mpModel;  // offset: 0x50
    uDDOModel* mpTouchUnit;  // offset: 0x58
    bool mbSlave;  // offset: 0x60
    MtString mMessage;  // offset: 0x68
    bool mbDialog;  // offset: 0x70
protected:
    uGUIBase* mpGUISingleton;  // offset: 0x78
public:
    bool mbAreaMaster;  // offset: 0x80
    bool mbLoopAct;  // offset: 0x81
    bool mbFirst;  // offset: 0x82
    bool mbLinkNav;  // offset: 0x83
    bool mbNavEnd;  // offset: 0x84
    MtGeomOBB mNavOBB;  // offset: 0x90
    static MyDTI DTI;
};

class cpOmBaseEx : public cpOmBase
{
public:
    enum
    {
        MES_TYPE_OK = 0,
        MES_TYPE_TIMER = 1,
        MES_TYPE_SELECT = 2,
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
    cpOmBaseEx();
    virtual ~cpOmBaseEx();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    void reqSysDialog2(u32 text, u32 keyNo);
    void reqSysDialog3(u32 text, u32 keyNo);
public:
    u32 mRno;  // offset: 0xf0
    u8 mMesType;  // offset: 0xf4
    f32 mMesTimer;  // offset: 0xf8
    static MyDTI DTI;
};

class cpOmBath : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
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
    cpOmBath();
    virtual ~cpOmBath();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
public:
    u32 mRno;  // offset: 0xf0
    bool mbDone;  // offset: 0xf4
    cGeneralPointPtr mpPoint;  // offset: 0xf8
    static MyDTI DTI;
};

class cpOmBowlOfLife : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
        RNO_ABSORB = 2,
        RNO_WAIT2 = 3,
        RNO_FULL = 4,
        RNO_FINISH = 5,
        RNO_END = 6,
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
    cpOmBowlOfLife();
    virtual ~cpOmBowlOfLife();
    virtual void move();  // vtable slot 7
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmBreak : public cpOmBase
{
public:
    enum
    {
        RNO_WAIT = 0,
        RNO_BREAK = 1,
        RNO_BREAK2 = 2,
        RNO_BREAK3 = 3,
        RNO_BREAK4 = 4,
        RNO_BREAK_WAIT = 5,
        RNO_BREAK_WAIT2 = 6,
        RNO_BREAK_WAIT3 = 7,
        RNO_BROKEN = 8,
        RNO_BREAK_RECEIVE = 9,
        RNO_END = 10,
    };
    enum
    {
        ACT_INVALID = 0,
        ACT_WAIT = 1,
        ACT_BREAK = 2,
        ACT_NUM = 3,
    };
public:
    class MyDTI;
    class ActWait;
    class ActBreak;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ActWait : public cAction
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
        ActWait();
        virtual ~ActWait() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActBreak : public cAction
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
        ActBreak();
        virtual ~ActBreak() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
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
    cpOmBreak();
    virtual ~cpOmBreak();
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void initAction(uOmModel* puom);  // vtable slot 18
public:
    u32 mRno;  // offset: 0xf0
    f32 mBreakWait;  // offset: 0xf4
    u32 mKillNodeCount;  // offset: 0xf8
    bool mbBroken;  // offset: 0xfc
    static MyDTI DTI;
};

class cpOmBreakTarget : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_BREAK = 2,
        RNO_BROKEN = 3,
        RNO_BROKEN_WAIT = 4,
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
    cpOmBreakTarget();
    virtual ~cpOmBreakTarget();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    u32 mBreakHitNum;  // offset: 0xf0
    u32 mHitNum;  // offset: 0xf4
    u32 mRno;  // offset: 0xf8
    static MyDTI DTI;
};

class cpOmCarrying : public cpOmBase
{
public:
    enum
    {
        ACT_INVALID = 0,
        ACT_WAIT = 1,
        ACT_CATCH = 2,
        ACT_THROW = 3,
        ACT_PUT = 4,
        ACT_DROP = 5,
        ACT_VANISH = 6,
        ACT_NUM = 7,
    };
public:
    class MyDTI;
    class ActWait;
    class ActCatch;
    class ActThrow;
    class ActPut;
    class ActDrop;
    class ActVanish;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ActWait : public cAction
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
        ActWait();
        virtual ~ActWait() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActCatch : public cAction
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
        ActCatch();
        virtual ~ActCatch() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActThrow : public cAction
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
        ActThrow();
        virtual ~ActThrow() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
        void callbackCollide(const cPhysicsContactInfo* pInfo);
    public:
        bool mbReceive;  // offset: 0x24
        static MyDTI DTI;
    };
public:
    class ActPut : public cAction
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
        ActPut();
        virtual ~ActPut() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActDrop : public cAction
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
        ActDrop();
        virtual ~ActDrop() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
        void callbackCollide(const cPhysicsContactInfo* pInfo);
    public:
        bool mbReceive;  // offset: 0x24
        static MyDTI DTI;
    };
public:
    class ActVanish : public cAction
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
        ActVanish();
        virtual ~ActVanish() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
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
    cpOmCarrying();
    virtual ~cpOmCarrying();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    virtual void initAction(uOmModel* puom);  // vtable slot 18
public:
    static MyDTI DTI;
};

class cpOmClanQuestBoard : public cpOmBase
{
public:
    enum
    {
        RNO_WAIT = 0,
        RNO_TOUCH = 1,
        RNO_GUI_REQ = 2,
        RNO_GUI_WAIT = 3,
        RNO_ERROR_NOTNOW = 4,
        RNO_END = 5,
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
    cpOmClanQuestBoard();
    virtual ~cpOmClanQuestBoard();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setBoardID(s32);
    u32 getBoardID() const;
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
public:
    u32 mRno;  // offset: 0xf0
private:
    u32 mBoardID;  // offset: 0xf4
public:
    static MyDTI DTI;
};

class cpOmDelivery : public cpOmBase
{
public:
    enum
    {
        ACT_INVALID = 0,
        ACT_WAIT = 1,
        ACT_TOUCH = 2,
        ACT_NUM = 3,
    };
public:
    class MyDTI;
    class ActWait;
    class ActTouch;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ActWait : public cAction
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
        ActWait();
        virtual ~ActWait() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActTouch : public cAction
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
        ActTouch();
        virtual ~ActTouch() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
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
    cpOmDelivery();
    virtual ~cpOmDelivery();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    virtual void initAction(uOmModel* puom);  // vtable slot 18
public:
    static MyDTI DTI;
};

class cpOmDoor : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_TOUCH = 2,
        RNO_TOUCH_WAIT = 3,
        RNO_GUI_USE_KEY_WAIT = 4,
        RNO_UNLOCK_WAIT = 5,
        RNO_OPEN = 6,
        RNO_OPEN_WAIT = 7,
        RNO_GUI_WAIT = 8,
        RNO_SELECT_SETUP = 9,
        RNO_SELECT_WAIT = 10,
        RNO_SELECT_LEADER_BOOT = 11,
        RNO_SELECT_LEADER_READY = 12,
        RNO_SELECT_LEADER_READY_CANCEL = 13,
        RNO_SELECT_LEADER_GO = 14,
        RNO_SELECT_LEADER_GO2 = 15,
        RNO_SELECT_READY = 16,
        RNO_SELECT_READY_CANCEL = 17,
        RNO_OPEN_MOT_WAIT = 18,
        RNO_OPENED = 19,
        RNO_OPENED_WAIT = 20,
        RNO_OPEN_CANSEL = 21,
        RNO_CANSEL_WAIT = 22,
        RNO_ADVANCE_WAIT = 23,
        RNO_END = 24,
    };
    enum
    {
        MES_TYPE_OK = 0,
        MES_TYPE_TIMER = 1,
        MES_TYPE_SELECT = 2,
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
    cpOmDoor();
    virtual ~cpOmDoor();
    virtual void kill();  // vtable slot 8
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    void reqSysDialog(u32 text);
    void reqSysDialog2(u32 text, u32 keyNo);
    bool reqSysDialog(u32 text, u32 type);
    bool reqSysDialog(u32 text, u32 type, u32 keyNo);
    void reqSysSelectDialog(u32 text, u32 defPos);
    void setTouchCol(bool v);
    void setUseItemRnoDoor(bool isUsed, u32 rno, bool isOpposite);
    virtual void updateEfcHandle();  // vtable slot 10
    void setTouchPRT(uDDOModel* pUnit);
    virtual void cancelTouch();  // vtable slot 17
    void movePRT();
    void updateDispKey();
public:
    u32 mRno;  // offset: 0xf0
    f32 mColliOffTimer;  // offset: 0xf4
    uBaseModel* mpuBaseModel;  // offset: 0xf8
    bool mIsReadyAll;  // offset: 0x100
    bool mIsReady;  // offset: 0x101
    u8 mMesType;  // offset: 0x102
    f32 mMesTimer;  // offset: 0x104
    bool mbPRT;  // offset: 0x108
    s32 mTouchType;  // offset: 0x10c
    bool mbTouchCol;  // offset: 0x110
    bool mbOpen;  // offset: 0x111
    cEfcHandle* mpEfcHandle;  // offset: 0x118
    bool mbPRTCol;  // offset: 0x120
    static MyDTI DTI;
};

class cpOmEXM : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_DIVIDE = 2,
        RNO_DIVIDE_WAIT = 3,
        RNO_OK = 4,
        RNO_FALSE = 5,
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
    cpOmEXM();
    virtual ~cpOmEXM();
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmElfSW : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
        RNO_OPEN = 2,
        RNO_OPENED = 3,
        RNO_END = 4,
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
    cpOmElfSW();
    virtual ~cpOmElfSW();
    virtual void move();  // vtable slot 7
    virtual void updateEfcHandle();  // vtable slot 10
public:
    u32 mRno;  // offset: 0xf0
    u32 mPLCount;  // offset: 0xf4
    f32 mRadius;  // offset: 0xf8
    bool mbOnMyPL;  // offset: 0xfc
    cGeneralPointPtr mpPoint;  // offset: 0x100
    static MyDTI DTI;
};

class cpOmErosionBlock : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_OPEN = 2,
        RNO_OPENED = 3,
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
    cpOmErosionBlock();
    virtual ~cpOmErosionBlock();
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmEventBoard : public cpOmBase
{
public:
    enum
    {
        ACT_INVALID = 0,
        ACT_WAIT = 1,
        ACT_TOUCH = 2,
        ACT_NUM = 3,
    };
public:
    class MyDTI;
    class ActWait;
    class ActTouch;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ActWait : public cAction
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
        ActWait();
        virtual ~ActWait() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActTouch : public cAction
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
        ActTouch();
        virtual ~ActTouch() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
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
    cpOmEventBoard();
    virtual ~cpOmEventBoard();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    void createGUI();
    virtual void initAction(uOmModel* puom);  // vtable slot 18
public:
    static MyDTI DTI;
};

class cpOmFall : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
        RNO_FALL = 2,
        RNO_FALLED = 3,
        RNO_END = 4,
    };
    enum
    {
        RNO2_WAIT = 0,
        RNO2_FALL_WAIT = 1,
        RNO2_END = 2,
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
    cpOmFall();
    virtual ~cpOmFall();
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    u32 mRno;  // offset: 0xf0
    u32 mRno2;  // offset: 0xf4
    f32 mRadius;  // offset: 0xf8
    f32 mHeight;  // offset: 0xfc
    f32 mBreakHeight;  // offset: 0x100
    bool mbOnMyPL;  // offset: 0x104
    f32 mSpeed;  // offset: 0x108
    f32 mAcce;  // offset: 0x10c
    f32 mNowSpeed;  // offset: 0x110
    f32 mNowHeight;  // offset: 0x114
    MtVector3 mStartPos;  // offset: 0x120
    bool mbReset;  // offset: 0x130
    f32 mDiffuseColorCtr;  // offset: 0x134
    static MyDTI DTI;
};

class cpOmFeed : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_TOUCH = 2,
        RNO_GUI_REQ = 3,
        RNO_GUI_WAIT = 4,
        RNO_END = 5,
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
    cpOmFeed();
    virtual ~cpOmFeed();
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmFxBlock : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_OPEN = 2,
        RNO_OPENED = 3,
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
    cpOmFxBlock();
    virtual ~cpOmFxBlock();
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmGate : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_NEAR = 1,
        RNO_FAR = 2,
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
    cpOmGate();
    virtual ~cpOmGate();
    virtual void updatePtr();  // vtable slot 9
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
public:
    u32 mRno;  // offset: 0xf0
    uDayNightInfiniteLight* mpuLight;  // offset: 0xf8
    static MyDTI DTI;
};

class cpOmHakuryuu : public cpOmBase
{
public:
    enum
    {
        STATUS_WAIT = 0,
        STATUS_BOOT = 1,
        STATUS_TALK = 2,
    };
    enum
    {
        MOT_WAIT_TOP = 0,
        MOT_BOOT_TOP = 4,
        MOT_BOOT_RET_TOP = 8,
        MOT_TALK_TOP = 12,
        MOT_TALK_RET_TOP = 16,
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
    cpOmHakuryuu();
    virtual ~cpOmHakuryuu();
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setWaitMotion();
    void setMotion(u32 mot);
public:
    u32 mRno;  // offset: 0xf0
    u32 mMot;  // offset: 0xf4
    u32 mStatus;  // offset: 0xf8
    static MyDTI DTI;
};

class cpOmHeal : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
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
    cpOmHeal();
    virtual ~cpOmHeal();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
public:
    u32 mRno;  // offset: 0xf0
    bool mbDone;  // offset: 0xf4
    cGeneralPointPtr mpPoint;  // offset: 0xf8
    static MyDTI DTI;
};

class cpOmJukeBox : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_GUI_SETUP = 2,
        RNO_GUI_SELECT = 3,
        RNO_GUI_END = 4,
        RNO_END = 5,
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
    cpOmJukeBox();
    virtual ~cpOmJukeBox();
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
public:
    u32 mRno;  // offset: 0xf0
    MtString mBgmName[16];  // offset: 0xf8
    static MyDTI DTI;
};

class cpOmKeep : public cpOmBase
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
    cpOmKeep();
    virtual ~cpOmKeep();
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
public:
    bool mbMenu;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmLadder : public cpComponent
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
    cpOmLadder();
    virtual ~cpOmLadder();
    virtual void updatePtr();  // vtable slot 9
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void compMoveAfter();
    void setupModelUnit();
    virtual void draw(cDraw* pDraw) {}  // vtable slot 15
public:
    uOmModel* mpuOm;  // offset: 0x50
    bool mbSetup;  // offset: 0x58
    u32 mHeight;  // offset: 0x5c
    cHitNode* mpHitNode[3];  // offset: 0x60
    f32 mOfsY[24];  // offset: 0x78
    static MyDTI DTI;
    static const u32 UnitNum = 24;
};

class cpOmLadderEx : public cpOmLadder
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
    cpOmLadderEx();
    virtual ~cpOmLadderEx();
    virtual void updatePtr();  // vtable slot 9
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void compMoveAfter();
    void setupModelUnit();
    virtual void draw(cDraw* pDraw);  // vtable slot 15
public:
    rModel* mprModel[3];  // offset: 0xd8
    uModel* mpuModel[24];  // offset: 0xf0
    static MyDTI DTI;
    static const u32 UnitNum = 24;
};

class cpOmLever : public cpOmBase
{
public:
    enum
    {
        ACT_INVALID = 0,
        ACT_WAIT = 1,
        ACT_TOUCH = 2,
        ACT_PULL = 3,
        ACT_PULLED = 4,
        ACT_NUM = 5,
    };
public:
    class MyDTI;
    class ActWait;
    class ActTouch;
    class ActPull;
    class ActPulled;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ActWait : public cAction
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
        ActWait();
        virtual ~ActWait() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActTouch : public cAction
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
        ActTouch();
        virtual ~ActTouch() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActPull : public cAction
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
        ActPull();
        virtual ~ActPull() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActPulled : public cAction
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
        ActPulled();
        virtual ~ActPulled() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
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
    cpOmLever();
    virtual ~cpOmLever();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    virtual void initAction(uOmModel* puom);  // vtable slot 18
public:
    bool mbPull;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmMapErase : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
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
    cpOmMapErase();
    virtual ~cpOmMapErase();
    virtual void move();  // vtable slot 7
public:
    u32 mRno;  // offset: 0xf0
    bool mbDone;  // offset: 0xf4
    static MyDTI DTI;
};

class cpOmMelgoda : public cpOmBase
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
    cpOmMelgoda();
    virtual ~cpOmMelgoda();
    virtual void move();  // vtable slot 7
public:
    u32 mRno;  // offset: 0xf0
    MtVector3 mCenter;  // offset: 0x100
    f32 mMin;  // offset: 0x110
    f32 mMax;  // offset: 0x114
    f32 mSpeed;  // offset: 0x118
    f32 mTimer;  // offset: 0x11c
    static MyDTI DTI;
};

class cpOmMotionSet : public cpOmBase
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
    cpOmMotionSet();
    virtual ~cpOmMotionSet();
    virtual void move();  // vtable slot 7
    void setMotion(u32 category, u32 no);
public:
    bool mIsActive;  // offset: 0xf0
private:
    s32 mMotIndex;  // offset: 0xf4
    f32 mMotTimer;  // offset: 0xf8
    u32 mMotCategory;  // offset: 0xfc
    u32 mMotNo;  // offset: 0x100
public:
    static MyDTI DTI;
};

class cpOmMoveFloor : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_MOVE = 2,
        RNO_MOVE_WAIT = 3,
        RNO_MOVED = 4,
        RNO_MOVED_WAIT = 5,
        RNO_WAIT2 = 6,
        RNO_MOVE2 = 7,
        RNO_MOVE_WAIT2 = 8,
        RNO_MOVED2 = 9,
        RNO_MOVED_WAIT2 = 10,
        RNO_RESET_WAIT = 11,
        RNO_END = 12,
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
    cpOmMoveFloor();
    virtual ~cpOmMoveFloor();
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmMoveWall : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_MOVE = 2,
        RNO_MOVE_WAIT = 3,
        RNO_MOVED = 4,
        RNO_MOVED_WAIT = 5,
        RNO_RESET_WAIT = 6,
        RNO_END = 7,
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
    cpOmMoveWall();
    virtual ~cpOmMoveWall();
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmNav : public cpOmBase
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
    cpOmNav();
    virtual ~cpOmNav();
    virtual void move();  // vtable slot 7
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmNoticeBorad : public cpOmBase
{
public:
    enum
    {
        ACT_INVALID = 0,
        ACT_WAIT = 1,
        ACT_TOUCH = 2,
        ACT_NUM = 3,
    };
public:
    class MyDTI;
    class ActWait;
    class ActTouch;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ActWait : public cAction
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
        ActWait();
        virtual ~ActWait() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActTouch : public cAction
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
        ActTouch();
        virtual ~ActTouch() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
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
    cpOmNoticeBorad();
    virtual ~cpOmNoticeBorad();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    void setBoardID(s32);
    u32 getBoardID() const;
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    virtual void initAction(uOmModel* puom);  // vtable slot 18
private:
    u32 mBoardID;  // offset: 0xf0
public:
    static MyDTI DTI;
};

class cpOmOldDoor : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_OPEN = 2,
        RNO_OPEN_WAIT = 3,
        RNO_OPENED = 4,
        RNO_END = 5,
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
    cpOmOldDoor();
    virtual ~cpOmOldDoor();
    virtual void move();  // vtable slot 7
public:
    u32 mRno;  // offset: 0xf0
    bool mbChgFx[3];  // offset: 0xf4
    static MyDTI DTI;
};

class cpOmOldSw : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_OPEN = 2,
        RNO_OPEN_WAIT = 3,
        RNO_OPENED = 4,
        RNO_OPENED_WAIT = 5,
        RNO_END = 6,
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
    cpOmOldSw();
    virtual ~cpOmOldSw();
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
    virtual void updateEfcHandle();  // vtable slot 10
public:
    u32 mRno;  // offset: 0xf0
    f32 mRadius;  // offset: 0xf4
    static MyDTI DTI;
};

class cpOmOneWay : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_GUI_SETUP = 2,
        RNO_GUI_SELECT = 3,
        RNO_GUI_END = 4,
        RNO_OPEN = 5,
        RNO_OPENED = 6,
        RNO_END = 7,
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
    cpOmOneWay();
    virtual ~cpOmOneWay();
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmPlPowerUp : public cpOmBase
{
public:
    enum
    {
        RNO_WAIT_ENTRY = 0,
        RNO_ITEM_CHECK_INIT = 1,
        RNO_ITEM_CHECK_WAIT = 2,
        RNO_ITEM_CHECK_END = 3,
        RNO_WAIT_SYS_DIALOG_INIT = 4,
        RNO_WAIT_SYS_DIALOG_WAIT = 5,
        RNO_WAIT_SYS_DIALOG_END = 6,
        RNO_ITEM_USE_CHECK_INIT = 7,
        RNO_ITEM_USE_CHECK_WAIT = 8,
        RNO_POWER_UP = 9,
        RNO_END_DIALOG_DISP_WAIT = 10,
        RNO_END = 11,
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
    cpOmPlPowerUp();
    virtual ~cpOmPlPowerUp();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
protected:
    void reqItemHaveCheck();
    void reqItemUseCheck();
    void itemReqResult(void* param);
    void itemUseReqResult(void* param);
public:
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void updatePtr();  // vtable slot 9
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    void initDialog();
protected:
    uOmModel* mpModel;  // offset: 0xf0
    u32 mRno;  // offset: 0xf8
    uDDOModel* mpTouchUnit;  // offset: 0x100
    uGUIDogmaOrb* mpGUIDogmaOrb;  // offset: 0x108
    bool mItemChkResult;  // offset: 0x110
public:
    static MyDTI DTI;
};

class cpOmRange : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
        RNO_INSIDE = 2,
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
    cpOmRange();
    virtual ~cpOmRange();
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    u32 mRno;  // offset: 0xf0
    f32 mRange;  // offset: 0xf4
    u32 mGrp;  // offset: 0xf8
    bool mIsAll;  // offset: 0xfc
    bool mIsOneTime;  // offset: 0xfd
    static MyDTI DTI;
};

class cpOmRanking : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
        RNO_GUI_WAIT = 2,
        RNO_END = 3,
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
    cpOmRanking();
    virtual ~cpOmRanking();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    void createGUI();
public:
    u32 mRno;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmRim : public cpOmBase
{
public:
    enum
    {
        ACT_INVALID = 0,
        ACT_WAIT = 1,
        ACT_TOUCH = 2,
        ACT_NUM = 3,
    };
public:
    class MyDTI;
    class ActWait;
    class ActTouch;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ActWait : public cAction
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
        ActWait();
        virtual ~ActWait() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActTouch : public cAction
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
        ActTouch();
        virtual ~ActTouch() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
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
    cpOmRim();
    virtual ~cpOmRim();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    virtual void initAction(uOmModel* puom);  // vtable slot 18
public:
    u32 mERNo;  // offset: 0xf0
    f32 mAnimFrame;  // offset: 0xf4
    static MyDTI DTI;
};

class cpOmShip : public cpOmBase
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
    cpOmShip();
    virtual ~cpOmShip();
    virtual void move();  // vtable slot 7
public:
    u32 mRno;  // offset: 0xf0
    MtVector3 mCenter;  // offset: 0x100
    f32 mMin;  // offset: 0x110
    f32 mMax;  // offset: 0x114
    f32 mSpeed;  // offset: 0x118
    f32 mTimer;  // offset: 0x11c
    static MyDTI DTI;
};

class cpOmSpa : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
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
    cpOmSpa();
    virtual ~cpOmSpa();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
public:
    u32 mRno;  // offset: 0xf0
    bool mbDone;  // offset: 0xf4
    static MyDTI DTI;
};

class cpOmTegakariChk : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
        RNO_SETUP = 2,
        RNO_REQ_SERVER = 3,
        RNO_WAIT_SERVER = 4,
        RNO_GUI_SETUP = 5,
        RNO_GUI_GROUP_LIST_SETUP = 6,
        RNO_GUI_GROUP_LIST_WAIT = 7,
        RNO_GUI_ABOUT_CLUE = 8,
        RNO_GUI_CLUE_LIST_SETUP = 9,
        RNO_GUI_CLUE_LIST_WAIT = 10,
        RNO_GUI_CLUE_DETAIL = 11,
        RNO_GUI_END = 12,
        RNO_END = 13,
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
    cpOmTegakariChk();
    virtual ~cpOmTegakariChk();
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
private:
    uGUISystemMsg* createSystemMsg();
    MT_CTSTR getMsg(u32 index);
private:
    u32 mRno;  // offset: 0xf0
    TICKET mTicket;  // offset: 0xf8
    s32 mGroupPos;  // offset: 0x100
    s32 mCluePos;  // offset: 0x104
    rGUIMessage* mpGMDRes;  // offset: 0x108
public:
    static MyDTI DTI;
};

class cpOmText : public cpOmBase
{
public:
    enum
    {
        RNO_WAIT = 0,
        RNO_TOUCH = 1,
        RNO_GUI_REQ = 2,
        RNO_GUI_WAIT = 3,
        RNO_END = 4,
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
    cpOmText();
    virtual ~cpOmText();
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
public:
    u32 mRno;  // offset: 0xf0
    u32 mTextType;  // offset: 0xf4
    u32 mTextNo;  // offset: 0xf8
    u32 mQuestNo;  // offset: 0xfc
    bool mIsFinish;  // offset: 0x100
    static MyDTI DTI;
};

class cpOmWall : public cpOmBase
{
public:
    enum
    {
        RNO_INIT = 0,
        RNO_WAIT = 1,
        RNO_END = 2,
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
    cpOmWall();
    virtual ~cpOmWall();
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    u32 mRno;  // offset: 0xf0
    u32 mWallType;  // offset: 0xf4
    sCollision::SBC_HANDLE mhSbc;  // offset: 0xf8
    static MyDTI DTI;
};

class cpOmWarehouse : public cpOmBase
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
    cpOmWarehouse();
    virtual ~cpOmWarehouse();
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    virtual void updatePtr();  // vtable slot 9
    void createGUI(bool isBaggage);
    void releaseGUI();
public:
    uGUIBase* mpGUIWarehouse;  // offset: 0xf0
    static MyDTI DTI;
};

class cpOmWarp : public cpOmBaseEx
{
    friend class uGUIGaugeNpc;
public:
    enum
    {
        RNO_WAIT = 0,
        RNO_MSG = 1,
        RNO_SELECT = 2,
        RNO_GUI_WAIT = 3,
        RNO_GUI_USE_KEY_WAIT = 4,
        RNO_MSG_CREATE = 5,
        RNO_END = 6,
        RNO_ERROR = 7,
        RNO_ERROR_SELECT = 8,
        RNO_ERROR_END = 9,
        RNO_LOST_CHECK = 10,
    };
public:
    class MyDTI;
    struct stWarpParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stWarpParam
    {
    public:
        u32 mStageNo;  // offset: 0x0
        u32 mStartPosNo;  // offset: 0x4
        u32 mQuestNo;  // offset: 0x8
        u32 mFlagNo;  // offset: 0xc
        u32 mSpotId;  // offset: 0x10
        u32 mSpotMessId;  // offset: 0x14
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
    cpOmWarp();
    virtual ~cpOmWarp();
    virtual void kill();  // vtable slot 8
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void updatePtr();  // vtable slot 9
    void getStageName(MtString& stgName, u8& recLv, const stWarpParam* param);
    void jumpStage(u32 stageNo, u32 startPos);
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    void updateDispKey();
    bool isReleasedWarpPoint(u32 warpPointId);
    void setAnimFrame(f32 frame);
    bool IsValidWarpParam(const stWarpParam& warpParam);
    const stWarpParam* getWarpParam(u32 warpIndex) const;
    u32 getWarpNum() const;
    static bool IsUseSpotName(const stWarpParam& param);
    bool isEnableStageJump();
protected:
    uDDOModel* mpTouchUnit;  // offset: 0x100
    u32 mRno;  // offset: 0x108
    MtString mMessage;  // offset: 0x110
    MtString mChoice[4];  // offset: 0x118
    stWarpParam mWarpParam[3];  // offset: 0x138
    stWarpParam mWarpParamChoice[4];  // offset: 0x180
    u32 mWarpNum;  // offset: 0x1e0
    u32 mChoiceNum;  // offset: 0x1e4
    u32 mChoiceNo;  // offset: 0x1e8
public:
    f32 mAnimFrame;  // offset: 0x1ec
    uBaseModel* mpuBaseModel;  // offset: 0x1f0
    static MyDTI DTI;
private:
    static const u32 OM_PAWN_DOOR_ID = 511140;
};

class cpOmWeatherNews : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_REQ_SERVER = 2,
        RNO_WAIT_SERVER = 3,
        RNO_GUI_SETUP = 4,
        RNO_GUI_WAIT = 5,
        RNO_GUI_END = 6,
        RNO_END = 7,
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
    cpOmWeatherNews();
    virtual ~cpOmWeatherNews();
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
private:
    MT_CTSTR getMsg(u32 index);
public:
    u32 mRno;  // offset: 0xf0
private:
    rGUIMessage* mpGMDRes;  // offset: 0xf8
    bool mIsOtenkiMotion;  // offset: 0x100
public:
    static MyDTI DTI;
};

class cpOmAloneWarp : public cpOmWarp
{
public:
    enum
    {
        RNO_WAIT = 0,
        RNO_MSG = 1,
        RNO_SELECT = 2,
        RNO_GUI_WAIT = 3,
        RNO_GUI_USE_KEY_WAIT = 4,
        RNO_MSG_CREATE = 5,
        RNO_END = 6,
        RNO_ERROR = 7,
        RNO_ERROR_SELECT = 8,
        RNO_ERROR_END = 9,
        RNO_LOST_CHECK = 10,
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
    cpOmAloneWarp();
    virtual ~cpOmAloneWarp();
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
public:
    bool mbWarpReq;  // offset: 0x1f8
    static MyDTI DTI;
};

class cpOmBadStatus : public cpOmBase
{
public:
    enum
    {
        RNO_SETUP = 0,
        RNO_WAIT = 1,
        RNO_BREAK = 2,
        RNO_BROKEN = 3,
        RNO_BROKEN_WAIT = 4,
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
    cpOmBadStatus();
    virtual ~cpOmBadStatus();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void kill();  // vtable slot 8
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void killBadStatus();
public:
    f32 mBadRadius;  // offset: 0xf0
    f32 mBadHeight;  // offset: 0xf4
    MtVector3 mBadPos;  // offset: 0x100
    bool mbFxCam;  // offset: 0x110
    u32 mBreakHitNum;  // offset: 0x114
    u32 mHitNum;  // offset: 0x118
    f32 mShlTimer;  // offset: 0x11c
    bool mbEnablePitch;  // offset: 0x120
    s32 mPitch;  // offset: 0x124
    u32 mRno;  // offset: 0x128
    static MyDTI DTI;
};

inline void* cpOmAloneWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmBadStatus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmBaseEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmBath::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmBowlOfLife::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmBreak::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmBreak::ActWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmBreak::ActWait::ActWait() {
}

inline void* cpOmBreak::ActBreak::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmBreak::ActBreak::ActBreak() {
}

inline void* cpOmBreakTarget::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmCarrying::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmCarrying::ActWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmCarrying::ActWait::ActWait() {
}

inline void* cpOmCarrying::ActCatch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmCarrying::ActCatch::ActCatch() {
}

inline void* cpOmCarrying::ActThrow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmCarrying::ActThrow::ActThrow() {
    this->mbReceive = false;
}

inline void* cpOmCarrying::ActPut::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmCarrying::ActPut::ActPut() {
}

inline void* cpOmCarrying::ActDrop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmCarrying::ActDrop::ActDrop() {
    this->mbReceive = false;
}

inline void* cpOmCarrying::ActVanish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmCarrying::ActVanish::ActVanish() {
}

inline void* cpOmClanQuestBoard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmDelivery::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmDelivery::ActWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmDelivery::ActWait::ActWait() {
}

inline void* cpOmDelivery::ActTouch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmDelivery::ActTouch::ActTouch() {
}

inline void* cpOmDoor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmEXM::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmElfSW::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmErosionBlock::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmEventBoard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmEventBoard::ActWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmEventBoard::ActWait::ActWait() {
}

inline void* cpOmEventBoard::ActTouch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmEventBoard::ActTouch::ActTouch() {
}

inline void* cpOmFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmFeed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmFxBlock::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmGate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmHakuryuu::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmHeal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmJukeBox::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmKeep::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmLadderEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmLever::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmLever::ActWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmLever::ActWait::ActWait() {
}

inline void* cpOmLever::ActTouch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmLever::ActTouch::ActTouch() {
}

inline void* cpOmLever::ActPull::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmLever::ActPull::ActPull() {
}

inline void* cpOmLever::ActPulled::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmLever::ActPulled::ActPulled() {
}

inline void* cpOmMapErase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmMelgoda::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmMotionSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmMoveFloor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmMoveWall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmNav::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmNoticeBorad::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmNoticeBorad::ActWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmNoticeBorad::ActWait::ActWait() {
}

inline void* cpOmNoticeBorad::ActTouch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmNoticeBorad::ActTouch::ActTouch() {
}

inline void* cpOmOldDoor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmOldSw::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmOneWay::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmPlPowerUp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cpOmPlPowerUp::initDialog() {
    this->mRno = 1;
}

inline void* cpOmRange::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmRanking::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmRim::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmRim::ActWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmRim::ActWait::ActWait() {
}

inline void* cpOmRim::ActTouch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmRim::ActTouch::ActTouch() {
}

inline void* cpOmShip::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmSpa::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmTegakariChk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmText::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmWall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmWarehouse::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmWeatherNews::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cOmControl.h"
#include "cTalkMsgData.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uOmModel.h"

inline void cpOmBase::createGUISingleton(MT_CTSTR name) {
    createGUISingleton(MtDTI::from(name, MtDTI::mDTI));
}

inline bool cpOmBase::getUseItem() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return false;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return false;
    }
    u32 v = pctrl->mPacket.mData.mUseItem;
    return v != 0;
}

inline bool cpOmBase::isAreaMaster() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return true;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return true;
    }
    if (pctrl->mLot.mAreaMasterNo == 0) {
        return true;
    }
    return mbAreaMaster;
}

inline void cpOmBase::reqTextAnnounce(cTalkMsgData* pMsgData, u32 color) {
    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(pMsgData->getMessage(), color, nullptr, nullptr, 0, 0, true);
}

inline void cpOmBase::setRno(u32 rno) {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    InsValue packet;
    packet.setU32(pctrl->mPacket.getU32());
    packet.mData.mRno = rno;
    pctrl->sendPacket(packet);
}

inline void cpOmBase::setRnoGimmick(u32 rno) {
    uOmModel* puom = mpModel;
    if (puom == nullptr) { return; }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) { return; }
    InsValue pack;
    pack.setU32(pctrl->mPacket.getU32());
    pack.mData.mRno = rno;
    pack.mData.mGimmick = 1;
    pctrl->sendPacket(pack);
}

inline u32 cpOmClanQuestBoard::getBoardID() const {
    return mBoardID;
}

inline cpOmEventBoard::cpOmEventBoard() {
    // unproven
}

inline void* cpOmEventBoard::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cpOmEventBoard::DTI)->memAlloc(sz, align, cpOmEventBoard::DTI.getID());
}

inline u32 cpOmNoticeBorad::getBoardID() const {
    return mBoardID;
}

inline bool cpOmWarp::IsUseSpotName(const cpOmWarp::stWarpParam& param) {
    return param.mSpotId != 0;
}

inline bool cpOmWarp::isReleasedWarpPoint(u32 warpPointId) {
    const cGUIExtNetMgr::WarpPoint& warp_point = static_cast<sGUIExt*>(sGUI::getInstance())->getWarpPointList();
    for (u32 i = 0; i < warp_point.Num; i++) {
        if (warp_point.Id[i] == warpPointId) {
            return true;
        }
    }
    return false;
}

inline MtAllocator* cpOmAloneWarp::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmAloneWarp::DTI);
}

inline void cpOmAloneWarp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmAloneWarp::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmBadStatus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmBadStatus::DTI);
}

inline void cpOmBadStatus::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmBadStatus::DTI)->memFree(p_addr);
}

inline void* cpOmBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmBase::DTI)->memAlloc(sz, align, ::cpOmBase::DTI.::MtDTI::getID());
}

inline void cpOmBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmBase::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmBaseEx::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmBaseEx::DTI);
}

inline void cpOmBaseEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmBaseEx::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmBath::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmBath::DTI);
}

inline void cpOmBath::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmBath::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmBowlOfLife::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmBowlOfLife::DTI);
}

inline void cpOmBowlOfLife::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmBowlOfLife::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmBreak::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmBreak::DTI);
}

inline void cpOmBreak::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmBreak::DTI)->memFree(p_addr);
}

inline void* cpOmBreak::ActWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmBreak::ActWait::DTI)->memAlloc(sz, align, ::cpOmBreak::ActWait::DTI.::MtDTI::getID());
}

inline void cpOmBreak::ActWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmBreak::ActWait::DTI)->memFree(p_addr);
}

inline void* cpOmBreak::ActBreak::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmBreak::ActBreak::DTI)->memAlloc(sz, align, ::cpOmBreak::ActBreak::DTI.::MtDTI::getID());
}

inline void cpOmBreak::ActBreak::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmBreak::ActBreak::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmBreakTarget::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmBreakTarget::DTI);
}

inline void cpOmBreakTarget::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmBreakTarget::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmCarrying::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmCarrying::DTI);
}

inline void cpOmCarrying::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmCarrying::DTI)->memFree(p_addr);
}

inline void* cpOmCarrying::ActWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActWait::DTI)->memAlloc(sz, align, ::cpOmCarrying::ActWait::DTI.::MtDTI::getID());
}

inline void cpOmCarrying::ActWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActWait::DTI)->memFree(p_addr);
}

inline void* cpOmCarrying::ActCatch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActCatch::DTI)->memAlloc(sz, align, ::cpOmCarrying::ActCatch::DTI.::MtDTI::getID());
}

inline void cpOmCarrying::ActCatch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActCatch::DTI)->memFree(p_addr);
}

inline void* cpOmCarrying::ActThrow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActThrow::DTI)->memAlloc(sz, align, ::cpOmCarrying::ActThrow::DTI.::MtDTI::getID());
}

inline void cpOmCarrying::ActThrow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActThrow::DTI)->memFree(p_addr);
}

inline void* cpOmCarrying::ActPut::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActPut::DTI)->memAlloc(sz, align, ::cpOmCarrying::ActPut::DTI.::MtDTI::getID());
}

inline void cpOmCarrying::ActPut::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActPut::DTI)->memFree(p_addr);
}

inline void* cpOmCarrying::ActDrop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActDrop::DTI)->memAlloc(sz, align, ::cpOmCarrying::ActDrop::DTI.::MtDTI::getID());
}

inline void cpOmCarrying::ActDrop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActDrop::DTI)->memFree(p_addr);
}

inline void* cpOmCarrying::ActVanish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActVanish::DTI)->memAlloc(sz, align, ::cpOmCarrying::ActVanish::DTI.::MtDTI::getID());
}

inline void cpOmCarrying::ActVanish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmCarrying::ActVanish::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmClanQuestBoard::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmClanQuestBoard::DTI);
}

inline void cpOmClanQuestBoard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmClanQuestBoard::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmDelivery::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmDelivery::DTI);
}

inline void cpOmDelivery::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmDelivery::DTI)->memFree(p_addr);
}

inline void* cpOmDelivery::ActWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmDelivery::ActWait::DTI)->memAlloc(sz, align, ::cpOmDelivery::ActWait::DTI.::MtDTI::getID());
}

inline void cpOmDelivery::ActWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmDelivery::ActWait::DTI)->memFree(p_addr);
}

inline void* cpOmDelivery::ActTouch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmDelivery::ActTouch::DTI)->memAlloc(sz, align, ::cpOmDelivery::ActTouch::DTI.::MtDTI::getID());
}

inline void cpOmDelivery::ActTouch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmDelivery::ActTouch::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmDoor::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmDoor::DTI);
}

inline void cpOmDoor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmDoor::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmEXM::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmEXM::DTI);
}

inline void cpOmEXM::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmEXM::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmElfSW::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmElfSW::DTI);
}

inline void cpOmElfSW::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmElfSW::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmErosionBlock::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmErosionBlock::DTI);
}

inline void cpOmErosionBlock::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmErosionBlock::DTI)->memFree(p_addr);
}

inline void cpOmEventBoard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmEventBoard::DTI)->memFree(p_addr);
}

inline void cpOmEventBoard::createGUI() {
    this->::cpOmBase::mpGUISingleton = static_cast<sGUIExt*>(::sGUI::mpInstance)->::sGUIExt::createEventBoard();
}

inline void* cpOmEventBoard::ActWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmEventBoard::ActWait::DTI)->memAlloc(sz, align, ::cpOmEventBoard::ActWait::DTI.::MtDTI::getID());
}

inline void cpOmEventBoard::ActWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmEventBoard::ActWait::DTI)->memFree(p_addr);
}

inline void* cpOmEventBoard::ActTouch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmEventBoard::ActTouch::DTI)->memAlloc(sz, align, ::cpOmEventBoard::ActTouch::DTI.::MtDTI::getID());
}

inline void cpOmEventBoard::ActTouch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmEventBoard::ActTouch::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmFall::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmFall::DTI);
}

inline void cpOmFall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmFall::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmFeed::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmFeed::DTI);
}

inline void cpOmFeed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmFeed::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmFxBlock::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmFxBlock::DTI);
}

inline void cpOmFxBlock::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmFxBlock::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmGate::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmGate::DTI);
}

inline void cpOmGate::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmGate::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmHakuryuu::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmHakuryuu::DTI);
}

inline void cpOmHakuryuu::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmHakuryuu::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmHeal::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmHeal::DTI);
}

inline void cpOmHeal::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmHeal::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmJukeBox::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmJukeBox::DTI);
}

inline void cpOmJukeBox::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmJukeBox::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmKeep::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmKeep::DTI);
}

inline void cpOmKeep::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmKeep::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmLadder::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmLadder::DTI);
}

inline void cpOmLadder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmLadder::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmLadderEx::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmLadderEx::DTI);
}

inline void cpOmLadderEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmLadderEx::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmLever::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmLever::DTI);
}

inline void cpOmLever::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmLever::DTI)->memFree(p_addr);
}

inline void* cpOmLever::ActWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmLever::ActWait::DTI)->memAlloc(sz, align, ::cpOmLever::ActWait::DTI.::MtDTI::getID());
}

inline void cpOmLever::ActWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmLever::ActWait::DTI)->memFree(p_addr);
}

inline void* cpOmLever::ActTouch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmLever::ActTouch::DTI)->memAlloc(sz, align, ::cpOmLever::ActTouch::DTI.::MtDTI::getID());
}

inline void cpOmLever::ActTouch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmLever::ActTouch::DTI)->memFree(p_addr);
}

inline void* cpOmLever::ActPull::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmLever::ActPull::DTI)->memAlloc(sz, align, ::cpOmLever::ActPull::DTI.::MtDTI::getID());
}

inline void cpOmLever::ActPull::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmLever::ActPull::DTI)->memFree(p_addr);
}

inline void* cpOmLever::ActPulled::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmLever::ActPulled::DTI)->memAlloc(sz, align, ::cpOmLever::ActPulled::DTI.::MtDTI::getID());
}

inline void cpOmLever::ActPulled::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmLever::ActPulled::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmMapErase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmMapErase::DTI);
}

inline void cpOmMapErase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmMapErase::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmMelgoda::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmMelgoda::DTI);
}

inline void cpOmMelgoda::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmMelgoda::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmMotionSet::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmMotionSet::DTI);
}

inline void cpOmMotionSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmMotionSet::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmMoveFloor::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmMoveFloor::DTI);
}

inline void cpOmMoveFloor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmMoveFloor::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmMoveWall::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmMoveWall::DTI);
}

inline void cpOmMoveWall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmMoveWall::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmNav::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmNav::DTI);
}

inline void cpOmNav::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmNav::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmNoticeBorad::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmNoticeBorad::DTI);
}

inline void cpOmNoticeBorad::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmNoticeBorad::DTI)->memFree(p_addr);
}

inline void* cpOmNoticeBorad::ActWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmNoticeBorad::ActWait::DTI)->memAlloc(sz, align, ::cpOmNoticeBorad::ActWait::DTI.::MtDTI::getID());
}

inline void cpOmNoticeBorad::ActWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmNoticeBorad::ActWait::DTI)->memFree(p_addr);
}

inline void* cpOmNoticeBorad::ActTouch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmNoticeBorad::ActTouch::DTI)->memAlloc(sz, align, ::cpOmNoticeBorad::ActTouch::DTI.::MtDTI::getID());
}

inline void cpOmNoticeBorad::ActTouch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmNoticeBorad::ActTouch::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmOldDoor::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmOldDoor::DTI);
}

inline void cpOmOldDoor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmOldDoor::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmOldSw::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmOldSw::DTI);
}

inline void cpOmOldSw::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmOldSw::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmOneWay::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmOneWay::DTI);
}

inline void cpOmOneWay::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmOneWay::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmPlPowerUp::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmPlPowerUp::DTI);
}

inline void cpOmPlPowerUp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmPlPowerUp::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmRange::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmRange::DTI);
}

inline void cpOmRange::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmRange::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmRanking::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmRanking::DTI);
}

inline void cpOmRanking::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmRanking::DTI)->memFree(p_addr);
}

inline void cpOmRanking::createGUI() {
    this->::cpOmBase::mpGUISingleton = static_cast<sGUIExt*>(::sGUI::mpInstance)->::sGUIExt::createRankingBoard();
}

inline MtAllocator* cpOmRim::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmRim::DTI);
}

inline void cpOmRim::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmRim::DTI)->memFree(p_addr);
}

inline void* cpOmRim::ActWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmRim::ActWait::DTI)->memAlloc(sz, align, ::cpOmRim::ActWait::DTI.::MtDTI::getID());
}

inline void cpOmRim::ActWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmRim::ActWait::DTI)->memFree(p_addr);
}

inline void* cpOmRim::ActTouch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmRim::ActTouch::DTI)->memAlloc(sz, align, ::cpOmRim::ActTouch::DTI.::MtDTI::getID());
}

inline void cpOmRim::ActTouch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmRim::ActTouch::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmShip::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmShip::DTI);
}

inline void cpOmShip::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmShip::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmSpa::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmSpa::DTI);
}

inline void cpOmSpa::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmSpa::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmTegakariChk::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmTegakariChk::DTI);
}

inline void cpOmTegakariChk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmTegakariChk::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmText::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmText::DTI);
}

inline void cpOmText::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmText::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmWall::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmWall::DTI);
}

inline void cpOmWall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmWall::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmWarehouse::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmWarehouse::DTI);
}

inline void cpOmWarehouse::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmWarehouse::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmWarp::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmWarp::DTI);
}

inline void cpOmWarp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmWarp::DTI)->memFree(p_addr);
}

inline MtAllocator* cpOmWeatherNews::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmWeatherNews::DTI);
}

inline void cpOmWeatherNews::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmWeatherNews::DTI)->memFree(p_addr);
}
