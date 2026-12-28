#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class AHShapeBox;
class AHShapeBoxRotate;
class AreaHitShape;
class MtAABB;
class MtCollision;
namespace MtCollisionUtil { class MtLinerTree; }
namespace MtCollisionUtil { class MtRect3DC; }
namespace MtCollisionUtil { class MtSimplexSolver; }
class MtCylinder;
class MtGeomAABB;
class MtGeomCapsule;
class MtGeomCylinder;
class MtGeomLine;
class MtGeomLineSegment;
class MtGeomOBB;
class MtGeomRay;
class MtGeomSphere;
class MtGeomTriangle;
class MtGeometry;
struct MtHalf2;
struct MtInt3;
class MtSphere;
class MtTriangle;
class aStage;
class cAIGrid;
class cAINavMultiPathTrace;
class cAIPathTrace;
class cAIQuadTree;
class cAISvDynamicPathFinding;
class cAISvOpenField;
class cAISvPathFinding;
class cAIWayGraphTrace;
class cAnimalData;
class cAreaHit;
class cBVHCollision;
class cCamImpMot;
class cCamImpPhoto;
class cCamImpTarget;
class cCamInterAll;
class cCamInterPreset;
class cCamInterporateAng3Time;
class cCharacterEditCameraParam;
class cCharacterEditMuscle;
class cChildRegionStatus;
class cCollGeom;
class cContextCharacter;
class cContextInterface;
class cDDMaterialCtrl;
class cDamageMsg;
class cDamageSeInfo;
class cDayNightColorFogParam;
class cDayNightLightParam;
class cEffectClothPolygon;
class cEffectCulling;
class cEffectJoint;
class cEmActAirAtkJumpStart;
class cEmActAirShrinkBlow;
class cEmActAirSwayed;
class cEmActAltitudeFall;
class cEmActBlow;
class cEmActDead;
class cEmActDmgToFall;
class cEmActFallSwayed;
class cEmActFallToDown;
class cEmActFlyMove;
class cEmActHoverMove;
class cEmActHoverTraceMove;
class cEmActJumpSwayed;
class cEmActLandingApproach;
class cEmActMoveFreezeDie;
class cEmActNmlFall;
class cEmActNmlJump;
class cEmActNmlTraceMove;
class cEmActRigid;
class cEmActRigidAir;
class cEmActRigidFly;
class cEmActShrink;
class cEmActSpBlow;
class cEmActWind;
class cEmEffectTable;
class cEmSoundTable;
namespace cEnemyThinkName { class cEnemyThink; }
class cFSMOrderParamJumpPos;
class cFSMOrderParamSetCallSe;
class cFSMOrderParamSetEffect;
class cFSMOrderParamStartQuake;
class cFSMUnit;
class cFurniture;
class cFurnitureData;
class cGUIFontFilterShadow;
class cGroundAttrInfo;
class cGroupParam;
class cHitInfo;
class cHitInfoAfter;
class cHitInfoAfterLocal;
class cHmActBringOMJumpLand;
class cHmActCatchLoop;
class cHmMagicChantWalk;
class cHumanActAirCatchLadder;
class cHumanActAltitudeFallLand;
class cHumanActAutoRunBase;
class cHumanActBaphometEXMWarp;
class cHumanActBowAttackEnd;
class cHumanActBowAttackMove;
class cHumanActBowAttackWait;
class cHumanActClutched;
class cHumanActCommonLand;
class cHumanActDeathWarp;
class cHumanActEarthQuake;
class cHumanActEmotionRabbitJump;
class cHumanActEnemyClimb;
class cHumanActEnemyClimbBase;
class cHumanActEnemyClimbStep;
class cHumanActFootwork;
class cHumanActGetOffLadder;
class cHumanActGraspedLoop;
class cHumanActHomingAutoRun;
class cHumanActHugeble;
class cHumanActInjuredLoop;
class cHumanActInjuredStart;
class cHumanActJumpLadder;
class cHumanActLost;
class cHumanActMotionPlay;
class cHumanActOcdRescue;
class cHumanActOnsenIn;
class cHumanActReceiveErosionRescue;
class cHumanActReceiveErosionRescueEnd;
class cHumanActRescueEnd;
class cHumanActRun;
class cHumanActSetMotion;
class cHumanActShrink;
class cHumanActShrinkAir;
class cHumanActShrinkLadder;
class cHumanActSitChairBegin;
class cHumanActSitChairSuccess;
class cHumanActSleep;
class cHumanActSlideLadderEnd;
class cHumanActSlipSlope;
class cHumanActSlipSlopeEnd;
class cHumanActStaminaOutLand;
class cHumanActStaminaOutWalk;
class cHumanActStaminaRecover;
class cHumanActStaminaRescue;
class cHumanActStraightAutoRun;
class cHumanActTouchAct;
class cHumanActTouchActLoop;
class cHumanActUkemi;
class cHumanActWakeUp;
class cHumanActWalk;
class cHumanActWallClimb;
class cHumanActWallClimbDetach;
class cHumanActWallClimbFastMove;
class cHumanActWallClimbLand;
class cHumanActWallClimbShrink;
class cHumanActWarpBegin;
class cHumanActWarpEnd;
class cHumanActWeatherForecast;
class cHumanBathtubAction;
class cHumanBedAction;
class cJob01Custom09;
class cJob02AttackAirLLand00;
class cJob02AttackLEnd;
class cJob02Custom01_attack01;
class cJob02Custom05JumpWire;
class cJob02Custom05JumpWireAir;
class cJob02Custom05WireThrowBase;
class cJob02Custom07Air_Jump;
class cJob02Custom12SuccessBase;
class cJob02Custom14_ZentyuLand;
class cJob02Custom14_ZentyuLoop;
class cJob02EvasionFall;
class cJob02WallJumpPre;
class cJob02WireJumpHitKick;
class cJob02WireThrowAir;
class cJob04AttackS;
class cJob04CircleShift;
class cJob05Custom13;
class cJob05ElementChangeEnd;
class cJob05GCBackStep;
class cJob05LightBase_Loop;
class cJob06BackStep;
class cJob06IceSpearChargeShotSpear;
class cJob06ProminentSphereNextChant;
class cJob06ProminentSpherePreShot;
class cJob06ProminentSphereShot;
class cJob07AttackAirL01;
class cJob07Custom12CaelumMitteLand;
class cJob09Custom02Finish;
class cJob09Custom06Air;
class cJob09Custom10ComLand;
class cJob09SecondJump;
class cJob10Custom04;
class cJumpParamCtrl;
class cLanternParam;
class cLayoutSetOm;
class cMenuEntryBoardItem;
class cMenuEntryBoardItemList;
class cPRTManager;
class cParabolicMoveCtrl;
class cParticleGenerator;
class cParticleGeneratorClothPolygon;
class cParticleGeneratorLitePolygon;
class cPawnActInterStandOff;
class cPawnActInterWarp;
class cPlActWpnBow;
class cPrim;
class cPrioThkIO;
class cQuakeParam;
class cQuestMarkerManager;
class cSTFInfLEnemyActionSpritDragon;
class cSTFSpotLEnemyActionSpritDragon;
class cSetInfoCoord;
class cSetInfoOmBadStatus;
class cSetInfoOmDoor;
class cSetInfoOmNav;
class cSetInfoOmOneWay;
class cSetInfoOmWall;
class cShlLogNode;
class cShlNotifyInfo;
class cShlParamBase;
class cShlParamCustomConditionFollowMove;
class cShlParamFollowMove;
class cShlParamGeneTarget;
class cShlParamGenerator;
class cShlParamRenmadanCtrl;
class cShlParamShortCharge;
class cShlParamSpline;
class cSoundTriggerLayoutInfo;
class cStageMap;
class cStartPos;
class cStateActCliff;
class cStateEnemyActDead;
namespace cThinkMgrName { class cThinkMgrTargetData; }
class cWeatherFogInfo;
class cWeatherParam;
class cZoneListenerEffectEFL;
class cZoneListenerLight;
class cpCatchCtrl;
class cpCheckWallCliff;
class cpEmWarpCtrl;
class cpHeadCtrl;
class cpHugeble;
class cpHumanWarpCtrl;
class cpJob02;
class cpJob06;
class cpJob09;
class cpJob10;
class cpObjCollisionBase;
class cpOmMelgoda;
class cpOmShip;
class cpReturnTerritory;
class cpShakeCtrl;
class cpShlShotCtrl;
class cpSlave;
class cpWallExitCtrl;
class cpWallMaria;
class cpWaypoint;
namespace nCollision { class cCollisionNodeGroup; }
namespace nCollision { class cCollisionNodeObject; }
namespace nCollision { class cGeometry; }
namespace nCollision { class cGeometryExpansion; }
namespace nCollision { class cGeometryJoint; }
namespace nDDOUtility { class cRNSplineBase; }
namespace nMarker { class cMarkerInfo; }
namespace nPhysics { class Material; }
namespace nPhysics { class System; }
namespace nShlBase { class cShlFuwaMove; }
namespace nShlBase { class cShlStickContextInfo; }
namespace nShlStick { class cStickObjectCtrl; }
namespace nZone { class ShapeInfoAABB; }
namespace nZone { class ShapeInfoArea; }
namespace nZone { class ShapeInfoCapsule; }
namespace nZone { class ShapeInfoCone; }
namespace nZone { class ShapeInfoCylinder; }
namespace nZone { class ShapeInfoGlobal; }
namespace nZone { class ShapeInfoLine; }
namespace nZone { class ShapeInfoOBB; }
namespace nZone { class ShapeInfoPanel; }
namespace nZone { class ShapeInfoPoint; }
namespace nZone { class ShapeInfoSphere; }
class rAIDynamicLayout;
class rAIWayPoint;
class rAIWayPointGraph;
class rCnsJointOffset;
class rConvexHull;
class rDeformWeightMap;
class rDungeonMarker;
class rFieldAreaMarkerInfo;
class rFullbodyIKHuman2;
class rGeometry2;
class rLocationData;
class rMapSpotData;
class rNavigationMesh;
class rPlantTree;
class rQuestMarkerInfo;
class rRigidBody;
class rSky;
class rStageConnect;
class rStageCustomPartsEx;
class rStageInfo;
class rStartPos;
class rWaypoint;
class sAIExt;
class sAIPawnTalkMgr;
class sCollision;
class sControlManager;
class sEffect;
class sEffectExt;
class sGUIExt;
class sGame;
class sOmManager;
class sScreenShot;
class sSoundManager;
class sWeatherManager;
class sWorldOffset;
class uAmbientShadow;
class uAnimal;
class uBaseEffect;
class uBloomFilter;
class uCamera;
class uCapsuleCubeMapLight;
class uChain;
class uCharacter;
class uCloudControl;
class uCnsBowUpper;
class uCnsChain;
class uCnsIK;
class uCnsJointOffset;
class uCnsLookAt;
class uCnsLookAtEyeball;
class uCnsShakeCtrl;
class uCnsTurnUpper;
class uColorCorrectFilter;
class uCorePointSearch;
class uCustomSimSoftBody;
class uDDOModel;
class uDNInfLightStateTransSpritDragon;
class uDPEnvMap;
class uEfCam;
class uEffect;
class uEffectExt;
class uEnvMap;
class uFreeCamera;
class uFullbodyIKHuman2;
class uGUIAim;
class uGUIAreaMaster;
class uGUIArisenCard;
class uGUIBase;
class uGUIBazaar;
class uGUIBazaarItemSearch;
class uGUIBoughtBox;
class uGUICraft;
class uGUIDamage;
class uGUIGPConfirm;
class uGUIItemAppraise;
class uGUIItemBase01;
class uGUIItemKeyItem01;
class uGUIPawnExpedition;
class uGUIPopBase;
class uGUIPopCmd01;
class uGUIQuestInfo;
class uGUIShop;
class uGUISkill;
class uGUIUseItemBase;
class uGeometry2;
class uGeometry2GroupCollider;
class uGeometry3;
class uGodRaysFilter;
class uGrass;
class uGrass2;
class uGrassMarkLine;
class uGrassMarkPoint;
class uGrassWindDirection;
class uGrassWindLine;
class uGrassWindPoint;
class uHuman;
class uLight;
class uLightSpaceShadow;
class uModel;
class uMotionCamera;
class uOmModel;
class uOrthoCamera;
class uPointCubeMapLight;
class uPointLight;
class uPointLightExt;
class uPointShadow;
class uProjectionEffect;
class uProjectionShadow;
class uProjectionTexture;
class uRagdoll;
class uReflectionMap;
class uReflectiveShadowMap;
class uRigidBody;
class uScrBaseModel;
class uScrModel;
class uScrollCollisionGeometry;
class uShlAlchemyTrapAttack;
class uShlArrowInc;
class uShlBakuensen;
class uShlBase;
class uShlFollowMove;
class uShlGeneAlongGround;
class uShlGenerator;
class uShlHoming;
class uShlJob06CS12;
class uShlMeteo;
class uShlMeteoCtrl;
class uShlRenmadanCtrl;
class uShlSpeed;
class uSimSoftBody;
class uSky;
class uSkyGrass;
class uSkyHemiSphereLight;
class uSkyInfiniteLight;
class uSkySpotLight;
class uSkyWaterModel;
class uSoftBody;
class uSoundSequenceSe;
class uSpotLight;
class uSpotLightExt;
class uSpotShadow;
class uStableShadow;
class uTVNoiseFilter;
class uUniformShadow;
class uWeapon;
class uWeather;
class uWind;

// Declarations
struct MT_IF;
struct MtFloat2;
struct MtFloat2A;
struct MtFloat3;
struct MtFloat3A;
struct MtFloat3x3;
struct MtFloat3x4;
struct MtFloat4;
struct MtFloat4A;
struct MtFloat4x3;
struct MtFloat4x4;
struct MtHalf;
struct MtHalf4;
struct MtInt2;
class MtMath;
class MtMatrix;
class MtMatrix33;
class MtQuaternion;
class MtVector2;
class MtVector3;
class MtVector4;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using f32 = float;
using s16 = short;
using s32 = int;
using u32 = unsigned int;
using u64 = __uint64_t;

// Functions the classes below befriend, declared first
namespace nDDOMath { MtVector3 lerp(MtVector3& v0, MtVector3& v2, f32 rate); }
namespace nDDOMath { void closest(const MtVector3& pos, const MtSphere& sphere, MtVector3& ResultHitPos, MtVector3& ResultHitNormal); }

struct MT_IF
{
public:
    union
    {
    public:
        s32 i;  // offset: 0x0
        f32 f;  // offset: 0x0
    };  // offset: 0x0
};

struct MtFloat2
{
public:
    MtFloat2();
    MtFloat2(f32 _x, f32 _y);
    MtFloat2(const MtVector3& v);
    MtFloat2(const MtVector4& v);
    const MtFloat2& operator=(const MtVector3&);
    const MtFloat2& operator=(const MtVector4& v);
    operator float *();
    operator float *() const;
    bool operator==(const MtFloat2& s) const;
    bool operator!=(const MtFloat2& s) const;
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    static const MtFloat2 Zero;
    static const MtFloat2 One;
};

struct MtFloat2A
{
public:
    MtFloat2A();
    MtFloat2A(f32 _x, f32 _y);
    MtFloat2A(const MtVector3&);
    MtFloat2A(const MtVector4&);
    const MtFloat2A& operator=(const MtVector3&);
    const MtFloat2A& operator=(const MtVector4&);
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    static const MtFloat2A Zero;
    static const MtFloat2A One;
};

struct MtFloat3
{
public:
    MtFloat3();
    MtFloat3(f32 _x, f32 _y, f32 _z);
    MtFloat3(const MtVector3& v);
    MtFloat3(const MtVector4& v);
    const MtFloat3& operator=(const MtVector3& v);
    const MtFloat3& operator=(const MtVector4& v);
    operator float *();
    operator float *() const;
    bool operator==(const MtFloat3&) const;
    bool operator!=(const MtFloat3&) const;
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    f32 z;  // offset: 0x8
    static const MtFloat3 Zero;
    static const MtFloat3 One;
};

struct MtFloat3A
{
public:
    MtFloat3A();
    MtFloat3A(f32 _x, f32 _y, f32 _z);
    MtFloat3A(const MtVector3& v);
    MtFloat3A(const MtVector4&);
    const MtFloat3A& operator=(const MtVector3& v);
    const MtFloat3A& operator=(const MtVector4& v);
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    f32 z;  // offset: 0x8
    static const MtFloat3A Zero;
    static const MtFloat3A One;
};

