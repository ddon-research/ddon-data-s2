#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtProperty;
class MtPropertyList;
class MtSphere;
class MtUI;
class MtVector3;
class aStage;
class cCamImpBase;
class cContextPlayerInfo;
class cDamageMsg;
class cDraw;
class cGUIUtility;
class cMenuKeyConfig;
class cParticle;
class cParticleGenerator;
class cParticleGeneratorFilter;
class cQuestPersonalData;
class cSynchronization;
class cpCatchCtrl;
class cpEquip;
class cpErosionSuperEnemy;
class cpIKCtrl;
class cpJob02;
class cpJob06;
class cpOmHakuryuu;
class cpSoftBody;
class cpWorkRate;
namespace nFsm { class cCameraCtrl; }
class sCamera;
class sCollision;
class sControlManager;
class sEffect;
class sEffectExt;
class sGUIExt;
class sSoundExt;
class sUnit;
class sUnitManager;
class uActorModel;
class uArmor;
class uBaseEffect;
class uBaseModel;
class uCharacterEdit;
class uCharacterEditBase;
class uCnsLookAt;
class uCnsTinyChain;
class uConstraint;
class uDDOActorModelPl;
class uDDOModel;
class uDynamicSbc;
class uEditSaveLoadFlow;
class uEffect;
class uEffect2DExt;
class uEffectEmitter;
class uEffectExt;
class uEnemy;
class uFade;
class uFilter;
class uFullbodyIKHuman2;
class uFullbodyIKHumanDDO;
class uGUI;
class uGUIAreaMaster;
class uGUIArisenCard;
class uGUIBase;
class uGUIBazaar;
class uGUIBazaarItemSearch;
class uGUIBazaarPopItemList;
class uGUIBoxGachaInfo;
class uGUICaplinkFriendList;
class uGUICaplinkMenuBase;
class uGUICaplinkProfileEdit;
class uGUICaplinkTopMenu;
class uGUICaplinkTrophyReceive;
class uGUICharacterEdit;
class uGUIClanStatus;
class uGUICraft;
class uGUIDogmaOrb;
class uGUIGPShop;
class uGUIGPShopDialog;
class uGUIGameMenu;
class uGUIGaugeEnemy;
class uGUIGaugeNpcBase;
class uGUIMissionResult;
class uGUINewspaper;
class uGUIOption;
class uGUIPawnReview;
class uGUIPointer;
class uGUIPopRmcQuestInfo;
class uGUIQuestBoard;
class uGUIQuestDelivery;
class uGUIQuestList;
class uGUIRankUp;
class uGUIRetry;
class uGUIRimWarp;
class uGUISkill;
class uGUISkillLvUp;
class uGUIWarehouseSelect;
class uGrassWindDirection;
class uGrassWindPoint;
class uHuman;
class uHumanEnemy;
class uLantern;
class uLight;
class uModel;
class uMovie;
class uOmShell;
class uOmSwingModel;
class uPointShadowExt;
class uResidingCallDraw;
class uRigidBody;
class uScheduler;
class uScrollCollisionGeometry;
class uScrollCollisionGeometryGroupModel;
class uScrollCollisionGeometryModel;
class uScrollCollisionSbc;
class uShadow;
class uShlAlchemy;
class uShlAlchemyTrap;
class uShlBakuensen;
class uShlBase;
class uSimSoftBody;
class uSky;
class uSkyCloudModel;
class uSoundGenerator;
class uStageJointMdl;
class uStageMyRoom;
class uStagePartsCtrl;
class uStagePartsMdl;
class uStageRevivalPawn;
class uWeapon;

