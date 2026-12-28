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
class cEmActAirShrinkBlow;
class cEmActBlow;
class cEmActNmlTraceMove;
class cEmActShrink;
class cEmActSpBlow;
class cEmActWind;
class cFSMUnit;
class cGUIUtility;
class cHmActCatchWait;
class cHmMagicChantCustomNextChant;
class cHumanActAirCatchLadder;
class cHumanActBaphometEXMWarp;
class cHumanActDead;
class cHumanActDeathWarp;
class cHumanActDown;
class cHumanActEm011041Magic;
class cHumanActEnemyClimbEndure;
class cHumanActErosionLost;
class cHumanActStoneLost;
class cHumanActWallClimbLand;
class cJob01Custom01;
class cJob02Evasion00;
class cJob04AttackAirLEnd;
class cJob04Floating;
class cJob05ClimbEnemyAttackLoop;
class cJob05Custom08_CatchWait;
class cJob05Custom11Shot;
class cJob06BackStep;
class cJob09Custom01Attack;
class cLightVolumePolyhedron;
class cLightVolumeRectangle;
class cMenuKeyConfig;
class cParticle;
class cParticleGenerator;
class cParticleGeneratorFilter;
class cPawnActInterAutoMotion;
class cQuestPersonalData;
class cSynchronization;
class cpCatchCtrl;
class cpEquip;
class cpErosionSuperEnemy;
class cpIKCtrl;
class cpJob02;
class cpJob06;
class cpOmHakuryuu;
class cpOmText;
class cpReaction;
class cpSoftBody;
class cpWallExitCtrl;
class cpWorkRate;
namespace nFsm { class cCameraCtrl; }
namespace nNetMsg { class cNetMsgCtrlAction; }
class sCamera;
class sCollision;
class sControlManager;
class sEffect;
class sEffectExt;
class sEventManager;
class sGUIExt;
class sGame;
class sGrass;
class sScene;
class sSoundExt;
class sUnit;
class sUnitManager;
class uActorModel;
class uAdhesion;
class uAmbientShadow;
class uArmor;
class uBaseEffect;
class uBaseModel;
class uCameraGame;
class uChain;
class uCharacter;
class uCharacterEdit;
class uCharacterEditBase;
class uCnsChain;
class uCnsLookAt;
class uCnsParentN;
class uCnsTinyChain;
class uConstraint;
class uControl;
class uDDOActorModelPl;
class uDDOBaseModel;
class uDDOModel;
class uDPEnvMap;
class uDynamicSbc;
class uEditSaveLoadFlow;
class uEfCamNoPause;
class uEffect;
class uEffect2D;
class uEffect2DExt;
class uEffect2DExtNoPause;
class uEffectEmitter;
class uEffectExt;
class uEffectExtNoPause;
class uEnemy;
class uEnvMap;
class uFacial;
class uFade;
class uFilter;
class uFullbodyIKHuman2;
class uFullbodyIKHumanDDO;
class uGUI;
class uGUIAchievement;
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
class uGUICharacterSelect;
class uGUIClanShop;
class uGUIClanStatus;
class uGUICraft;
class uGUIDogmaOrb;
class uGUIGPShop;
class uGUIGPShopDialog;
class uGUIGameMenu;
class uGUIGaugeEnemy;
class uGUIGaugeNpcBase;
class uGUIGiveAndTake;
class uGUIJobOrbTree;
class uGUIMenuAreaInfo;
class uGUIMissionResult;
class uGUINewspaper;
class uGUIOption;
class uGUIPPShopBuy;
class uGUIPSStore;
class uGUIPawnExpedition;
class uGUIPawnReview;
class uGUIPointer;
class uGUIPopBuffBonus;
class uGUIPopCmd01;
class uGUIPopRmcQuestInfo;
class uGUIQuestBoard;
class uGUIQuestDelivery;
class uGUIQuestList;
class uGUIRankUp;
class uGUIRetry;
class uGUIRimWarp;
class uGUIShop;
class uGUISkill;
class uGUISkillLvUp;
class uGUIWarehouseSelect;
class uGeometry2Collider;
class uGrassReceiver;
class uGrassWindDirection;
class uGrassWindGlobal;
class uGrassWindLine;
class uGrassWindPoint;
class uHuman;
class uHumanEnemy;
class uISC;
class uLantern;
class uLight;
class uLightSpaceShadow;
class uMetaSet;
class uModel;
class uMotionCamera;
class uMovie;
class uMovieExt;
class uOfsMotionCamera;
class uOmShell;
class uOmSwingModel;
class uPointShadowExt;
class uProjectionShadow;
class uReflectionMap;
class uReflectiveShadowMap;
class uResidingCallDraw;
class uRigidBody;
class uScheduler;
class uScrBaseModelDayNight;
class uScreenSpace;
class uScrollCollisionGeometry;
class uScrollCollisionGeometryGroupModel;
class uScrollCollisionGeometryModel;
class uScrollCollisionSbc;
class uShadow;
class uShadowRegion;
class uShlAlchemy;
class uShlAlchemyObj;
class uShlAlchemyTrap;
class uShlBakuensen;
class uShlBase;
class uSimSoftBody;
class uSky;
class uSkyCloudModel;
class uSkyInfiniteLight;
class uSoundGenerator;
class uStableShadow;
class uStageJointMdl;
class uStageMyRoom;
class uStagePartsCtrl;
class uStagePartsMdl;
class uStageRevivalPawn;
class uSynchroAdhesion;
class uTextureBlend;
class uUniformShadow;
class uWeapon;
class uWeather;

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
    friend class cEmActAirShrinkBlow;
    friend class cEmActBlow;
    friend class cEmActNmlTraceMove;
    friend class cEmActShrink;
    friend class cEmActSpBlow;
    friend class cEmActWind;
    friend class cFSMUnit;
    friend class cGUIUtility;
    friend class cHmActCatchWait;
    friend class cHmMagicChantCustomNextChant;
    friend class cHumanActAirCatchLadder;
    friend class cHumanActBaphometEXMWarp;
    friend class cHumanActDead;
    friend class cHumanActDeathWarp;
    friend class cHumanActDown;
    friend class cHumanActEm011041Magic;
    friend class cHumanActEnemyClimbEndure;
    friend class cHumanActErosionLost;
    friend class cHumanActStoneLost;
    friend class cHumanActWallClimbLand;
    friend class cJob01Custom01;
    friend class cJob02Evasion00;
    friend class cJob04AttackAirLEnd;
    friend class cJob04Floating;
    friend class cJob05ClimbEnemyAttackLoop;
    friend class cJob05Custom08_CatchWait;
    friend class cJob05Custom11Shot;
    friend class cJob06BackStep;
    friend class cJob09Custom01Attack;
    friend class cLightVolumePolyhedron;
    friend class cLightVolumeRectangle;
    friend class cMenuKeyConfig;
    friend class cParticle;
    friend class cParticleGenerator;
    friend class cParticleGeneratorFilter;
    friend class cPawnActInterAutoMotion;
    friend class cQuestPersonalData;
    friend class cSynchronization;
    friend class cpCatchCtrl;
    friend class cpEquip;
    friend class cpErosionSuperEnemy;
    friend class cpIKCtrl;
    friend class cpJob02;
    friend class cpJob06;
    friend class cpOmHakuryuu;
    friend class cpOmText;
    friend class cpReaction;
    friend class cpSoftBody;
    friend class cpWallExitCtrl;
    friend class cpWorkRate;
    friend class nFsm::cCameraCtrl;
    friend class nNetMsg::cNetMsgCtrlAction;
    friend class sCamera;
    friend class sCollision;
    friend class sControlManager;
    friend class sEffect;
    friend class sEffectExt;
    friend class sEventManager;
    friend class sGUIExt;
    friend class sGame;
    friend class sGrass;
    friend class sScene;
    friend class sSoundExt;
    friend class sUnit;
    friend class sUnitManager;
    friend class uActorModel;
    friend class uAdhesion;
    friend class uAmbientShadow;
    friend class uArmor;
    friend class uBaseEffect;
    friend class uBaseModel;
    friend class uCameraGame;
    friend class uChain;
    friend class uCharacter;
    friend class uCharacterEdit;
    friend class uCharacterEditBase;
    friend class uCnsChain;
    friend class uCnsLookAt;
    friend class uCnsParentN;
    friend class uCnsTinyChain;
    friend class uConstraint;
    friend class uControl;
    friend class uDDOActorModelPl;
    friend class uDDOBaseModel;
    friend class uDDOModel;
    friend class uDPEnvMap;
    friend class uDynamicSbc;
    friend class uEditSaveLoadFlow;
    friend class uEfCamNoPause;
    friend class uEffect;
    friend class uEffect2D;
    friend class uEffect2DExt;
    friend class uEffect2DExtNoPause;
    friend class uEffectEmitter;
    friend class uEffectExt;
    friend class uEffectExtNoPause;
    friend class uEnemy;
    friend class uEnvMap;
    friend class uFacial;
    friend class uFade;
    friend class uFilter;
    friend class uFullbodyIKHuman2;
    friend class uFullbodyIKHumanDDO;
    friend class uGUI;
    friend class uGUIAchievement;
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
    friend class uGUICharacterSelect;
    friend class uGUIClanShop;
    friend class uGUIClanStatus;
    friend class uGUICraft;
    friend class uGUIDogmaOrb;
    friend class uGUIGPShop;
    friend class uGUIGPShopDialog;
    friend class uGUIGameMenu;
    friend class uGUIGaugeEnemy;
    friend class uGUIGaugeNpcBase;
    friend class uGUIGiveAndTake;
    friend class uGUIJobOrbTree;
    friend class uGUIMenuAreaInfo;
    friend class uGUIMissionResult;
    friend class uGUINewspaper;
    friend class uGUIOption;
    friend class uGUIPPShopBuy;
    friend class uGUIPSStore;
    friend class uGUIPawnExpedition;
    friend class uGUIPawnReview;
    friend class uGUIPointer;
    friend class uGUIPopBuffBonus;
    friend class uGUIPopCmd01;
    friend class uGUIPopRmcQuestInfo;
    friend class uGUIQuestBoard;
    friend class uGUIQuestDelivery;
    friend class uGUIQuestList;
    friend class uGUIRankUp;
    friend class uGUIRetry;
    friend class uGUIRimWarp;
    friend class uGUIShop;
    friend class uGUISkill;
    friend class uGUISkillLvUp;
    friend class uGUIWarehouseSelect;
    friend class uGeometry2Collider;
    friend class uGrassReceiver;
    friend class uGrassWindDirection;
    friend class uGrassWindGlobal;
    friend class uGrassWindLine;
    friend class uGrassWindPoint;
    friend class uHuman;
    friend class uHumanEnemy;
    friend class uISC;
    friend class uLantern;
    friend class uLight;
    friend class uLightSpaceShadow;
    friend class uMetaSet;
    friend class uModel;
    friend class uMotionCamera;
    friend class uMovie;
    friend class uMovieExt;
    friend class uOfsMotionCamera;
    friend class uOmShell;
    friend class uOmSwingModel;
    friend class uPointShadowExt;
    friend class uProjectionShadow;
    friend class uReflectionMap;
    friend class uReflectiveShadowMap;
    friend class uResidingCallDraw;
    friend class uRigidBody;
    friend class uScheduler;
    friend class uScrBaseModelDayNight;
    friend class uScreenSpace;
    friend class uScrollCollisionGeometry;
    friend class uScrollCollisionGeometryGroupModel;
    friend class uScrollCollisionGeometryModel;
    friend class uScrollCollisionSbc;
    friend class uShadow;
    friend class uShadowRegion;
    friend class uShlAlchemy;
    friend class uShlAlchemyObj;
    friend class uShlAlchemyTrap;
    friend class uShlBakuensen;
    friend class uShlBase;
    friend class uSimSoftBody;
    friend class uSky;
    friend class uSkyCloudModel;
    friend class uSkyInfiniteLight;
    friend class uSoundGenerator;
    friend class uStableShadow;
    friend class uStageJointMdl;
    friend class uStageMyRoom;
    friend class uStagePartsCtrl;
    friend class uStagePartsMdl;
    friend class uStageRevivalPawn;
    friend class uSynchroAdhesion;
    friend class uTextureBlend;
    friend class uUniformShadow;
    friend class uWeapon;
    friend class uWeather;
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