struct MtFloat3x3
{
public:
    MtFloat3x3();
    MtFloat3x3(const MtMatrix& v);
    const MtFloat3x3& operator=(const MtMatrix& v);
public:
    f32 m[3][3];  // offset: 0x0
};

struct MtFloat3x4
{
public:
    MtFloat3x4();
    MtFloat3x4(const MtMatrix& v);
    const MtFloat3x4& operator=(const MtMatrix& v);
public:
    f32 m[3][4];  // offset: 0x0
};

struct MtFloat4
{
public:
    MtFloat4();
    MtFloat4(f32 _x, f32 _y, f32 _z, f32 _w);
    MtFloat4(const MtVector4& v);
    MtFloat4(const MtQuaternion& v);
    const MtFloat4& operator=(const MtVector4& v);
    const MtFloat4& operator=(const MtQuaternion&);
    operator float *();
    operator float *() const;
    bool operator==(const MtFloat4&) const;
    bool operator!=(const MtFloat4& s) const;
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    f32 z;  // offset: 0x8
    f32 w;  // offset: 0xc
    static const MtFloat4 Zero;
    static const MtFloat4 One;
};

struct MtFloat4A
{
public:
    MtFloat4A();
    MtFloat4A(f32 _x, f32 _y, f32 _z, f32 _w);
    MtFloat4A(const MtVector4&);
    MtFloat4A(const MtQuaternion&);
    const MtFloat4A& operator=(const MtVector4&);
    const MtFloat4A& operator=(const MtQuaternion&);
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    f32 z;  // offset: 0x8
    f32 w;  // offset: 0xc
    static const MtFloat4A Zero;
    static const MtFloat4A One;
};

struct MtFloat4x3
{
public:
    MtFloat4x3();
    MtFloat4x3(const MtMatrix& v);
    const MtFloat4x3& operator=(const MtMatrix& v);
public:
    f32 m[4][3];  // offset: 0x0
};

struct MtFloat4x4
{
public:
    MtFloat4x4();
    MtFloat4x4(const MtMatrix& v);
    const MtFloat4x4& operator=(const MtMatrix& v);
public:
    f32 m[4][4];  // offset: 0x0
};

struct MtHalf
{
public:
    union MT_UF;
public:
    union MT_UF
    {
    public:
        u32 u;  // offset: 0x0
        f32 f;  // offset: 0x0
    };
public:
    MtHalf();
    MtHalf(s16);
    MtHalf(f32);
    static f32 toF32(s16 y);
    static s16 fromF32(f32 f);
public:
    s16 value;  // offset: 0x0
};

struct MtHalf4
{
public:
    MtHalf4();
    MtHalf4(f32, f32, f32, f32);
    MtHalf4(const MtHalf4&);
    MtHalf4(const MtVector4& v);
    const MtHalf4& operator=(const MtVector4&);
public:
    s16 x;  // offset: 0x0
    s16 y;  // offset: 0x2
    s16 z;  // offset: 0x4
    s16 w;  // offset: 0x6
};

struct MtInt2
{
public:
    MtInt2();
    MtInt2(s32 _x, s32 _y);
    operator int *();
    operator int *() const;
    bool operator==(const MtInt3&) const;
    bool operator!=(const MtInt3&) const;
public:
    s32 x;  // offset: 0x0
    s32 y;  // offset: 0x4
};

class MtMath
{
    friend class cGUIFontFilterShadow;
    friend class cParticleGenerator;
    friend class cParticleGeneratorLitePolygon;
    friend class cPrim;
public:
    static f32 sinT(f32 t);
    static f32 cosT(f32 t);
    static f32 sinI(u32 i);
    static f32 cosI(u32 i);
    static f32 sqrtT(f32);
    static u32 randomT(u32 s);
    static f32 randomTF(u32 s);
    static u32 U32(f32);
    static s32 S32(f32);
    static s32 absi(s32 i);
    static f32 absf(f32 f);
    static s32 mini(s32 a, s32 b);
    static s32 maxi(s32 a, s32 b);
    static f32 clampGT1(f32 f);
    static f32 clampLT0(f32 f);
    static f32 clampGT0(f32);
    static f32 clamp0_1(f32 f);
    static f32 limitAngle(f32 r, f32 min, f32 max, bool* pIsOver);
    static f32 lerp(f32 a, f32 b, f32 t);
private:
    MtMath();
public:
    static MtMath mInstance;
private:
    static f32 mTfsin[4096];
    static s32 mTfsqrt[4096];
    static u32 mTrandom[4096];
    static f32 mTrandomF[4096];
};

class alignas(16) MtQuaternion
{
public:
    MtQuaternion();
    explicit MtQuaternion(const f32* p);
    MtQuaternion(f32, f32, f32);
    MtQuaternion(f32 _x, f32 _y, f32 _z, f32 _w);
    MtQuaternion(const MtVector4& v);
    MtQuaternion(const MtQuaternion& v);
    MtQuaternion(const MtFloat4& v);
    MtQuaternion(const MtFloat3&);
    MtQuaternion(const MtFloat4A&);
    MtQuaternion(const MtFloat3A&);
    MtQuaternion(const MtVector3& base_direction, const MtVector3& target_direction);
    MtQuaternion(const MtMatrix& rotation);
    const MtQuaternion& operator=(const MtQuaternion& v);
    const MtQuaternion& operator=(const MtFloat4& v);
    const MtQuaternion& operator=(const MtFloat3&);
    const MtQuaternion& operator=(const MtFloat4A&);
    const MtQuaternion& operator=(const MtFloat3A&);
    operator float *();
    operator const float *() const;
    MtQuaternion operator+() const;
    MtQuaternion operator-() const;
    MtQuaternion& operator+=(const MtQuaternion& s);
    MtQuaternion& operator+=(f32);
    MtQuaternion& operator-=(const MtQuaternion&);
    MtQuaternion& operator-=(f32);
    MtQuaternion& operator*=(const MtQuaternion& q);
    MtQuaternion& operator*=(f32 s);
    MtQuaternion operator+(const MtQuaternion&) const;
    MtQuaternion operator+(f32) const;
    MtQuaternion operator-(const MtQuaternion& s) const;
    MtQuaternion operator-(f32) const;
    MtQuaternion operator*(const MtQuaternion& t) const;
    MtQuaternion operator*(f32 s) const;
    bool operator==(const MtQuaternion& q) const;
    bool operator!=(const MtQuaternion&) const;
    const MtQuaternion inverse() const;
    f32 dot(const MtQuaternion& q) const;
    const MtQuaternion conjugate() const;
    f32 length() const;
    f32 lengthSq() const;
    const MtQuaternion normalize() const;
    void setRotationAxis(const MtVector3& v, f32 angle);
    void setRotationArc(const MtVector3& v0, const MtVector3& v1);
    void setRotationRollPitchYaw(f32 pitch, f32 yaw, f32 roll);
    void setRotationRollPitchYawFromVector(const MtVector3& r);
    void setRotationMatrix(const MtMatrix& mat);
    const MtQuaternion exp() const;
    const MtQuaternion log() const;
    static const MtQuaternion lerp(const MtQuaternion& q0, const MtQuaternion& q1, f32 t);
    static const MtQuaternion slerp(const MtQuaternion& q0, const MtQuaternion& q1, f32 t);
    static const MtQuaternion slerpFast(const MtQuaternion& q0, const MtQuaternion& q1, f32 t);
    static const MtQuaternion squad(const MtQuaternion&, const MtQuaternion&, const MtQuaternion&, const MtQuaternion&, f32);
    static const MtQuaternion squadFast(const MtQuaternion&, const MtQuaternion&, const MtQuaternion&, const MtQuaternion&, f32);
    static void squadSetup(MtQuaternion&, MtQuaternion&, MtQuaternion&, const MtQuaternion&, const MtQuaternion&, const MtQuaternion&, const MtQuaternion&);
    const MtQuaternion angleConstraint(const MtQuaternion&, const MtVector3&, const MtVector3&);
    static MtQuaternion fromPolar32(u32);
    static MtQuaternion fromPolar56(u64);
    static MtQuaternion fromInteger56(u64 v);
    MtVector3 getDirection() const;
    MtQuaternion multiply(const MtVector3&);
    MtQuaternion multiply(const MtVector3&, const f32);
    void getRotationAxis(MtVector3& axis, f32& angle) const;
    static u32 toPolar32(const MtQuaternion& _q);
    static u64 toPolar56(const MtQuaternion& _q);
    static u64 toInteger56(const MtQuaternion& _q);
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    f32 z;  // offset: 0x8
    f32 w;  // offset: 0xc
    static const MtQuaternion Identity;
    static const MtQuaternion Zero;
};

class alignas(8) MtVector2
{
public:
    MtVector2();
    explicit MtVector2(const f32*);
    MtVector2(f32 _x, f32 _y);
    MtVector2(const MtVector4& v);
    MtVector2(const MtVector3& v);
    MtVector2(const MtVector2& v);
    MtVector2(const MtFloat4&);
    MtVector2(const MtFloat3&);
    MtVector2(const MtFloat2& v);
    MtVector2(const MtFloat4A&);
    MtVector2(const MtFloat3A&);
    MtVector2(const MtFloat2A&);
    MtVector2(const MtHalf4&);
    MtVector2(const MtHalf2& v);
    explicit MtVector2(f32 v);
    const MtVector2& operator=(const MtVector4& v);
    const MtVector2& operator=(const MtVector3& v);
    const MtVector2& operator=(const MtVector2& v);
    const MtVector2& operator=(const MtFloat4&);
    const MtVector2& operator=(const MtFloat3&);
    const MtVector2& operator=(const MtFloat2& v);
    const MtVector2& operator=(const MtFloat4A&);
    const MtVector2& operator=(const MtFloat3A&);
    const MtVector2& operator=(const MtFloat2A&);
    const MtVector2& operator=(const MtHalf4&);
    const MtVector2& operator=(const MtHalf2&);
    const MtVector2& operator=(f32);
    operator float *();
    operator const float *() const;
    MtVector2 operator+() const;
    MtVector2 operator-() const;
    MtVector2& operator+=(const MtVector2& s);
    MtVector2& operator+=(f32);
    MtVector2& operator-=(const MtVector2& s);
    MtVector2& operator-=(f32 s);
    MtVector2& operator*=(const MtVector2&);
    MtVector2& operator*=(f32 s);
    MtVector2 operator+(const MtVector2& s) const;
    MtVector2 operator+(f32) const;
    MtVector2 operator-(const MtVector2& s) const;
    MtVector2 operator-(f32) const;
    MtVector2 operator*(const MtVector2&) const;
    MtVector2 operator*(f32 s) const;
    bool operator==(const MtVector2& s) const;
    bool operator!=(const MtVector2& s) const;
    const MtVector2 abs() const;
    const MtVector2 minimize(const MtVector2&) const;
    const MtVector2 maximize(const MtVector2&) const;
    static const MtVector2 lerp(const MtVector2& a, const MtVector2& b, f32 t);
    static const MtVector2 hermite(const MtVector2&, const MtVector2&, const MtVector2&, const MtVector2&, f32);
    static const MtVector2 catmullrom(const MtVector2&, const MtVector2&, const MtVector2&, const MtVector2&, f32);
    f32 innerProduct(const MtVector2& s) const;
    MtVector4 innerProductBq(const MtVector2&) const;
    f32 outerProduct(const MtVector2& s) const;
    const MtVector2 normalize() const;
    const MtVector2 normalizeFast() const;
    const MtVector2 normalizeEst() const;
    f32 length() const;
    MtVector4 lengthBq() const;
    f32 lengthSq() const;
    MtVector3 transform(const MtMatrix&) const;
    MtVector2 transformCoord(const MtMatrix&) const;
    MtVector2 transformNormal(const MtMatrix&) const;
    MtVector3 transform(const MtMatrix33&) const;
    MtVector2 transformCoord(const MtMatrix33&) const;
    MtVector2 transformNormal(const MtMatrix33&) const;
    void setLength(f32);
    MtVector2 sin() const;
    MtVector2 cos() const;
    MtVector2 tan() const;
    MtVector2 asin() const;
    MtVector2 atan() const;
    void sincos(MtVector2*, MtVector2*) const;
    u32 closestAxis() const;
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    static const MtVector2 Zero;
    static const MtVector2 One;
    static const MtVector2 AxisX;
    static const MtVector2 AxisY;
    static const MtVector2 Min;
    static const MtVector2 Max;
};

