#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtAllocator;
class MtArray;
class MtCipherStream;
class MtClipboardStream;
namespace MtCollisionUtil { class MtArrayEx; }
namespace MtCollisionUtil { class MtDataBuffer; }
namespace MtCollisionUtil { class MtDtiObject; }
namespace MtCollisionUtil { class MtDtiSelecter; }
namespace MtCollisionUtil { class MtDtiSelecterIntermediate; }
namespace MtCollisionUtil { class MtFuncBase; }
namespace MtCollisionUtil { class MtLinerTree; }
namespace MtCollisionUtil { class MtList; }
namespace MtCollisionUtil { class MtListElement; }
namespace MtCollisionUtil { class MtTreeDTI; }
class MtDataWriter;
class MtDtiSelecter;
class MtExHeapAllocator;
class MtFCurve;
class MtFile;
class MtFileStream;
class MtGeomAABB;
class MtGeomAABB4;
class MtGeomCapsule;
class MtGeomCylinder;
class MtGeomLine;
class MtGeomLineSegment;
class MtGeomLineSegment4;
class MtGeomLineSweptSphere;
class MtGeomOBB;
class MtGeomPlane;
class MtGeomRay;
class MtGeomSphere;
class MtGeomTriangle;
class MtMap;
namespace MtMemoryAllocator { class Initializer; }
class MtMemoryCachedStream;
class MtMemoryStream;
namespace MtNet { namespace Utility { namespace PS4 { class BlockList; } } }
namespace MtNet { namespace Utility { namespace PS4 { class Json; } } }
namespace MtNet { namespace Utility { namespace PS4 { class Match; } } }
namespace MtNet { namespace Utility { namespace PS4 { class MtNetString; } } }
namespace MtNet { namespace Utility { namespace PS4 { class WebApi; } } }
class MtNetObject;
class MtNetRanking;
class MtNetServiceError;
class MtNetUniqueId;
class MtObject;
class MtPerformance;
class MtPerformanceCounter;
class MtPropertyList;
class MtRegistry;
class MtScalableAllocator;
class MtStream;
class MtThread;
class MtTree;
class MtVirtualExtendAllocator;
class aStage;
class cAIAStar;
class cAIConditionTreeNode;
class cAIDEnum;
class cAIFSM;
class cAIFSMCluster;
class cAIFSMData;
class cAIFSMLink;
class cAIFSMNode;
class cAIFSMProcessContainer;
class cAIGraph;
class cAINavMultiPathTrace;
class cAINavPathTrace;
class cAIObject;
class cAIPacket;
class cAIPacketList;
class cAIPacketQueue;
class cAIPathTrace;
class cAIQuadTree;
class cAIResource;
class cAIService;
class cAISvDynamicPathFinding;
class cAISvFSM;
class cAISvNavPathFinding;
class cAISvOpenField;
class cAISvPathFinding;
class cAISvPathManager;
class cAISvUserProcess;
class cAISvWayPathFinding;
class cAISvWayPointGraph;
class cAITask;
class cAITaskJobPrim;
class cAITaskJobPrimList;
class cAITreeBase;
class cAIUserProcess;
class cAIUserProcessCallback;
class cAIUserProcessReference;
class cAIWayGraphTrace;
class cAIWayPathTrace;
class cAction;
class cBVHCollision;
class cCamellia;
class cColliderGeometryParam;
class cColliderNodeParam;
class cContextInterface;
class cContextPlayerInfo;
class cDDMaterialCtrl;
class cDraw;
class cDynamicBVHCollision;
class cEffectUnitGenerator;
class cEmAct01501YoroyoroDamage;
class cEmActDead;
namespace cEnemyThinkName { class cEnemyThink; }
class cFSMBase;
class cFSMCamEv;
class cFSMEvent;
class cFSMOrder;
class cFSMUnit;
class cGUIFontFilterGradationOverlay;
class cGUIFontFilterTextureBlend;
class cGUIInstAnimControl;
class cGUIInstAnimVariable;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIInstRoot;
class cGUIInstScissorMask;
class cGUIInstance;
class cGUIMessageAnalyzer;
class cGUIObjChildAnimationRoot;
class cGUIObjColorAdjust;
class cGUIObjNull;
class cGUIObjPolygon;
class cGUIObjRoot;
class cGUIObjScissorMask;
class cGUIUtility;
class cGUIVarFloat;
class cGUIVarInt;
class cGeneralPoint;
class cGeomConvexHull;
class cGridCollision;
class cHttpClient;
class cHumanActEmotionBase;
class cHumanCustomDodgeBeforeBase;
class cJob01Custom07;
class cJob05ProvokeLoopAir;
class cLayoutSetEnemy;
class cLayoutSetOm;
class cMenuBase;
class cMenuMyPawnList;
class cMenuPawnSearch;
class cMenuPawnShareRange;
class cMenuRentalPawnList;
class cMetaSetPropertyData;
class cOmControl;
class cParticleGeneratorAdhesion;
class cParticleGeneratorAxisPolygon;
class cParticleGeneratorBillboard;
class cParticleGeneratorBillboardStrip;
class cParticleGeneratorClothPolygon;
class cParticleGeneratorCustom;
class cParticleGeneratorFilter;
class cParticleGeneratorForce;
class cParticleGeneratorHit;
class cParticleGeneratorLensFlare;
class cParticleGeneratorLight;
class cParticleGeneratorLightShaft;
class cParticleGeneratorLine;
class cParticleGeneratorLiteBillboard;
class cParticleGeneratorLitePolygon;
class cParticleGeneratorLitePolyline;
class cParticleGeneratorMassBillboard;
class cParticleGeneratorModel;
class cParticleGeneratorPoint;
class cParticleGeneratorPolygon;
class cParticleGeneratorPolygonStrip;
class cParticleGeneratorPolyline;
class cParticleGeneratorPrimModel;
class cParticleGeneratorSizeBillboard;
class cParticleGeneratorTexline;
class cParticleGeneratorTrail;
class cParticleNode;
class cParticleNodeInfinite;
class cPawnActInterIO;
class cPlActWpnBow;
class cPrim;
class cPrimBuffer;
class cPrimBufferManager;
class cPrimObj;
class cPrimTagList;
class cPrimTagManager;
class cPrimTexHandle;
class cPrimTexHandleManager;
class cPrioThkCmdAddHiPrioEnemy;
class cQuestMarkerManager;
class cQuestSvNoticeCallback;
class cQuestSvReqQuestCancel;
class cQuestSvReqQuestProgress;
class cQuestSvRequestManager;
class cRemoteCall;
class cSetInfoCharacter;
class cSetInfoEnemy;
class cSetInfoGeneralPoint;
class cSetInfoOm;
class cSetInfoOmBadStatus;
class cSetInfoOmBlock;
class cSetInfoOmBoard;
class cSetInfoOmBowlOfLife;
class cSetInfoOmBreakTarget;
class cSetInfoOmCtrl;
class cSetInfoOmDoor;
class cSetInfoOmElfSW;
class cSetInfoOmEx;
class cSetInfoOmFall;
class cSetInfoOmGather;
class cSetInfoOmHakuryuu;
class cSetInfoOmHeal;
class cSetInfoOmLadder;
class cSetInfoOmLever;
class cSetInfoOmNav;
class cSetInfoOmOldDoor;
class cSetInfoOmOneWay;
class cSetInfoOmRange;
class cSetInfoOmText;
class cSetInfoOmTreasureBox;
class cSetInfoOmWall;
class cSetInfoOmWarp;
class cSoundGeneratorListener;
class cSoundMultiBandEQ;
class cSoundTriggerListener;
class cStateMachineBase;
class cSwing;
class cSwingModel;
class cTalkStatePawnQuest;
class cUnit;
class cWebsocketClient;
class cWind;
class cZoneContents;
class cZoneExtendObject;
class cZoneLayout;
class cpBakeJoint;
class cpCharacterEdit;
class cpDDMrlMgr;
class cpEffectStatusManager;
class cpEquip;
class cpFlightCtrl;
class cpFsmCtrl;
class cpFsmItem;
class cpHmHeadCtrl;
class cpHumanWarpCtrl;
class cpIKCtrl;
class cpJob02;
class cpJob09;
class cpJobBase;
class cpNpc;
class cpOmBase;
class cpOmDoor;
class cpOmFeed;
class cpOmFell;
class cpOmMine;
class cpOmPRT;
class cpOmText;
class cpPartnerPawn;
class cpShlCustomCondition;
class cpShlSelectorJob10Cs08;
class cpSoftBody;
class cpTalkPartnerPawn;
class cpTalkPawn;
namespace nAI { class EnumObject; }
namespace nAI { class LocalPropertyList; }
namespace nAI { class EnumProp; }