inline void* cUnit::cHardwareDispCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* cUnit::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cUnit::DTI);
}

inline cUnit* cUnit::getNextUnit() const {
    // unproven
    return mpNextUnit;
}

inline bool cUnit::isDraw() const {
    return (mBeFlag == BEFLAG_MOVE) & ((mUnitAttr & (UATTR_DRAW | UATTR_VISIBLE)) == (UATTR_DRAW | UATTR_VISIBLE));
}

__attribute__((used)) inline bool cUnit::isFix() const {
    return (mUnitAttr & UATTR_FIX) != 0;
}

__attribute__((used)) inline void cUnit::kill() {
    if (isFix()) {
        return;
    }
    if (mBeFlag == BEFLAG_PRE_MOVE || mBeFlag == BEFLAG_MOVE) {
        mBeFlag = BEFLAG_PRE_DELETE;
    }
}

inline void cUnit::setDeltaTime(f32 dt) {
    mDeltaTime = dt;
}

__attribute__((used)) inline void cUnit::setDraw(bool draw) {
    bool IsDraw = isDraw();
    if (draw) {
        mUnitAttr |= UATTR_DRAW;
    } else {
        mUnitAttr &= ~UATTR_DRAW;
    }
    if (IsDraw && !isDraw()) {
        callbackChangeVisibleTrueToFalse();
    }
}

inline void cUnit::setUnitParam(u32 v) {
    mUnitParam = v;
}

inline void cUnit::setVisible(bool visible) {
    bool IsDraw = isDraw();
    if (visible) {
        mUnitAttr |= UATTR_VISIBLE;
    } else {
        mUnitAttr &= ~UATTR_VISIBLE;
    }
    if (IsDraw && !isDraw()) {
        callbackChangeVisibleTrueToFalse();
    }
}

inline cUnit::cHardwareDispCtrl::cHardwareDispCtrl() {
    init();
}

inline cUnit::cHardwareDispCtrl::cHardwareDispCtrl(cUnit* pOwner) {
    init();
    this->mpOwner = pOwner;
}

inline void cUnit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cUnit::DTI)->memFree(p_addr);
}

inline void cUnit::cHardwareDispCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cUnit::cHardwareDispCtrl::DTI)->memFree(p_addr);
}