class alignas(16) MtVector3
{
    friend class AHShapeBox;
    friend class AHShapeBoxRotate;
    friend class AreaHitShape;
    friend class MtAABB;
    friend class MtCollision;
    friend class MtCollisionUtil::MtLinerTree;
    friend class MtCollisionUtil::MtRect3DC;
    friend class MtCollisionUtil::MtSimplexSolver;
    friend class MtCylinder;
    friend class MtGeomAABB;
    friend class MtGeomCapsule;
    friend class MtGeomCylinder;
    friend class MtGeomLine;
    friend class MtGeomLineSegment;
    friend class MtGeomOBB;
    friend class MtGeomRay;
    friend class MtGeomSphere;
    friend class MtGeomTriangle;
    friend class MtGeometry;
    friend class MtMatrix;
    friend class MtSphere;
    friend class MtTriangle;
    friend class aStage;
    friend class cAIGrid;
    friend class cAINavMultiPathTrace;
    friend class cAIPathTrace;
    friend class cAIQuadTree;
    friend class cAISvDynamicPathFinding;
    friend class cAISvOpenField;
    friend class cAISvPathFinding;
    friend class cAIWayGraphTrace;
    friend class cAnimalData;
    friend class cAreaHit;
    friend class cBVHCollision;
    friend class cCamImpMot;
    friend class cCamImpPhoto;
    friend class cCamImpTarget;
    friend class cCamInterAll;
    friend class cCamInterPreset;
    friend class cCamInterporateAng3Time;
    friend class cCharacterEditCameraParam;
    friend class cCharacterEditMuscle;
    friend class cChildRegionStatus;
    friend class cCollGeom;
    friend class cContextCharacter;
    friend class cContextInterface;
    friend class cDDMaterialCtrl;
    friend class cDamageMsg;
    friend class cDamageSeInfo;
    friend class cDayNightColorFogParam;
    friend class cDayNightLightParam;
    friend class cEffectClothPolygon;
    friend class cEffectCulling;
    friend class cEffectJoint;
    friend class cEmActAirAtkJumpStart;
    friend class cEmActAirShrinkBlow;
    friend class cEmActAirSwayed;
    friend class cEmActAltitudeFall;
    friend class cEmActBlow;
    friend class cEmActDead;
    friend class cEmActDmgToFall;
    friend class cEmActFallSwayed;
    friend class cEmActFallToDown;
    friend class cEmActFlyMove;
    friend class cEmActHoverMove;
    friend class cEmActHoverTraceMove;
    friend class cEmActJumpSwayed;
    friend class cEmActLandingApproach;
    friend class cEmActMoveFreezeDie;
    friend class cEmActNmlFall;
    friend class cEmActNmlJump;
    friend class cEmActNmlTraceMove;
    friend class cEmActRigid;
    friend class cEmActRigidAir;
    friend class cEmActRigidFly;
    friend class cEmActShrink;
    friend class cEmActSpBlow;
    friend class cEmActWind;
    friend class cEmEffectTable;
    friend class cEmSoundTable;
    friend class cEnemyThinkName::cEnemyThink;
    friend class cFSMOrderParamJumpPos;
    friend class cFSMOrderParamSetCallSe;
    friend class cFSMOrderParamSetEffect;
    friend class cFSMOrderParamStartQuake;
    friend class cFSMUnit;
    friend class cFurniture;
    friend class cFurnitureData;
    friend class cGroundAttrInfo;
    friend class cGroupParam;
    friend class cHitInfo;
    friend class cHitInfoAfter;
    friend class cHitInfoAfterLocal;
    friend class cHmActBringOMJumpLand;
    friend class cHmActCatchLoop;
    friend class cHmMagicChantWalk;
    friend class cHumanActAirCatchLadder;
    friend class cHumanActAltitudeFallLand;
    friend class cHumanActAutoRunBase;
    friend class cHumanActBaphometEXMWarp;
    friend class cHumanActBowAttackEnd;
    friend class cHumanActBowAttackMove;
    friend class cHumanActBowAttackWait;
    friend class cHumanActClutched;
    friend class cHumanActCommonLand;
    friend class cHumanActDeathWarp;
    friend class cHumanActEarthQuake;
    friend class cHumanActEmotionRabbitJump;
    friend class cHumanActEnemyClimb;
    friend class cHumanActEnemyClimbBase;
    friend class cHumanActEnemyClimbStep;
    friend class cHumanActFootwork;
    friend class cHumanActGetOffLadder;
    friend class cHumanActGraspedLoop;
    friend class cHumanActHomingAutoRun;
    friend class cHumanActHugeble;
    friend class cHumanActInjuredLoop;
    friend class cHumanActInjuredStart;
    friend class cHumanActJumpLadder;
    friend class cHumanActLost;
    friend class cHumanActMotionPlay;
    friend class cHumanActOcdRescue;
    friend class cHumanActOnsenIn;
    friend class cHumanActReceiveErosionRescue;
    friend class cHumanActReceiveErosionRescueEnd;
    friend class cHumanActRescueEnd;
    friend class cHumanActRun;
    friend class cHumanActSetMotion;
    friend class cHumanActShrink;
    friend class cHumanActShrinkAir;
    friend class cHumanActShrinkLadder;
    friend class cHumanActSitChairBegin;
    friend class cHumanActSitChairSuccess;
    friend class cHumanActSleep;
    friend class cHumanActSlideLadderEnd;
    friend class cHumanActSlipSlope;
    friend class cHumanActSlipSlopeEnd;
    friend class cHumanActStaminaOutLand;
    friend class cHumanActStaminaOutWalk;
    friend class cHumanActStaminaRecover;
    friend class cHumanActStaminaRescue;
    friend class cHumanActStraightAutoRun;
    friend class cHumanActTouchAct;
    friend class cHumanActTouchActLoop;
    friend class cHumanActUkemi;
    friend class cHumanActWakeUp;
    friend class cHumanActWalk;
    friend class cHumanActWallClimb;
    friend class cHumanActWallClimbDetach;
    friend class cHumanActWallClimbFastMove;
    friend class cHumanActWallClimbLand;
    friend class cHumanActWallClimbShrink;
    friend class cHumanActWarpBegin;
    friend class cHumanActWarpEnd;
    friend class cHumanActWeatherForecast;
    friend class cHumanBathtubAction;
    friend class cHumanBedAction;
    friend class cJob01Custom09;
    friend class cJob02AttackAirLLand00;
    friend class cJob02AttackLEnd;
    friend class cJob02Custom01_attack01;
    friend class cJob02Custom05JumpWire;
    friend class cJob02Custom05JumpWireAir;
    friend class cJob02Custom05WireThrowBase;
    friend class cJob02Custom07Air_Jump;
    friend class cJob02Custom12SuccessBase;
    friend class cJob02Custom14_ZentyuLand;
    friend class cJob02Custom14_ZentyuLoop;
    friend class cJob02EvasionFall;
    friend class cJob02WallJumpPre;
    friend class cJob02WireJumpHitKick;
    friend class cJob02WireThrowAir;
    friend class cJob04AttackS;
    friend class cJob04CircleShift;
    friend class cJob05Custom13;
    friend class cJob05ElementChangeEnd;
    friend class cJob05GCBackStep;
    friend class cJob05LightBase_Loop;
    friend class cJob06BackStep;
    friend class cJob06IceSpearChargeShotSpear;
    friend class cJob06ProminentSphereNextChant;
    friend class cJob06ProminentSpherePreShot;
    friend class cJob06ProminentSphereShot;
    friend class cJob07AttackAirL01;
    friend class cJob07Custom12CaelumMitteLand;
    friend class cJob09Custom02Finish;
    friend class cJob09Custom06Air;
    friend class cJob09Custom10ComLand;
    friend class cJob09SecondJump;
    friend class cJob10Custom04;
    friend class cJumpParamCtrl;
    friend class cLanternParam;
    friend class cLayoutSetOm;
    friend class cMenuEntryBoardItem;
    friend class cMenuEntryBoardItemList;
    friend class cPRTManager;
    friend class cParabolicMoveCtrl;
    friend class cParticleGenerator;
    friend class cParticleGeneratorClothPolygon;
    friend class cPawnActInterStandOff;
    friend class cPawnActInterWarp;
    friend class cPlActWpnBow;
    friend class cPrioThkIO;
    friend class cQuakeParam;
    friend class cQuestMarkerManager;
    friend class cSTFInfLEnemyActionSpritDragon;
    friend class cSTFSpotLEnemyActionSpritDragon;
    friend class cSetInfoCoord;
    friend class cSetInfoOmBadStatus;
    friend class cSetInfoOmDoor;
    friend class cSetInfoOmNav;
    friend class cSetInfoOmOneWay;
    friend class cSetInfoOmWall;
    friend class cShlLogNode;
    friend class cShlNotifyInfo;
    friend class cShlParamBase;
    friend class cShlParamCustomConditionFollowMove;
    friend class cShlParamFollowMove;
    friend class cShlParamGeneTarget;
    friend class cShlParamGenerator;
    friend class cShlParamRenmadanCtrl;
    friend class cShlParamShortCharge;
    friend class cShlParamSpline;
    friend class cSoundTriggerLayoutInfo;
    friend class cStageMap;
    friend class cStartPos;
    friend class cStateActCliff;
    friend class cStateEnemyActDead;
    friend class cThinkMgrName::cThinkMgrTargetData;
    friend class cWeatherFogInfo;
    friend class cWeatherParam;
    friend class cZoneListenerEffectEFL;
    friend class cZoneListenerLight;
    friend class cpCatchCtrl;
    friend class cpCheckWallCliff;
    friend class cpEmWarpCtrl;
    friend class cpHeadCtrl;
    friend class cpHugeble;
    friend class cpHumanWarpCtrl;
    friend class cpJob02;
    friend class cpJob06;
    friend class cpJob09;
    friend class cpJob10;
    friend class cpObjCollisionBase;
    friend class cpOmMelgoda;
    friend class cpOmShip;
    friend class cpReturnTerritory;
    friend class cpShakeCtrl;
    friend class cpShlShotCtrl;
    friend class cpSlave;
    friend class cpWallExitCtrl;
    friend class cpWallMaria;
    friend class cpWaypoint;
    friend class nCollision::cCollisionNodeGroup;
    friend class nCollision::cCollisionNodeObject;
    friend class nCollision::cGeometry;
    friend class nCollision::cGeometryExpansion;
    friend class nCollision::cGeometryJoint;
    friend void nDDOMath::closest(const MtVector3& pos, const MtSphere& sphere, MtVector3& ResultHitPos, MtVector3& ResultHitNormal);
    friend MtVector3 nDDOMath::lerp(MtVector3& v0, MtVector3& v2, f32 rate);
    friend class nDDOUtility::cRNSplineBase;
    friend class nMarker::cMarkerInfo;
    friend class nPhysics::Material;
    friend class nPhysics::System;
    friend class nShlBase::cShlFuwaMove;
    friend class nShlBase::cShlStickContextInfo;
    friend class nShlStick::cStickObjectCtrl;
    friend class nZone::ShapeInfoAABB;
    friend class nZone::ShapeInfoArea;
    friend class nZone::ShapeInfoCapsule;
    friend class nZone::ShapeInfoCone;
    friend class nZone::ShapeInfoCylinder;
    friend class nZone::ShapeInfoGlobal;
    friend class nZone::ShapeInfoLine;
    friend class nZone::ShapeInfoOBB;
    friend class nZone::ShapeInfoPanel;
    friend class nZone::ShapeInfoPoint;
    friend class nZone::ShapeInfoSphere;
    friend class rAIDynamicLayout;
    friend class rAIWayPoint;
    friend class rAIWayPointGraph;
    friend class rCnsJointOffset;
    friend class rConvexHull;
    friend class rDeformWeightMap;
    friend class rDungeonMarker;
    friend class rFieldAreaMarkerInfo;
    friend class rFullbodyIKHuman2;
    friend class rGeometry2;
    friend class rLocationData;
    friend class rMapSpotData;
    friend class rNavigationMesh;
    friend class rPlantTree;
    friend class rQuestMarkerInfo;
    friend class rRigidBody;
    friend class rSky;
    friend class rStageConnect;
    friend class rStageCustomPartsEx;
    friend class rStageInfo;
    friend class rStartPos;
    friend class rWaypoint;
    friend class sAIExt;
    friend class sAIPawnTalkMgr;
    friend class sCollision;
    friend class sControlManager;
    friend class sEffect;
    friend class sEffectExt;
    friend class sGUIExt;
    friend class sGame;
    friend class sOmManager;
    friend class sScreenShot;
    friend class sSoundManager;
    friend class sWeatherManager;
    friend class sWorldOffset;
    friend class uAmbientShadow;
    friend class uAnimal;
    friend class uBaseEffect;
    friend class uBloomFilter;
    friend class uCamera;
    friend class uCapsuleCubeMapLight;
    friend class uChain;
    friend class uCharacter;
    friend class uCloudControl;
    friend class uCnsBowUpper;
    friend class uCnsChain;
    friend class uCnsIK;
    friend class uCnsJointOffset;
    friend class uCnsLookAt;
    friend class uCnsLookAtEyeball;
    friend class uCnsShakeCtrl;
    friend class uCnsTurnUpper;
    friend class uColorCorrectFilter;
    friend class uCorePointSearch;
    friend class uCustomSimSoftBody;
    friend class uDDOModel;
    friend class uDNInfLightStateTransSpritDragon;
    friend class uDPEnvMap;
    friend class uEfCam;
    friend class uEffect;
    friend class uEffectExt;
    friend class uEnvMap;
    friend class uFreeCamera;
    friend class uFullbodyIKHuman2;
    friend class uGUIAim;
    friend class uGUIAreaMaster;
    friend class uGUIArisenCard;
    friend class uGUIBase;
    friend class uGUIBazaar;
    friend class uGUIBazaarItemSearch;
    friend class uGUIBoughtBox;
    friend class uGUICraft;
    friend class uGUIDamage;
    friend class uGUIGPConfirm;
    friend class uGUIItemAppraise;
    friend class uGUIItemBase01;
    friend class uGUIItemKeyItem01;
    friend class uGUIPawnExpedition;
    friend class uGUIPopBase;
    friend class uGUIPopCmd01;
    friend class uGUIQuestInfo;
    friend class uGUIShop;
    friend class uGUISkill;
    friend class uGUIUseItemBase;
    friend class uGeometry2;
    friend class uGeometry2GroupCollider;
    friend class uGeometry3;
    friend class uGodRaysFilter;
    friend class uGrass;
    friend class uGrass2;
    friend class uGrassMarkLine;
    friend class uGrassMarkPoint;
    friend class uGrassWindDirection;
    friend class uGrassWindLine;
    friend class uGrassWindPoint;
    friend class uHuman;
    friend class uLight;
    friend class uLightSpaceShadow;
    friend class uModel;
    friend class uMotionCamera;
    friend class uOmModel;
    friend class uOrthoCamera;
    friend class uPointCubeMapLight;
    friend class uPointLight;
    friend class uPointLightExt;
    friend class uPointShadow;
    friend class uProjectionEffect;
    friend class uProjectionShadow;
    friend class uProjectionTexture;
    friend class uRagdoll;
    friend class uReflectionMap;
    friend class uReflectiveShadowMap;
    friend class uRigidBody;
    friend class uScrBaseModel;
    friend class uScrModel;
    friend class uScrollCollisionGeometry;
    friend class uShlAlchemyTrapAttack;
    friend class uShlArrowInc;
    friend class uShlBakuensen;
    friend class uShlBase;
    friend class uShlFollowMove;
    friend class uShlGeneAlongGround;
    friend class uShlGenerator;
    friend class uShlHoming;
    friend class uShlJob06CS12;
    friend class uShlMeteo;
    friend class uShlMeteoCtrl;
    friend class uShlRenmadanCtrl;
    friend class uShlSpeed;
    friend class uSimSoftBody;
    friend class uSky;
    friend class uSkyGrass;
    friend class uSkyHemiSphereLight;
    friend class uSkyInfiniteLight;
    friend class uSkySpotLight;
    friend class uSkyWaterModel;
    friend class uSoftBody;
    friend class uSoundSequenceSe;
    friend class uSpotLight;
    friend class uSpotLightExt;
    friend class uSpotShadow;
    friend class uStableShadow;
    friend class uTVNoiseFilter;
    friend class uUniformShadow;
    friend class uWeapon;
    friend class uWeather;
    friend class uWind;
public:
    MtVector3();
    explicit MtVector3(const f32* f);
    MtVector3(f32 _x, f32 _y, f32 _z);
    MtVector3(const MtVector4& v);
    MtVector3(const MtVector3& v);
    MtVector3(const MtVector2& v, f32 _z);
    MtVector3(const MtFloat4& v);
    MtVector3(const MtFloat3& v);
    MtVector3(const MtFloat2& v, f32 _z);
    MtVector3(const MtFloat4A&);
    MtVector3(const MtFloat3A& v);
    MtVector3(const MtFloat2A&, f32);
    MtVector3(const MtHalf4&);
    explicit MtVector3(f32 v);
    const MtVector3& operator=(const MtVector4& v);
    const MtVector3& operator=(const MtVector3& v);
    const MtVector3& operator=(const MtFloat4& v);
    const MtVector3& operator=(const MtFloat3& v);
    const MtVector3& operator=(const MtFloat4A&);
    const MtVector3& operator=(const MtFloat3A& v);
    const MtVector3& operator=(const MtHalf4&);
    const MtVector3& operator=(f32 v);
    operator float *();
    operator const float *() const;
    MtVector3 operator+() const;
    MtVector3 operator-() const;
    MtVector3& operator+=(const MtVector3& s);
    MtVector3& operator+=(f32 s);
    MtVector3& operator-=(const MtVector3& s);
    MtVector3& operator-=(f32 s);
    MtVector3& operator*=(const MtVector3& s);
    MtVector3& operator*=(f32 s);
    MtVector3 operator+(const MtVector3& s) const;
    MtVector3 operator+(f32 s) const;
    MtVector3 operator-(const MtVector3& s) const;
    MtVector3 operator-(f32 s) const;
    MtVector3 operator*(const MtVector3& s) const;
    MtVector3 operator*(f32 s) const;
    bool operator==(const MtVector3& s) const;
    bool operator!=(const MtVector3& s) const;
    bool isNearEqual(const MtVector3& s, const MtVector3& epsilon) const;
    const MtVector3 abs() const;
    const MtVector3 minimize(const MtVector3& v) const;
    const MtVector3 maximize(const MtVector3& v) const;
    static const MtVector3 lerp(const MtVector3& a, const MtVector3& b, f32 t);
    static const MtVector3 hermite(const MtVector3& v0, const MtVector3& v1, const MtVector3& d0, const MtVector3& d1, f32 t);
    static const MtVector3 catmullrom(const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&, f32);
    f32 innerProduct(const MtVector3& s) const;
    MtVector4 innerProductBq(const MtVector3& s) const;
    MtVector3 outerProduct(const MtVector3& t) const;
    const MtVector3 normalize() const;
    const MtVector3 normalizeFast() const;
    const MtVector3 normalizeEst() const;
    f32 length() const;
    MtVector4 lengthBq() const;
    f32 lengthSq() const;
    MtVector4 transform(const MtMatrix& m) const;
    MtVector3 transformCoord(const MtMatrix& m) const;
    MtVector3 transformNormal(const MtMatrix& m) const;
    void setLength(f32 len);
    MtVector3 sin() const;
    MtVector3 cos() const;
    MtVector3 tan() const;
    MtVector3 asin() const;
    MtVector3 atan() const;
    void sincos(MtVector3* psin, MtVector3* pcos) const;
    u32 closestAxis() const;
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    f32 z;  // offset: 0x8
private:
    f32 pad_;  // offset: 0xc
public:
    static const MtVector3 Zero;
    static const MtVector3 One;
    static const MtVector3 NegativeOne;
    static const MtVector3 AxisX;
    static const MtVector3 AxisY;
    static const MtVector3 AxisZ;
    static const MtVector3 Min;
    static const MtVector3 Max;
    static const MtVector3 Epsilon;
};