// Declarations
class cUnit;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cUnit : public MtObject
{
    friend class aStage;
    friend class cCamImpBase;
    friend class cContextPlayerInfo;
    friend class cDamageMsg;
    friend class cGUIUtility;
    friend class cMenuKeyConfig;
    friend class cParticle;
    friend class cParticleGenerator;
    friend class cParticleGeneratorFilter;
    friend class cQuestPersonalData;
    friend class cSynchronization;
    friend class cpCatchCtrl;
    friend class cpEquip;
    friend class cpErosionSuperEnemy;
    friend class cpIKCtrl;
    friend class cpJob02;
    friend class cpJob06;
    friend class cpOmHakuryuu;
    friend class cpSoftBody;
    friend class cpWorkRate;
    friend class nFsm::cCameraCtrl;
    friend class sCamera;
    friend class sCollision;
    friend class sControlManager;
    friend class sEffect;
    friend class sEffectExt;
    friend class sGUIExt;
    friend class sSoundExt;
    friend class sUnit;
    friend class sUnitManager;
    friend class uActorModel;
    friend class uArmor;
    friend class uBaseEffect;
    friend class uBaseModel;
    friend class uCharacterEdit;
    friend class uCharacterEditBase;
    friend class uCnsLookAt;
    friend class uCnsTinyChain;
    friend class uConstraint;
    friend class uDDOActorModelPl;
    friend class uDDOModel;
    friend class uDynamicSbc;
    friend class uEditSaveLoadFlow;
    friend class uEffect;
    friend class uEffect2DExt;
    friend class uEffectEmitter;
    friend class uEffectExt;
    friend class uEnemy;
    friend class uFade;
    friend class uFilter;
    friend class uFullbodyIKHuman2;
    friend class uFullbodyIKHumanDDO;
    friend class uGUI;
    friend class uGUIAreaMaster;
    friend class uGUIArisenCard;
    friend class uGUIBase;
    friend class uGUIBazaar;
    friend class uGUIBazaarItemSearch;
    friend class uGUIBazaarPopItemList;
    friend class uGUIBoxGachaInfo;
    friend class uGUICaplinkFriendList;
    friend class uGUICaplinkMenuBase;
    friend class uGUICaplinkProfileEdit;
    friend class uGUICaplinkTopMenu;
    friend class uGUICaplinkTrophyReceive;
    friend class uGUICharacterEdit;
    friend class uGUIClanStatus;
    friend class uGUICraft;
    friend class uGUIDogmaOrb;
    friend class uGUIGPShop;
    friend class uGUIGPShopDialog;
    friend class uGUIGameMenu;
    friend class uGUIGaugeEnemy;
    friend class uGUIGaugeNpcBase;
    friend class uGUIMissionResult;
    friend class uGUINewspaper;
    friend class uGUIOption;
    friend class uGUIPawnReview;
    friend class uGUIPointer;
    friend class uGUIPopRmcQuestInfo;
    friend class uGUIQuestBoard;
    friend class uGUIQuestDelivery;
    friend class uGUIQuestList;
    friend class uGUIRankUp;
    friend class uGUIRetry;
    friend class uGUIRimWarp;
    friend class uGUISkill;
    friend class uGUISkillLvUp;
    friend class uGUIWarehouseSelect;
    friend class uGrassWindDirection;
    friend class uGrassWindPoint;
    friend class uHuman;
    friend class uHumanEnemy;
    friend class uLantern;
    friend class uLight;
    friend class uModel;
    friend class uMovie;
    friend class uOmShell;
    friend class uOmSwingModel;
    friend class uPointShadowExt;
    friend class uResidingCallDraw;
    friend class uRigidBody;
    friend class uScheduler;
    friend class uScrollCollisionGeometry;
    friend class uScrollCollisionGeometryGroupModel;
    friend class uScrollCollisionGeometryModel;
    friend class uScrollCollisionSbc;
    friend class uShadow;
    friend class uShlAlchemy;
    friend class uShlAlchemyTrap;
    friend class uShlBakuensen;
    friend class uShlBase;
    friend class uSimSoftBody;
    friend class uSky;
    friend class uSkyCloudModel;
    friend class uSoundGenerator;
    friend class uStageJointMdl;
    friend class uStageMyRoom;
    friend class uStagePartsCtrl;
    friend class uStagePartsMdl;
    friend class uStageRevivalPawn;
    friend class uWeapon;
public:
    enum BEFLAG
    {
        BEFLAG_DISABLE = 0,
        BEFLAG_PRE_MOVE = 1,
        BEFLAG_MOVE = 2,
        BEFLAG_PRE_DELETE = 3,
        BEFLAG_DELETE = 4,
    };
    enum UNIT_ATTR
    {
        UATTR_MOVE = 1,
        UATTR_DRAW = 2,
        UATTR_SELECT = 4,
        UATTR_FIX = 8,
        UATTR_VISIBLE = 16,
    };
    enum DRAW_VIEW
    {
        VIEW_0 = 1,
        VIEW_1 = 2,
        VIEW_2 = 4,
        VIEW_3 = 8,
        VIEW_4 = 16,
        VIEW_5 = 32,
        VIEW_6 = 64,
        VIEW_7 = 128,
        VIEW_OVERLAY = 256,
        VIEW_COMMON = 512,
    };
public:
    class MyDTI;
    class cHardwareDispCtrl;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cHardwareDispCtrl : public MtObject
    {
        friend class uLight;
        friend class uShadow;
    public:
        enum UNIT_HDC_KIND_BIT
        {
            PS3_OFF_BIT = 1,
            PS4_OFF_BIT = 2,
            PC_OFF_BIT = 4,
        };
        enum UNIT_HDC_KIND_ID
        {
            PS3_ID = 0,
            PS4_ID = 1,
            PC_ID = 2,
            UNIT_HDC_KIND_MAX = 3,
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
        cHardwareDispCtrl();
        cHardwareDispCtrl(cUnit* pOwner);
        virtual ~cHardwareDispCtrl() {}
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
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual void init();  // vtable slot 6
        virtual void update();  // vtable slot 7
        virtual bool isDispOperateHard();  // vtable slot 8
        virtual bool isDispOperateHardOld();  // vtable slot 9
        void setFlag(UNIT_HDC_KIND_BIT set);
        void relFlag(UNIT_HDC_KIND_BIT set);
        void setHard(u32 HardId);
        u32 getFlag();
        u32 getOldFlag();
        u32 getHard();
        cUnit* getOwner();
    private:
        cUnit* mpOwner;  // offset: 0x8
        u32 mHard;  // offset: 0x10
        u32 mFlag;  // offset: 0x14
        u32 mOldFlag;  // offset: 0x18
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
    cUnit();
    virtual ~cUnit();
    virtual void setup();  // vtable slot 6
    s32 getMoveLine() const;
    u64 getUnitGroup() const;
    bool checkUnitGroup(u32 group) const;
    virtual u64 getDefaultUnitGroup() const;  // vtable slot 7
    virtual u64 getSystemUnitGroup() const;  // vtable slot 8
    virtual void move() {}  // vtable slot 9
    virtual void moveAfter() {}  // vtable slot 10
    virtual void sync() {}  // vtable slot 11
    virtual void draw(cDraw* pdraw) {}  // vtable slot 12
    virtual bool getBoundary(MtSphere* pdst);  // vtable slot 13
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual MT_CTSTR getName();  // vtable slot 14
    cUnit* getNextUnit() const;
    cUnit* getPrevUnit() const;
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {}  // vtable slot 15
    virtual void kill();  // vtable slot 16
    bool isEnable() const;
    void setFix(bool fix);
    void setMove(bool move);
    void setDraw(bool draw);
    void setDrawMode(u32 draw_mode);
    u32 getDrawMode() const;
    void setDrawView(u32 draw_scene);
    u32 getDrawView() const;
    f32 getDeltaTime() const;
    void setDeltaTime(f32 dt);
    u32 getBeFlag() const;
    void setSelect(bool);
    void setVisible(bool visible);
    bool isVisible() const;
    bool isSelect() const;
    bool isFix() const;
    bool isMove() const;
    bool isDraw() const;
    u32 getUnitParam() const;
    void setUnitParam(u32 v);
    virtual void updatePtr() {}  // vtable slot 17
    cUnit* getSelfPtr();
    u32 getUnitAttr() const;
    virtual void getDrawUnitState(u32& type, u32& priority) const;  // vtable slot 18
    virtual void callbackChangeVisibleTrueToFalse() {}  // vtable slot 19
    virtual u32 getUseCommandCacheNum();  // vtable slot 20
    virtual u32 getUseMaxCommandCacheNum();  // vtable slot 21
    virtual bool isPossibleDrawFromDrawBuffer();  // vtable slot 22
protected:
    virtual bool isEnableInstance() const;  // vtable slot 3
    void setBeFlag(u32 bf);
private:
    bool getTrans() const;
    void setUnitAttr(u32);
    void setMoveLine(u32 line);
    void setName(MT_CTSTR);
public:
    virtual cHardwareDispCtrl* createHardwareDispCtrl();  // vtable slot 23
    void deleteHardwareDispCtrl();
    cHardwareDispCtrl* getHardwareDispCtrl();
    void setHardwareDispCtrl(cHardwareDispCtrl* set);
protected:
    union
    {
    public:
        u32 mRno;  // offset: 0x0
        struct
        {
        public:
            u32 mRno0 : 8;  // offset: 0x0
            u32 mRno1 : 8;  // offset: 0x0
            u32 mRno2 : 8;  // offset: 0x0
            u32 mRno3 : 8;  // offset: 0x0
        };  // offset: 0x0
    };  // offset: 0x8
    u32 mUnitParam;  // offset: 0xc
private:
    u32 mBeFlag : 3;  // offset: 0x10
    u32 mMoveLine : 7;  // offset: 0x10
    u32 mUnitAttr : 6;  // offset: 0x10
    u32 mDrawView : 10;  // offset: 0x10
    u32 mDrawMode;  // offset: 0x14
    cUnit* mpNextUnit;  // offset: 0x18
    cUnit* mpPrevUnit;  // offset: 0x20
    f32 mDeltaTime;  // offset: 0x28
    u64 mUnitGroup;  // offset: 0x30
    u32 padding[2];  // offset: 0x38
    cHardwareDispCtrl* mpHardwareDispCtrl;  // offset: 0x40
public:
    static MyDTI DTI;
};

inline void* cUnit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 cUnit::getMoveLine() const {
    return static_cast<s32>(this->mMoveLine);
}

inline u64 cUnit::getUnitGroup() const {
    return this->mUnitGroup;
}

inline bool cUnit::isEnable() const {
    return (this->mBeFlag - 1u) <= 1u;
}

inline void cUnit::setFix(bool fix) {
    if (fix) {
        this->mUnitAttr = this->mUnitAttr | 8u;
    } else {
        this->mUnitAttr = this->mUnitAttr & 55u;
    }
}

inline void cUnit::setMove(bool move) {
    if (move) {
        this->mUnitAttr = this->mUnitAttr | 1u;
    } else {
        this->mUnitAttr = this->mUnitAttr & 62u;
    }
}

inline void cUnit::setDrawMode(u32 draw_mode) {
    this->mDrawMode = draw_mode;
}

inline u32 cUnit::getDrawMode() const {
    return this->mDrawMode;
}

inline void cUnit::setDrawView(u32 draw_scene) {
    this->mDrawView = draw_scene;
}

inline u32 cUnit::getDrawView() const {
    return this->mDrawView;
}

inline f32 cUnit::getDeltaTime() const {
    return this->mDeltaTime;
}

inline u32 cUnit::getBeFlag() const {
    return this->mBeFlag;
}

inline bool cUnit::isVisible() const {
    return (this->mUnitAttr & 16u) != 0;
}

inline u32 cUnit::getUnitParam() const {
    return this->mUnitParam;
}

inline cUnit::cHardwareDispCtrl* cUnit::getHardwareDispCtrl() {
    return this->mpHardwareDispCtrl;
}

inline cUnit::cHardwareDispCtrl::cHardwareDispCtrl() {
    this->mHard = 1;
    this->mFlag = 0;
    this->mOldFlag = 0;
    this->mpOwner = nullptr;
}

inline void* cUnit::cHardwareDispCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void cUnit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cUnit::DTI)->memFree(p_addr);
}

inline void cUnit::cHardwareDispCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cUnit::cHardwareDispCtrl::DTI)->memFree(p_addr);
}