namespace nAI { class TaskPerformanceInfo; }
namespace nCaplink { class ChatGroupCreateReqCtx; }
namespace nCaplink { class ChatGroupListGetReqCtx; }
namespace nCaplink { class ChatGroupMemberAddReqCtx; }
namespace nCaplink { class ChatGroupMemberLeaveReqCtx; }
namespace nCaplink { class ChatGroupMemberListGetReqCtx; }
namespace nCaplink { class ChatGroupMemberRejectReqCtx; }
namespace nCaplink { class ChatGroupModifyReqCtx; }
namespace nCaplink { class ChatGroupRemoveReqCtx; }
namespace nCaplink { class ChatGroupResignReqCtx; }
namespace nCaplink { class ChatLastIdReqCtx; }
namespace nCaplink { class ChatListGetReqCtx; }
namespace nCaplink { class ChatReadReqCtx; }
namespace nCaplink { class ChatSendReqCtx; }
namespace nCaplink { class ContentAchievementGetReqCtx; }
namespace nCaplink { class ContentAchievementListGetReqCtx; }
namespace nCaplink { class ContentAchievementRelationGetReqCtx; }
namespace nCaplink { class ContentInviteAvailableListGetReqCtx; }
namespace nCaplink { class ContentInviteListGetReqCtx; }
namespace nCaplink { class ContentInviteRemoveReqCtx; }
namespace nCaplink { class ContentInviteReqCtx; }
namespace nCaplink { class ContentInviteTotalGetReqCtx; }
namespace nCaplink { class ContentListGetReqCtx; }
namespace nCaplink { class ContentTotalGetReqCtx; }
namespace nCaplink { class Context; }
namespace nCaplink { class ContextListener; }
namespace nCaplink { class FriendAttributeReqCtx; }
namespace nCaplink { class FriendEntryCancelReqCtx; }
namespace nCaplink { class FriendEntryRecvListGetReqCtx; }
namespace nCaplink { class FriendEntryReplyReqCtx; }
namespace nCaplink { class FriendEntrySendListGetReqCtx; }
namespace nCaplink { class FriendEntrySendReqCtx; }
namespace nCaplink { class FriendListGetReqCtx; }
namespace nCaplink { class FriendModifyReqCtx; }
namespace nCaplink { class FriendReleaseReqCtx; }
namespace nCaplink { class FriendTagContentListGetReqCtx; }
namespace nCaplink { class FriendTagContentTotalGetReqCtx; }
namespace nCaplink { class FriendTagFreeListGetReqCtx; }
namespace nCaplink { class FriendTagFreeReqCtx; }
namespace nCaplink { class FriendTagFreeTotalGetReqCtx; }
namespace nCaplink { class LoginCogKeyReqCtx; }
namespace nCaplink { class LoginReqCtx; }
namespace nCaplink { class NotifyAppListGetReqCtx; }
namespace nCaplink { class NotifyAppReadReqCtx; }
namespace nCaplink { class NotifyDeviceSettingModifyReqCtx; }
namespace nCaplink { class NotifyDeviceSettingReqCtx; }
namespace nCaplink { class NotifyReqCtx; }
namespace nCaplink { class NotifyTimeGetReqCtx; }
namespace nCaplink { class NotifyTimeModifyReqCtx; }
namespace nCaplink { class Object; }
namespace nCaplink { class ReauthReqCtx; }
namespace nCaplink { class ReportReqCtx; }
namespace nCaplink { class ResourcePresetListGetReqCtx; }
namespace nCaplink { class ResourcePresetTotalGetReqCtx; }
namespace nCaplink { class ResourceUserIconUploadReqCtx; }
namespace nCaplink { class ResourceUserUploadReqCtx; }
namespace nCaplink { class TagListGetReqCtx; }
namespace nCaplink { class TagModifyReqCtx; }
namespace nCaplink { class TagTotalGetReqCtx; }
namespace nCaplink { class TagVisibleModifyReqCtx; }
namespace nCaplink { class UserIgnoreListGetReqCtx; }
namespace nCaplink { class UserIgnoreRemoveReqCtx; }
namespace nCaplink { class UserIgnoreTotalGetReqCtx; }
namespace nCaplink { class UserProfileContentListGetReqCtx; }
namespace nCaplink { class UserProfileContentModifyReqCtx; }
namespace nCaplink { class UserProfileContentTotalGetReqCtx; }
namespace nCaplink { class UserProfileGetReqCtx; }
namespace nCaplink { class UserProfileModifyReqCtx; }
namespace nCaplink { class UserSearchReqCtx; }
namespace nCaplink { class WebsocketServerListGetReqCtx; }
namespace nCaplink { class cAchievementExtendedInfo; }
namespace nCaplink { class cAchievementListInfo; }
namespace nCaplink { class cAchievementRelationInfo; }
namespace nCaplink { class cAchievementRewardInfo; }
namespace nCaplink { class cChatGroupInfo; }
namespace nCaplink { class cChatUserInfo; }
namespace nCaplink { class cContentInfo; }
namespace nCaplink { class cContentInviteAvailableUserInfo; }
namespace nCaplink { class cContentInviteUserInfo; }
namespace nCaplink { class cContentTagInfo; }
namespace nCaplink { class cFreeTagAliveInfo; }
namespace nCaplink { class cFreeTagInfo; }
namespace nCaplink { class cFriendEntryInfo; }
namespace nCaplink { class cFriendInfo; }
namespace nCaplink { class cIgnoreUserInfo; }
namespace nCaplink { class cNotifyAppInfo; }
namespace nCaplink { class cResourceInfo; }
namespace nCaplink { class cTagInfo; }
namespace nCaplink { class cTagVisibleInfo; }
namespace nCaplink { class cTimelinePostCommentInfo; }
namespace nCaplink { class cTimelinePostInfo; }
namespace nCaplink { class cTimelinePostLikeInfo; }
namespace nCaplink { class cUserBaseInfo; }
namespace nCaplink { class cUserContentInfo; }
namespace nCaplink { class cWebsocketServerInfo; }
namespace nCollision { class cCollisionNode; }
namespace nCollision { class cCollisionNodeGroup; }
namespace nCollision { class cCollisionNodeObject; }
namespace nCollision { class cGeometry; }
namespace nCollision { class cGeometryExpansion; }
namespace nCollision { class cGeometryJointGroup; }
namespace nCollision { class cMotionSequenceSupport; }
namespace nCollision { class cObjectBase; }
namespace nCollision { class cScrCollisionMoveMatrix; }
namespace nCollision { class cScrCommonFilter; }
namespace nCollision { class cScrGeometryGroupParam; }
namespace nCollision { class uPreviewModel; }
namespace nCollisionUtil { class cOwnerSystem; }
namespace nDraw { class Animation; }
namespace nDraw { class BlendState; }
namespace nDraw { class DepthStencilState; }
namespace nDraw { class DepthStencilView; }
namespace nDraw { class IndexBuffer; }
namespace nDraw { class InputLayout; }
namespace nDraw { class MaterialConstant; }
namespace nDraw { class MaterialNull; }
namespace nDraw { class MaterialSSS; }
namespace nDraw { class MaterialStd; }
namespace nDraw { class MaterialStdDM; }
namespace nDraw { class MaterialStdEst; }
namespace nDraw { class MaterialStdPN; }
namespace nDraw { class OcclusionQuery; }
namespace nDraw { class RasterizerState; }
namespace nDraw { class SamplerState; }
namespace nDraw { class Scene; }
namespace nDraw { class Texture; }
namespace nDraw { class VertexBuffer; }
namespace nGUI { class Draw; }
namespace nGUI { class WrapPoint; }
namespace nGraphComponent { class Color; }
namespace nNetBase { class cNetBase; }
namespace nNetwork { class BlockBuffer; }
namespace nNetwork { class BlockPool; }
namespace nNetwork { class BlockQueue; }
namespace nNetwork { class Callback; }
namespace nNetwork { class Connect; }
namespace nNetwork { class Context; }
namespace nNetwork { class Match; }
namespace nNetwork { class ProtocolStandard; }
namespace nNetwork { class RpcNetSystem_AnsDetour; }
namespace nNetwork { class RpcNetSystem_Config; }
namespace nNetwork { class RpcNetSystem_Core; }
namespace nNetwork { class RpcNetSystem_HealthCheck; }
namespace nNetwork { class RpcNetSystem_Leave; }
namespace nNetwork { class RpcNetSystem_LinkState; }
namespace nNetwork { class RpcNetSystem_Match; }
namespace nNetwork { class RpcNetSystem_ReqDetour; }
namespace nNetwork { class RpcNetSystem_RouteKey; }
namespace nNetwork { class RpcNetSystem_RouteKeyAck; }
namespace nNetwork { class RpcNetSystem_Terminate; }
namespace nNetwork { class RpcNetSystem_TryConnect; }
namespace nNetwork { class ScoreOptionPtr; }
namespace nNetwork { class SearchKeyPtr; }
namespace nNetwork { class SessionDatabase; }
namespace nNetwork { class SessionDriver; }
namespace nNetwork { class SessionListener; }
namespace nNetwork { class Storage; }
namespace nNetwork { class TagChecker; }
namespace nNetwork { class Transport; }
namespace nNetwork { class VoiceChat; }
namespace nNetwork { namespace nAchievement { class Object; } }
namespace nNetwork { namespace nRanking { class Object; } }
namespace nNetwork { namespace nSharedMemory2 { class CNode; } }
namespace nNetwork { namespace nSharedMemory2 { class CProtocol; } }
namespace nNetwork { namespace nSharedMemory2 { class CRecord; } }
namespace nNetwork { namespace nSharedMemory2 { class CSessionListener; } }
namespace nNetwork { namespace nSharedMemory2 { class Object; } }
namespace nPhysics { class InertiaTensor; }
namespace nPhysics { class Mass; }
namespace nPhysics { class Material; }
namespace nPhysics { class RigidBody; }
namespace nQuest { class cGUINewspaperSetQuestInfoList; }
namespace nSessionManager { class cNetSessionManager; }
namespace nZone { class ShapeInfoAABB; }
namespace nZone { class ShapeInfoArea; }
namespace nZone { class ShapeInfoCapsule; }
namespace nZone { class ShapeInfoCone; }
namespace nZone { class ShapeInfoCylinder; }
namespace nZone { class ShapeInfoOBB; }
namespace nZone { class ShapeInfoPanel; }
namespace nZone { class ShapeInfoSphere; }
namespace nZone { class cContentsPool; }
namespace nZone { class cLayoutElement; }
class rAI;
class rAIConditionTree;
class rAIDynamicLayout;
class rAIFSM;
class rAIFSMList;
class rAIPathBase;
class rAIPathBaseXml;
class rAIWayPoint;
class rAIWayPointGraph;
class rArchive;
class rCameraList;
class rCnsIK;
class rCnsJointOffset;
class rCnsLookAt;
class rCnsLookAtEyeball;
class rCnsMatrix;
class rCnsParent;
class rCnsParentN;
class rCnsRotateLimit;
class rCnsScaleNormalize;
class rCollisionHeightField;
class rCollisionObj;
class rDeformWeightMap;
class rDynamicSbc;
class rEffect2D;
class rEffectAnim;
class rEffectList;
class rEffectStrip;
class rFacialAnimation;
class rFullbodyIKHuman2;
class rGUI;
class rGUIIconInfo;
class rGUIMessage;
class rGeometry2;
class rGrass2Setting;
class rGrassWind;
class rImplicitSurface;
class rLayout;
class rMaterial;
class rMetaSet;
class rMetaSetXml;
class rModel;
class rMotionList;
class rNavigationMesh;
class rNulls;
class rOccluder;
class rRenderTargetTexture;
class rRigidBody;
class rScheduler;
class rShader2;
class rShaderCache;
class rShaderPackage;
class rSky;
class rSoundBank;
class rSoundCurveSet;
class rSoundCurveXml;
class rSoundDirectionalCurveXml;
class rSoundDirectionalSet;
class rSoundPhysicsJoint;
class rSoundPhysicsList;
class rSoundPhysicsRigidBody;
class rSoundPhysicsSoftBody;
class rSoundSourceStreamAT9;
class rSoundStreamSourcePackage;
class rStarCatalog;
class rSwingModel;
class rTexture;
class rTextureMemory;
class rTexturePNG;
class rVertices;
class rVibration;
class rZone;
class sAI;
class sApp;
class sArea;
class sAreaExt;
class sBenchmark;
class sCamera;
class sCapture;
class sCollision;
class sCommonDialog;
class sContextManager;
class sControlManager;
class sCoprocessor;
class sEffect;
class sEffectExt;
class sEnemyManager;
class sEventManager;
class sFile;
class sGUI;
class sGUIExt;
class sGame;
class sGpuParticle;
class sGrass;
class sKeyboard;
class sMain;
class sMouse;
class sMovie;
class sNetwork;
class sOccluder;
class sOmManager;
class sPlatformUtil;
class sPrimitive;
class sQuestManagerExt;
class sRemoteProcedure;
class sResource;
class sSavedata;
class sScene;
class sSetManager;
class sShader2;
class sShadow;
class sSound;
class sSyncPoint;
class sTalkManager;
class sUnit;
class sUnitExt;
class sUserManager;
class sVibration;
class sWeatherManager;
class sZone;
class sZoneStatus;
class uActorModel;
class uAdhesion;
class uAmbientShadow;
class uBaseModel;
class uBlurFilter;
class uBokehFilter;
class uCapsuleLight;
class uChain;
class uCharacter;
class uChromaticAberrationFilter;
class uCloudControl;
class uCnsChain;
class uCnsGroup;
class uCnsIK;
class uCnsJointOffset;
class uCnsLookAt;
class uCnsLookAtEyeball;
class uCnsMatrix;
class uCnsParentN;
class uCnsRotateLimit;
class uCnsScaleNormalize;
class uCnsSkeleton;
class uCnsTinyChain;
class uCnsTinyIK;
class uColorCorrectFilter;
class uColorFog;
class uConstraint;
class uControl;
class uCuboidCubeMapLight;
class uCuboidLight;
class uDOFFilter;
class uDPEnvMap;
class uDynamicSbc;
class uEfCamNoPause;
class uEffect;
class uEffect2D;
class uEffectExt;
class uEffectExtNoPause;
class uFSMTask;
class uFacial;
class uFreeCamera;
class uFullbodyIKHuman2;
class uGUI;
class uGUIBase;
class uGUICaplinkMenuBase;
class uGUICharacter;
class uGUICharacterEdit;
class uGUICommunityList;
class uGUIItem01;
class uGUIItemBaggageEx;
class uGUIItemBase01;
class uGUIMap;
class uGUINpcWindow;
class uGUIPopNumber01;
class uGUIStorage;
class uGUISubtitles;
class uGUIUseItemBase;
class uGeometry2;
class uGeometry2Collider;
class uGeometry2Group;
class uGeometry2GroupCollider;
class uGodRaysFilter;
class uGrass;
class uGrassWind;
class uHemiSphereLight;
class uHuman;
class uImagePlaneFilter;
class uInfiniteLight;
class uLight;
class uLightScatteringFog;
class uLightSpaceShadow;
class uMaterialControl;
class uMetaSet;
class uMirage;
class uMirror;
class uModel;
class uModelSky;
class uModelSymmetry;
class uMotionBlurFilter;
class uMotionCamera;
class uMovie;
class uMultiBloomFilter;
class uMultiBlurFilter;
class uMultiColorCorrectFilter;
class uMultiGodRaysFilter;
class uNetStorage;
class uNpc;
class uOccluderMover;
class uOrthoCamera;
class uOutlineFilter;
class uPointLight;
class uPointShadow;
class uProjectionShadow;
class uProjectionTexture;
class uRagdoll;
class uReflectionMap;
class uReflectiveShadowMap;
class uRigidBody;
class uScheduler;
class uScrBaseModel;
class uScrModel;
class uScreenSpace;
class uScrollCollisionGeometry;
class uScrollCollisionGeometryGroupModel;
class uScrollCollisionGeometryModel;
class uShadow;
class uShallowWind;
class uShlComponentCtrl;
class uShlCustomConditionBase;
class uShlDamageSync;
class uShlRenmadanCtrl;
class uSimSoftBody;
class uSimpleEffect;
class uSky;
class uSoftBody;
class uSoundMotionSe;
class uSpotLight;
class uSpotShadow;
class uStableShadow;
class uSwingJointModel;
class uSwingModel;
class uSynchroAdhesion;
class uSynchroGrassWindDirection;
class uSynchroGrassWindLine;
class uSynchroGrassWindPoint;
class uSynchroLightShaft;
class uSynchroModel;
class uSynchroPointLight;
class uSynchroSpotLight;
class uTextureBlend;
class uToneMapControl;
class uUniformShadow;
class uWater;
class uWeapon;
class uWind;