class alignas(16) MtVector4
{
public:
    MtVector4();
    explicit MtVector4(const f32* f);
    MtVector4(f32 _x, f32 _y, f32 _z);
    MtVector4(f32 _x, f32 _y, f32 _z, f32 _w);
    explicit MtVector4(f32 v);
    MtVector4(const MtQuaternion& v);
    MtVector4(const MtVector4& v);
    MtVector4(const MtVector3& v, f32 _w);
    MtVector4(const MtVector2& v, f32 _z, f32 _w);
    MtVector4(const MtFloat4& v);
    MtVector4(const MtFloat3& v, f32 _w);
    MtVector4(const MtFloat2& v, f32 _z, f32 _w);
    MtVector4(const MtFloat4A&);
    MtVector4(const MtFloat3A& v, f32 _w);
    MtVector4(const MtFloat2A&, f32, f32);
    MtVector4(const MtHalf4& v);
    const MtVector4& operator=(const MtQuaternion& v);
    const MtVector4& operator=(const MtVector4& v);
    const MtVector4& operator=(const MtFloat4& v);
    const MtVector4& operator=(const MtFloat4A&);
    const MtVector4& operator=(const MtHalf4&);
    const MtVector4& operator=(f32 v);
    operator float *();
    operator const float *() const;
    MtVector4 operator+() const;
    MtVector4 operator-() const;
    MtVector4& operator+=(const MtVector4& s);
    MtVector4& operator+=(f32);
    MtVector4& operator-=(const MtVector4& s);
    MtVector4& operator-=(f32);
    MtVector4& operator*=(const MtVector4& s);
    MtVector4& operator*=(f32 s);
    MtVector4 operator+(const MtVector4& s) const;
    MtVector4 operator+(f32 s) const;
    MtVector4 operator-(const MtVector4& s) const;
    MtVector4 operator-(f32) const;
    MtVector4 operator*(const MtVector4& s) const;
    MtVector4 operator*(f32 s) const;
    bool operator==(const MtVector4& s) const;
    bool operator!=(const MtVector4& s) const;
    bool isNearEqual(const MtVector4&, const MtVector4&) const;
    const MtVector4 abs() const;
    const MtVector4 minimize(const MtVector4& v) const;
    const MtVector4 maximize(const MtVector4& v) const;
    static const MtVector4 lerp(const MtVector4& a, const MtVector4& b, f32 t);
    static const MtVector4 hermite(const MtVector4& v0, const MtVector4& v1, const MtVector4& d0, const MtVector4& d1, f32 t);
    static const MtVector4 catmullrom(const MtVector4&, const MtVector4&, const MtVector4&, const MtVector4&, f32);
    f32 innerProduct(const MtVector4& s) const;
    f32 innerProduct(const MtVector3& s) const;
    MtVector4 innerProductBq(const MtVector4&) const;
    MtVector3 outerProduct(const MtVector3& t) const;
    const MtVector4 normalize() const;
    const MtVector4 normalizeFast() const;
    const MtVector4 normalizeEst() const;
    f32 length() const;
    MtVector4 lengthBq() const;
    f32 lengthSq() const;
    MtVector4 transform(const MtMatrix& m) const;
    MtVector4 transformPos(const MtMatrix& m) const;
    MtVector4 transformNormal(const MtMatrix& m) const;
    void setLength(f32 len);
    MtVector4 sin() const;
    MtVector4 cos() const;
    MtVector4 asin() const;
    MtVector4 acos() const;
    MtVector4 atan() const;
    void sincos(MtVector4*, MtVector4*) const;
    MtVector4 pow(const MtVector4&) const;
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    f32 z;  // offset: 0x8
    f32 w;  // offset: 0xc
    static const MtVector4 Zero;
    static const MtVector4 One;
    static const MtVector4 NegativeOne;
    static const MtVector4 Identity;
    static const MtVector4 AxisX;
    static const MtVector4 AxisY;
    static const MtVector4 AxisZ;
    static const MtVector4 AxisW;
    static const MtVector4 Min;
    static const MtVector4 Max;
    static const MtVector4 Epsilon;
};

class MtMatrix
{
public:
    MtMatrix();
    explicit MtMatrix(const f32*);
    MtMatrix(f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11, f32 m12, f32 m13, f32 m20, f32 m21, f32 m22, f32 m23, f32 m30, f32 m31, f32 m32, f32 m33);
    MtMatrix(const MtMatrix& s);
    MtMatrix(const MtMatrix33& v);
    MtMatrix(const MtFloat3x3& v);
    MtMatrix(const MtFloat4x3& v);
    MtMatrix(const MtFloat3x4& v);
    MtMatrix(const MtFloat4x4& v);
    MtMatrix(const MtQuaternion& rotation);
    MtMatrix(const MtQuaternion& rotation, const MtVector3& translation);
    void identity();
    MtMatrix& operator=(const MtMatrix& s);
    MtMatrix& operator=(const MtMatrix33&);
    MtMatrix& operator=(const MtFloat3x3&);
    MtMatrix& operator=(const MtFloat4x3&);
    MtMatrix& operator=(const MtFloat3x4&);
    MtMatrix& operator=(const MtFloat4x4& v);
    MtMatrix operator*(const MtMatrix& s) const;
    void operator*=(const MtMatrix& s);
    MtMatrix operator*(f32 s) const;
    MtMatrix operator+(const MtMatrix& s) const;
    void operator+=(const MtMatrix& s);
    bool operator==(const MtMatrix& s) const;
    bool operator!=(const MtMatrix& s) const;
    operator float *() const;
    void setRotateX(f32 a);
    void setRotateXFast(f32 a);
    void setRotateXSinCos(f32, f32);
    void setRotateY(f32 a);
    void setRotateYFast(f32 a);
    void setRotateYSinCos(f32 siny, f32 cosy);
    void setRotateZ(f32 a);
    void setRotateZFast(f32);
    void setRotateZSinCos(f32 sinz, f32 cosz);
    void setRotateXYZ(const MtVector3& v);
    void setRotateXZY(const MtVector3& v);
    void setRotateYXZ(const MtVector3& v);
    void setRotateYZX(const MtVector3& v);
    void setRotateZXY(const MtVector3& v);
    void setRotateZYX(const MtVector3& v);
    void setRotateAxis(const MtVector3& v, f32 a);
    void setRotateQuaternion(const MtQuaternion& q);
    void setRotTransQuaternion(const MtQuaternion& q, const MtVector3& t);
    void setRotateVectorXY(const MtVector3&, const MtVector3&, const MtVector3&);
    void setRotateVectorXZ(const MtVector3&, const MtVector3&, const MtVector3&);
    void setRotateVectorYX(const MtVector3&, const MtVector3&, const MtVector3&);
    void setRotateVectorYZ(const MtVector3&, const MtVector3&, const MtVector3&);
    void setRotateVectorZX(const MtVector3&, const MtVector3&, const MtVector3&);
    void setRotateVectorZY(const MtVector3&, const MtVector3&, const MtVector3&);
    void setTranslate(const MtVector3& v);
    void setScale(const MtVector3& v);
    void setRotTransXYZ(const MtVector3& v, const MtVector3& trans);
    void setMulMatrix(const MtMatrix& a, const MtMatrix& b);
    void setMulTransposeMatrix(const MtMatrix& a, const MtMatrix& b);
    void mulScale(const MtVector3& v);
    void mulRotateX(f32 a);
    void mulRotateY(f32 a);
    void mulRotateZ(f32 a);
    void setRotateAxisFast(const MtVector3&, f32);
    void mulRotateXFast(f32);
    void mulRotateYFast(f32 a);
    void mulRotateZFast(f32);
    void mulTranslate(const MtVector3& v);
    void mulRotTransXYZ(const MtVector3& rot, const MtVector3& trans);
    void mulMatrix(const MtMatrix& s);
    void setLookAtRH(const MtVector3& eye, const MtVector3& at, const MtVector3& up);
    void setLookAtLH(const MtVector3& eye, const MtVector3& at, const MtVector3& up);
    void setPerspectiveFovRH(f32 near_plane, f32 far_plane, f32 fov, f32 aspect);
    void setPerspectiveFovLH(f32 near_plane, f32 far_plane, f32 fov, f32 aspect);
    void setPerspectiveRH(f32 w, f32 h, f32 near_plane, f32 far_plane);
    void setPerspectiveLH(f32 w, f32 h, f32 near_plane, f32 far_plane);
    void setOrthoRH(f32 w, f32 h, f32 zn, f32 zf);
    void setOrthoLH(f32 w, f32 h, f32 zn, f32 zf);
    void setFrustum(f32 left, f32 right, f32 bottom, f32 top, f32 nearval, f32 farval);
    void setAxisZ(const MtVector3& pos, const MtVector3& dir);
    void setTranspose3x4(const MtFloat3x4& t);
    MtMatrix inverseFast() const;
    MtMatrix inverse() const;
    MtMatrix transpose() const;
    MtFloat3x4 transpose3x4() const;
    MtMatrix orthogonalize() const;
    const MtVector3 eulerAngleXYZ() const;
    const MtVector3 eulerAngleXZY() const;
    const MtVector3 eulerAngleYXZ() const;
    const MtVector3 eulerAngleYZX() const;
    const MtVector3 eulerAngleZXY() const;
    const MtVector3 eulerAngleZYX() const;
    void setInterpolationXY(const MtMatrix& _a, const MtMatrix& _s, f32 rate);
    void setProjection(const MtVector4& _plane, const MtVector4& _dir);
    void setReflection(const MtVector4& _plane);
    void setAxisX(const MtVector3&);
    void setAxisY(const MtVector3&);
    void setAxisZ(const MtVector3&);
    void setPos(const MtVector3& pos);
    MtVector3 axisX() const;
    MtVector3 axisY() const;
    MtVector3 axisZ() const;
    MtVector3 pos() const;
public:
    MtVector4 m[4];  // offset: 0x0
    static const MtMatrix Zero;
    static const MtMatrix Identity;
    static const MtMatrix RGB2YCbCr;
    static const MtMatrix YCbCr2RGB;
};

class MtMatrix33
{
public:
    MtMatrix33();
    explicit MtMatrix33(const f32*);
    MtMatrix33(f32 m00, f32 m01, f32 m02, f32 m10, f32 m11, f32 m12, f32 m20, f32 m21, f32 m22);
    MtMatrix33(const MtMatrix33&);
    MtMatrix33(const MtMatrix& v);
    MtMatrix33(const MtFloat3x3&);
    void identity();
    MtMatrix33& operator=(const MtMatrix33&);
    MtMatrix33& operator=(const MtMatrix& v);
    MtMatrix33& operator=(const MtFloat3x3&);
    MtMatrix33 operator*(const MtMatrix33&) const;
    void operator*=(const MtMatrix33&);
    MtMatrix33 operator*(f32) const;
    MtMatrix33 operator+(const MtMatrix33&) const;
    void operator+=(const MtMatrix33&);
    bool operator==(const MtMatrix33&) const;
    bool operator!=(const MtMatrix33&) const;
    operator float *() const;
    void setRotateZ(f32);
    void setRotateZFast(f32);
    void setRotateZSinCos(f32, f32);
    void setTranslate(const MtVector2&);
    void setScale(const MtVector2&);
    void setMulMatrix(const MtMatrix33&, const MtMatrix33&);
    void setMulTransposeMatrix(const MtMatrix33&, const MtMatrix33&);
    void mulScale(const MtVector2&);
    void mulRotateZ(f32);
    void mulRotateZFast(f32);
    void mulTranslate(const MtVector2&);
    void mulMatrix(const MtMatrix33&);
    MtMatrix33 inverseFast() const;
    MtMatrix33 inverse() const;
    MtMatrix33 transpose() const;
    f32 eulerAngleZ() const;
public:
    MtVector3 m[3];  // offset: 0x0
    static const MtMatrix33 Zero;
    static const MtMatrix33 Identity;
};

inline MtFloat2::MtFloat2() {
}

inline MtFloat2A::MtFloat2A() {
}

inline MtFloat3::MtFloat3() {
}

inline MtFloat3A::MtFloat3A() {
}

inline MtFloat3x3::MtFloat3x3() {
}

inline MtFloat3x4::MtFloat3x4() {
}

inline MtFloat4::MtFloat4() {
}

inline MtFloat4::MtFloat4(f32 _x, f32 _y, f32 _z, f32 _w) {
    this->x = _x;
    this->y = _y;
    this->z = _z;
    this->w = _w;
}

inline MtFloat4A::MtFloat4A() {
}

inline MtFloat4x3::MtFloat4x3() {
}

inline MtFloat4x4::MtFloat4x4() {
}

inline MtHalf::MtHalf() {
}

inline MtHalf4::MtHalf4() {
}

inline MtInt2::MtInt2() {
}

inline s32 MtMath::absi(s32 i) {
    return (i ^ (i >> 31)) - (i >> 31);
}

inline MtMatrix::MtMatrix() {
}

inline MtMatrix::MtMatrix(const MtMatrix& s) {
    this->m[0] = s.m[0];
    this->m[1] = s.m[1];
    this->m[2] = s.m[2];
    this->m[3] = s.m[3];
}

inline MtMatrix::MtMatrix(const MtFloat3x3& v) {
    this->m[0] = MtVector4(v.m[0][0], v.m[0][1], v.m[0][2], 0.0f);
    this->m[1] = MtVector4(v.m[1][0], v.m[1][1], v.m[1][2], 0.0f);
    this->m[2] = MtVector4(v.m[2][0], v.m[2][1], v.m[2][2], 0.0f);
    this->m[3] = MtVector4(0.0f, 0.0f, 0.0f, 1.0f);
}

inline MtMatrix::MtMatrix(const MtFloat4x3& v) {
    this->m[0] = MtVector4(v.m[0][0], v.m[0][1], v.m[0][2], 0.0f);
    this->m[1] = MtVector4(v.m[1][0], v.m[1][1], v.m[1][2], 0.0f);
    this->m[2] = MtVector4(v.m[2][0], v.m[2][1], v.m[2][2], 0.0f);
    this->m[3] = MtVector4(v.m[3][0], v.m[3][1], v.m[3][2], 1.0f);
}

inline MtMatrix::MtMatrix(const MtFloat3x4& v) {
    this->m[0] = MtVector4(v.m[0][0], v.m[0][1], v.m[0][2], v.m[0][3]);
    this->m[1] = MtVector4(v.m[1][0], v.m[1][1], v.m[1][2], v.m[1][3]);
    this->m[2] = MtVector4(v.m[2][0], v.m[2][1], v.m[2][2], v.m[2][3]);
    this->m[3] = MtVector4(0.0f, 0.0f, 0.0f, 1.0f);
}

inline MtMatrix::MtMatrix(const MtFloat4x4& v) {
    this->m[0] = MtVector4(v.m[0][0], v.m[0][1], v.m[0][2], v.m[0][3]);
    this->m[1] = MtVector4(v.m[1][0], v.m[1][1], v.m[1][2], v.m[1][3]);
    this->m[2] = MtVector4(v.m[2][0], v.m[2][1], v.m[2][2], v.m[2][3]);
    this->m[3] = MtVector4(v.m[3][0], v.m[3][1], v.m[3][2], v.m[3][3]);
}

inline MtQuaternion::MtQuaternion() {
}

inline MtQuaternion::MtQuaternion(const MtQuaternion& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = v.w;
}

inline const MtQuaternion& MtQuaternion::operator=(const MtQuaternion& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = v.w;
    return *this;
}

inline MtVector2::MtVector2() {
}

inline MtVector2::MtVector2(const MtVector2& v) {
    this->x = v.x;
    this->y = v.y;
}

inline const MtVector2& MtVector2::operator=(const MtVector2& v) {
    this->x = v.x;
    this->y = v.y;
    return *this;
}

inline MtVector3::MtVector3() {
    this->pad_ = 0.0f;
}

inline const MtVector3& MtVector3::operator=(const MtVector3& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->pad_ = 0.0f;
    return *this;
}

inline const MtVector3& MtVector3::operator=(const MtFloat3& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->pad_ = 0.0f;
    return *this;
}

inline MtVector4::MtVector4() {
}

inline MtVector4::MtVector4(const MtVector4& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = v.w;
}

#include <emmintrin.h>
#include <math.h>
#include <string.h>
#include <xmmintrin.h>
inline MtFloat2::MtFloat2(f32 _x, f32 _y) {
    this->x = _x;
    this->y = _y;
}

inline MtFloat2::MtFloat2(const MtVector3& v) {
    this->x = v.x;
    this->y = v.y;
}

