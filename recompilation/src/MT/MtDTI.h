#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtAllocator;
class MtArray;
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
class MtMemoryStream;
namespace MtNet { namespace Utility { namespace PS4 { class BlockList; } } }
namespace MtNet { namespace Utility { namespace PS4 { class Json; } } }
namespace MtNet { namespace Utility { namespace PS4 { class Match; } } }
namespace MtNet { namespace Utility { namespace PS4 { class MtNetString; } } }
namespace MtNet { namespace Utility { namespace PS4 { class WebApi; } } }
class MtNetObject;
class MtNetRanking;
class MtNetServiceError;
class MtObject;
class MtPerformance;
class MtPerformanceCounter;
class MtPropertyList;
class MtRegistry;
class MtScalableAllocator;
class MtStream;
class MtThread;
class MtTree;
class aStage;
class cAIConditionTreeNode;
class cAIDEnum;
class cAIFSM;
class cAIFSMCluster;
class cAIFSMData;
class cAIFSMLink;
class cAIFSMNode;
class cAIFSMProcessContainer;
class cAIGraph;
class cAINavPathTrace;
class cAIObject;
class cAIPathTrace;
class cAIQuadTree;
class cAIResource;
class cAIService;
class cAISvDynamicPathFinding;
class cAISvFSM;
class cAISvNavPathFinding;
class cAISvPathFinding;
class cAISvUserProcess;
class cAITaskJobPrim;
class cAITaskJobPrimList;
class cAITreeBase;
class cAIUserProcess;
class cAIUserProcessCallback;
class cAIUserProcessReference;
class cAction;
class cBVHCollision;
class cCamellia;
class cColliderGeometryParam;
class cColliderNodeParam;
class cContextInterface;
class cDDMaterialCtrl;
class cDynamicBVHCollision;
class cEffectUnitGenerator;
class cFSMBase;
class cFSMOrder;
class cFSMUnit;
class cGUIFontFilterGradationOverlay;
class cGUIFontFilterTextureBlend;
class cGUIInstAnimation;
class cGUIInstRoot;
class cGUIMessageAnalyzer;
class cGUIObjChildAnimationRoot;
class cGUIObjPolygon;
class cGUIObjScissorMask;
class cGUIUtility;
class cGeneralPoint;
class cGeomConvexHull;
class cGridCollision;
class cHttpClient;
class cHumanActEmotionBase;
class cLayoutSetEnemy;
class cLayoutSetOm;
class cMenuBase;
class cMenuMyPawnList;
class cMenuPawnSearch;
class cMenuRentalPawnList;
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
class cPlActWpnBow;
class cPrim;
class cPrimBuffer;
class cPrimBufferManager;
class cPrimObj;
class cPrimTagList;
class cPrimTagManager;
class cPrimTexHandle;
class cPrimTexHandleManager;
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
class cSoundTriggerListener;
class cStateMachineBase;
class cSwing;
class cUnit;
class cWebsocketClient;
class cZoneContents;
class cZoneExtendObject;
class cZoneLayout;
class cpBakeJoint;
class cpCharacterEdit;
class cpDDMrlMgr;
class cpEquip;
class cpFlightCtrl;
class cpFsmItem;
class cpHmHeadCtrl;
class cpHumanWarpCtrl;
class cpIKCtrl;
class cpJob02;
class cpJob09;
class cpJobBase;
class cpOmBase;
class cpOmDoor;
class cpOmFeed;
class cpOmPRT;
class cpOmText;
class cpShlSelectorJob10Cs08;
class cpSoftBody;
class cpTalkPartnerPawn;
class cpTalkPawn;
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
namespace nCaplink { class Context; }
namespace nCaplink { class ContextListener; }
namespace nCaplink { class FriendAttributeReqCtx; }
namespace nCaplink { class FriendEntryCancelReqCtx; }
namespace nCaplink { class FriendEntryRecvListGetReqCtx; }
namespace nCaplink { class FriendEntryReplyReqCtx; }
namespace nCaplink { class FriendEntrySendListGetReqCtx; }
namespace nCaplink { class FriendEntrySendReqCtx; }
namespace nCaplink { class FriendListGetReqCtx; }
namespace nCaplink { class FriendReleaseReqCtx; }
namespace nCaplink { class FriendTagContentListGetReqCtx; }
namespace nCaplink { class FriendTagFreeListGetReqCtx; }
namespace nCaplink { class FriendTagFreeReqCtx; }
namespace nCaplink { class LoginCogKeyReqCtx; }
namespace nCaplink { class NotifyAppListGetReqCtx; }
namespace nCaplink { class NotifyAppReadReqCtx; }
namespace nCaplink { class NotifyDeviceSettingModifyReqCtx; }
namespace nCaplink { class NotifyDeviceSettingReqCtx; }
namespace nCaplink { class NotifyReqCtx; }
namespace nCaplink { class NotifyTimeGetReqCtx; }
namespace nCaplink { class NotifyTimeModifyReqCtx; }
namespace nCaplink { class Object; }
namespace nCaplink { class ReportReqCtx; }
namespace nCaplink { class ResourcePresetListGetReqCtx; }
namespace nCaplink { class TagListGetReqCtx; }
namespace nCaplink { class TagModifyReqCtx; }
namespace nCaplink { class UserIgnoreListGetReqCtx; }
namespace nCaplink { class UserIgnoreRemoveReqCtx; }
namespace nCaplink { class UserProfileContentListGetReqCtx; }
namespace nCaplink { class UserProfileContentModifyReqCtx; }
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
namespace nCaplink { class cUserBaseInfo; }
namespace nCaplink { class cUserContentInfo; }
namespace nCaplink { class cWebsocketServerInfo; }
namespace nCollision { class cCollisionNode; }
namespace nCollision { class cCollisionNodeGroup; }
namespace nCollision { class cCollisionNodeObject; }
namespace nCollision { class cMotionSequenceSupport; }
namespace nCollision { class cObjectBase; }
namespace nCollision { class cScrCommonFilter; }
namespace nCollisionUtil { class cOwnerSystem; }
namespace nDraw { class Animation; }
namespace nDraw { class BlendState; }
namespace nDraw { class DepthStencilState; }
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
namespace nNetBase { class cNetBase; }
namespace nNetwork { class BlockBuffer; }
namespace nNetwork { class BlockPool; }
namespace nNetwork { class BlockQueue; }
namespace nNetwork { class Callback; }
namespace nNetwork { class Connect; }
namespace nNetwork { class Match; }
namespace nNetwork { class ProtocolStandard; }
namespace nNetwork { class RpcNetSystem_AnsDetour; }
namespace nNetwork { class RpcNetSystem_Config; }
namespace nNetwork { class RpcNetSystem_HealthCheck; }
namespace nNetwork { class RpcNetSystem_LinkState; }
namespace nNetwork { class RpcNetSystem_Match; }
namespace nNetwork { class RpcNetSystem_RouteKey; }
namespace nNetwork { class RpcNetSystem_RouteKeyAck; }
namespace nNetwork { class RpcNetSystem_Terminate; }
namespace nNetwork { class RpcNetSystem_TryConnect; }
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
class rAIConditionTree;
class rAIFSM;
class rAIPathBase;
class rArchive;
class rCameraList;
class rCnsIK;
class rCollisionHeightField;
class rDeformWeightMap;
class rDynamicSbc;
class rEffect2D;
class rEffectAnim;
class rEffectList;
class rEffectStrip;
class rFullbodyIKHuman2;
class rGUI;
class rGUIIconInfo;
class rGUIMessage;
class rGeometry2;
class rGrassWind;
class rImplicitSurface;
class rMaterial;
class rModel;
class rMotionList;
class rNavigationMesh;
class rOccluder;
class rRenderTargetTexture;
class rScheduler;
class rShader2;
class rShaderCache;
class rShaderPackage;
class rSky;
class rSoundBank;
class rSoundCurveSet;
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
class sFile;
class sGUI;
class sGUIExt;
class sGpuParticle;
class sGrass;
class sMain;
class sMouse;
class sMovie;
class sOmManager;
class sPlatformUtil;
class sPrimitive;
class sQuestManagerExt;
class sRemoteProcedure;
class sResource;
class sScene;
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
class uActorModel;
class uBaseModel;
class uCharacter;
class uCnsGroup;
class uCnsIK;
class uCnsJointOffset;
class uCnsLookAt;
class uCnsTinyChain;
class uColorCorrectFilter;
class uConstraint;
class uDOFFilter;
class uDynamicSbc;
class uEffect;
class uEffect2D;
class uEffectExt;
class uFSMTask;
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
class uGUIUseItemBase;
class uGeometry2;
class uGeometry2Collider;
class uGeometry2Group;
class uGeometry2GroupCollider;
class uHuman;
class uInfiniteLight;
class uLight;
class uModel;
class uMotionBlurFilter;
class uMotionCamera;
class uMovie;
class uMultiBloomFilter;
class uMultiBlurFilter;
class uMultiColorCorrectFilter;
class uMultiGodRaysFilter;
class uNpc;
class uPointLight;
class uPointShadow;
class uRagdoll;
class uRigidBody;
class uScheduler;
class uScrBaseModel;
class uScrModel;
class uScreenSpace;
class uScrollCollisionGeometry;
class uScrollCollisionGeometryGroupModel;
class uScrollCollisionGeometryModel;
class uShadow;
class uShlComponentCtrl;
class uShlRenmadanCtrl;
class uSimSoftBody;
class uSimpleEffect;
class uSoundMotionSe;
class uSpotLight;
class uSpotShadow;
class uSynchroGrassWindDirection;
class uSynchroPointLight;
class uSynchroSpotLight;
class uWeapon;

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
    friend class MtMemoryStream;
    friend class MtNet::Utility::PS4::BlockList;
    friend class MtNet::Utility::PS4::Json;
    friend class MtNet::Utility::PS4::Match;
    friend class MtNet::Utility::PS4::MtNetString;
    friend class MtNet::Utility::PS4::WebApi;
    friend class MtNetObject;
    friend class MtNetRanking;
    friend class MtNetServiceError;
    friend class MtPerformance;
    friend class MtPerformanceCounter;
    friend class MtPropertyList;
    friend class MtRegistry;
    friend class MtScalableAllocator;
    friend class MtStream;
    friend class MtThread;
    friend class MtTree;
    friend class aStage;
    friend class cAIConditionTreeNode;
    friend class cAIDEnum;
    friend class cAIFSM;
    friend class cAIFSMCluster;
    friend class cAIFSMData;
    friend class cAIFSMLink;
    friend class cAIFSMNode;
    friend class cAIFSMProcessContainer;
    friend class cAIGraph;
    friend class cAINavPathTrace;
    friend class cAIObject;
    friend class cAIPathTrace;
    friend class cAIQuadTree;
    friend class cAIResource;
    friend class cAIService;
    friend class cAISvDynamicPathFinding;
    friend class cAISvFSM;
    friend class cAISvNavPathFinding;
    friend class cAISvPathFinding;
    friend class cAISvUserProcess;
    friend class cAITaskJobPrim;
    friend class cAITaskJobPrimList;
    friend class cAITreeBase;
    friend class cAIUserProcess;
    friend class cAIUserProcessCallback;
    friend class cAIUserProcessReference;
    friend class cAction;
    friend class cBVHCollision;
    friend class cCamellia;
    friend class cColliderGeometryParam;
    friend class cColliderNodeParam;
    friend class cContextInterface;
    friend class cDDMaterialCtrl;
    friend class cDynamicBVHCollision;
    friend class cEffectUnitGenerator;
    friend class cFSMBase;
    friend class cFSMOrder;
    friend class cFSMUnit;
    friend class cGUIFontFilterGradationOverlay;
    friend class cGUIFontFilterTextureBlend;
    friend class cGUIInstAnimation;
    friend class cGUIInstRoot;
    friend class cGUIMessageAnalyzer;
    friend class cGUIObjChildAnimationRoot;
    friend class cGUIObjPolygon;
    friend class cGUIObjScissorMask;
    friend class cGUIUtility;
    friend class cGeneralPoint;
    friend class cGeomConvexHull;
    friend class cGridCollision;
    friend class cHttpClient;
    friend class cHumanActEmotionBase;
    friend class cLayoutSetEnemy;
    friend class cLayoutSetOm;
    friend class cMenuBase;
    friend class cMenuMyPawnList;
    friend class cMenuPawnSearch;
    friend class cMenuRentalPawnList;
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
    friend class cPlActWpnBow;
    friend class cPrim;
    friend class cPrimBuffer;
    friend class cPrimBufferManager;
    friend class cPrimObj;
    friend class cPrimTagList;
    friend class cPrimTagManager;
    friend class cPrimTexHandle;
    friend class cPrimTexHandleManager;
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
    friend class cSoundTriggerListener;
    friend class cStateMachineBase;
    friend class cSwing;
    friend class cUnit;
    friend class cWebsocketClient;
    friend class cZoneContents;
    friend class cZoneExtendObject;
    friend class cZoneLayout;
    friend class cpBakeJoint;
    friend class cpCharacterEdit;
    friend class cpDDMrlMgr;
    friend class cpEquip;
    friend class cpFlightCtrl;
    friend class cpFsmItem;
    friend class cpHmHeadCtrl;
    friend class cpHumanWarpCtrl;
    friend class cpIKCtrl;
    friend class cpJob02;
    friend class cpJob09;
    friend class cpJobBase;
    friend class cpOmBase;
    friend class cpOmDoor;
    friend class cpOmFeed;
    friend class cpOmPRT;
    friend class cpOmText;
    friend class cpShlSelectorJob10Cs08;
    friend class cpSoftBody;

    friend class nAI::EnumProp;
    friend class cpTalkPartnerPawn;
    friend class cpTalkPawn;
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
    friend class nCaplink::Context;
    friend class nCaplink::ContextListener;
    friend class nCaplink::FriendAttributeReqCtx;
    friend class nCaplink::FriendEntryCancelReqCtx;
    friend class nCaplink::FriendEntryRecvListGetReqCtx;
    friend class nCaplink::FriendEntryReplyReqCtx;
    friend class nCaplink::FriendEntrySendListGetReqCtx;
    friend class nCaplink::FriendEntrySendReqCtx;
    friend class nCaplink::FriendListGetReqCtx;
    friend class nCaplink::FriendReleaseReqCtx;
    friend class nCaplink::FriendTagContentListGetReqCtx;
    friend class nCaplink::FriendTagFreeListGetReqCtx;
    friend class nCaplink::FriendTagFreeReqCtx;
    friend class nCaplink::LoginCogKeyReqCtx;
    friend class nCaplink::NotifyAppListGetReqCtx;
    friend class nCaplink::NotifyAppReadReqCtx;
    friend class nCaplink::NotifyDeviceSettingModifyReqCtx;
    friend class nCaplink::NotifyDeviceSettingReqCtx;
    friend class nCaplink::NotifyReqCtx;
    friend class nCaplink::NotifyTimeGetReqCtx;
    friend class nCaplink::NotifyTimeModifyReqCtx;
    friend class nCaplink::Object;
    friend class nCaplink::ReportReqCtx;
    friend class nCaplink::ResourcePresetListGetReqCtx;
    friend class nCaplink::TagListGetReqCtx;
    friend class nCaplink::TagModifyReqCtx;
    friend class nCaplink::UserIgnoreListGetReqCtx;
    friend class nCaplink::UserIgnoreRemoveReqCtx;
    friend class nCaplink::UserProfileContentListGetReqCtx;
    friend class nCaplink::UserProfileContentModifyReqCtx;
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
    friend class nCaplink::cUserBaseInfo;
    friend class nCaplink::cUserContentInfo;
    friend class nCaplink::cWebsocketServerInfo;
    friend class nCollision::cCollisionNode;
    friend class nCollision::cCollisionNodeGroup;
    friend class nCollision::cCollisionNodeObject;
    friend class nCollision::cMotionSequenceSupport;
    friend class nCollision::cObjectBase;
    friend class nCollision::cScrCommonFilter;
    friend class nCollisionUtil::cOwnerSystem;
    friend class nDraw::Animation;
    friend class nDraw::BlendState;
    friend class nDraw::DepthStencilState;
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
    friend class nNetBase::cNetBase;
    friend class nNetwork::BlockBuffer;
    friend class nNetwork::BlockPool;
    friend class nNetwork::BlockQueue;
    friend class nNetwork::Callback;
    friend class nNetwork::Connect;
    friend class nNetwork::Match;
    friend class nNetwork::ProtocolStandard;
    friend class nNetwork::RpcNetSystem_AnsDetour;
    friend class nNetwork::RpcNetSystem_Config;
    friend class nNetwork::RpcNetSystem_HealthCheck;
    friend class nNetwork::RpcNetSystem_LinkState;
    friend class nNetwork::RpcNetSystem_Match;
    friend class nNetwork::RpcNetSystem_RouteKey;
    friend class nNetwork::RpcNetSystem_RouteKeyAck;
    friend class nNetwork::RpcNetSystem_Terminate;
    friend class nNetwork::RpcNetSystem_TryConnect;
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
    friend class rAIConditionTree;
    friend class rAIFSM;
    friend class rAIPathBase;
    friend class rArchive;
    friend class rCameraList;
    friend class rCnsIK;
    friend class rCollisionHeightField;
    friend class rDeformWeightMap;
    friend class rDynamicSbc;
    friend class rEffect2D;
    friend class rEffectAnim;
    friend class rEffectList;
    friend class rEffectStrip;
    friend class rFullbodyIKHuman2;
    friend class rGUI;
    friend class rGUIIconInfo;
    friend class rGUIMessage;
    friend class rGeometry2;
    friend class rGrassWind;
    friend class rImplicitSurface;
    friend class rMaterial;
    friend class rModel;
    friend class rMotionList;
    friend class rNavigationMesh;
    friend class rOccluder;
    friend class rRenderTargetTexture;
    friend class rScheduler;
    friend class rShader2;
    friend class rShaderCache;
    friend class rShaderPackage;
    friend class rSky;
    friend class rSoundBank;
    friend class rSoundCurveSet;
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
    friend class sFile;
    friend class sGUI;
    friend class sGUIExt;
    friend class sGpuParticle;
    friend class sGrass;
    friend class sMain;
    friend class sMouse;
    friend class sMovie;
    friend class sOmManager;
    friend class sPlatformUtil;
    friend class sPrimitive;
    friend class sQuestManagerExt;
    friend class sRemoteProcedure;
    friend class sResource;
    friend class sScene;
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
    friend class uActorModel;
    friend class uBaseModel;
    friend class uCharacter;
    friend class uCnsGroup;
    friend class uCnsIK;
    friend class uCnsJointOffset;
    friend class uCnsLookAt;
    friend class uCnsTinyChain;
    friend class uColorCorrectFilter;
    friend class uConstraint;
    friend class uDOFFilter;
    friend class uDynamicSbc;
    friend class uEffect;
    friend class uEffect2D;
    friend class uEffectExt;
    friend class uFSMTask;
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
    friend class uGUIUseItemBase;
    friend class uGeometry2;
    friend class uGeometry2Collider;
    friend class uGeometry2Group;
    friend class uGeometry2GroupCollider;
    friend class uHuman;
    friend class uInfiniteLight;
    friend class uLight;
    friend class uModel;
    friend class uMotionBlurFilter;
    friend class uMotionCamera;
    friend class uMovie;
    friend class uMultiBloomFilter;
    friend class uMultiBlurFilter;
    friend class uMultiColorCorrectFilter;
    friend class uMultiGodRaysFilter;
    friend class uNpc;
    friend class uPointLight;
    friend class uPointShadow;
    friend class uRagdoll;
    friend class uRigidBody;
    friend class uScheduler;
    friend class uScrBaseModel;
    friend class uScrModel;
    friend class uScreenSpace;
    friend class uScrollCollisionGeometry;
    friend class uScrollCollisionGeometryGroupModel;
    friend class uScrollCollisionGeometryModel;
    friend class uShadow;
    friend class uShlComponentCtrl;
    friend class uShlRenmadanCtrl;
    friend class uSimSoftBody;
    friend class uSimpleEffect;
    friend class uSoundMotionSe;
    friend class uSpotLight;
    friend class uSpotShadow;
    friend class uSynchroGrassWindDirection;
    friend class uSynchroPointLight;
    friend class uSynchroSpotLight;
    friend class uWeapon;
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
    static const MtDTI* from(MT_CTSTR name, const MtDTI& root);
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
    for (MtDTI* pt = const_cast<MtDTI*>(&s); pt != nullptr; pt = pt->mpParent) {
        if (pt->mName == d.mName) {
            return true;
        }
    }
    return false;
}

inline bool MtDTI::operator==(const MtDTI& type) const {
    return compare(*this, type);
}