// Declarations
class MtDTI;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

// Functions the classes below befriend, declared first
namespace MtCollisionUtil { bool saveDTI(MtDataWriter& w, const MtDTI* pSaveDTI); }
namespace MtMemoryAllocator { MtAllocator* getAllocator(const MtDTI& dti); }
namespace MtMemoryAllocator { void setMtMemoryAllocator(const Initializer& init); }

class MtDTI
{
    friend class MtArray;
    friend class MtCipherStream;
    friend class MtClipboardStream;
    friend class MtCollisionUtil::MtArrayEx;
    friend class MtCollisionUtil::MtDataBuffer;
    friend class MtCollisionUtil::MtDtiObject;
    friend class MtCollisionUtil::MtDtiSelecter;
    friend class MtCollisionUtil::MtDtiSelecterIntermediate;
    friend class MtCollisionUtil::MtFuncBase;
    friend class MtCollisionUtil::MtLinerTree;
    friend class MtCollisionUtil::MtList;
    friend class MtCollisionUtil::MtListElement;
    friend class MtCollisionUtil::MtTreeDTI;
    friend bool MtCollisionUtil::saveDTI(MtDataWriter& w, const MtDTI* pSaveDTI);
    friend class MtDtiSelecter;
    friend class MtExHeapAllocator;
    friend class MtFCurve;
    friend class MtFile;
    friend class MtFileStream;
    friend class MtGeomAABB;
    friend class MtGeomAABB4;
    friend class MtGeomCapsule;
    friend class MtGeomCylinder;
    friend class MtGeomLine;
    friend class MtGeomLineSegment;
    friend class MtGeomLineSegment4;
    friend class MtGeomLineSweptSphere;
    friend class MtGeomOBB;
    friend class MtGeomPlane;
    friend class MtGeomRay;
    friend class MtGeomSphere;
    friend class MtGeomTriangle;
    friend class MtMap;
    friend MtAllocator* MtMemoryAllocator::getAllocator(const MtDTI& dti);
    friend void MtMemoryAllocator::setMtMemoryAllocator(const MtMemoryAllocator::Initializer& init);
    friend class MtMemoryCachedStream;
    friend class MtMemoryStream;
    friend class MtNet::Utility::PS4::BlockList;
    friend class MtNet::Utility::PS4::Json;
    friend class MtNet::Utility::PS4::Match;
    friend class MtNet::Utility::PS4::MtNetString;
    friend class MtNet::Utility::PS4::WebApi;
    friend class MtNetObject;
    friend class MtNetRanking;
    friend class MtNetServiceError;
    friend class MtNetUniqueId;
    friend class MtPerformance;
    friend class MtPerformanceCounter;
    friend class MtPropertyList;
    friend class MtRegistry;
    friend class MtScalableAllocator;
    friend class MtStream;
    friend class MtThread;
    friend class MtTree;
    friend class MtVirtualExtendAllocator;
    friend class aStage;
    friend class cAIAStar;
    friend class cAIConditionTreeNode;
    friend class cAIDEnum;
    friend class cAIFSM;
    friend class cAIFSMCluster;
    friend class cAIFSMData;
    friend class cAIFSMLink;
    friend class cAIFSMNode;
    friend class cAIFSMProcessContainer;
    friend class cAIGraph;
    friend class cAINavMultiPathTrace;
    friend class cAINavPathTrace;
    friend class cAIObject;
    friend class cAIPacket;
    friend class cAIPacketList;
    friend class cAIPacketQueue;
    friend class cAIPathTrace;
    friend class cAIQuadTree;
    friend class cAIResource;
    friend class cAIService;
    friend class cAISvDynamicPathFinding;
    friend class cAISvFSM;
    friend class cAISvNavPathFinding;
    friend class cAISvOpenField;
    friend class cAISvPathFinding;
    friend class cAISvPathManager;
    friend class cAISvUserProcess;
    friend class cAISvWayPathFinding;
    friend class cAISvWayPointGraph;
    friend class cAITask;
    friend class cAITaskJobPrim;
    friend class cAITaskJobPrimList;
    friend class cAITreeBase;
    friend class cAIUserProcess;
    friend class cAIUserProcessCallback;
    friend class cAIUserProcessReference;
    friend class cAIWayGraphTrace;
    friend class cAIWayPathTrace;
    friend class cAction;
    friend class cBVHCollision;
    friend class cCamellia;
    friend class cColliderGeometryParam;
    friend class cColliderNodeParam;
    friend class cContextInterface;
    friend class cContextPlayerInfo;
    friend class cDDMaterialCtrl;
    friend class cDraw;
    friend class cDynamicBVHCollision;
    friend class cEffectUnitGenerator;
    friend class cEmAct01501YoroyoroDamage;
    friend class cEmActDead;
    friend class cEnemyThinkName::cEnemyThink;
    friend class cFSMBase;
    friend class cFSMCamEv;
    friend class cFSMEvent;
    friend class cFSMOrder;
    friend class cFSMUnit;
    friend class cGUIFontFilterGradationOverlay;
    friend class cGUIFontFilterTextureBlend;
    friend class cGUIInstAnimControl;
    friend class cGUIInstAnimVariable;
    friend class cGUIInstAnimation;
    friend class cGUIInstNull;
    friend class cGUIInstRoot;
    friend class cGUIInstScissorMask;
    friend class cGUIInstance;
    friend class cGUIMessageAnalyzer;
    friend class cGUIObjChildAnimationRoot;
    friend class cGUIObjColorAdjust;
    friend class cGUIObjNull;
    friend class cGUIObjPolygon;
    friend class cGUIObjRoot;
    friend class cGUIObjScissorMask;
    friend class cGUIUtility;
    friend class cGUIVarFloat;
    friend class cGUIVarInt;
    friend class cGeneralPoint;
    friend class cGeomConvexHull;
    friend class cGridCollision;
    friend class cHttpClient;
    friend class cHumanActEmotionBase;
    friend class cHumanCustomDodgeBeforeBase;
    friend class cJob01Custom07;
    friend class cJob05ProvokeLoopAir;
    friend class cLayoutSetEnemy;
    friend class cLayoutSetOm;
    friend class cMenuBase;
    friend class cMenuMyPawnList;
    friend class cMenuPawnSearch;
    friend class cMenuPawnShareRange;
    friend class cMenuRentalPawnList;
    friend class cMetaSetPropertyData;
    friend class cOmControl;
    friend class cParticleGeneratorAdhesion;
    friend class cParticleGeneratorAxisPolygon;
    friend class cParticleGeneratorBillboard;
    friend class cParticleGeneratorBillboardStrip;
    friend class cParticleGeneratorClothPolygon;
    friend class cParticleGeneratorCustom;
    friend class cParticleGeneratorFilter;
    friend class cParticleGeneratorForce;
    friend class cParticleGeneratorHit;
    friend class cParticleGeneratorLensFlare;
    friend class cParticleGeneratorLight;
    friend class cParticleGeneratorLightShaft;
    friend class cParticleGeneratorLine;
    friend class cParticleGeneratorLiteBillboard;
    friend class cParticleGeneratorLitePolygon;
    friend class cParticleGeneratorLitePolyline;
    friend class cParticleGeneratorMassBillboard;
    friend class cParticleGeneratorModel;
    friend class cParticleGeneratorPoint;
    friend class cParticleGeneratorPolygon;
    friend class cParticleGeneratorPolygonStrip;
    friend class cParticleGeneratorPolyline;
    friend class cParticleGeneratorPrimModel;
    friend class cParticleGeneratorSizeBillboard;
    friend class cParticleGeneratorTexline;
    friend class cParticleGeneratorTrail;
    friend class cParticleNode;
    friend class cParticleNodeInfinite;
    friend class cPawnActInterIO;
    friend class cPlActWpnBow;
    friend class cPrim;
    friend class cPrimBuffer;
    friend class cPrimBufferManager;
    friend class cPrimObj;
    friend class cPrimTagList;
    friend class cPrimTagManager;
    friend class cPrimTexHandle;
    friend class cPrimTexHandleManager;
    friend class cPrioThkCmdAddHiPrioEnemy;
    friend class cQuestMarkerManager;
    friend class cQuestSvNoticeCallback;
    friend class cQuestSvReqQuestCancel;
    friend class cQuestSvReqQuestProgress;
    friend class cQuestSvRequestManager;
    friend class cRemoteCall;
    friend class cSetInfoCharacter;
    friend class cSetInfoEnemy;
    friend class cSetInfoGeneralPoint;
    friend class cSetInfoOm;
    friend class cSetInfoOmBadStatus;
    friend class cSetInfoOmBlock;
    friend class cSetInfoOmBoard;
    friend class cSetInfoOmBowlOfLife;
    friend class cSetInfoOmBreakTarget;
    friend class cSetInfoOmCtrl;
    friend class cSetInfoOmDoor;
    friend class cSetInfoOmElfSW;
    friend class cSetInfoOmEx;
    friend class cSetInfoOmFall;
    friend class cSetInfoOmGather;
    friend class cSetInfoOmHakuryuu;
    friend class cSetInfoOmHeal;
    friend class cSetInfoOmLadder;
    friend class cSetInfoOmLever;
    friend class cSetInfoOmNav;
    friend class cSetInfoOmOldDoor;
    friend class cSetInfoOmOneWay;
    friend class cSetInfoOmRange;
    friend class cSetInfoOmText;
    friend class cSetInfoOmTreasureBox;
    friend class cSetInfoOmWall;
    friend class cSetInfoOmWarp;
    friend class cSoundGeneratorListener;
    friend class cSoundMultiBandEQ;
    friend class cSoundTriggerListener;
    friend class cStateMachineBase;
    friend class cSwing;
    friend class cSwingModel;
    friend class cTalkStatePawnQuest;
    friend class cUnit;
    friend class cWebsocketClient;
    friend class cWind;
    friend class cZoneContents;
    friend class cZoneExtendObject;
    friend class cZoneLayout;
    friend class cpBakeJoint;
    friend class cpCharacterEdit;
    friend class cpDDMrlMgr;
    friend class cpEffectStatusManager;
    friend class cpEquip;
    friend class cpFlightCtrl;
    friend class cpFsmCtrl;
    friend class cpFsmItem;
    friend class cpHmHeadCtrl;
    friend class cpHumanWarpCtrl;
    friend class cpIKCtrl;
    friend class cpJob02;
    friend class cpJob09;
    friend class cpJobBase;
    friend class cpNpc;
    friend class cpOmBase;
    friend class cpOmDoor;
    friend class cpOmFeed;
    friend class cpOmFell;
    friend class cpOmMine;
    friend class cpOmPRT;
    friend class cpOmText;
    friend class cpPartnerPawn;
    friend class cpShlCustomCondition;
    friend class cpShlSelectorJob10Cs08;
    friend class cpSoftBody;