inline MtFloat2::MtFloat2(const MtVector4& v) {
    this->x = v.x;
    this->y = v.y;
}

inline MtFloat2::operator float *() {
    // unproven
    return &x;
}

inline bool MtFloat2::operator!=(const MtFloat2& s) const {
    // unproven
    return x != s.x || y != s.y;
}

inline const MtFloat2& MtFloat2::operator=(const MtVector4& v) {
    x = v.x;
    y = v.y;
    return *this;
}

inline bool MtFloat2::operator==(const MtFloat2& s) const {
    // unproven
    return x == s.x && y == s.y;
}

inline MtFloat3::MtFloat3(f32 _x, f32 _y, f32 _z) {
    // unproven
    this->x = _x;
    this->y = _y;
    this->z = _z;
}

inline MtFloat3::MtFloat3(const MtVector3& v) {
    // unproven
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
}

inline MtFloat3::operator float *() {
    // unproven
    return &x;
}

inline const MtFloat3& MtFloat3::operator=(const MtVector3& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    return *this;
}

inline const MtFloat3& MtFloat3::operator=(const MtVector4& v) {
    // unproven
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    return *this;
}

inline const MtFloat3A& MtFloat3A::operator=(const MtVector4& v) {
    // unproven
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    return *this;
}

inline const MtFloat3x3& MtFloat3x3::operator=(const MtMatrix& v) {
    // unproven
    m[0][0] = v.m[0].x;
    m[0][1] = v.m[0].y;
    m[0][2] = v.m[0].z;
    m[1][0] = v.m[1].x;
    m[1][1] = v.m[1].y;
    m[1][2] = v.m[1].z;
    m[2][0] = v.m[2].x;
    m[2][1] = v.m[2].y;
    m[2][2] = v.m[2].z;
    return *this;
}

inline MtFloat3x4::MtFloat3x4(const MtMatrix& v) {
    for (u32 i = 0; i < 3; i++) {
        m[i][0] = (&v.m[0].x)[i];
        m[i][1] = (&v.m[1].x)[i];
        m[i][2] = (&v.m[2].x)[i];
        m[i][3] = (&v.m[3].x)[i];
    }
}

inline const MtFloat3x4& MtFloat3x4::operator=(const MtMatrix& v) {
    // unproven
    for (u32 i = 0; i < 3; i++) {
        m[i][0] = (&v.m[0].x)[i];
        m[i][1] = (&v.m[1].x)[i];
        m[i][2] = (&v.m[2].x)[i];
        m[i][3] = (&v.m[3].x)[i];
    }
    return *this;
}