    friend class nAI::EnumProp;
    friend class cpTalkPartnerPawn;
    friend class cpTalkPawn;
    friend class nAI::EnumObject;
    friend class nAI::LocalPropertyList;
    friend class nAI::TaskPerformanceInfo;
    friend class nCaplink::ChatGroupCreateReqCtx;
    friend class nCaplink::ChatGroupListGetReqCtx;
    friend class nCaplink::ChatGroupMemberAddReqCtx;
    friend class nCaplink::ChatGroupMemberLeaveReqCtx;
    friend class nCaplink::ChatGroupMemberListGetReqCtx;
    friend class nCaplink::ChatGroupMemberRejectReqCtx;
    friend class nCaplink::ChatGroupModifyReqCtx;
    friend class nCaplink::ChatGroupRemoveReqCtx;
    friend class nCaplink::ChatGroupResignReqCtx;
    friend class nCaplink::ChatLastIdReqCtx;
    friend class nCaplink::ChatListGetReqCtx;
    friend class nCaplink::ChatReadReqCtx;
    friend class nCaplink::ChatSendReqCtx;
    friend class nCaplink::ContentAchievementGetReqCtx;
    friend class nCaplink::ContentAchievementListGetReqCtx;
    friend class nCaplink::ContentAchievementRelationGetReqCtx;
    friend class nCaplink::ContentInviteAvailableListGetReqCtx;
    friend class nCaplink::ContentInviteListGetReqCtx;
    friend class nCaplink::ContentInviteRemoveReqCtx;
    friend class nCaplink::ContentInviteReqCtx;
    friend class nCaplink::ContentInviteTotalGetReqCtx;
    friend class nCaplink::ContentListGetReqCtx;
    friend class nCaplink::ContentTotalGetReqCtx;
    friend class nCaplink::Context;
    friend class nCaplink::ContextListener;
    friend class nCaplink::FriendAttributeReqCtx;
    friend class nCaplink::FriendEntryCancelReqCtx;
    friend class nCaplink::FriendEntryRecvListGetReqCtx;
    friend class nCaplink::FriendEntryReplyReqCtx;
    friend class nCaplink::FriendEntrySendListGetReqCtx;
    friend class nCaplink::FriendEntrySendReqCtx;
    friend class nCaplink::FriendListGetReqCtx;
    friend class nCaplink::FriendModifyReqCtx;
    friend class nCaplink::FriendReleaseReqCtx;
    friend class nCaplink::FriendTagContentListGetReqCtx;
    friend class nCaplink::FriendTagContentTotalGetReqCtx;
    friend class nCaplink::FriendTagFreeListGetReqCtx;
    friend class nCaplink::FriendTagFreeReqCtx;
    friend class nCaplink::FriendTagFreeTotalGetReqCtx;
    friend class nCaplink::LoginCogKeyReqCtx;
    friend class nCaplink::LoginReqCtx;
    friend class nCaplink::NotifyAppListGetReqCtx;
    friend class nCaplink::NotifyAppReadReqCtx;
    friend class nCaplink::NotifyDeviceSettingModifyReqCtx;
    friend class nCaplink::NotifyDeviceSettingReqCtx;
    friend class nCaplink::NotifyReqCtx;
    friend class nCaplink::NotifyTimeGetReqCtx;
    friend class nCaplink::NotifyTimeModifyReqCtx;
    friend class nCaplink::Object;
    friend class nCaplink::ReauthReqCtx;
    friend class nCaplink::ReportReqCtx;
    friend class nCaplink::ResourcePresetListGetReqCtx;
    friend class nCaplink::ResourcePresetTotalGetReqCtx;
    friend class nCaplink::ResourceUserIconUploadReqCtx;
    friend class nCaplink::ResourceUserUploadReqCtx;
    friend class nCaplink::TagListGetReqCtx;
    friend class nCaplink::TagModifyReqCtx;
    friend class nCaplink::TagTotalGetReqCtx;
    friend class nCaplink::TagVisibleModifyReqCtx;
    friend class nCaplink::UserIgnoreListGetReqCtx;
    friend class nCaplink::UserIgnoreRemoveReqCtx;
    friend class nCaplink::UserIgnoreTotalGetReqCtx;
    friend class nCaplink::UserProfileContentListGetReqCtx;
    friend class nCaplink::UserProfileContentModifyReqCtx;
    friend class nCaplink::UserProfileContentTotalGetReqCtx;
    friend class nCaplink::UserProfileGetReqCtx;
    friend class nCaplink::UserProfileModifyReqCtx;
    friend class nCaplink::UserSearchReqCtx;
    friend class nCaplink::WebsocketServerListGetReqCtx;
    friend class nCaplink::cAchievementExtendedInfo;
    friend class nCaplink::cAchievementListInfo;
    friend class nCaplink::cAchievementRelationInfo;
    friend class nCaplink::cAchievementRewardInfo;
    friend class nCaplink::cChatGroupInfo;
    friend class nCaplink::cChatUserInfo;
    friend class nCaplink::cContentInfo;
    friend class nCaplink::cContentInviteAvailableUserInfo;
    friend class nCaplink::cContentInviteUserInfo;
    friend class nCaplink::cContentTagInfo;
    friend class nCaplink::cFreeTagAliveInfo;
    friend class nCaplink::cFreeTagInfo;
    friend class nCaplink::cFriendEntryInfo;
    friend class nCaplink::cFriendInfo;
    friend class nCaplink::cIgnoreUserInfo;
    friend class nCaplink::cNotifyAppInfo;
    friend class nCaplink::cResourceInfo;
    friend class nCaplink::cTagInfo;
    friend class nCaplink::cTagVisibleInfo;
    friend class nCaplink::cTimelinePostCommentInfo;
    friend class nCaplink::cTimelinePostInfo;
    friend class nCaplink::cTimelinePostLikeInfo;
    friend class nCaplink::cUserBaseInfo;
    friend class nCaplink::cUserContentInfo;
    friend class nCaplink::cWebsocketServerInfo;
    friend class nCollision::cCollisionNode;
    friend class nCollision::cCollisionNodeGroup;
    friend class nCollision::cCollisionNodeObject;
    friend class nCollision::cGeometry;
    friend class nCollision::cGeometryExpansion;
    friend class nCollision::cGeometryJointGroup;
    friend class nCollision::cMotionSequenceSupport;
    friend class nCollision::cObjectBase;
    friend class nCollision::cScrCollisionMoveMatrix;
    friend class nCollision::cScrCommonFilter;
    friend class nCollision::cScrGeometryGroupParam;
    friend class nCollision::uPreviewModel;
    friend class nCollisionUtil::cOwnerSystem;
    friend class nDraw::Animation;
    friend class nDraw::BlendState;
    friend class nDraw::DepthStencilState;
    friend class nDraw::DepthStencilView;
    friend class nDraw::IndexBuffer;
    friend class nDraw::InputLayout;
    friend class nDraw::MaterialConstant;
    friend class nDraw::MaterialNull;
    friend class nDraw::MaterialSSS;
    friend class nDraw::MaterialStd;
    friend class nDraw::MaterialStdDM;
    friend class nDraw::MaterialStdEst;
    friend class nDraw::MaterialStdPN;
    friend class nDraw::OcclusionQuery;
    friend class nDraw::RasterizerState;
    friend class nDraw::SamplerState;
    friend class nDraw::Scene;
    friend class nDraw::Texture;
    friend class nDraw::VertexBuffer;
    friend class nGUI::Draw;
    friend class nGUI::WrapPoint;
    friend class nGraphComponent::Color;
    friend class nNetBase::cNetBase;
    friend class nNetwork::BlockBuffer;
    friend class nNetwork::BlockPool;
    friend class nNetwork::BlockQueue;
    friend class nNetwork::Callback;
    friend class nNetwork::Connect;
    friend class nNetwork::Context;
    friend class nNetwork::Match;
    friend class nNetwork::ProtocolStandard;
    friend class nNetwork::RpcNetSystem_AnsDetour;
    friend class nNetwork::RpcNetSystem_Config;
    friend class nNetwork::RpcNetSystem_Core;
    friend class nNetwork::RpcNetSystem_HealthCheck;
    friend class nNetwork::RpcNetSystem_Leave;
    friend class nNetwork::RpcNetSystem_LinkState;
    friend class nNetwork::RpcNetSystem_Match;
    friend class nNetwork::RpcNetSystem_ReqDetour;
    friend class nNetwork::RpcNetSystem_RouteKey;
    friend class nNetwork::RpcNetSystem_RouteKeyAck;
    friend class nNetwork::RpcNetSystem_Terminate;
    friend class nNetwork::RpcNetSystem_TryConnect;
    friend class nNetwork::ScoreOptionPtr;
    friend class nNetwork::SearchKeyPtr;
    friend class nNetwork::SessionDatabase;
    friend class nNetwork::SessionDriver;
    friend class nNetwork::SessionListener;
    friend class nNetwork::Storage;
    friend class nNetwork::TagChecker;
    friend class nNetwork::Transport;
    friend class nNetwork::VoiceChat;
    friend class nNetwork::nAchievement::Object;
    friend class nNetwork::nRanking::Object;
    friend class nNetwork::nSharedMemory2::CNode;
    friend class nNetwork::nSharedMemory2::CProtocol;
    friend class nNetwork::nSharedMemory2::CRecord;
    friend class nNetwork::nSharedMemory2::CSessionListener;
    friend class nNetwork::nSharedMemory2::Object;
    friend class nPhysics::InertiaTensor;
    friend class nPhysics::Mass;
    friend class nPhysics::Material;
    friend class nPhysics::RigidBody;
    friend class nQuest::cGUINewspaperSetQuestInfoList;
    friend class nSessionManager::cNetSessionManager;
    friend class nZone::ShapeInfoAABB;
    friend class nZone::ShapeInfoArea;
    friend class nZone::ShapeInfoCapsule;
    friend class nZone::ShapeInfoCone;
    friend class nZone::ShapeInfoCylinder;
    friend class nZone::ShapeInfoOBB;
    friend class nZone::ShapeInfoPanel;
    friend class nZone::ShapeInfoSphere;
    friend class nZone::cContentsPool;
    friend class nZone::cLayoutElement;
    friend class rAI;
    friend class rAIConditionTree;
    friend class rAIDynamicLayout;
    friend class rAIFSM;
    friend class rAIFSMList;
    friend class rAIPathBase;
    friend class rAIPathBaseXml;
    friend class rAIWayPoint;
    friend class rAIWayPointGraph;
    friend class rArchive;
    friend class rCameraList;
    friend class rCnsIK;
    friend class rCnsJointOffset;
    friend class rCnsLookAt;
    friend class rCnsLookAtEyeball;
    friend class rCnsMatrix;
    friend class rCnsParent;
    friend class rCnsParentN;
    friend class rCnsRotateLimit;
    friend class rCnsScaleNormalize;
    friend class rCollisionHeightField;
    friend class rCollisionObj;
    friend class rDeformWeightMap;
    friend class rDynamicSbc;
    friend class rEffect2D;
    friend class rEffectAnim;
    friend class rEffectList;
    friend class rEffectStrip;
    friend class rFacialAnimation;
    friend class rFullbodyIKHuman2;
    friend class rGUI;
    friend class rGUIIconInfo;
    friend class rGUIMessage;
    friend class rGeometry2;
    friend class rGrass2Setting;
    friend class rGrassWind;
    friend class rImplicitSurface;
    friend class rLayout;
    friend class rMaterial;
    friend class rMetaSet;
    friend class rMetaSetXml;
    friend class rModel;
    friend class rMotionList;
    friend class rNavigationMesh;
    friend class rNulls;
    friend class rOccluder;
    friend class rRenderTargetTexture;
    friend class rRigidBody;
    friend class rScheduler;
    friend class rShader2;
    friend class rShaderCache;
    friend class rShaderPackage;
    friend class rSky;
    friend class rSoundBank;
    friend class rSoundCurveSet;
    friend class rSoundCurveXml;
    friend class rSoundDirectionalCurveXml;
    friend class rSoundDirectionalSet;

    friend class rSoundAreaInfo;
    friend class rSoundRequest;
    friend class rSoundStreamRequest;
    friend class rZone;

    friend class rSoundReverb;
    friend class rSoundPhysicsJoint;
    friend class rSoundPhysicsList;
    friend class rSoundPhysicsRigidBody;
    friend class rSoundPhysicsSoftBody;
    friend class rSoundSourceStreamAT9;
    friend class rSoundStreamSourcePackage;
    friend class rStarCatalog;
    friend class rSwingModel;
    friend class rTexture;
    friend class rTextureMemory;
    friend class rTexturePNG;
    friend class rVertices;
    friend class rVibration;
    friend class rZone;
    friend class sAI;
    friend class sApp;
    friend class sArea;
    friend class sAreaExt;
    friend class sBenchmark;
    friend class sCamera;
    friend class sCapture;
    friend class sCollision;
    friend class sCommonDialog;
    friend class sContextManager;
    friend class sControlManager;
    friend class sCoprocessor;
    friend class sEffect;
    friend class sEffectExt;
    friend class sEnemyManager;
    friend class sEventManager;
    friend class sFile;
    friend class sGUI;
    friend class sGUIExt;
    friend class sGame;
    friend class sGpuParticle;
    friend class sGrass;
    friend class sKeyboard;
    friend class sMain;
    friend class sMouse;
    friend class sMovie;
    friend class sNetwork;
    friend class sOccluder;
    friend class sOmManager;
    friend class sPlatformUtil;
    friend class sPrimitive;
    friend class sQuestManagerExt;
    friend class sRemoteProcedure;
    friend class sResource;
    friend class sSavedata;
    friend class sScene;
    friend class sSetManager;
    friend class sShader2;
    friend class sShadow;
    friend class sSound;
    friend class sSyncPoint;
    friend class sTalkManager;
    friend class sUnit;
    friend class sUnitExt;
    friend class sUserManager;
    friend class sVibration;
    friend class sWeatherManager;
    friend class sZone;
    friend class sZoneStatus;
    friend class uActorModel;
    friend class uAdhesion;
    friend class uAmbientShadow;
    friend class uBaseModel;
    friend class uBlurFilter;
    friend class uBokehFilter;
    friend class uCapsuleLight;
    friend class uChain;
    friend class uCharacter;
    friend class uChromaticAberrationFilter;
    friend class uCloudControl;
    friend class uCnsChain;
    friend class uCnsGroup;
    friend class uCnsIK;
    friend class uCnsJointOffset;
    friend class uCnsLookAt;
    friend class uCnsLookAtEyeball;
    friend class uCnsMatrix;
    friend class uCnsParentN;
    friend class uCnsRotateLimit;
    friend class uCnsScaleNormalize;
    friend class uCnsSkeleton;
    friend class uCnsTinyChain;
    friend class uCnsTinyIK;
    friend class uColorCorrectFilter;
    friend class uColorFog;
    friend class uConstraint;
    friend class uControl;
    friend class uCuboidCubeMapLight;
    friend class uCuboidLight;
    friend class uDOFFilter;
    friend class uDPEnvMap;
    friend class uDynamicSbc;
    friend class uEfCamNoPause;
    friend class uEffect;
    friend class uEffect2D;
    friend class uEffectExt;
    friend class uEffectExtNoPause;
    friend class uFSMTask;
    friend class uFacial;
    friend class uFreeCamera;
    friend class uFullbodyIKHuman2;
    friend class uGUI;
    friend class uGUIBase;
    friend class uGUICaplinkMenuBase;
    friend class uGUICharacter;
    friend class uGUICharacterEdit;
    friend class uGUICommunityList;
    friend class uGUIItem01;
    friend class uGUIItemBaggageEx;
    friend class uGUIItemBase01;
    friend class uGUIMap;
    friend class uGUINpcWindow;
    friend class uGUIPopNumber01;
    friend class uGUIStorage;
    friend class uGUISubtitles;
    friend class uGUIUseItemBase;
    friend class uGeometry2;
    friend class uGeometry2Collider;
    friend class uGeometry2Group;
    friend class uGeometry2GroupCollider;
    friend class uGodRaysFilter;
    friend class uGrass;
    friend class uGrassWind;
    friend class uHemiSphereLight;
    friend class uHuman;
    friend class uImagePlaneFilter;
    friend class uInfiniteLight;
    friend class uLight;
    friend class uLightScatteringFog;
    friend class uLightSpaceShadow;
    friend class uMaterialControl;
    friend class uMetaSet;
    friend class uMirage;
    friend class uMirror;
    friend class uModel;
    friend class uModelSky;
    friend class uModelSymmetry;
    friend class uMotionBlurFilter;
    friend class uMotionCamera;
    friend class uMovie;
    friend class uMultiBloomFilter;
    friend class uMultiBlurFilter;
    friend class uMultiColorCorrectFilter;
    friend class uMultiGodRaysFilter;
    friend class uNetStorage;
    friend class uNpc;
    friend class uOccluderMover;
    friend class uOrthoCamera;
    friend class uOutlineFilter;
    friend class uPointLight;
    friend class uPointShadow;
    friend class uProjectionShadow;
    friend class uProjectionTexture;
    friend class uRagdoll;
    friend class uReflectionMap;
    friend class uReflectiveShadowMap;
    friend class uRigidBody;
    friend class uScheduler;
    friend class uScrBaseModel;
    friend class uScrModel;
    friend class uScreenSpace;
    friend class uScrollCollisionGeometry;
    friend class uScrollCollisionGeometryGroupModel;
    friend class uScrollCollisionGeometryModel;
    friend class uShadow;
    friend class uShallowWind;
    friend class uShlComponentCtrl;
    friend class uShlCustomConditionBase;
    friend class uShlDamageSync;
    friend class uShlRenmadanCtrl;
    friend class uSimSoftBody;
    friend class uSimpleEffect;
    friend class uSky;
    friend class uSoftBody;
    friend class uSoundMotionSe;
    friend class uSpotLight;
    friend class uSpotShadow;
    friend class uStableShadow;
    friend class uSwingJointModel;
    friend class uSwingModel;
    friend class uSynchroAdhesion;
    friend class uSynchroGrassWindDirection;
    friend class uSynchroGrassWindLine;
    friend class uSynchroGrassWindPoint;
    friend class uSynchroLightShaft;
    friend class uSynchroModel;
    friend class uSynchroPointLight;
    friend class uSynchroSpotLight;
    friend class uTextureBlend;
    friend class uToneMapControl;
    friend class uUniformShadow;
    friend class uWater;
    friend class uWeapon;
    friend class uWind;
public:
    enum ATTR
    {
        ATTR_ABSTRACT = 1,
        ATTR_HIDE = 2,
    };
public:
    MtDTI();
    MtDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr, u32 alloc_id);
    virtual ~MtDTI() {}
    static const MtDTI* from(MT_CTSTR name, const MtDTI& root = mDTI);
    static const MtDTI* from(u32 id);
    static void trace();
    static void init();
    static u32 makeID(MT_CTSTR name);
    bool isHide() const;
    bool isAbstract() const;
    MT_CTSTR getName() const;
    operator const char *() const;
    u32 getSize() const;
    u32 getID() const;
    bool operator==(MT_CTSTR) const;
    bool operator!=(MT_CTSTR str) const;
    bool operator==(const MtDTI& type) const;
    bool operator!=(const MtDTI& type) const;
    const MtDTI* getSuper() const;
    const MtDTI* getChild() const;
    const MtDTI* getNext() const;
    virtual MtObject* newInstance() const;  // vtable slot 2
    u32 getAllocIndex() const;
    void setAllocIndex(u32 alloc_id, bool update_child);
    bool compare(const MtDTI&) const;