inline MtFloat4::MtFloat4(const MtVector4& v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline MtFloat4::MtFloat4(const MtQuaternion& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = v.w;
}

inline MtFloat4::operator float *() {
    // unproven
    return &x;
}

inline MtFloat4::operator float *() const {
    return const_cast<float*>(&x);
}

inline const MtFloat4x4& MtFloat4x4::operator=(const MtMatrix& v) {
    // unproven
    memcpy(this, &v, sizeof(MtFloat4x4));
    return *this;
}

inline f32 MtMath::absf(f32 f) {
    union {
        f32 f;
        u32 i;
    } v;
    v.f = f;
    v.i &= 0x7fffffffu;
    return v.f;
}

inline f32 MtMath::clampLT0(f32 f) {
    return 0.0f > f ? 0.0f : f;
}

inline f32 MtMath::cosI(u32 i) {
    return mTfsin[(i + 1024u) & 4095ul];
}

inline f32 MtMath::cosT(f32 t) {
    // unproven
    MT_IF n;
    n.f = t * 651.898621f + 12582912.0f;
    return mTfsin[(n.i + 1024u) & 4095u];
}

inline f32 MtMath::lerp(f32 a, f32 b, f32 t) {
    // unproven
    return a + t * (b - a);
}

inline s32 MtMath::maxi(s32 a, s32 b) {
    s32 t = (a - b) >> 31;
    return (b & t) | (a & ~t);
}

inline s32 MtMath::mini(s32 a, s32 b) {
    s32 t = (b - a) >> 31;
    return (b & t) | (a & ~t);
}

inline u32 MtMath::randomT(u32 s) {
    // unproven
    return mTrandom[s & 4095u];
}

inline f32 MtMath::randomTF(u32 s) {
    // unproven
    return mTrandomF[s & 4095u];
}

inline f32 MtMath::sinI(u32 i) {
    return mTfsin[i & 4095ul];
}

inline f32 MtMath::sinT(f32 t) {
    // unproven
    MT_IF n;
    n.f = t * 651.898621f + 12582912.0f;
    return mTfsin[n.i & 4095u];
}

inline MtMatrix::MtMatrix(f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11, f32 m12, f32 m13, f32 m20, f32 m21, f32 m22, f32 m23, f32 m30, f32 m31, f32 m32, f32 m33) {
    m[0] = MtVector4(m00, m01, m02, m03);
    m[1] = MtVector4(m10, m11, m12, m13);
    m[2] = MtVector4(m20, m21, m22, m23);
    m[3] = MtVector4(m30, m31, m32, m33);
}

inline MtMatrix::MtMatrix(const MtQuaternion& rotation) {
    // unproven
    setRotateQuaternion(rotation);
}

inline MtMatrix::MtMatrix(const MtQuaternion& rotation, const MtVector3& translation) {
    // unproven
    f32 x2 = rotation.x + rotation.x;
    f32 y2 = rotation.y + rotation.y;
    f32 z2 = rotation.z + rotation.z;
    f32 wx = x2 * rotation.w;
    f32 wy = y2 * rotation.w;
    f32 wz = z2 * rotation.w;
    f32 xx = rotation.x * x2;
    f32 xy = rotation.x * y2;
    f32 xz = rotation.x * z2;
    f32 yy = rotation.y * y2;
    f32 yz = rotation.y * z2;
    f32 zz = rotation.z * z2;
    m[0].x = 1.0f - (yy + zz);
    m[0].y = xy + wz;
    m[0].z = xz - wy;
    m[0].w = 0.0f;
    m[1].x = xy - wz;
    m[1].y = 1.0f - (xx + zz);
    m[1].z = yz + wx;
    m[1].w = 0.0f;
    m[2].x = xz + wy;
    m[2].y = yz - wx;
    m[2].z = 1.0f - (xx + yy);
    m[2].w = 0.0f;
    m[3].x = translation.x;
    m[3].y = translation.y;
    m[3].z = translation.z;
    m[3].w = 1.0f;
}

inline MtVector3 MtMatrix::axisZ() const {
    return MtVector3(this->m[2]);
}

inline void MtMatrix::identity() {
    *this = Identity;
}

__attribute__((used)) inline MtMatrix MtMatrix::inverse() const {
    // unproven
    MtMatrix d;
    f32 d0 = (*this)[5] * (*this)[10] * (*this)[15] + (*this)[6] * (*this)[11] * (*this)[13] + (*this)[7] * (*this)[9] * (*this)[14] - (*this)[7] * (*this)[10] * (*this)[13] - (*this)[11] * (*this)[14] * (*this)[5] - (*this)[15] * (*this)[6] * (*this)[9];
    f32 d1 = -((*this)[1] * (*this)[10] * (*this)[15] + (*this)[2] * (*this)[11] * (*this)[13] + (*this)[3] * (*this)[9] * (*this)[14] - (*this)[3] * (*this)[10] * (*this)[13] - (*this)[11] * (*this)[14] * (*this)[1] - (*this)[15] * (*this)[2] * (*this)[9]);
    f32 d2 = (*this)[1] * (*this)[6] * (*this)[15] + (*this)[2] * (*this)[7] * (*this)[13] + (*this)[3] * (*this)[5] * (*this)[14] - (*this)[3] * (*this)[6] * (*this)[13] - (*this)[7] * (*this)[14] * (*this)[1] - (*this)[15] * (*this)[2] * (*this)[5];
    f32 d3 = -((*this)[1] * (*this)[6] * (*this)[11] + (*this)[2] * (*this)[7] * (*this)[9] + (*this)[3] * (*this)[5] * (*this)[10] - (*this)[3] * (*this)[6] * (*this)[9] - (*this)[7] * (*this)[10] * (*this)[1] - (*this)[11] * (*this)[2] * (*this)[5]);
    f32 s = (*this)[0] * d0 + (*this)[4] * d1 + (*this)[8] * d2 + (*this)[12] * d3;
    if (s == 0.0f) {
        d = MtMatrix::Identity;
        return d;
    }
    s = 1.0f / s;
    d.m[0].x = d0 * s;
    d.m[0].y = d1 * s;
    d.m[0].z = d2 * s;
    d.m[0].w = d3 * s;
    d.m[1].x = -((*this)[4] * (*this)[10] * (*this)[15] + (*this)[6] * (*this)[11] * (*this)[12] + (*this)[7] * (*this)[8] * (*this)[14] - (*this)[7] * (*this)[10] * (*this)[12] - (*this)[11] * (*this)[14] * (*this)[4] - (*this)[15] * (*this)[6] * (*this)[8]) * s;
    d.m[1].y = ((*this)[0] * (*this)[10] * (*this)[15] + (*this)[2] * (*this)[11] * (*this)[12] + (*this)[3] * (*this)[8] * (*this)[14] - (*this)[3] * (*this)[10] * (*this)[12] - (*this)[11] * (*this)[14] * (*this)[0] - (*this)[15] * (*this)[2] * (*this)[8]) * s;
    d.m[1].z = -((*this)[0] * (*this)[6] * (*this)[15] + (*this)[2] * (*this)[7] * (*this)[12] + (*this)[3] * (*this)[4] * (*this)[14] - (*this)[3] * (*this)[6] * (*this)[12] - (*this)[7] * (*this)[14] * (*this)[0] - (*this)[15] * (*this)[2] * (*this)[4]) * s;
    d.m[1].w = ((*this)[0] * (*this)[6] * (*this)[11] + (*this)[2] * (*this)[7] * (*this)[8] + (*this)[3] * (*this)[4] * (*this)[10] - (*this)[3] * (*this)[6] * (*this)[8] - (*this)[7] * (*this)[10] * (*this)[0] - (*this)[11] * (*this)[2] * (*this)[4]) * s;
    d.m[2].x = ((*this)[4] * (*this)[9] * (*this)[15] + (*this)[5] * (*this)[11] * (*this)[12] + (*this)[7] * (*this)[8] * (*this)[13] - (*this)[7] * (*this)[9] * (*this)[12] - (*this)[11] * (*this)[13] * (*this)[4] - (*this)[15] * (*this)[5] * (*this)[8]) * s;
    d.m[2].y = -((*this)[0] * (*this)[9] * (*this)[15] + (*this)[1] * (*this)[11] * (*this)[12] + (*this)[3] * (*this)[8] * (*this)[13] - (*this)[3] * (*this)[9] * (*this)[12] - (*this)[11] * (*this)[13] * (*this)[0] - (*this)[15] * (*this)[1] * (*this)[8]) * s;
    d.m[2].z = ((*this)[0] * (*this)[5] * (*this)[15] + (*this)[1] * (*this)[7] * (*this)[12] + (*this)[3] * (*this)[4] * (*this)[13] - (*this)[3] * (*this)[5] * (*this)[12] - (*this)[7] * (*this)[13] * (*this)[0] - (*this)[15] * (*this)[1] * (*this)[4]) * s;
    d.m[2].w = -((*this)[0] * (*this)[5] * (*this)[11] + (*this)[1] * (*this)[7] * (*this)[8] + (*this)[3] * (*this)[4] * (*this)[9] - (*this)[3] * (*this)[5] * (*this)[8] - (*this)[7] * (*this)[9] * (*this)[0] - (*this)[11] * (*this)[1] * (*this)[4]) * s;
    d.m[3].x = -((*this)[4] * (*this)[9] * (*this)[14] + (*this)[5] * (*this)[10] * (*this)[12] + (*this)[6] * (*this)[8] * (*this)[13] - (*this)[6] * (*this)[9] * (*this)[12] - (*this)[10] * (*this)[13] * (*this)[4] - (*this)[14] * (*this)[5] * (*this)[8]) * s;
    d.m[3].y = ((*this)[0] * (*this)[9] * (*this)[14] + (*this)[1] * (*this)[10] * (*this)[12] + (*this)[2] * (*this)[8] * (*this)[13] - (*this)[2] * (*this)[9] * (*this)[12] - (*this)[10] * (*this)[13] * (*this)[0] - (*this)[14] * (*this)[1] * (*this)[8]) * s;
    d.m[3].z = -((*this)[0] * (*this)[5] * (*this)[14] + (*this)[1] * (*this)[6] * (*this)[12] + (*this)[2] * (*this)[4] * (*this)[13] - (*this)[2] * (*this)[5] * (*this)[12] - (*this)[6] * (*this)[13] * (*this)[0] - (*this)[14] * (*this)[1] * (*this)[4]) * s;
    d.m[3].w = ((*this)[0] * (*this)[5] * (*this)[10] + (*this)[1] * (*this)[6] * (*this)[8] + (*this)[2] * (*this)[4] * (*this)[9] - (*this)[2] * (*this)[5] * (*this)[8] - (*this)[6] * (*this)[9] * (*this)[0] - (*this)[10] * (*this)[1] * (*this)[4]) * s;
    return d;
}

inline MtMatrix MtMatrix::inverseFast() const {
    // unproven
    MtMatrix r;
    r.m[0].x = m[0].x;
    r.m[1].x = m[0].y;
    r.m[2].x = m[0].z;
    r.m[0].y = m[1].x;
    r.m[1].y = m[1].y;
    r.m[2].y = m[1].z;
    r.m[0].z = m[2].x;
    r.m[1].z = m[2].y;
    r.m[2].z = m[2].z;
    r.m[3].x = -(m[0].x * m[3].x + m[0].y * m[3].y + m[0].z * m[3].z);
    r.m[3].y = -(m[1].x * m[3].x + m[1].y * m[3].y + m[1].z * m[3].z);
    r.m[3].z = -(m[2].x * m[3].x + m[2].y * m[3].y + m[2].z * m[3].z);
    r.m[2].w = 0.0f;
    r.m[1].w = 0.0f;
    r.m[0].w = 0.0f;
    r.m[3].w = 1.0f;
    return r;
}

inline void MtMatrix::mulMatrix(const MtMatrix& s) {
    *this *= s;
}

inline void MtMatrix::mulRotateX(f32 a) {
    MtMatrix m;
    m.setRotateX(a);
    *this *= m;
}

inline void MtMatrix::mulRotateY(f32 a) {
    MtMatrix mat;
    mat.setRotateY(a);
    *this *= mat;
}

inline void MtMatrix::mulRotateYFast(f32 a) {
    MtMatrix m;
    m.setRotateYFast(a);
    *this *= m;
}

inline void MtMatrix::mulRotateZ(f32 a) {
    MtMatrix m;
    m.setRotateZ(a);
    *this *= m;
}

inline void MtMatrix::mulScale(const MtVector3& v) {
    // unproven
    MtMatrix s;
    s.setScale(v);
    *this *= s;
}

inline void MtMatrix::mulTranslate(const MtVector3& v) {
    // unproven
    MtMatrix s;
    s.setTranslate(v);
    *this *= s;
}

inline MtMatrix::operator float *() const {
    // unproven
    return const_cast<f32*>(&m[0].x);
}

inline MtMatrix MtMatrix::operator*(const MtMatrix& s) const {
    // unproven
    return MtMatrix(
        m[0][0] * s.m[0].x + m[0][1] * s.m[1].x + m[0][2] * s.m[2].x + m[0][3] * s.m[3].x,
        m[0][0] * s.m[0].y + m[0][1] * s.m[1].y + m[0][2] * s.m[2].y + m[0][3] * s.m[3].y,
        m[0][0] * s.m[0].z + m[0][1] * s.m[1].z + m[0][2] * s.m[2].z + m[0][3] * s.m[3].z,
        m[0][0] * s.m[0].w + m[0][1] * s.m[1].w + m[0][2] * s.m[2].w + m[0][3] * s.m[3].w,
        m[1][0] * s.m[0].x + m[1][1] * s.m[1].x + m[1][2] * s.m[2].x + m[1][3] * s.m[3].x,
        m[1][0] * s.m[0].y + m[1][1] * s.m[1].y + m[1][2] * s.m[2].y + m[1][3] * s.m[3].y,
        m[1][0] * s.m[0].z + m[1][1] * s.m[1].z + m[1][2] * s.m[2].z + m[1][3] * s.m[3].z,
        m[1][0] * s.m[0].w + m[1][1] * s.m[1].w + m[1][2] * s.m[2].w + m[1][3] * s.m[3].w,
        m[2][0] * s.m[0].x + m[2][1] * s.m[1].x + m[2][2] * s.m[2].x + m[2][3] * s.m[3].x,
        m[2][0] * s.m[0].y + m[2][1] * s.m[1].y + m[2][2] * s.m[2].y + m[2][3] * s.m[3].y,
        m[2][0] * s.m[0].z + m[2][1] * s.m[1].z + m[2][2] * s.m[2].z + m[2][3] * s.m[3].z,
        m[2][0] * s.m[0].w + m[2][1] * s.m[1].w + m[2][2] * s.m[2].w + m[2][3] * s.m[3].w,
        m[3][0] * s.m[0].x + m[3][1] * s.m[1].x + m[3][2] * s.m[2].x + m[3][3] * s.m[3].x,
        m[3][0] * s.m[0].y + m[3][1] * s.m[1].y + m[3][2] * s.m[2].y + m[3][3] * s.m[3].y,
        m[3][0] * s.m[0].z + m[3][1] * s.m[1].z + m[3][2] * s.m[2].z + m[3][3] * s.m[3].z,
        m[3][0] * s.m[0].w + m[3][1] * s.m[1].w + m[3][2] * s.m[2].w + m[3][3] * s.m[3].w);
}

inline MtMatrix MtMatrix::operator*(f32 s) const {
    // unproven
    MtMatrix r;
    const __m128 f = _mm_set1_ps(s);
    const __m128 a0 = _mm_mul_ps(_mm_loadu_ps(&m[0].x), f);
    const __m128 a1 = _mm_mul_ps(_mm_loadu_ps(&m[1].x), f);
    const __m128 a2 = _mm_mul_ps(_mm_loadu_ps(&m[2].x), f);
    const __m128 a3 = _mm_mul_ps(_mm_loadu_ps(&m[3].x), f);
    _mm_storeu_ps(&r.m[0].x, a0);
    _mm_storeu_ps(&r.m[1].x, a1);
    _mm_storeu_ps(&r.m[2].x, a2);
    _mm_storeu_ps(&r.m[3].x, a3);
    return r;
}

inline void MtMatrix::operator*=(const MtMatrix& s) {
    // unproven
    f32 d00 = m[0][0] * s.m[0].x + m[0][1] * s.m[1].x + m[0][2] * s.m[2].x + m[0][3] * s.m[3].x;
    f32 d01 = m[0][0] * s.m[0].y + m[0][1] * s.m[1].y + m[0][2] * s.m[2].y + m[0][3] * s.m[3].y;
    f32 d02 = m[0][0] * s.m[0].z + m[0][1] * s.m[1].z + m[0][2] * s.m[2].z + m[0][3] * s.m[3].z;
    f32 d03 = m[0][0] * s.m[0].w + m[0][1] * s.m[1].w + m[0][2] * s.m[2].w + m[0][3] * s.m[3].w;
    f32 d10 = m[1][0] * s.m[0].x + m[1][1] * s.m[1].x + m[1][2] * s.m[2].x + m[1][3] * s.m[3].x;
    f32 d11 = m[1][0] * s.m[0].y + m[1][1] * s.m[1].y + m[1][2] * s.m[2].y + m[1][3] * s.m[3].y;
    f32 d12 = m[1][0] * s.m[0].z + m[1][1] * s.m[1].z + m[1][2] * s.m[2].z + m[1][3] * s.m[3].z;
    f32 d13 = m[1][0] * s.m[0].w + m[1][1] * s.m[1].w + m[1][2] * s.m[2].w + m[1][3] * s.m[3].w;
    f32 d20 = m[2][0] * s.m[0].x + m[2][1] * s.m[1].x + m[2][2] * s.m[2].x + m[2][3] * s.m[3].x;
    f32 d21 = m[2][0] * s.m[0].y + m[2][1] * s.m[1].y + m[2][2] * s.m[2].y + m[2][3] * s.m[3].y;
    f32 d22 = m[2][0] * s.m[0].z + m[2][1] * s.m[1].z + m[2][2] * s.m[2].z + m[2][3] * s.m[3].z;
    f32 d23 = m[2][0] * s.m[0].w + m[2][1] * s.m[1].w + m[2][2] * s.m[2].w + m[2][3] * s.m[3].w;
    f32 d30 = m[3][0] * s.m[0].x + m[3][1] * s.m[1].x + m[3][2] * s.m[2].x + m[3][3] * s.m[3].x;
    f32 d31 = m[3][0] * s.m[0].y + m[3][1] * s.m[1].y + m[3][2] * s.m[2].y + m[3][3] * s.m[3].y;
    f32 d32 = m[3][0] * s.m[0].z + m[3][1] * s.m[1].z + m[3][2] * s.m[2].z + m[3][3] * s.m[3].z;
    f32 d33 = m[3][0] * s.m[0].w + m[3][1] * s.m[1].w + m[3][2] * s.m[2].w + m[3][3] * s.m[3].w;
    m[0].x = d00; m[0].y = d01; m[0].z = d02; m[0].w = d03;
    m[1].x = d10; m[1].y = d11; m[1].z = d12; m[1].w = d13;
    m[2].x = d20; m[2].y = d21; m[2].z = d22; m[2].w = d23;
    m[3].x = d30; m[3].y = d31; m[3].z = d32; m[3].w = d33;
}

inline MtMatrix MtMatrix::operator+(const MtMatrix& s) const {
    // unproven
    MtMatrix r;
    r.m[0] = m[0] + s.m[0];
    r.m[1] = m[1] + s.m[1];
    r.m[2] = m[2] + s.m[2];
    r.m[3] = m[3] + s.m[3];
    return r;
}

inline void MtMatrix::operator+=(const MtMatrix& s) {
    // unproven
    _mm_storeu_ps(&m[0].x, _mm_add_ps(_mm_loadu_ps(&m[0].x), _mm_loadu_ps(&s.m[0].x)));
    _mm_storeu_ps(&m[1].x, _mm_add_ps(_mm_loadu_ps(&m[1].x), _mm_loadu_ps(&s.m[1].x)));
    _mm_storeu_ps(&m[2].x, _mm_add_ps(_mm_loadu_ps(&m[2].x), _mm_loadu_ps(&s.m[2].x)));
    _mm_storeu_ps(&m[3].x, _mm_add_ps(_mm_loadu_ps(&m[3].x), _mm_loadu_ps(&s.m[3].x)));
}

inline bool MtMatrix::operator==(const MtMatrix& s) const {
    // unproven
    const __m128 c0 = _mm_cmpeq_ps(_mm_loadu_ps(&m[0].x), _mm_loadu_ps(&s.m[0].x));
    const __m128 c1 = _mm_cmpeq_ps(_mm_loadu_ps(&m[1].x), _mm_loadu_ps(&s.m[1].x));
    const __m128 c2 = _mm_cmpeq_ps(_mm_loadu_ps(&m[2].x), _mm_loadu_ps(&s.m[2].x));
    const __m128 c3 = _mm_cmpeq_ps(_mm_loadu_ps(&m[3].x), _mm_loadu_ps(&s.m[3].x));
    const __v4si r = reinterpret_cast<__v4si>(_mm_and_si128(_mm_castps_si128(_mm_and_ps(_mm_and_ps(c3, c2), _mm_and_ps(c1, c0))), _mm_set1_epi32(1)));
    return r[0] && r[1] && r[2] && r[3];
}

inline MtVector3 MtMatrix::pos() const {
    // unproven
    return MtVector3(m[3]);
}

inline void MtMatrix::setMulMatrix(const MtMatrix& a, const MtMatrix& b) {
    *this = a * b;
}

inline void MtMatrix::setMulTransposeMatrix(const MtMatrix& a, const MtMatrix& b) {
    *this = a * b;
    *this = transpose();
}

inline void MtMatrix::setPos(const MtVector3& pos) {
    // unproven
    m[3] = MtVector4(pos, 1.0f);
}

inline void MtMatrix::setRotTransQuaternion(const MtQuaternion& q, const MtVector3& t) {
    // unproven
    f32* p = *this;
    f32 x2 = q.x + q.x;
    f32 y2 = q.y + q.y;
    f32 z2 = q.z + q.z;
    f32 wx = x2 * q.w;
    f32 wy = y2 * q.w;
    f32 wz = z2 * q.w;
    f32 xx = q.x * x2;
    f32 xy = q.x * y2;
    f32 xz = q.x * z2;
    f32 yy = q.y * y2;
    f32 yz = q.y * z2;
    f32 zz = q.z * z2;
    p[0] = 1.0f - (yy + zz);
    p[1] = xy + wz;
    p[2] = xz - wy;
    p[3] = 0.0f;
    p[4] = xy - wz;
    p[5] = 1.0f - (xx + zz);
    p[6] = yz + wx;
    p[7] = 0.0f;
    p[8] = xz + wy;
    p[9] = yz - wx;
    p[10] = 1.0f - (xx + yy);
    p[11] = 0.0f;
    p[12] = t.x;
    p[13] = t.y;
    p[14] = t.z;
    p[15] = 1.0f;
}

inline void MtMatrix::setRotateAxis(const MtVector3& v, f32 a) {
    a *= 0.5f;
    f32 sin_ = sinf(a);
    f32 cos_ = cosf(a);
    f32 x = v.x * sin_;
    f32 y = v.y * sin_;
    f32 z = v.z * sin_;
    m[3].x = 0.0f;
    m[3].y = 0.0f;
    m[3].z = 0.0f;
    m[0].x = -2.0f * (y * y + z * z) + 1.0f;
    m[0].y = 2.0f * (x * y + cos_ * z);
    m[0].z = 2.0f * (x * z - cos_ * y);
    m[0].w = 0.0f;
    m[1].x = 2.0f * (x * y - cos_ * z);
    m[1].y = 1.0f - 2.0f * (x * x + z * z);
    m[1].z = 2.0f * (y * z + cos_ * x);
    m[1].w = 0.0f;
    m[2].x = 2.0f * (cos_ * y + x * z);
    m[2].y = 2.0f * (y * z - cos_ * x);
    m[2].z = 1.0f - 2.0f * (x * x + y * y);
    m[2].w = 0.0f;
    m[3].w = 1.0f;
}

inline void MtMatrix::setRotateQuaternion(const MtQuaternion& q) {
    // unproven
    f32 x2 = q.x + q.x;
    f32 y2 = q.y + q.y;
    f32 z2 = q.z + q.z;
    f32 wx = x2 * q.w;
    f32 wy = y2 * q.w;
    f32 wz = z2 * q.w;
    f32 xx = q.x * x2;
    f32 xy = q.x * y2;
    f32 xz = q.x * z2;
    f32 yy = q.y * y2;
    f32 yz = q.y * z2;
    f32 zz = q.z * z2;
    m[0][0] = 1.0f - (yy + zz);
    m[0][1] = xy + wz;
    m[0][2] = xz - wy;
    m[0][3] = 0.0f;
    m[1][0] = xy - wz;
    m[1][1] = 1.0f - (xx + zz);
    m[1][2] = yz + wx;
    m[1][3] = 0.0f;
    m[2][0] = xz + wy;
    m[2][1] = yz - wx;
    m[2][2] = 1.0f - (xx + yy);
    m[2][3] = 0.0f;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

inline void MtMatrix::setRotateX(f32 a) {
    f32 sinx = sinf(a);
    f32 cosx = cosf(a);
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[0][0] = 1.0f;
    m[1][0] = 0.0f;
    m[1][1] = cosx;
    m[1][2] = sinx;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = -sinx;
    m[2][3] = 0.0f;
    m[2][2] = cosx;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

inline void MtMatrix::setRotateXFast(f32 a) {
    f32 sinx = MtMath::sinT(a);
    f32 cosx = MtMath::cosT(a);
    m[0].y = 0.0f; m[0].z = 0.0f; m[0].w = 0.0f; m[0].x = 1.0f;
    m[1].x = 0.0f; m[1].y = cosx; m[1].z = sinx; m[1].w = 0.0f;
    m[2].x = 0.0f; m[2].y = -sinx; m[2].w = 0.0f; m[2].z = cosx;
    m[3].x = 0.0f; m[3].y = 0.0f; m[3].z = 0.0f; m[3].w = 1.0f;
}

inline void MtMatrix::setRotateXYZ(const MtVector3& v) {
    // unproven
    MtVector3 s;
    MtVector3 c;
    v.sincos(&s, &c);
    f32 cx = c.x;
    f32 sx = s.x;
    f32 cy = c.y;
    f32 sy = s.y;
    f32 cz = c.z;
    f32 sz = s.z;
    m[0][0] = cy * cz;
    m[0][1] = sz * cy;
    m[0][2] = -sy;
    m[0][3] = 0.0f;
    m[1][0] = -cx * sz + sx * (sy * cz);
    m[1][1] = cx * cz + sx * (sy * sz);
    m[1][2] = sx * cy;
    m[1][3] = 0.0f;
    m[2][0] = sx * sz + cx * (sy * cz);
    m[2][1] = -sx * cz + cx * (sy * sz);
    m[2][3] = 0.0f;
    m[2][2] = cx * cy;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

inline void MtMatrix::setRotateXZY(const MtVector3& v) {
    // unproven
    MtVector3 s;
    MtVector3 c;
    v.sincos(&s, &c);
    f32 cx = c.x;
    f32 sx = s.x;
    f32 cy = c.y;
    f32 sy = s.y;
    f32 cz = c.z;
    f32 sz = s.z;
    m[0][0] = cy * cz;
    m[0][1] = sz;
    m[0][2] = -(sy * cz);
    m[0][3] = 0.0f;
    m[1][0] = -(cx * sz) * cy + sx * sy;
    m[1][1] = cx * cz;
    m[1][2] = cx * sy * sz + sx * cy;
    m[1][3] = 0.0f;
    m[2][0] = cx * sy + cy * (sx * sz);
    m[2][1] = -sx * cz;
    m[2][3] = 0.0f;
    m[2][2] = -sx * sy * sz + cx * cy;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

inline void MtMatrix::setRotateY(f32 a) {
    f32 siny = sinf(a);
    f32 cosy = cosf(a);
    m[0].x = cosy; m[0].y = 0.0f; m[0].z = -siny; m[0].w = 0.0f;
    m[1].x = 0.0f; m[1].y = 1.0f; m[1].z = 0.0f; m[1].w = 0.0f;
    m[2].x = siny; m[2].y = 0.0f; m[2].w = 0.0f; m[2].z = cosy;
    m[3].x = 0.0f; m[3].y = 0.0f; m[3].z = 0.0f; m[3].w = 1.0f;
}

inline void MtMatrix::setRotateYFast(f32 a) {
    f32 siny = MtMath::sinT(a);
    f32 cosy = MtMath::cosT(a);
    m[0].x = cosy; m[0].y = 0.0f; m[0].z = -siny; m[0].w = 0.0f;
    m[1].x = 0.0f; m[1].y = 1.0f; m[1].z = 0.0f; m[1].w = 0.0f;
    m[2].x = siny; m[2].y = 0.0f; m[2].w = 0.0f; m[2].z = cosy;
    m[3].x = 0.0f; m[3].y = 0.0f; m[3].z = 0.0f; m[3].w = 1.0f;
}

inline void MtMatrix::setRotateYXZ(const MtVector3& v) {
    // unproven
    MtVector3 s;
    MtVector3 c;
    v.sincos(&s, &c);
    f32 cx = c.x;
    f32 sx = s.x;
    f32 cy = c.y;
    f32 sy = s.y;
    f32 cz = c.z;
    f32 sz = s.z;
    m[0][0] = cy * cz - sx * sy * sz;
    m[0][1] = sz * cy + sx * sy * cz;
    m[0][2] = -cx * sy;
    m[0][3] = 0.0f;
    m[1][0] = -cx * sz;
    m[1][1] = cx * cz;
    m[1][2] = sx;
    m[1][3] = 0.0f;
    m[2][0] = sy * cz + sz * (sx * cy);
    m[2][1] = sy * sz - sx * cy * cz;
    m[2][3] = 0.0f;
    m[2][2] = cx * cy;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

inline void MtMatrix::setRotateYZX(const MtVector3& v) {
    // unproven
    MtVector3 s;
    MtVector3 c;
    v.sincos(&s, &c);
    f32 cx = c.x;
    f32 sx = s.x;
    f32 cy = c.y;
    f32 sy = s.y;
    f32 cz = c.z;
    f32 sz = s.z;
    m[0][0] = cy * cz;
    m[0][1] = cx * cy * sz + sx * sy;
    m[0][2] = sx * (sz * cy) - cx * sy;
    m[0][3] = 0.0f;
    m[1][0] = -sz;
    m[1][1] = cx * cz;
    m[1][2] = sx * cz;
    m[1][3] = 0.0f;
    m[2][0] = sy * cz;
    m[2][1] = sz * (cx * sy) - sx * cy;
    m[2][3] = 0.0f;
    m[2][2] = sx * sy * sz + cx * cy;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

inline void MtMatrix::setRotateZ(f32 a) {
    f32 sinz = sinf(a);
    f32 cosz = cosf(a);
    m[0][0] = cosz; m[0][1] = sinz; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = -sinz; m[1][2] = 0.0f; m[1][3] = 0.0f; m[1][1] = cosz;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][3] = 0.0f; m[2][2] = 1.0f;
    m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
}

inline void MtMatrix::setRotateZSinCos(f32 sinz, f32 cosz) {
    m[0][0] = cosz;
    m[0][1] = sinz;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][2] = m[1][3] = 0.0f;
    m[1][0] = -sinz;
    m[1][1] = cosz;
    m[2][0] = m[2][1] = m[2][3] = 0.0f;
    m[2][2] = 1.0f;
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

inline void MtMatrix::setRotateZXY(const MtVector3& v) {
    MtVector3 s;
    MtVector3 c;
    v.sincos(&s, &c);
    f32 cx = c.x;
    f32 sx = s.x;
    f32 cy = c.y;
    f32 sy = s.y;
    f32 cz = c.z;
    f32 sz = s.z;
    this->m[0].x = cy * cz + sx * sy * sz;
    this->m[0].y = sz * cx;
    this->m[0].z = -(sy * cz) + sx * sz * cy;
    this->m[0].w = 0.0f;
    this->m[1].x = -(sz * cy) + sy * (sx * cz);
    this->m[1].y = cx * cz;
    this->m[1].z = sy * sz + sx * cy * cz;
    this->m[1].w = 0.0f;
    this->m[2].x = sy * cx;
    this->m[2].y = -sx;
    this->m[2].w = 0.0f;
    this->m[2].z = cx * cy;
    this->m[3].x = 0.0f;
    this->m[3].y = 0.0f;
    this->m[3].z = 0.0f;
    this->m[3].w = 1.0f;
}

inline void MtMatrix::setRotateZYX(const MtVector3& v) {
    // unproven
    MtVector3 s;
    MtVector3 c;
    v.sincos(&s, &c);
    f32 cx = c.x;
    f32 sx = s.x;
    f32 cy = c.y;
    f32 sy = s.y;
    f32 cz = c.z;
    f32 sz = s.z;
    m[0][0] = cy * cz;
    m[0][1] = cx * sz + sx * (sy * cz);
    m[0][2] = sx * sz - sy * (cx * cz);
    m[0][3] = 0.0f;
    m[1][0] = -(sz * cy);
    m[1][1] = cx * cz - sx * sy * sz;
    m[1][2] = sx * cz + sz * (cx * sy);
    m[1][3] = 0.0f;
    m[2][0] = sy;
    m[2][1] = -(sx * cy);
    m[2][3] = 0.0f;
    m[2][2] = cx * cy;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

inline void MtMatrix::setScale(const MtVector3& v) {
    m[0][0] = v.x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = 0.0f; m[1][1] = v.y; m[1][2] = 0.0f; m[1][3] = 0.0f;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = v.z; m[2][3] = 0.0f;
    m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
}

inline void MtMatrix::setTranslate(const MtVector3& v) {
    m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
    m[3][0] = v.x; m[3][1] = v.y; m[3][2] = v.z; m[3][3] = 1.0f;
}

inline MtMatrix MtMatrix::transpose() const {
    MtMatrix t;
    t.m[0].x = m[0].x;
    t.m[0].y = m[1].x;
    t.m[0].z = m[2].x;
    t.m[0].w = m[3].x;
    t.m[1].x = m[0].y;
    t.m[1].y = m[1].y;
    t.m[1].z = m[2].y;
    t.m[1].w = m[3].y;
    t.m[2].x = m[0].z;
    t.m[2].y = m[1].z;
    t.m[2].z = m[2].z;
    t.m[2].w = m[3].z;
    t.m[3].x = m[0].w;
    t.m[3].y = m[1].w;
    t.m[3].z = m[2].w;
    t.m[3].w = m[3].w;
    return t;
}

inline MtFloat3x4 MtMatrix::transpose3x4() const {
    MtFloat3x4 t;
    t.m[0][0] = m[0].x;
    t.m[0][1] = m[1].x;
    t.m[0][2] = m[2].x;
    t.m[0][3] = m[3].x;
    t.m[1][0] = m[0].y;
    t.m[1][1] = m[1].y;
    t.m[1][2] = m[2].y;
    t.m[1][3] = m[3].y;
    t.m[2][0] = m[0].z;
    t.m[2][1] = m[1].z;
    t.m[2][2] = m[2].z;
    t.m[2][3] = m[3].z;
    return t;
}

inline MtQuaternion::MtQuaternion(f32 _x, f32 _y, f32 _z, f32 _w) {
    x = _x;
    y = _y;
    z = _z;
    w = _w;
}

inline MtQuaternion::MtQuaternion(const MtVector4& v) {
    // unproven
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline MtQuaternion::MtQuaternion(const MtFloat4& v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline MtQuaternion::MtQuaternion(const MtVector3& base_direction, const MtVector3& target_direction) {
    setRotationArc(base_direction, target_direction);
}

inline MtQuaternion::MtQuaternion(const MtMatrix& rotation) {
    // unproven
    setRotationMatrix(rotation);
}

inline f32 MtQuaternion::dot(const MtQuaternion& q) const {
    // unproven
    return x * q.x + y * q.y + z * q.z + w * q.w;
}

inline MtVector3 MtQuaternion::getDirection() const {
    MtVector4 work[4];
    const MtQuaternion t1 = *this * 2.0f;
    work[0] = MtVector4(t1.x, t1.y, t1.z, t1.w);
    work[1] = work[0] * w;
    work[2] = work[0] * x;
    work[3] = work[0] * y;
    MtVector3 result;
    result.x = work[2].z + work[1].y;
    result.y = work[3].z - work[1].x;
    result.z = 1.0f - (work[2].x + work[3].y);
    return result;
}

inline void MtQuaternion::getRotationAxis(MtVector3& axis, f32& angle) const {
    if (fabsf(this->w) < 0.999999f && MtVector3(this->x, this->y, this->z).lengthSq() > 1.0e-3f * 1.0e-3f) {
        const f32 angle_half = acosf(this->w);
        const f32 sin_angle_half = sinf(angle_half);
        if (fabsf(sin_angle_half) > 1.0e-10f) {
            axis = MtVector3(this->x, this->y, this->z) * (1.0f / sin_angle_half);
        } else {
            axis = MtVector3(this->x, this->y, this->z);
        }
        angle = angle_half * 2.0f;
    } else {
        axis = MtVector3::AxisX;
        angle = 0.0f;
    }
}

inline const MtQuaternion MtQuaternion::inverse() const {
    MtQuaternion q;
    const f32 lsq = lengthSq();
    if (lsq > 0.0f) {
        const f32 invLSq = 1.0f / lsq;
        q.w = w * invLSq;
        q.x = -(x * invLSq);
        q.y = -(y * invLSq);
        q.z = -(z * invLSq);
    } else {
        return Zero;
    }
    return q;
}

inline f32 MtQuaternion::length() const {
    return __builtin_sqrtf(this->x * this->x + this->y * this->y + this->z * this->z + this->w * this->w);
}

inline f32 MtQuaternion::lengthSq() const {
    return x * x + y * y + z * z + w * w;
}

inline const MtQuaternion MtQuaternion::lerp(const MtQuaternion& q0, const MtQuaternion& q1, f32 t) {
    // unproven
    if (q0.dot(q1) < 0.0f) {
        return (q0 * (1.0f - t) - q1 * t).normalize();
    }
    auto add = [](const MtQuaternion& a, const MtQuaternion& b) { return MtQuaternion(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w); };
    return add(q0 * (1.0f - t), q1 * t).normalize();
}

inline const MtQuaternion MtQuaternion::normalize() const {
    MtQuaternion q(*this);
    float _length = 1.0f / length();
    q.x *= _length;
    q.y *= _length;
    q.z *= _length;
    q.w *= _length;
    return q;
}

inline MtQuaternion MtQuaternion::operator*(const MtQuaternion& t) const {
    MtQuaternion r;
    r.w = w * t.w - x * t.x - y * t.y - z * t.z;
    r.x = w * t.x + x * t.w + y * t.z - z * t.y;
    r.y = w * t.y + y * t.w + z * t.x - x * t.z;
    r.z = w * t.z + z * t.w + x * t.y - y * t.x;
    return r;
}

inline MtQuaternion MtQuaternion::operator*(f32 s) const {
    return MtQuaternion(x * s, y * s, z * s, w * s);
}

inline MtQuaternion& MtQuaternion::operator*=(const MtQuaternion& q) {
    MtQuaternion t(*this);
    *this = q * t;
    return *this;
}

inline MtQuaternion& MtQuaternion::operator*=(f32 s) {
    this->x *= s;
    this->y *= s;
    this->z *= s;
    this->w *= s;
    return *this;
}

inline MtQuaternion MtQuaternion::operator-() const {
    // unproven
    return MtQuaternion(-x, -y, -z, -w);
}

inline MtQuaternion MtQuaternion::operator-(const MtQuaternion& s) const {
    // unproven
    return MtQuaternion(x - s.x, y - s.y, z - s.z, w - s.w);
}

inline const MtQuaternion& MtQuaternion::operator=(const MtFloat4& v) {
    // unproven
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
}

inline bool MtQuaternion::operator==(const MtQuaternion& q) const {
    return fabsf(w - q.w) < 1.0e-5f && fabsf(x - q.x) < 1.0e-5f && fabsf(y - q.y) < 1.0e-5f && fabsf(z - q.z) < 1.0e-5f;
}

inline void MtQuaternion::setRotationAxis(const MtVector3& v, f32 angle) {
    // unproven
    f32 half = angle * 0.5f;
    w = cosf(half);
    f32 s = sinf(half);
    x = v.x * s;
    y = v.y * s;
    z = v.z * s;
}

inline void MtQuaternion::setRotationRollPitchYaw(f32 pitch, f32 yaw, f32 roll) {
    MtQuaternion q0, q1, q2;
    q0.setRotationAxis(MtVector3::AxisZ, roll);
    q1.setRotationAxis(MtVector3::AxisX, pitch);
    q2.setRotationAxis(MtVector3::AxisY, yaw);
    *this = q2 * (q1 * q0);
}

inline const MtQuaternion MtQuaternion::slerp(const MtQuaternion& q0, const MtQuaternion& q1, f32 t) {
    // unproven
    f32 d = q0.dot(q1);
    f32 sign = 1.0f;
    if (d < 0.0f) {
        d = -d;
        sign = -1.0f;
    }
    f32 b;
    f32 a;
    if (d < 0.999999881f) {
        f32 angle = acosf(d);
        f32 inv = 1.0f / sinf(angle);
        a = inv * sinf((1.0f - t) * angle);
        b = inv * sinf(t * angle);
    } else {
        a = 1.0f - t;
        b = t;
    }
    a = sign * a;
    MtQuaternion r0 = q0 * a;
    MtQuaternion r1 = q1 * b;
    return MtQuaternion(r1.x + r0.x, r1.y + r0.y, r1.z + r0.z, r1.w + r0.w);
}

inline const MtQuaternion MtQuaternion::slerpFast(const MtQuaternion& q0, const MtQuaternion& q1, f32 t) {
    f32 adotb = q0.dot(q1);
    f32 inv = 1.0f;
    if (adotb < 0.0f) {
        adotb = -adotb;
        inv = -1.0f;
    }
    f32 recipOnePlusAdotB = 1.0f / (1.0f + adotb);
    f32 c1 = 1.57099438f + adotb * (0.564292967f + adotb * (-0.178365767f + adotb * 0.0431994945f));
    f32 c3 = -0.646139622f + adotb * (0.594565809f + adotb * (0.0861032382f + adotb * -0.034651231f));
    f32 c5 = 0.0794982389f + adotb * (-0.173043698f + adotb * (0.107927963f + adotb * -0.0143939778f));
    f32 c7 = -0.004354103f + adotb * (0.014189627f + adotb * (-0.0156718977f + adotb * 0.00584870623f));
    f32 T = 1.0f - t, T2 = T * T, t2 = t * t;
    f32 alpha = T * (c1 + T2 * (c3 + T2 * (c5 + T2 * c7))) * recipOnePlusAdotB;
    f32 beta = inv * (t * (c1 + t2 * (c3 + t2 * (c5 + t2 * c7))) * recipOnePlusAdotB);
    return MtQuaternion(q0.x * alpha + q1.x * beta, q0.y * alpha + q1.y * beta, q0.z * alpha + q1.z * beta, q0.w * alpha + q1.w * beta);
}

inline MtVector2::MtVector2(f32 _x, f32 _y) {
    this->x = _x;
    this->y = _y;
}

inline MtVector2::MtVector2(const MtVector4& v) {
    x = v.x;
    y = v.y;
}

inline MtVector2::MtVector2(const MtVector3& v) {
    this->x = v.x;
    this->y = v.y;
}

inline MtVector2::MtVector2(const MtFloat2& v) {
    this->x = v.x;
    this->y = v.y;
}

inline f32 MtVector2::innerProduct(const MtVector2& s) const {
    // unproven
    return x * s.x + y * s.y;
}

inline f32 MtVector2::length() const {
    // unproven
    return __builtin_sqrtf(this->x * this->x + this->y * this->y);
}

inline f32 MtVector2::lengthSq() const {
    // unproven
    return x * x + y * y;
}

inline const MtVector2 MtVector2::lerp(const MtVector2& a, const MtVector2& b, f32 t) {
    MtVector2 ret;
    ret.x = a.x + (b.x - a.x) * t;
    ret.y = a.y + (b.y - a.y) * t;
    return ret;
}

inline const MtVector2 MtVector2::normalize() const {
    // unproven
    f32 len = length();
    if (len < 1.1920929e-07f) {
        return *this;
    }
    return *this * (1.0f / len);
}

inline MtVector2::operator float *() {
    // unproven
    return &x;
}

inline bool MtVector2::operator!=(const MtVector2& s) const {
    return x != s.x || y != s.y;
}

inline MtVector2 MtVector2::operator*(f32 s) const {
    // unproven
    return MtVector2(x * s, y * s);
}

inline MtVector2& MtVector2::operator*=(f32 s) {
    x *= s;
    y *= s;
    return *this;
}

inline MtVector2 MtVector2::operator+(const MtVector2& s) const {
    return MtVector2(x + s.x, y + s.y);
}

inline MtVector2& MtVector2::operator+=(const MtVector2& s) {
    x += s.x;
    y += s.y;
    return *this;
}

inline MtVector2 MtVector2::operator-(const MtVector2& s) const {
    // unproven
    return MtVector2(x - s.x, y - s.y);
}

inline MtVector2& MtVector2::operator-=(const MtVector2& s) {
    x -= s.x;
    y -= s.y;
    return *this;
}

inline const MtVector2& MtVector2::operator=(const MtVector4& v) {
    x = v.x;
    y = v.y;
    return *this;
}

inline const MtVector2& MtVector2::operator=(const MtFloat2& v) {
    // unproven
    x = v.x;
    y = v.y;
    return *this;
}

inline bool MtVector2::operator==(const MtVector2& s) const {
    if (x == s.x && y == s.y) {
        return true;
    }
    return false;
}

inline MtVector3::MtVector3(const f32* f) {
    x = f[0];
    y = f[1];
    z = f[2];
    pad_ = 0.0f;
}

inline MtVector3::MtVector3(const MtVector4& v) {
    *reinterpret_cast<MtVector4*>(this) = v;
}

inline MtVector3::MtVector3(const MtVector3& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->pad_ = 0.0f;
}

inline MtVector3::MtVector3(const MtVector2& v, f32 _z) {
    this->x = v.x;
    this->y = v.y;
    this->z = _z;
    this->pad_ = 0.0f;
}

inline MtVector3::MtVector3(const MtFloat4& v) {
    *reinterpret_cast<MtVector4*>(this) = v;
}

inline MtVector3::MtVector3(const MtFloat3& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->pad_ = 0.0f;
}

inline MtVector3::MtVector3(const MtFloat2& v, f32 _z) {
    x = v.x;
    y = v.y;
    z = _z;
    pad_ = 0.0f;
}

inline MtVector3::MtVector3(const MtFloat3A& v) {
    // unproven
    x = v.x;
    y = v.y;
    z = v.z;
    pad_ = 0.0f;
}

inline MtVector3::MtVector3(f32 v) {
    x = y = z = v;
    pad_ = 0.0f;
}

inline const MtVector3 MtVector3::abs() const {
    MtVector3 v;
    v.x = fabsf(x);
    v.y = fabsf(y);
    v.z = fabsf(z);
    return v;
}

inline MtVector3 MtVector3::cos() const {
    // unproven
    return MtVector3(cosf(this->x), cosf(this->y), cosf(this->z));
}

inline const MtVector3 MtVector3::hermite(const MtVector3& v0, const MtVector3& v1, const MtVector3& d0, const MtVector3& d1, f32 t) {
    // unproven
    f32 t2 = t * t;
    f32 t3 = t * t2;
    return (v0 * 2.0f + v1 * -2.0f + d0 + d1) * t3 + (v0 * -3.0f + v1 * 3.0f + d0 * -2.0f - d1) * t2 + d0 * t + v0;
}

inline bool MtVector3::isNearEqual(const MtVector3& s, const MtVector3& epsilon) const {
    // unproven
    return fabsf(x - s.x) <= epsilon.x && fabsf(y - s.y) <= epsilon.y && fabsf(z - s.z) <= epsilon.z;
}

inline f32 MtVector3::length() const {
    return __builtin_sqrtf(this->x * this->x + this->y * this->y + this->z * this->z);
}

inline const MtVector3 MtVector3::lerp(const MtVector3& a, const MtVector3& b, f32 t) {
    MtVector3 v;
    f32 _t = 1.0f - t;
    v.x = _t * a.x + t * b.x;
    v.y = _t * a.y + t * b.y;
    v.z = _t * a.z + t * b.z;
    return v;
}

inline const MtVector3 MtVector3::normalize() const {
    f32 len = this->length();
    if (len < 1.1920929e-07f) {
        return *this;
    }
    return *this * (1.0f / len);
}

inline MtVector3::operator const float *() const {
    // unproven
    return &x;
}

inline MtVector3::operator float *() {
    // unproven
    return &x;
}

inline bool MtVector3::operator!=(const MtVector3& s) const {
    return x != s.x || y != s.y || z != s.z;
}

inline MtVector3 MtVector3::operator*(const MtVector3& s) const {
    // unproven
    return MtVector3(this->x * s.x, this->y * s.y, this->z * s.z);
}

inline MtVector3 MtVector3::operator*(f32 s) const {
    return MtVector3(this->x * s, this->y * s, this->z * s);
}

inline MtVector3& MtVector3::operator*=(const MtVector3& s) {
    // unproven
    this->x *= s.x;
    this->y *= s.y;
    this->z *= s.z;
    return *this;
}

inline MtVector3& MtVector3::operator*=(f32 s) {
    this->x = this->x * s;
    this->y = this->y * s;
    this->z = this->z * s;
    return *this;
}

inline MtVector3 MtVector3::operator+() const {
    // unproven
    return *this;
}

inline MtVector3& MtVector3::operator+=(const MtVector3& s) {
    this->x += s.x;
    this->y += s.y;
    this->z += s.z;
    return *this;
}

inline MtVector3& MtVector3::operator+=(f32 s) {
    // unproven
    x += s;
    y += s;
    z += s;
    return *this;
}

inline MtVector3 MtVector3::operator-() const {
    // unproven
    return MtVector3(-x, -y, -z);
}

inline MtVector3& MtVector3::operator-=(const MtVector3& s) {
    this->x -= s.x;
    this->y -= s.y;
    this->z -= s.z;
    return *this;
}

inline MtVector3& MtVector3::operator-=(f32 s) {
    // unproven
    x -= s;
    y -= s;
    z -= s;
    return *this;
}

inline const MtVector3& MtVector3::operator=(const MtVector4& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->pad_ = 0.0f;
    return *this;
}

inline const MtVector3& MtVector3::operator=(const MtFloat4& v) {
    // unproven
    x = v.x;
    y = v.y;
    z = v.z;
    pad_ = 0.0f;
    return *this;
}

inline const MtVector3& MtVector3::operator=(const MtFloat3A& v) {
    // unproven
    x = v.x;
    y = v.y;
    z = v.z;
    pad_ = 0.0f;
    return *this;
}

inline const MtVector3& MtVector3::operator=(f32 v) {
    // unproven
    x = y = z = v;
    pad_ = 0.0f;
    return *this;
}

inline bool MtVector3::operator==(const MtVector3& s) const {
    return x == s.x && y == s.y && z == s.z;
}

inline const MtVector4& MtVector4::operator=(const MtFloat4& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = v.w;
    return *this;
}

inline MtFloat3A::MtFloat3A(f32 _x, f32 _y, f32 _z) {
    this->x = _x;
    this->y = _y;
    this->z = _z;
}

inline const MtFloat3A& MtFloat3A::operator=(const MtVector3& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    return *this;
}

inline MtVector3::MtVector3(f32 _x, f32 _y, f32 _z) {
    this->x = _x;
    this->y = _y;
    this->z = _z;
    this->pad_ = 0.0f;
}

inline MtVector3 MtVector3::operator+(const MtVector3& s) const {
    return MtVector3(this->x + s.x, this->y + s.y, this->z + s.z);
}

inline MtVector3 MtVector3::operator+(f32 s) const {
    return MtVector3(this->x + s, this->y + s, this->z + s);
}

inline MtVector3 MtVector3::operator-(const MtVector3& s) const {
    return MtVector3(this->x - s.x, this->y - s.y, this->z - s.z);
}

inline f32 MtVector3::innerProduct(const MtVector3& s) const {
    return (x * s.x + y * s.y) + z * s.z;
}

inline f32 MtVector3::lengthSq() const {
    return innerProduct(*this);
}

inline const MtVector3 MtVector3::normalizeFast() const {
    return *this * (1.0f / __builtin_sqrtf(lengthSq()));
}

inline MtVector3 MtVector3::operator-(f32 s) const {
    return MtVector3(this->x - s, this->y - s, this->z - s);
}

inline const MtVector3 MtVector3::minimize(const MtVector3& v) const {
    return MtVector3(
        this->x < v.x ? this->x : v.x,
        this->y < v.y ? this->y : v.y,
        this->z < v.z ? this->z : v.z
    );
}

inline const MtVector3 MtVector3::maximize(const MtVector3& v) const {
    return MtVector3(
        this->x > v.x ? this->x : v.x,
        this->y > v.y ? this->y : v.y,
        this->z > v.z ? this->z : v.z
    );
}

inline MtVector4::MtVector4(const MtVector3& v, f32 _w) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = _w;
}

inline const MtVector4& MtVector4::operator=(const MtVector4& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = v.w;
    return *this;
}

inline MtMatrix& MtMatrix::operator=(const MtMatrix& s) {
    this->m[0] = s.m[0];
    this->m[1] = s.m[1];
    this->m[2] = s.m[2];
    this->m[3] = s.m[3];
    return *this;
}

inline MtVector3 MtVector3::outerProduct(const MtVector3& t) const {
    // unproven
    return MtVector3(y * t.z - z * t.y, z * t.x - x * t.z, x * t.y - y * t.x);
}

inline void MtVector3::setLength(f32 len) {
    *this *= (1.0f / this->length()) * len;
}

inline MtVector3 MtVector3::sin() const {
    // unproven
    return MtVector3(sinf(this->x), sinf(this->y), sinf(this->z));
}

inline void MtVector3::sincos(MtVector3* psin, MtVector3* pcos) const {
    // unproven
    *psin = this->sin();
    *pcos = this->cos();
}

inline MtVector4 MtVector3::transform(const MtMatrix& m) const {
    return MtVector4(
        x * m.m[0].x + y * m.m[1].x + z * m.m[2].x + m.m[3].x,
        x * m.m[0].y + y * m.m[1].y + z * m.m[2].y + m.m[3].y,
        x * m.m[0].z + y * m.m[1].z + z * m.m[2].z + m.m[3].z,
        x * m.m[0].w + y * m.m[1].w + z * m.m[2].w + m.m[3].w);
}

inline MtVector3 MtVector3::transformCoord(const MtMatrix& m) const {
    f32 w = m.m[0].w * this->x + m.m[1].w * this->y + m.m[2].w * this->z + m.m[3].w;
    f32 rhw = (w != 0.0f) ? 1.0f / w : 0.0f;
    return MtVector3(rhw * (this->x * m.m[0].x + this->y * m.m[1].x + this->z * m.m[2].x + m.m[3].x), rhw * (this->x * m.m[0].y + this->y * m.m[1].y + this->z * m.m[2].y + m.m[3].y), rhw * (this->x * m.m[0].z + this->y * m.m[1].z + this->z * m.m[2].z + m.m[3].z));
}

inline MtVector3 MtVector3::transformNormal(const MtMatrix& m) const {
    // unproven
    const f32* pm = m;
    return MtVector3(pm[0] * x + pm[4] * y + pm[8] * z,
                     pm[1] * x + pm[5] * y + pm[9] * z,
                     pm[2] * x + pm[6] * y + pm[10] * z);
}

inline MtVector4::MtVector4(const f32* f) {
    this->x = f[0];
    this->y = f[1];
    this->z = f[2];
    this->w = f[3];
}

inline MtVector4::MtVector4(f32 _x, f32 _y, f32 _z, f32 _w) {
    this->x = _x;
    this->y = _y;
    this->z = _z;
    this->w = _w;
}

inline MtVector4::MtVector4(f32 v) {
    // unproven
    this->x = v;
    this->y = v;
    this->z = v;
    this->w = v;
}

inline MtVector4::MtVector4(const MtQuaternion& v) {
    // unproven
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline MtVector4::MtVector4(const MtVector2& v, f32 _z, f32 _w) {
    // unproven
    x = v.x;
    y = v.y;
    z = _z;
    w = _w;
}

inline MtVector4::MtVector4(const MtFloat4& v) {
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = v.w;
}

inline MtVector4::MtVector4(const MtFloat3& v, f32 _w) {
    // unproven
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = _w;
}

inline MtVector4::MtVector4(const MtFloat2& v, f32 _z, f32 _w) {
    x = v.x;
    y = v.y;
    z = _z;
    w = _w;
}

inline MtVector4::MtVector4(const MtFloat3A& v, f32 _w) {
    // unproven
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    this->w = _w;
}

inline const MtVector4 MtVector4::abs() const {
    return MtVector4(fabsf(x), fabsf(y), fabsf(z), fabsf(w));
}

inline f32 MtVector4::innerProduct(const MtVector4& s) const {
    // unproven
    return x * s.x + y * s.y + z * s.z + w * s.w;
}

inline f32 MtVector4::innerProduct(const MtVector3& s) const {
    // unproven
    return x * s.x + y * s.y + z * s.z;
}

inline f32 MtVector4::length() const {
    return sqrtf(x * x + y * y + z * z + w * w);
}

inline f32 MtVector4::lengthSq() const {
    // unproven
    return x * x + y * y + z * z + w * w;
}

inline const MtVector4 MtVector4::lerp(const MtVector4& a, const MtVector4& b, f32 t) {
    // unproven
    return a * (1.0f - t) + b * t;
}

inline const MtVector4 MtVector4::normalize() const {
    // unproven
    f32 len = this->length();
    if (len < 1.1920929e-07f) {
        return *this;
    }
    return *this * (1.0f / len);
}

inline const MtVector4 MtVector4::normalizeFast() const {
    f32 l = this->length();
    f32 rhl = 1.0f / l;
    return *this * rhl;
}

inline MtVector4::operator const float *() const {
    return reinterpret_cast<const float*>(this);
}

inline MtVector4::operator float *() {
    // unproven
    return &x;
}

inline bool MtVector4::operator!=(const MtVector4& s) const {
    // unproven
    return x != s.x || y != s.y || z != s.z || w != s.w;
}

inline MtVector4 MtVector4::operator*(const MtVector4& s) const {
    // unproven
    return MtVector4(x * s.x, y * s.y, z * s.z, w * s.w);
}

inline MtVector4 MtVector4::operator*(f32 s) const {
    return MtVector4(x * s, y * s, z * s, w * s);
}

inline MtVector4& MtVector4::operator*=(const MtVector4& s) {
    // unproven
    x *= s.x;
    y *= s.y;
    z *= s.z;
    w *= s.w;
    return *this;
}

inline MtVector4& MtVector4::operator*=(f32 s) {
    x *= s;
    y *= s;
    z *= s;
    w *= s;
    return *this;
}

inline MtVector4 MtVector4::operator+(const MtVector4& s) const {
    return MtVector4(x + s.x, y + s.y, z + s.z, w + s.w);
}

inline MtVector4& MtVector4::operator+=(const MtVector4& s) {
    // unproven
    this->x += s.x;
    this->y += s.y;
    this->z += s.z;
    this->w += s.w;
    return *this;
}

inline MtVector4 MtVector4::operator-() const {
    // unproven
    return MtVector4(-x, -y, -z, -w);
}

inline MtVector4 MtVector4::operator-(const MtVector4& s) const {
    return MtVector4(x - s.x, y - s.y, z - s.z, w - s.w);
}

inline MtVector4& MtVector4::operator-=(const MtVector4& s) {
    // unproven
    this->x -= s.x;
    this->y -= s.y;
    this->z -= s.z;
    this->w -= s.w;
    return *this;
}

inline const MtVector4& MtVector4::operator=(f32 v) {
    // unproven
    x = v;
    y = v;
    z = v;
    w = v;
    return *this;
}

inline bool MtVector4::operator==(const MtVector4& s) const {
    // unproven
    return x == s.x && y == s.y && z == s.z && w == s.w;
}

inline MtVector3 MtVector4::outerProduct(const MtVector3& t) const {
    return MtVector3(y * t.z - z * t.y, z * t.x - x * t.z, x * t.y - y * t.x);
}

inline void MtVector4::setLength(f32 len) {
    f32 rhl = 1.0f / this->length() * len;
    *this *= rhl;
}

inline MtVector4 MtVector4::transform(const MtMatrix& m) const {
    // unproven
    return MtVector4(m.m[0].x * x + m.m[1].x * y + m.m[2].x * z + m.m[3].x * w,
                     m.m[0].y * x + m.m[1].y * y + m.m[2].y * z + m.m[3].y * w,
                     m.m[0].z * x + m.m[1].z * y + m.m[2].z * z + m.m[3].z * w,
                     m.m[0].w * x + m.m[1].w * y + m.m[2].w * z + m.m[3].w * w);
}

inline MtVector4 MtVector4::transformNormal(const MtMatrix& m) const {
    // unproven
    return MtVector4(m.m[0].x * x + m.m[1].x * y + m.m[2].x * z,
                     m.m[0].y * x + m.m[1].y * y + m.m[2].y * z,
                     m.m[0].z * x + m.m[1].z * y + m.m[2].z * z,
                     m.m[0].w * x + m.m[1].w * y + m.m[2].w * z);
}

inline MtVector4 MtVector4::transformPos(const MtMatrix& m) const {
    __m128 v = _mm_mul_ps(_mm_set1_ps(x), _mm_loadu_ps(&m.m[0].x));
    v = _mm_add_ps(v, _mm_mul_ps(_mm_set1_ps(y), _mm_loadu_ps(&m.m[1].x)));
    v = _mm_add_ps(v, _mm_mul_ps(_mm_set1_ps(z), _mm_loadu_ps(&m.m[2].x)));
    v = _mm_add_ps(v, _mm_loadu_ps(&m.m[3].x));
    MtVector4 r;
    _mm_storeu_ps(&r.x, v);
    return r;
}