private:
    void getTypeCount(u32 depth, u32* count);
    void trace(s32 depth);
    void sort();
    MtDTI* getType(MT_CTSTR name) const;
    MtDTI* getType(u32 id) const;
    bool compare(const MtDTI& s, const MtDTI& d) const;
    void updateChildAlloc();
private:
    MT_CTSTR mName;  // offset: 0x8
    MtDTI* mpNext;  // offset: 0x10
    MtDTI* mpChild;  // offset: 0x18
    MtDTI* mpParent;  // offset: 0x20
    MtDTI* mpLink;  // offset: 0x28
    u32 mSize : 23;  // offset: 0x30
    u32 mAllocatorIndex : 6;  // offset: 0x30
    u32 mAttr : 3;  // offset: 0x30
    u32 mID;  // offset: 0x34
    static MtDTI mDTI;
    static const u32 MAX_HASH = 256;
    static const u32 MTDTI_CLASSSIZE_BITSHIFT = 2;
    static MtDTI* mpHashTable[256];
};

inline MT_CTSTR MtDTI::getName() const {
    return this->mName;
}

inline MtDTI::operator const char *() const {
    return this->mName;
}

inline u32 MtDTI::getID() const {
    return this->mID;
}

inline u32 MtDTI::getSize() const {
    return mSize << MTDTI_CLASSSIZE_BITSHIFT;
}

inline bool MtDTI::compare(const MtDTI& s, const MtDTI& d) const {
    if (s.mName == d.mName) {
        return true;
    }
    MtDTI* pt = s.mpParent;
    while (pt != nullptr) {
        if (pt->mName == d.mName) {
            return true;
        }
        pt = pt->mpParent;
    }
    return false;
}

inline const MtDTI* MtDTI::getChild() const {
    return mpChild;
}

inline const MtDTI* MtDTI::getNext() const {
    return mpNext;
}

inline const MtDTI* MtDTI::getSuper() const {
    return mpParent;
}

inline bool MtDTI::isAbstract() const {
    return (mAttr & ATTR_ABSTRACT) != 0;
}

inline bool MtDTI::isHide() const {
    return (mAttr & ATTR_HIDE) != 0;
}

inline bool MtDTI::operator!=(const MtDTI& type) const {
    return !compare(*this, type);
}

inline bool MtDTI::operator==(const MtDTI& type) const {
    return compare(*this, type);
}

inline void MtDTI::setAllocIndex(u32 alloc_id, bool update_child) {
    mAllocatorIndex = alloc_id;
    if (update_child) {
        updateChildAlloc();
    }
}
