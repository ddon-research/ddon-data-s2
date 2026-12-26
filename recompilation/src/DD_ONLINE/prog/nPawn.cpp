// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "nPawn.h"
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtRandom.h"
#include "aStage.h"
#include "cAIGrid.h"
#include "cAITargetInfo.h"
#include "cAction.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEquipData.h"
#include "cEvaluation.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHumanActBow.h"
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cOcdBase.h"
#include "cOmControl.h"
#include "cPawnActInterface.h"
#include "../../XFramework/cUnit.h"
#include "cpAIPawnEmChecker.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpCorePointCtrl.h"
#include "cpJob02.h"
#include "cpJob03.h"
#include "cpJob04.h"
#include "cpJob05.h"
#include "cpJob06.h"
#include "cpJob09.h"
#include "cpOcdCtrl.h"
#include "cpjob10.h"
#include "../../generated/shared/nDDOGame.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "nEnemyID.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nObjCondition.h"
#include "nOcdMsg.h"
#include "nShlStick.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAIPawnEmParam.h"
#include "rAIPawnOrder.h"
#include "rAIPawnSkillParam.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rOmParam.h"
#include "rPriorityThink.h"
#include "sAIPawnSys.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sEnemyManager.h"
#include "sGame.h"
#include "sOmManager.h"
#include "sSetManager.h"
#include "sShlManager.h"
#include "sSoundManager.h"
#include "sTalkManager.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEm015720.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPawn.h"
#include "uShlAlchemy.h"
#include "uShlBase.h"
#include "uShlFollowMove.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
MtVector3 calcFrontPos(f32 angleY, const MtVector3& basePos, f32 len);
using cAIPawnOrderFlag = nDDOUtility::cBitSet<256>;
using cAIPawnOrderGroupArray = nDDOUtility::cArray<unsigned int, 3>;
bool isAIPawnOrder(const cAIPawnOrderGroupArray& orderArray, const cAIPawnOrderFlag& orderFlag);
bool isAIPawnAnimal(uDDOModel& target);
using f32 = float;
MtVector3 calcAngleOfsPos(f32 angleY, f32 len);
using cAIPawnOcdArray = nDDOUtility::cArray<unsigned int, 16>;
using s32 = int;
s32 calcOcdPriority(uCharacter& target, const cAIPawnOcdArray& ocdArray);
using f32 = float;
f32 getAIPawnHpRate(uCharacter& target);
bool isAIPawnTouchOM(uDDOModel& owner);
bool isSameBadStatus(uDDOModel& mod1, uDDOModel& mod2, nObjCondition::OCD_BAD_TYPE type);
uDDOModel* getTargetEvaUnit(uCharacter* pTarget);
using f32 = float;
bool checkAIPawnHpRate(uCharacter& target, f32 minVal, f32 maxVal);
void endPawnTalkWithPl(uDDOModel& pawn, uDDOModel& player);
using f32 = float;
using u32 = unsigned int;
f32 getTargetEvaPoint(uDDOModel* pOwner, uCharacter* pTarget, u32 category);
bool isAIDeadCharacter(uDDOModel& target);
bool isAIPawnActionEva(uCharacter& owner);
using f32 = float;
bool isAIPawnNearEnemy(uCharacter& target, cPawnActInterIO& param, f32 range);
using u32 = unsigned int;
u32 getAIOwnerActionNo(uDDOModel& owner);
bool isAIPawnActionHang(uCharacter& owner);
bool isAIPawnActionWire(uCharacter& owner);
bool isAIPawnAtBoosting(uDDOModel& target);
bool isClimbEnemyYoroke(cPrioThkIO& io, uCharacter& owner);
using u32 = unsigned int;
bool calcTargetPosAimScr(MtVector3* pDstPos, const MtVector3& basePos, uDDOModel& owner, u32 type);
using f32 = float;
bool calcTargetPosAimScr(MtVector3* pDstPos, const MtVector3& basePos, f32 upLen, f32 dnLen);
bool isAIPawnActionCatch(uCharacter& owner);
using s32 = int;
bool isAIPawnActionCatch(uCharacter& owner, s32 actNo);
bool isAIPawnActionGuard(uCharacter& owner);
bool isAIPawnAnimalEnemy(uDDOModel& target, uDDOModel& master, uDDOModel& owner);
bool isAIPawnNoFollowOcd(uDDOModel& target);
bool isAIPawnSupBoosting(uDDOModel& target);
bool isCurrentStageLobby();
bool isEndPawnTalkWithPl(uDDOModel& pawn, uDDOModel& player);
using f32 = float;
uShlBase* searchAIPawnShlNear(MtTypedArray<uShlBase>& src, const MtVector3& ownPos, f32 maxLen, const cPawnEnableArea* pArea, const MtVector3& areaPos, f32 angle);
using f32 = float;
f32 getAIPawnStaminaRate(uCharacter& target);
using f32 = float;
f32 getAIPawnWhiteHpRate(uCharacter& target);
bool isAIPawnDamageAction(uDDOModel& owner);
bool isAIPawnOnActiveSoul(uCharacter& target);
bool isAIPawnOnActiveSpot(uCharacter& target);
bool searchAIPawnIceSpear(MtTypedArray<uShlBase>& dst, uCharacter& owner);
using u32 = unsigned int;
bool searchAIPawnPartyShl(MtTypedArray<uShlBase>& dst, u32 shlId, cAITargetInfoArray* pPartyArray);
nDDOGame::ELEMENT_TYPE getAIPawnJob05Element(uCharacter& owner);
bool getTargetGoldBurstPos(MtVector3& tar_pos, cPawnActInterIO& param, uCharacter& owner);
using f32 = float;
bool isAIPawnJumpEnablePos(const MtVector3& ownerOfsPos, f32 angleY, f32 upLen, f32 dnLen, bool isdash);
bool isAIPawnOnActiveField(uCharacter& target);
bool isAIPawnOnActiveLight(uCharacter& target);
bool isAIPawnTouchCatapult(uDDOModel& owner);
bool isArrowSetCustomSkill(cPawnActInterIO& param, uCharacter& owner);
void requestPawnTalkWithPl(uDDOModel& pawn, uDDOModel& player);
using u32 = unsigned int;
bool searchAIPawnTargetShl(MtTypedArray<uShlBase>& dst, u32 shlId, u32 unitParm);
using f32 = float;
bool checkAIPawnStaminaRate(uCharacter& target, f32 minVal, f32 maxVal);
using f32 = float;
bool checkAIPawnWhiteHpRate(uCharacter& target, f32 minVal, f32 maxVal);
using u32 = unsigned int;
u32 getAIPawnCustomSkillLv(uDDOModel& owner, u32 skillId);
using f32 = float;
f32 getAIPawnForcegageRate(uCharacter& target);
bool isAIPawnActionCatapult(uCharacter& owner);
bool isAIPawnActionHikiyose(uCharacter& owner);
bool isAIPawnActionIceSpear(uCharacter& owner);
bool isAIPawnEnableReqBoost(uDDOModel& target);
bool isAIPawnOnActiveAnchor(uCharacter& target);
bool isAIPawnOnActiveCircle(uCharacter& target);
using u32 = unsigned int;
cAIPawnSkillParamNode* getAIPawnSkillParamNode(uCharacter& owner, u32 actNo);
using u32 = unsigned int;
u32 getCustomSkillPalletPos(const uCharacter& owner, u32 actNo);
bool isAICircleSaintShiftUse(cAITargetInfoArray* pParty, cAITargetInfoArray* pEnemy);
bool isAIPawnActionCatchLoop(uCharacter& owner);
bool isAIPawnActionHandOfGod(uCharacter& owner);
bool isAIPawnActionIronField(uCharacter& owner);
bool isAIPawnInBadStatusZone(uHuman& target);
using cAIPawnOcdArray = nDDOUtility::cArray<unsigned int, 16>;
bool isAIPawnStateCheckOcdOr(uCharacter& target, const cAIPawnOcdArray& ocdArray);
using f32 = float;
using u32 = unsigned int;
bool isAIPawnTargetShlNearly(uCharacter& target, const u32 shl_id, const f32 distance_sq);
bool isHaveClimbAttackAction(uDDOModel& owner);
using u32 = unsigned int;
bool isPawnAIActComCheckFlag(uDDOModel* pTarget, u32 chkFlag);
using s32 = int;
bool isAIPawnActionCatchBegin(uCharacter& owner, s32 actNo);
bool isAIPawnEnablImpactForce(uCharacter& target);
bool isAIPawnOnActiveSpotHeal(uCharacter& target);
using cAIPawnOcdArray = nDDOUtility::cArray<unsigned int, 16>;
bool isAIPawnStateCheckOcdAnd(uCharacter& target, const cAIPawnOcdArray& ocdArray);
using u32 = unsigned int;
bool isReceiveErosionHighPrio(cAITargetInfoArray* pParty, uDDOModel& owner, u32 level);
void recoverAIPawnNoFollowOcd(uDDOModel& target);
void recoverAIPawnNoFollowOcd(const cContextInstance& context);
using f32 = float;
f32 getAIPawnJob05GuardCharge(uDDOModel& owner);
bool isAIPawnActionAreaSupport(uCharacter& owner);
bool isAIPawnActionFieldAttack(uCharacter& owner);
bool isAIPawnActionFieldSorace(uCharacter& owner);
bool isAIPawnActionQuickCharge(uCharacter& owner);
bool isAIPawnDoCustomCancelAct(uCharacter& owner);
bool isAIPawnOnActiveBakuensen(uCharacter& target);
bool isAIPawnOnActiveFieldIron(uCharacter& target);
using s32 = int;
bool isAIPawnOnCircleFromActNo(uCharacter& target, s32 actNo);
using cAIPawnActionGroupFlag = nDDOUtility::cBitSet<128>;
bool isAIPawnOrderAttrGroupFlg(const cPrioThkIO& io, const cAIPawnActionGroupFlag& flg);
bool isAIPawnStateCheckEnchant(uCharacter& target);
bool isAIPawnTargetCanYusaburi(uEnemy& enemy);
bool isTargetEnemyAttackChance(const uDDOModel& target);
using cAIPawnActionGroupFlag = nDDOUtility::cBitSet<128>;
using cAIPawnOcdArray = nDDOUtility::cArray<unsigned int, 16>;
bool convertAIPawnActGroupToOcd(const cAIPawnActionGroupFlag& actGroup, cAIPawnOcdArray& ocdArray);
bool isAIPawnActionFieldDefence(uCharacter& owner);
bool isAIPawnOnActiveKaengoromo(uCharacter& target);
bool isAIPawnOnActiveSpotEnergy(uCharacter& target);
bool isAIPawnStateCheckElmCover(uCharacter& target);
bool isAIPawnStateCheckElmGuard(uCharacter& target);
bool isAIPawnTouchRecoverTarget(uDDOModel& owner);
bool searchAIPawnLightingAnchor(MtTypedArray<uShlBase>& dst, uCharacter& owner);
using cAIPawnActionGroupFlag = nDDOUtility::cBitSet<128>;
bool setTargetEnemyWeakGroupFlg(cAITargetInfoArray& target_array, cAIPawnActionGroupFlag& flg);
bool isAIPawnActionGuardReaction(uCharacter& owner);
bool isAIPawnEnableChantBackStep(uCharacter& target);
using u32 = unsigned int;
bool isAIPawnHaveShlCreateBySelf(uCharacter& owner, const u32 shl_id);
using f32 = float;
bool isAIPawnIsInTarasukuSBCArea(uDDOModel& owner, f32 distance);
bool isAIPawnOnActiveBlastOption(uCharacter& target);
bool isAIPawnOnActiveCircleSaint(uCharacter& target);
bool isAIPawnOnActiveCircleShift(uCharacter& target);
bool isAIPawnOnActiveFieldAttack(uCharacter& target);
bool isAIPawnOnActiveFieldSorace(uCharacter& target);
bool isAIPawnSituationMasterDead(uCharacter& master);
bool isAIPawnSpiritBarrierDisped(uCharacter& target);
bool isAIPawnStateCheckCureArrow(uCharacter& target);
bool isAIPawnStateCheckHealArrow(uCharacter& target);
bool isAIPawnStateCheckJob10CS07(uCharacter& target);
bool isAIPawnTargetTarasukuSBCOn(uDDOModel& target);
bool isAttackChanceToTargetEnemy(const cPrioThkIO& io);
using u32 = unsigned int;
bool isDoActReceiveErosionRescue(cAITargetInfoArray* pParty, uDDOModel& owner, u32 level);
using cPawnAIActComCheckFlag = nDDOUtility::cBitSet<10>;
void updatePawnAIActComCheckFlag(cPawnAIActComCheckFlag& dst, uDDOModel* pTarget);
bool isAIPawnOnActiveFieldDefence(uCharacter& target);
using s32 = int;
bool isAIPawnOnActiveLightElement(uCharacter& target, s32 actNo);
bool isAIPawnSpiritBarrierCharged(uCharacter& target);
using f32 = float;
bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, const cPawnEnableArea& area, const MtVector3* pRayPos);
using f32 = float;
bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3* pRayPos);
using f32 = float;
bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, f32 up, f32 dn, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3* pRayPos);
using cAIPawnActionGroupFlag = nDDOUtility::cBitSet<128>;
using cAIPawnOcdArray = nDDOUtility::cArray<unsigned int, 16>;
bool convertAIPawnActGroupOCDToOcd(const cAIPawnActionGroupFlag& actGroup, cAIPawnOcdArray& ocdArray);
using u32 = unsigned int;
u32 getAIPawnActGroupFromUseArrow(uCharacter& owner);
using u32 = unsigned int;
u32 getAIPawnActGroupFromUseMedal(uCharacter& owner);
bool isAIPawnActionGuardCancelTime(uCharacter& owner);
bool isAIPawnOnActiveCircleHealing(uCharacter& target);
bool isAIPawnOnActiveNormalSupport(uCharacter& target);
bool isAIPawnStateCheckCureArrowMe(uCharacter& target);
using cAIPawnOcdArray = nDDOUtility::cArray<unsigned int, 16>;
bool isAIPawnStateCheckOcdImmunity(uCharacter& target, const cAIPawnOcdArray& ocdArray);
using u32 = unsigned int;
u32 getAIPawnJob05GuardChargeStack(uDDOModel& owner);
bool isAIPawnCatchEnableStatusParty(uDDOModel& owner, uDDOModel& target, cAITargetInfoArray& partyList);
bool isAIPawnTargetCanErosionRescue(uCharacter& owner);
using u32 = unsigned int;
u32 convAIPawnElementTypeToActGroup(nDDOGame::ELEMENT_TYPE type);
using u32 = unsigned int;
u32 getAIPawnActGroupFromEquipArrow(uCharacter& owner, u32 equip);
using u32 = unsigned int;
u32 getAIPawnActGroupFromEquipMedal(uCharacter& owner, u32 equip);
bool isAIPawnActionJob01ChargeAttack(uCharacter& target);
bool isAIPawnStateCheckHuruwaseArrow(uCharacter& target);
using cAIPawnActionGroupFlag = nDDOUtility::cBitSet<128>;
using u32 = unsigned int;
u32 convAIPawnElementGroupFlagToEnum(const cAIPawnActionGroupFlag& flag);
using u32 = unsigned int;
u32 getAIPawnJob05ElementClimbOcdBad(uCharacter& owner);
using u32 = unsigned int;
u32 getAIPawnJob05ElementLightOcdBad(uCharacter& owner);
using u32 = unsigned int;
bool isAIPawnTargetFollowMoveShlConst(uCharacter& target, const u32 shl_id);
bool isAIPawnActionLightingAnchorChain(uCharacter& owner);
bool isAIPawnCatchEnableStatusEmStatus(uDDOModel& owner, uDDOModel& target, const cAIGrid* pDisableArea);
using f32 = float;
bool isAIPawnTargetLightingAnchorRange(const MtVector3& shl_pos, const MtVector3& target_pos, const f32 target_radius, const MtVector3& owner_pos, const bool is_adv);
bool isAIPawnTargetNearActiveCorePoint(cGeneralPoint* pTarget);
bool isAIPawnTargetOnActiveAlchemyPile(uCharacter& target, uCharacter& owner);
bool isAIPawnOnActiveNormalSupportBoost(uCharacter& target);
void onAIPawnTalkSituationFindPartyChar(uCharacter& owner, uCharacter& target);
bool isAIPawnStateCheckNearJob08CSShlConst(const cGeneralPoint* pGp);
bool isAIPawnTalkSituationFindPartyCharTarget(uCharacter& owner, uCharacter& target);
using f32 = float;
bool calcMoveActionGotoRangeRndPosAwayFromNowPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, const cPawnEnableArea& area, const MtVector3& nowPos, const f32 away_range, const MtVector3* pRayPos);
using f32 = float;
bool calcMoveActionGotoRangeRndPosAwayFromNowPos(MtVector3* pDstPos, f32 up, f32 dn, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3& nowPos, const f32 away_range, const MtVector3* pRayPos);

const MtDTI& cPawnEnableArea::getDTI() const {
    return cPawnEnableArea::DTI;
}

void cPawnEnableArea::operator delete(void* p_addr) {
    cPawnEnableArea::getAllocator()->memFree(p_addr);
}

bool cPawnEnableArea::isEnableArea(uCoord& owner, const MtVector3& targetOfsPos, f32 angle) const {
    return isEnableArea(owner.getWorldPos(), targetOfsPos, angle);
}

bool cPawnEnableArea::isEnableArea(const MtVector3& ownerPos, const MtVector3& targetOfsPos, f32 angle) const {
    f32 len = nDDOMath::getLengthXZ(ownerPos, targetOfsPos);
    if (mMaxXZ - mMinXZ > 1.1920929e-07f) {
        if (len < mMinXZ || len > mMaxXZ) {
            return false;
        }
    }
    if (mMaxY - mMinY > 1.1920929e-07f) {
        f32 height = ownerPos.y - targetOfsPos.y;
        if (height < mMinY || height > mMaxY) {
            return false;
        }
    }
    f32 range = mRadius;
    if (range != 0.0f) {
        if (range < 0.0f) {
            range = -range;
            angle = nDDOMath::clampRadian(angle + 3.14159274f);
        }
        if (!nDDOMath::isFront(targetOfsPos, ownerPos, angle, range * 0.5f)) {
            return false;
        }
    }
    return true;
}

bool cPawnEnableArea::isEnableAreaY(const MtVector3& ownerPos, const f32 targetY) const {
    if ((mMaxY - mMinY) > 1.1920929e-7f) {
        if (mMinY > (ownerPos.y - targetY)) {
            return false;
        } else {
            if ((ownerPos.y - targetY) > mMaxY) {
                return false;
            } else {
                return true;
            }
        }
    } else {
        return true;
    }
}

void cPawnEnableArea::load(MtDataReader& r) {
    nDDOIO::readData(r, mMinXZ);
    nDDOIO::readData(r, mMaxXZ);
    nDDOIO::readData(r, mMinY);
    nDDOIO::readData(r, mMaxY);
    nDDOIO::readData(r, mRadius);
}

void cPawnEnableArea::copy(const cPawnEnableArea& src) {
    mMinXZ = src.mMinXZ;
    mMaxXZ = src.mMaxXZ;
    mMinY = src.mMinY;
    mMaxY = src.mMaxY;
    mRadius = src.mRadius;
}

inline cPawnEnableArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnEnableArea::MyDTI cPawnEnableArea::DTI("cPawnEnableArea", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cPawnEnableArea::MyDTI::newInstance() const {
    return new (16u) cPawnEnableArea;
}

__attribute__((weak)) bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, f32 up, f32 dn, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3* pRayPos) {
    DDON_STUB("calcMoveActionGotoRangeRndPos")
    return {};
}

MtVector3 calcFrontPos(f32 angleY, const MtVector3& basePos, f32 len) {
    f32 t0 = nDDOMath::calcAngLimit(angleY);
    float t1 = _FSin(t0, 0u, 0);
    float t2 = _FSin(t0, 1u, 0);
    const f32 t3 = basePos.y;
    const f32 t4 = basePos.z;
    return MtVector3(basePos.x + (len * t1), 0.0f + t3, t4 + (len * t2));
}

__attribute__((weak)) bool calcTargetPosAimScr(MtVector3* pDstPos, const MtVector3& basePos, f32 upLen, f32 dnLen) {
    DDON_STUB("calcTargetPosAimScr")
    return {};
}

__attribute__((weak)) bool calcMoveActionGotoRangeRndPosAwayFromNowPos(MtVector3* pDstPos, f32 up, f32 dn, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3& nowPos, const f32 away_range, const MtVector3* pRayPos) {
    DDON_STUB("calcMoveActionGotoRangeRndPosAwayFromNowPos")
    return {};
}

__attribute__((weak)) bool calcMoveActionGotoRangeRndPosAwayFromNowPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, const cPawnEnableArea& area, const MtVector3& nowPos, const f32 away_range, const MtVector3* pRayPos) {
    DDON_STUB("calcMoveActionGotoRangeRndPosAwayFromNowPos")
    return {};
}

bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3* pRayPos) {
    return ::calcMoveActionGotoRangeRndPos(pDstPos, 250.0f, 250.0f, centerPos, centerAngle, radius, range, pRayPos);
}

__attribute__((weak)) bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, const cPawnEnableArea& area, const MtVector3* pRayPos) {
    DDON_STUB("calcMoveActionGotoRangeRndPos")
    return {};
}

bool calcTargetPosAimScr(MtVector3* pDstPos, const MtVector3& basePos, uDDOModel& owner, u32 type) {
    if (type == 1) {
        return ::calcTargetPosAimScr(pDstPos, basePos, 250.0f, 500.0f);
    } else {
        if (type == 2) {
            return ::calcTargetPosAimScr(pDstPos, basePos, 250.0f, 2000.0f);
        } else {
            return ::calcTargetPosAimScr(pDstPos, basePos, 250.0f, 250.0f);
        }
    }
}

__attribute__((weak)) MtVector3 calcAngleOfsPos(f32 angleY, f32 len) {
    DDON_STUB("calcAngleOfsPos")
    __builtin_unreachable();
}

u32 getAIOwnerActionNo(uDDOModel& owner) {
    if (owner.getActMgrPtr() != nullptr) {
        return owner.getActMgrPtr()->getActionNo();
    } else {
        return 0xFFFFFFFF;
    }
}

__attribute__((weak)) f32 getTargetEvaPoint(uDDOModel* pOwner, uCharacter* pTarget, u32 category) {
    DDON_STUB("getTargetEvaPoint")
    return {};
}

__attribute__((weak)) uDDOModel* getTargetEvaUnit(uCharacter* pTarget) {
    DDON_STUB("getTargetEvaUnit")
    return nullptr;
}

__attribute__((weak)) void updatePawnAIActComCheckFlag(cPawnAIActComCheckFlag& dst, uDDOModel* pTarget) {
    DDON_STUB("updatePawnAIActComCheckFlag")
    /* stub */
}

__attribute__((weak)) bool isPawnAIActComCheckFlag(uDDOModel* pTarget, u32 chkFlag) {
    DDON_STUB("isPawnAIActComCheckFlag")
    return {};
}

bool isAIPawnOnActiveCircleHealing(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        cpJob04* p_job04 = p_hm->mpJob04;
        if (p_job04 != nullptr) {
            if (p_job04->isActive()) {
                if (!p_job04->checkFeildBitFlg(4u)) {
                    return p_job04->checkShiftBitFlg(4u);
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool isAIPawnOnActiveCircleSaint(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        cpJob04* p_job04 = p_hm->mpJob04;
        if (p_job04 != nullptr) {
            if (p_job04->isActive()) {
                if (!p_job04->checkFeildBitFlg(32u)) {
                    return p_job04->checkShiftBitFlg(32u);
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool isAIPawnOnActiveBakuensen(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        if (p_hm->mpJob02 != nullptr) {
            if (p_hm->mpJob02->isActive()) {
                return p_hm->mpJob02->isSetBakuensen();
            }
        }
    }
    return false;
}

bool isAIPawnOnActiveFieldIron(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        cpJob04* p_job04 = p_hm->mpJob04;
        if (p_job04 != nullptr) {
            if (p_job04->isActive()) {
                if (!p_job04->checkFeildBitFlg(16u)) {
                    return p_job04->checkShiftBitFlg(16u);
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool isAIPawnOnActiveKaengoromo(uCharacter& target) {
    DDON_STUB("isAIPawnOnActiveKaengoromo")
    return {};
}

__attribute__((weak)) u32 getCustomSkillPalletPos(const uCharacter& owner, u32 actNo) {
    DDON_STUB("getCustomSkillPalletPos")
    return {};
}

cAIPawnSkillParamNode* getAIPawnSkillParamNode(uCharacter& owner, u32 actNo) {
    u8 t0 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
    cAIPawnSkillParamNode* p_node = sAIPawnSys::getInstance()->findAIPawnSkillParamNode(t0, static_cast<s32>(actNo));
    return p_node;
}

bool isAIPawnStateCheckEnchant(uCharacter& target) {
    cpOcdCtrl* t0 = target.getOcdCtrlPtr();
    if (t0 != nullptr) {
        if (!t0->isOcdActive(8193u)) {
            if (!t0->isOcdActive(8194u)) {
                if (!t0->isOcdActive(8195u)) {
                    if (!t0->isOcdActive(8196u)) {
                        return t0->isOcdActive(8197u);
                    }
                }
            }
        }
        return true;
    } else {
        return false;
    }
}

bool isAIPawnStateCheckElmGuard(uCharacter& target) {
    return cContextInterface::getElementGuardTime(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 8104))) > 0.0f;
}

bool isAIPawnStateCheckElmCover(uCharacter& target) {
    if (target.getOcdCtrlPtr() != nullptr) {
        return target.getOcdCtrlPtr()->isOcdActive(12293u);
    } else {
        return false;
    }
}

__attribute__((weak)) bool isAIPawnStateCheckHuruwaseArrow(uCharacter& target) {
    DDON_STUB("isAIPawnStateCheckHuruwaseArrow")
    return {};
}

bool isAIPawnStateCheckOcdOr(uCharacter& target, const cAIPawnOcdArray& ocdArray) {
    u32 i = 0;
    cpOcdCtrl* p_ocd_ctrl = target.getOcdCtrlPtr();
    if (target.getOcdCtrlPtr() != nullptr) {
        do {
            if (ocdArray.elems[i] != 0) {
                if (p_ocd_ctrl->isOcdActive(ocdArray.elems[i])) {
                    return true;
                }
            }
            i += 1u;
        } while (i <= 15u);
    }
    return false;
}

bool isAIPawnStateCheckOcdAnd(uCharacter& target, const cAIPawnOcdArray& ocdArray) {
    cpOcdCtrl* p_ocd_ctrl = target.getOcdCtrlPtr();
    bool b2_0;
    if (p_ocd_ctrl == nullptr) {
        b2_0 = false;
    } else {
        for (u32 i = 0;;) {
            if (ocdArray.elems[i] != 0) {
                if (!p_ocd_ctrl->isOcdActive(ocdArray.elems[i])) {
                    b2_0 = false;
                    return b2_0;
                }
            }
            if ((i + 1u) <= 15u) {
                i = i + 1u;
            } else {
                b2_0 = true;
                break;
            }
        }
    }
    return b2_0;
}

bool isAIPawnStateCheckOcdImmunity(uCharacter& target, const cAIPawnOcdArray& ocdArray) {
    cpOcdCtrl* p_ocd_ctrl = target.getOcdCtrlPtr();
    bool b2_0;
    if (p_ocd_ctrl == nullptr) {
        b2_0 = false;
    } else {
        for (u32 i = 0;;) {
            if (ocdArray.elems[i] != 0) {
                if (p_ocd_ctrl->isOcdApplyAble(ocdArray.elems[i])) {
                    b2_0 = false;
                    return b2_0;
                }
            }
            if ((i + 1u) <= 15u) {
                i = i + 1u;
            } else {
                b2_0 = true;
                break;
            }
        }
    }
    return b2_0;
}

bool isAIPawnActionCatchBegin(uCharacter& owner, s32 actNo) {
    return static_cast<unsigned int>(actNo - 71) <= 2;
}

bool isAIPawnActionCatchLoop(uCharacter& owner) {
    if (owner.getActMgrPtr() != nullptr) {
        return (owner.getActMgrPtr()->getActionNo() - 77u) <= 1u;
    } else {
        return false;
    }
}

bool isAIPawnActionCatch(uCharacter& owner, s32 actNo) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(actNo - 71) <= 7) {
        return static_cast<bool>((231u >> (static_cast<unsigned char>(actNo + 185) & 31)) & 1u);
    } else {
        return false;
    }
}

bool isAIPawnActionCatch(uCharacter& owner) {
    // Approximate from the ELF
    cpActionManager* p_act_mgr = owner.getActMgrPtr();
    if (p_act_mgr != nullptr) {
        u32 t0 = p_act_mgr->getActionNo();
        if ((t0 - 71u) <= 7u) {
            return static_cast<bool>((231u >> (static_cast<unsigned char>(t0 + 185u) & 31)) & 1u);
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool isAIPawnActionHang(uCharacter& owner) {
    if (owner.getActMgrPtr() != nullptr) {
        cAction* t0 = owner.getActMgrPtr()->getAction();
        if (t0 != nullptr) {
            const MtDTI& t1 = t0->getDTI();
            unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&cHumanActEnemyClimbBase::DTI) + 8);
            for (const MtDTI* v0_0 = &t1;;) {
                if (v0_1 == (*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 8))) {
                    return true;
                } else {
                    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32)) != 0) {
                        v0_0 = reinterpret_cast<const MtDTI*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32));
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool isAIPawnOrder(const cAIPawnOrderGroupArray& orderArray, const cAIPawnOrderFlag& orderFlag) {
    DDON_STUB("isAIPawnOrder")
    return {};
}

bool isAIPawnCatchEnableStatusEmStatus(uDDOModel& owner, uDDOModel& target, const cAIGrid* pDisableArea) {
    if ((target.mObjStatus & 0x40000ul) != 0) {
        return false;
    } else {
        cpCatchCtrl* p_catch = target.getCatchCtrlPtr();
        if (p_catch != nullptr) {
            nCatch::BEARDOWN_EFFECTIVE efc = p_catch->getBeardownEffective();
            if (static_cast<unsigned int>(efc) > 1) {
                return false;
            } else {
                if (p_catch->isCatch(static_cast<u8>(1))) {
                    if (pDisableArea != nullptr) {
                        const s32* p_val = pDisableArea->getGridValue(target.getWorldPos());
                        if (p_val != nullptr) {
                            if ((*p_val) > 300) {
                                return false;
                            }
                        }
                        return true;
                    } else {
                        return true;
                    }
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    }
}

__attribute__((weak)) bool isAIPawnCatchEnableStatusParty(uDDOModel& owner, uDDOModel& target, cAITargetInfoArray& partyList) {
    DDON_STUB("isAIPawnCatchEnableStatusParty")
    return {};
}

bool isAIPawnDamageAction(uDDOModel& owner) {
    return (owner.mObjStatus & 0x1000004ul) != 0;
}

__attribute__((weak)) bool isAIPawnJumpEnablePos(const MtVector3& ownerOfsPos, f32 angleY, f32 upLen, f32 dnLen, bool isdash) {
    DDON_STUB("isAIPawnJumpEnablePos")
    return {};
}

__attribute__((weak)) bool searchAIPawnPartyShl(MtTypedArray<uShlBase>& dst, u32 shlId, cAITargetInfoArray* pPartyArray) {
    DDON_STUB("searchAIPawnPartyShl")
    return {};
}

__attribute__((weak)) bool searchAIPawnTargetShl(MtTypedArray<uShlBase>& dst, u32 shlId, u32 unitParm) {
    DDON_STUB("searchAIPawnTargetShl")
    return {};
}

__attribute__((weak)) uShlBase* searchAIPawnShlNear(MtTypedArray<uShlBase>& src, const MtVector3& ownPos, f32 maxLen, const cPawnEnableArea* pArea, const MtVector3& areaPos, f32 angle) {
    DDON_STUB("searchAIPawnShlNear")
    return nullptr;
}

__attribute__((weak)) f32 getAIPawnHpRate(uCharacter& target) {
    DDON_STUB("getAIPawnHpRate")
    return {};
}

__attribute__((weak)) f32 getAIPawnWhiteHpRate(uCharacter& target) {
    DDON_STUB("getAIPawnWhiteHpRate")
    return {};
}

__attribute__((weak)) f32 getAIPawnStaminaRate(uCharacter& target) {
    DDON_STUB("getAIPawnStaminaRate")
    return {};
}

__attribute__((weak)) f32 getAIPawnForcegageRate(uCharacter& target) {
    DDON_STUB("getAIPawnForcegageRate")
    return {};
}

u32 getAIPawnActGroupFromUseArrow(uCharacter& owner) {
    uHuman* p_hm = static_cast<uHuman*>(&owner);
    if (p_hm->mpJob03 != nullptr) {
        if (p_hm->mpJob03->isActive()) {
            switch (p_hm->mpJob03->getArrowType(0u) - 1u) {
                case 0:
                {
                    return 11;
                }
                case 1:
                {
                    return 6;
                }
                case 2:
                {
                    return 13;
                }
                case 3:
                {
                    return 15;
                }
                case 4:
                {
                    return 12;
                }
                default:
                {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 getAIPawnActGroupFromEquipArrow(uCharacter& owner, u32 equip) {
    switch (cpJob03::convArrowTypeFromId(cContextInterface::getContextEquip(reinterpret_cast<cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104))).getEquip(static_cast<unsigned char>((equip == 2) ? 18 : 17), static_cast<u8>(0), true)) - 1u) {
        case 0:
        {
            return 11;
        }
        case 1:
        {
            return 6;
        }
        case 2:
        {
            return 13;
        }
        case 3:
        {
            return 15;
        }
        case 4:
        {
            return 12;
        }
        default:
        {
            return 0;
        }
    }
}

__attribute__((weak)) bool checkAIPawnHpRate(uCharacter& target, f32 minVal, f32 maxVal) {
    DDON_STUB("checkAIPawnHpRate")
    return {};
}

__attribute__((weak)) bool checkAIPawnWhiteHpRate(uCharacter& target, f32 minVal, f32 maxVal) {
    DDON_STUB("checkAIPawnWhiteHpRate")
    return {};
}

__attribute__((weak)) bool checkAIPawnStaminaRate(uCharacter& target, f32 minVal, f32 maxVal) {
    DDON_STUB("checkAIPawnStaminaRate")
    return {};
}

__attribute__((weak)) bool isAIPawnTalkSituationFindPartyCharTarget(uCharacter& owner, uCharacter& target) {
    DDON_STUB("isAIPawnTalkSituationFindPartyCharTarget")
    return {};
}

void onAIPawnTalkSituationFindPartyChar(uCharacter& owner, uCharacter& target) {
    s32 char_id = cContextInterface::getPlCharacterId(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 8104)));
    if (char_id != 0) {
        for (unsigned int i0_3 = 0; i0_3 <= 7u; i0_3 += 1u) {
            if (cContextInterface::getPawnTalkCharId(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)), i0_3) == 0) {
                cContextInterface::setPawnTalkCharId(reinterpret_cast<cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)), i0_3, static_cast<u32>(char_id));
                return;
            }
        }
    }
}

u32 getAIPawnCustomSkillLv(uDDOModel& owner, u32 skillId) {
    if (owner.mIsHuman) {
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 13376);
        if (t0 != 0) {
            if (static_cast<int>(skillId) <= 20) {
                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                    return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(skillId))) * 4)) + 2376);
                }
            }
        }
        return 0;
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 getAIPawnJob05GuardChargeStack(uDDOModel& owner) {
    DDON_STUB("getAIPawnJob05GuardChargeStack")
    return {};
}

__attribute__((weak)) f32 getAIPawnJob05GuardCharge(uDDOModel& owner) {
    DDON_STUB("getAIPawnJob05GuardCharge")
    return {};
}

__attribute__((weak)) bool isAIPawnTouchRecoverTarget(uDDOModel& owner) {
    DDON_STUB("isAIPawnTouchRecoverTarget")
    return {};
}

bool isAIPawnTouchCatapult(uDDOModel& owner) {
    if (owner.isMaster()) {
        if (owner.mIsPlayer) {
            if (owner.getActMgrPtr() != nullptr) {
                return owner.getActMgrPtr()->getActionNo() == 195;
            }
        }
    }
    return false;
}

bool isAIPawnTouchOM(uDDOModel& owner) {
    if (owner.mIsOmModel) {
        u32 check_unit_uid = owner.getUnitParam();
        cOmControl* pctrl = sOmManager::getInstance()->getOmCtrl(check_unit_uid);
        if (pctrl != nullptr) {
            if (pctrl->mpOmParam != nullptr) {
                if (!pctrl->mLot.mbPRT && (pctrl->mLot.mAreaMasterNo == 0)) {
                    if (((pctrl->mpOmParam->mUseComponent & 2u) != 0) && (pctrl->mLot.mKeyNo == 0)) {
                        return true;
                    }
                    return static_cast<bool>((pctrl->mpOmParam->mUseComponent & 64u) >> 6);
                }
            }
        }
        return false;
    } else {
        return false;
    }
}

bool isAIPawnAnimal(uDDOModel& target) {
    // Approximate from the ELF
    if (target.mIsEnemy) {
        uEnemy* p_em = static_cast<uEnemy*>(&target);
        u32 em_cl_type = nEnemy::emBaseInfoTbl[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&target) + 10008)].classType;
        bool t0 = nEnemy::isEnemyGroup(nEnemy::EM_GRP_SLIME, static_cast<nEnemy::ENEMY_ID>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&target) + 10008)));
        return ((em_cl_type == 12) || ((static_cast<unsigned int>(nEnemy::emBaseInfoTbl[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&target) + 10008)].classType) & 0xFFFFFFFEu) == 8)) && !t0;
    } else {
        return false;
    }
}

bool isAIPawnAnimalEnemy(uDDOModel& target, uDDOModel& master, uDDOModel& owner) {
    // Approximate from the ELF
    if (target.mIsEnemy) {
        const nEnemy::EM_CLASS_TYPE t0 = nEnemy::emBaseInfoTbl[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&target) + 10008)].classType;
        bool t1 = nEnemy::isEnemyGroup(nEnemy::EM_GRP_SLIME, static_cast<nEnemy::ENEMY_ID>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&target) + 10008)));
        if ((t0 == nEnemy::EM_CLASS_WEAK_AGGRESSIVE) || ((static_cast<unsigned int>(nEnemy::emBaseInfoTbl[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&target) + 10008)].classType) & 0xFFFFFFFEu) == 8)) {
            if (!t1) {
                u32 em_cl_type = nEnemy::emBaseInfoTbl[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&target) + 10008)].classType;
                if (em_cl_type == 8) {
                    return false;
                } else {
                    if (em_cl_type == 12) {
                        f32 target_range = sAIPawnSys::getInstance()->getPawnPrmF32("ANIMAL_PROT_R", 500.0f);
                        if (!nDDOMath::isInSide(master.getWorldPos(), target.getWorldPos(), target_range, -1.0f)) {
                            return nDDOMath::isInSide(owner.getWorldPos(), target.getWorldPos(), target_range, -1.0f);
                        } else {
                            return true;
                        }
                    } else {
                        uEnemy* p_em = static_cast<uEnemy*>(&target);
                        u32 t3 = p_em->getThinkMode();
                        return t3 == 1;
                    }
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool isAIPawnOnCircleFromActNo(uCharacter& target, s32 actNo) {
    DDON_STUB("isAIPawnOnCircleFromActNo")
    return {};
}

bool isAIPawnOnActiveFieldAttack(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        cpJob04* p_job04 = p_hm->mpJob04;
        if (p_job04 != nullptr) {
            if (p_job04->isActive()) {
                if (!p_job04->checkFeildBitFlg(1u)) {
                    return p_job04->checkShiftBitFlg(1u);
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool isAIPawnOnActiveFieldDefence(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        cpJob04* p_job04 = p_hm->mpJob04;
        if (p_job04 != nullptr) {
            if (p_job04->isActive()) {
                if (!p_job04->checkFeildBitFlg(2u)) {
                    return p_job04->checkShiftBitFlg(2u);
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool isAIPawnOnActiveSoul(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        if (p_hm->mpJob04 != nullptr) {
            if (p_hm->mpJob04->isActive()) {
                return p_hm->mpJob04->checkFeildBitFlg(8u);
            }
        }
    }
    return false;
}

bool isAIPawnOnActiveFieldSorace(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        cpJob04* p_job04 = p_hm->mpJob04;
        if (p_job04 != nullptr) {
            if (p_job04->isActive()) {
                if (!p_job04->checkFeildBitFlg(64u)) {
                    return p_job04->checkShiftBitFlg(64u);
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool isAIPawnOnActiveBlastOption(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        if (p_hm->mpJob04 != nullptr) {
            if (p_hm->mpJob04->isActive()) {
                return p_hm->mpJob04->checkFeildBitFlg(128u);
            }
        }
    }
    return false;
}

__attribute__((weak)) bool isAIPawnOnActiveCircle(uCharacter& target) {
    DDON_STUB("isAIPawnOnActiveCircle")
    return {};
}

bool isAIPawnOnActiveCircleShift(uCharacter& target) {
    // Approximate from the ELF
    if (target.getActMgrPtr() != nullptr) {
        u32 t0 = target.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 8104)));
        return (t1 == 4) && ((t0 - 8213u) <= 1u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 8104)));
        return false;
    }
}

__attribute__((weak)) bool isAIPawnOnActiveField(uCharacter& target) {
    DDON_STUB("isAIPawnOnActiveField")
    return {};
}

__attribute__((weak)) bool isAIPawnOnActiveSpot(uCharacter& target) {
    DDON_STUB("isAIPawnOnActiveSpot")
    return {};
}

bool isAIPawnOnActiveSpotHeal(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        if (p_hm->mpJob04 != nullptr) {
            if (p_hm->mpJob04->isActive()) {
                return p_hm->mpJob04->getIsHealSpot();
            }
        }
    }
    return false;
}

bool isAIPawnOnActiveSpotEnergy(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        if (p_hm->mpJob04 != nullptr) {
            if (p_hm->mpJob04->isActive()) {
                return p_hm->mpJob04->isEnergySpot();
            }
        }
    }
    return false;
}

__attribute__((weak)) bool isAIPawnOnActiveLight(uCharacter& target) {
    DDON_STUB("isAIPawnOnActiveLight")
    return {};
}

__attribute__((weak)) bool isAIPawnOnActiveLightElement(uCharacter& target, s32 actNo) {
    DDON_STUB("isAIPawnOnActiveLightElement")
    return {};
}

__attribute__((weak)) bool isAIPawnOnActiveAnchor(uCharacter& target) {
    DDON_STUB("isAIPawnOnActiveAnchor")
    return {};
}

nDDOGame::ELEMENT_TYPE getAIPawnJob05Element(uCharacter& owner) {
    if (owner.uDDOModel::mIsHuman) {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8824)) != 0) {
            uHuman* p_hm = static_cast<uHuman*>(&owner);
            if (p_hm->mpJob05 != nullptr) {
                if (p_hm->mpJob05->isActive()) {
                    return p_hm->mpJob05->getElementType();
                }
            }
        }
    }
    return nDDOGame::ELEMENT_TYPE_INIT;
}

u32 getAIPawnJob05ElementClimbOcdBad(uCharacter& owner) {
    if (owner.uDDOModel::mIsHuman) {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8824)) != 0) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 12120)) != 0) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 12120)) + 24)) != 0) {
                    switch ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 12120)) + 88)) - 2u) {
                        case 0:
                        {
                            return 4108;
                        }
                        case 1:
                        {
                            return 4109;
                        }
                        case 2:
                        {
                            return 4110;
                        }
                        case 3:
                        {
                            return 4111;
                        }
                        case 4:
                        {
                            return 4112;
                        }
                        default:
                        {
                            return 0;
                        }
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

bool isAIPawnActionEva(uCharacter& owner) {
    if (owner.getActMgrPtr() != nullptr) {
        return (owner.getActMgrPtr()->getActionNo() - 8195u) <= 5u;
    } else {
        return false;
    }
}

bool isAIPawnActionCatapult(uCharacter& owner) {
    if (owner.getActMgrPtr() != nullptr) {
        return owner.getActMgrPtr()->getActionNo() == 195;
    } else {
        return false;
    }
}

bool isAIPawnActionFieldAttack(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return (t1 == 4) && ((t0 - 4096u) <= 2u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

bool isAIPawnActionFieldDefence(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return (t1 == 4) && ((t0 - 4101u) <= 2u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

bool isAIPawnActionFieldSorace(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return (t1 == 4) && ((t0 - 4143u) <= 2u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

__attribute__((weak)) bool isAIPawnActionGuard(uCharacter& owner) {
    DDON_STUB("isAIPawnActionGuard")
    return {};
}

__attribute__((weak)) bool isAIPawnActionGuardReaction(uCharacter& owner) {
    DDON_STUB("isAIPawnActionGuardReaction")
    return {};
}

bool isAIPawnActionGuardCancelTime(uCharacter& owner) {
    if (owner.getActMgrPtr() != nullptr) {
        owner.getActMgrPtr()->getActionNo();
    }
    if (cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104))) == 5) {
        if (owner.uDDOModel::mIsHuman) {
            uHuman* p_hm = static_cast<uHuman*>(&owner);
            if (p_hm->mpJob05 != nullptr) {
                if (p_hm->mpJob05->isActive()) {
                    return p_hm->mpJob05->getTransActTimer() > 0.0f;
                }
            }
        }
    }
    return false;
}

bool isAIPawnActionWire(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return (t1 == 2) && ((t0 - 8207u) <= 12u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

bool isAIPawnActionHikiyose(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return ((t0 & 0xFFFFFFFEu) == 4104) && (t1 == 2);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

bool isAIPawnActionJob01ChargeAttack(uCharacter& target) {
    // Approximate from the ELF
    if (target.getActMgrPtr() != nullptr) {
        u32 t0 = target.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 8104)));
        return (t1 == 1) && ((t0 - 8197u) <= 1u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 8104)));
        return false;
    }
}

__attribute__((weak)) u32 convAIPawnElementGroupFlagToEnum(const cAIPawnActionGroupFlag& flag) {
    DDON_STUB("convAIPawnElementGroupFlagToEnum")
    return {};
}

__attribute__((weak)) u32 convAIPawnElementTypeToActGroup(nDDOGame::ELEMENT_TYPE type) {
    DDON_STUB("convAIPawnElementTypeToActGroup")
    return {};
}

bool isAIPawnSituationMasterDead(uCharacter& master) {
    return cContextInterface::isInjured(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&master) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&master) + 8112)));
}

__attribute__((weak)) bool isAIDeadCharacter(uDDOModel& target) {
    DDON_STUB("isAIDeadCharacter")
    return {};
}

__attribute__((weak)) bool isAIPawnNoFollowOcd(uDDOModel& target) {
    DDON_STUB("isAIPawnNoFollowOcd")
    return {};
}

__attribute__((weak)) bool isAIPawnTargetNearActiveCorePoint(cGeneralPoint* pTarget) {
    DDON_STUB("isAIPawnTargetNearActiveCorePoint")
    return {};
}

void recoverAIPawnNoFollowOcd(uDDOModel& target) {
    cpOcdCtrl* p_ocd_ctrl = target.getOcdCtrlPtr();
    if (p_ocd_ctrl == nullptr) {
        return;
    }
    if (p_ocd_ctrl->isOcdActive(4099u)) {
        p_ocd_ctrl->reqOcdCure(4099u);
    }
    if (p_ocd_ctrl->isOcdActive(4100u)) {
        p_ocd_ctrl->reqOcdCure(4100u);
    }
    if (p_ocd_ctrl->isOcdActive(4108u)) {
        p_ocd_ctrl->reqOcdCure(4108u);
    }
    if (!p_ocd_ctrl->isOcdActive(4109u)) {
        return;
    }
    p_ocd_ctrl->reqOcdCure(4109u);
}

__attribute__((weak)) void recoverAIPawnNoFollowOcd(const cContextInstance& context) {
    DDON_STUB("recoverAIPawnNoFollowOcd")
    /* stub */
}

__attribute__((weak)) bool isAICircleSaintShiftUse(cAITargetInfoArray* pParty, cAITargetInfoArray* pEnemy) {
    DDON_STUB("isAICircleSaintShiftUse")
    return {};
}

__attribute__((weak)) bool isAIPawnDoCustomCancelAct(uCharacter& owner) {
    DDON_STUB("isAIPawnDoCustomCancelAct")
    return {};
}

__attribute__((weak)) bool setTargetEnemyWeakGroupFlg(cAITargetInfoArray& target_array, cAIPawnActionGroupFlag& flg) {
    DDON_STUB("setTargetEnemyWeakGroupFlg")
    return {};
}

__attribute__((weak)) bool isAttackChanceToTargetEnemy(const cPrioThkIO& io) {
    DDON_STUB("isAttackChanceToTargetEnemy")
    return {};
}

bool isTargetEnemyAttackChance(const uDDOModel& target) {
    if ((target.mObjStatus & 0x40000ul) == 0) {
        cpOcdCtrl* pOcdCtrl = target.getOcdCtrlPtr();
        if (pOcdCtrl != nullptr) {
            if (!pOcdCtrl->isOcdActive(4109u)) {
                if (!pOcdCtrl->isOcdActive(4100u)) {
                    if (!pOcdCtrl->isOcdActive(4106u)) {
                        if (!pOcdCtrl->isOcdActive(4107u)) {
                            if ((target.mObjStatus & 0x80000000ul) == 0) {
                                return static_cast<bool>((target.mObjStatus & 0x20000ul) >> 17);
                            }
                        }
                    }
                }
            }
        } else {
            if ((target.mObjStatus & 0x80000000ul) == 0) {
                return static_cast<bool>((target.mObjStatus & 0x20000ul) >> 17);
            }
        }
        return true;
    } else {
        return true;
    }
}

bool isCurrentStageLobby() {
    aStage* p_stage = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentStage();
    if (p_stage != nullptr) {
        return p_stage->isLobby();
    } else {
        return false;
    }
}

__attribute__((weak)) bool isHaveClimbAttackAction(uDDOModel& owner) {
    DDON_STUB("isHaveClimbAttackAction")
    return {};
}

__attribute__((weak)) bool isAIPawnStateCheckHealArrow(uCharacter& target) {
    DDON_STUB("isAIPawnStateCheckHealArrow")
    return {};
}

__attribute__((weak)) bool isAIPawnStateCheckCureArrow(uCharacter& target) {
    DDON_STUB("isAIPawnStateCheckCureArrow")
    return {};
}

__attribute__((weak)) bool isAIPawnStateCheckCureArrowMe(uCharacter& target) {
    DDON_STUB("isAIPawnStateCheckCureArrowMe")
    return {};
}

bool isAIPawnActionIronField(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return (t1 == 4) && ((t0 - 4128u) <= 2u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

u32 getAIPawnJob05ElementLightOcdBad(uCharacter& owner) {
    if (owner.uDDOModel::mIsHuman) {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8824)) != 0) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 12120)) != 0) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 12120)) + 24)) != 0) {
                    switch ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 12120)) + 88)) - 2u) {
                        case 0:
                        {
                            return 4113;
                        }
                        case 1:
                        {
                            return 4114;
                        }
                        case 2:
                        {
                            return 4115;
                        }
                        case 3:
                        {
                            return 4116;
                        }
                        case 4:
                        {
                            return 4117;
                        }
                        default:
                        {
                            return 0;
                        }
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) bool isAIPawnStateCheckNearJob08CSShlConst(const cGeneralPoint* pGp) {
    DDON_STUB("isAIPawnStateCheckNearJob08CSShlConst")
    return {};
}

bool isAIPawnActionHandOfGod(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return (t1 == 5) && ((t0 - 4137u) <= 2u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

bool isAIPawnActionQuickCharge(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return (t1 == 4) && ((t0 - 4139u) <= 2u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

__attribute__((weak)) bool isAIPawnTargetOnActiveAlchemyPile(uCharacter& target, uCharacter& owner) {
    DDON_STUB("isAIPawnTargetOnActiveAlchemyPile")
    return {};
}

__attribute__((weak)) bool isAIPawnTargetShlNearly(uCharacter& target, const u32 shl_id, const f32 distance_sq) {
    DDON_STUB("isAIPawnTargetShlNearly")
    return {};
}

__attribute__((weak)) bool isAIPawnHaveShlCreateBySelf(uCharacter& owner, const u32 shl_id) {
    DDON_STUB("isAIPawnHaveShlCreateBySelf")
    return {};
}

__attribute__((weak)) bool isAIPawnOrderAttrGroupFlg(const cPrioThkIO& io, const cAIPawnActionGroupFlag& flg) {
    DDON_STUB("isAIPawnOrderAttrGroupFlg")
    return {};
}

u32 getAIPawnActGroupFromUseMedal(uCharacter& owner) {
    if (owner.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        if (p_hm->mpJob09 != nullptr) {
            if (p_hm->mpJob09->isActive()) {
                switch (p_hm->mpJob09->getCurrentMedalId(p_hm->mpJob09->getMedalIndex()) - 10155u) {
                    case 0:
                    {
                        return 15;
                    }
                    case 1:
                    {
                        return 6;
                    }
                    case 2:
                    {
                        return 7;
                    }
                    case 3:
                    {
                        return 8;
                    }
                    case 4:
                    {
                        return 9;
                    }
                    case 5:
                    {
                        return 10;
                    }
                    case 6:
                    {
                        return 11;
                    }
                    case 7:
                    {
                        return 13;
                    }
                    case 8:
                    {
                        return 14;
                    }
                    case 9:
                    {
                        return 17;
                    }
                    case 10:
                    {
                        return 18;
                    }
                    default:
                    {
                        return 0;
                    }
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 getAIPawnActGroupFromEquipMedal(uCharacter& owner, u32 equip) {
    switch (static_cast<unsigned int>(cContextInterface::getContextEquip(reinterpret_cast<cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104))).getEquip(static_cast<unsigned char>((equip == 2) ? 18 : 17), static_cast<u8>(0), true) - 10155)) {
        case 0:
        {
            return 15;
        }
        case 1:
        {
            return 6;
        }
        case 2:
        {
            return 7;
        }
        case 3:
        {
            return 8;
        }
        case 4:
        {
            return 9;
        }
        case 5:
        {
            return 10;
        }
        case 6:
        {
            return 11;
        }
        case 7:
        {
            return 13;
        }
        case 8:
        {
            return 14;
        }
        case 9:
        {
            return 17;
        }
        case 10:
        {
            return 18;
        }
        default:
        {
            return 0;
        }
    }
}

bool isAIPawnEnableChantBackStep(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        if (p_hm->mpJob06 != nullptr) {
            if (p_hm->mpJob06->isActive()) {
                return p_hm->mpJob06->isCanChantBackStep();
            }
        }
    }
    return false;
}

bool isClimbEnemyYoroke(cPrioThkIO& io, uCharacter& owner) {
    if (owner.getActMgrPtr() != nullptr) {
        cAction* t0 = owner.getActMgrPtr()->getAction();
        if (t0 != nullptr) {
            const MtDTI& t1 = t0->getDTI();
            unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&cHumanActEnemyClimbBase::DTI) + 8);
            for (const MtDTI* v0_0 = &t1;;) {
                if (v0_1 == (*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 8))) {
                    if (owner.uDDOModel::mIsHuman) {
                        uDDOModel* t2 = static_cast<uHuman*>(&owner)->getClimbEnemy();
                        if (t2 != nullptr) {
                            if (t2->mIsEnemy) {
                                if (static_cast<uEnemy*>(t2)->isStatusRage()) {
                                    if ((((t2->mObjStatus >> 8) & 2ul) != 0) && ((t2->mObjStatusOld & 512ul) == 0)) {
                                        return true;
                                    }
                                    if ((t2->mObjStatus & 0x20000ul) != 0) {
                                        if ((t2->mObjStatusOld & 0x20000ul) == 0) {
                                            return true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    break;
                } else {
                    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32)) != 0) {
                        v0_0 = reinterpret_cast<const MtDTI*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32));
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return false;
}

bool isAIPawnActionLightingAnchorChain(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return ((t0 & 0xFFFFFFFEu) == 4162) && (t1 == 6);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

__attribute__((weak)) bool searchAIPawnLightingAnchor(MtTypedArray<uShlBase>& dst, uCharacter& owner) {
    DDON_STUB("searchAIPawnLightingAnchor")
    return {};
}

bool isAIPawnTargetLightingAnchorRange(const MtVector3& shl_pos, const MtVector3& target_pos, const f32 target_radius, const MtVector3& owner_pos, const bool is_adv) {
    // Approximate from the ELF
    if (!is_adv) {
        if (!nDDOMath::isInSide(target_pos, shl_pos, 120.0f + target_radius, -1.0f)) {
            const f32 t0 = target_pos.x;
            const f32 t1 = target_pos.y;
            const f32 t2 = owner_pos.x;
            const f32 t3 = owner_pos.y;
            const f32 t4 = target_pos.z;
            const f32 t5 = owner_pos.z;
            f32 angle = acosf(((((t0 - t2) * (1.0f / __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) * ((shl_pos.x - t2) * (1.0f / __builtin_sqrtf((((shl_pos.x - t2) * (shl_pos.x - t2)) + ((shl_pos.y - t3) * (shl_pos.y - t3))) + ((shl_pos.z - t5) * (shl_pos.z - t5)))))) + (((t1 - t3) * (1.0f / __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) * ((shl_pos.y - t3) * (1.0f / __builtin_sqrtf((((shl_pos.x - t2) * (shl_pos.x - t2)) + ((shl_pos.y - t3) * (shl_pos.y - t3))) + ((shl_pos.z - t5) * (shl_pos.z - t5))))))) + (((t4 - t5) * (1.0f / __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) * ((shl_pos.z - t5) * (1.0f / __builtin_sqrtf((((shl_pos.x - t2) * (shl_pos.x - t2)) + ((shl_pos.y - t3) * (shl_pos.y - t3))) + ((shl_pos.z - t5) * (shl_pos.z - t5)))))));
            if (angle >= 1.308997f) {
                return false;
            } else {
                float t6 = _FSin(angle, 0u, 0);
                if ((t6 * __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5)))) > (80.0f + target_radius)) {
                    return false;
                } else {
                    float t8 = _FSin(angle, 1u, 0);
                    return !(0.0f > (t8 * __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) && !(((t8 * __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5)))) * (t8 * __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) > ((((shl_pos.x - owner_pos.x) * (shl_pos.x - owner_pos.x)) + ((shl_pos.y - owner_pos.y) * (shl_pos.y - owner_pos.y))) + ((shl_pos.z - owner_pos.z) * (shl_pos.z - owner_pos.z))));
                }
            }
        } else {
            return true;
        }
    } else {
        if (!nDDOMath::isInSide(target_pos, shl_pos, 240.0f + target_radius, -1.0f)) {
            const f32 t0 = target_pos.x;
            const f32 t1 = target_pos.y;
            const f32 t2 = owner_pos.x;
            const f32 t3 = owner_pos.y;
            const f32 t4 = target_pos.z;
            const f32 t5 = owner_pos.z;
            f32 angle = acosf(((((t0 - t2) * (1.0f / __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) * ((shl_pos.x - t2) * (1.0f / __builtin_sqrtf((((shl_pos.x - t2) * (shl_pos.x - t2)) + ((shl_pos.y - t3) * (shl_pos.y - t3))) + ((shl_pos.z - t5) * (shl_pos.z - t5)))))) + (((t1 - t3) * (1.0f / __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) * ((shl_pos.y - t3) * (1.0f / __builtin_sqrtf((((shl_pos.x - t2) * (shl_pos.x - t2)) + ((shl_pos.y - t3) * (shl_pos.y - t3))) + ((shl_pos.z - t5) * (shl_pos.z - t5))))))) + (((t4 - t5) * (1.0f / __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) * ((shl_pos.z - t5) * (1.0f / __builtin_sqrtf((((shl_pos.x - t2) * (shl_pos.x - t2)) + ((shl_pos.y - t3) * (shl_pos.y - t3))) + ((shl_pos.z - t5) * (shl_pos.z - t5)))))));
            if (angle >= 1.308997f) {
                return false;
            } else {
                float t6 = _FSin(angle, 0u, 0);
                if ((t6 * __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5)))) > (80.0f + target_radius)) {
                    return false;
                } else {
                    float t8 = _FSin(angle, 1u, 0);
                    return !(0.0f > (t8 * __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) && !(((t8 * __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5)))) * (t8 * __builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))))) > ((((shl_pos.x - owner_pos.x) * (shl_pos.x - owner_pos.x)) + ((shl_pos.y - owner_pos.y) * (shl_pos.y - owner_pos.y))) + ((shl_pos.z - owner_pos.z) * (shl_pos.z - owner_pos.z))));
                }
            }
        } else {
            return true;
        }
    }
}

bool isAIPawnActionIceSpear(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return ((t0 & 0xFFFFFFFEu) == 4150) && (t1 == 6);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

__attribute__((weak)) bool searchAIPawnIceSpear(MtTypedArray<uShlBase>& dst, uCharacter& owner) {
    DDON_STUB("searchAIPawnIceSpear")
    return {};
}

__attribute__((weak)) bool getTargetGoldBurstPos(MtVector3& tar_pos, cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("getTargetGoldBurstPos")
    return {};
}

__attribute__((weak)) bool isAIPawnTargetCanYusaburi(uEnemy& enemy) {
    DDON_STUB("isAIPawnTargetCanYusaburi")
    return {};
}

bool isAIPawnTargetCanErosionRescue(uCharacter& owner) {
    if (owner.uDDOModel::mIsHuman && !owner.uDDOModel::mIsHumanEnemy) {
        if (owner.getActMgrPtr() != nullptr) {
            u32 act_no = owner.getActMgrPtr()->getActionNo();
            if (!static_cast<uHuman*>(&owner)->isFootWork()) {
                if (act_no != 3) {
                    if (act_no != 392) {
                        return false;
                    }
                }
            }
            return true;
        }
    }
    return false;
}

bool isArrowSetCustomSkill(cPawnActInterIO& param, uCharacter& owner) {
    bool b2_0;
    if (owner.getActMgrPtr() != nullptr) {
        cAction* p_act = owner.getActMgrPtr()->getAction();
        if (p_act != nullptr) {
            const MtDTI& t0 = p_act->getDTI();
            unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&cPlActWpnBow::DTI) + 8);
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != (*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 8))) {
                    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32)) != 0) {
                        v0_0 = reinterpret_cast<const MtDTI*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0) + 32));
                    } else {
                        break;
                    }
                } else {
                    b2_0 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p_act) + 408)) <= 3u;
                    return b2_0;
                }
            }
            b2_0 = false;
        } else {
            b2_0 = false;
        }
    } else {
        b2_0 = false;
    }
    return b2_0;
}

__attribute__((weak)) bool isDoActReceiveErosionRescue(cAITargetInfoArray* pParty, uDDOModel& owner, u32 level) {
    DDON_STUB("isDoActReceiveErosionRescue")
    return {};
}

__attribute__((weak)) bool isReceiveErosionHighPrio(cAITargetInfoArray* pParty, uDDOModel& owner, u32 level) {
    DDON_STUB("isReceiveErosionHighPrio")
    return {};
}

bool isSameBadStatus(uDDOModel& mod1, uDDOModel& mod2, nObjCondition::OCD_BAD_TYPE type) {
    if (mod1.getOcdCtrlPtr()->isOcdActive(static_cast<u32>(type)) && mod2.getOcdCtrlPtr()->isOcdActive(static_cast<u32>(type))) {
        return true;
    }
    return false;
}

__attribute__((weak)) bool isAIPawnEnableReqBoost(uDDOModel& target) {
    DDON_STUB("isAIPawnEnableReqBoost")
    return {};
}

bool isAIPawnSupBoosting(uDDOModel& target) {
    if (target.mIsHuman) {
        uHuman* p_hu = static_cast<uHuman*>(&target);
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) != 0) {
            if (((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) + 40)) == 10) && (p_hu->mpJob10->getBoostMode() == 2)) {
                return true;
            }
        }
    }
    return false;
}

bool isAIPawnAtBoosting(uDDOModel& target) {
    if (target.mIsHuman) {
        uHuman* p_hu = static_cast<uHuman*>(&target);
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) != 0) {
            if (((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) + 40)) == 10) && (p_hu->mpJob10->getBoostMode() == 1)) {
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) bool isAIPawnOnActiveNormalSupport(uCharacter& target) {
    DDON_STUB("isAIPawnOnActiveNormalSupport")
    return {};
}

__attribute__((weak)) bool isAIPawnOnActiveNormalSupportBoost(uCharacter& target) {
    DDON_STUB("isAIPawnOnActiveNormalSupportBoost")
    return {};
}

bool isAIPawnSpiritBarrierCharged(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hu = static_cast<uHuman*>(&target);
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) != 0) {
            if (((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) + 40)) == 10) && !p_hu->mpJob10->isSpritBarrierCharged()) {
                return false;
            }
        }
        return true;
    } else {
        return false;
    }
}

bool isAIPawnSpiritBarrierDisped(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hu = static_cast<uHuman*>(&target);
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) != 0) {
            if (((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) + 40)) == 10) && !p_hu->mpJob10->isSpritBarrier()) {
                return false;
            }
        }
        return true;
    } else {
        return false;
    }
}

bool isAIPawnEnablImpactForce(uCharacter& target) {
    if (target.uDDOModel::mIsHuman) {
        uHuman* p_hu = static_cast<uHuman*>(&target);
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) != 0) {
            if (((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&target) + 13376)) + 40)) == 10) && p_hu->mpJob10->isExistImpactForce()) {
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) bool isAIPawnNearEnemy(uCharacter& target, cPawnActInterIO& param, f32 range) {
    DDON_STUB("isAIPawnNearEnemy")
    return {};
}

bool isAIPawnActionAreaSupport(uCharacter& owner) {
    // Approximate from the ELF
    if (owner.getActMgrPtr() != nullptr) {
        u32 t0 = owner.getActMgrPtr()->getActionNo();
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return (t1 == 10) && ((t0 - 4126u) <= 2u);
    } else {
        u8 t1 = cContextInterface::getJob(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 8104)));
        return false;
    }
}

__attribute__((weak)) bool isAIPawnStateCheckJob10CS07(uCharacter& target) {
    DDON_STUB("isAIPawnStateCheckJob10CS07")
    return {};
}

__attribute__((weak)) bool isAIPawnTargetFollowMoveShlConst(uCharacter& target, const u32 shl_id) {
    DDON_STUB("isAIPawnTargetFollowMoveShlConst")
    return {};
}

bool isAIPawnInBadStatusZone(uHuman& target) {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&target) + 13736)) & 2) >> 1);
}

__attribute__((weak)) bool isAIPawnIsInTarasukuSBCArea(uDDOModel& owner, f32 distance) {
    DDON_STUB("isAIPawnIsInTarasukuSBCArea")
    return {};
}

bool isAIPawnTargetTarasukuSBCOn(uDDOModel& target) {
    if (!target.isKindOf(uEm015720::DTI)) {
        return false;
    } else {
        return static_cast<uEm015720*>(&target)->isSbcOn();
    }
}

__attribute__((weak)) bool convertAIPawnActGroupToOcd(const cAIPawnActionGroupFlag& actGroup, cAIPawnOcdArray& ocdArray) {
    DDON_STUB("convertAIPawnActGroupToOcd")
    return {};
}

__attribute__((weak)) bool convertAIPawnActGroupOCDToOcd(const cAIPawnActionGroupFlag& actGroup, cAIPawnOcdArray& ocdArray) {
    DDON_STUB("convertAIPawnActGroupOCDToOcd")
    return {};
}

__attribute__((weak)) s32 calcOcdPriority(uCharacter& target, const cAIPawnOcdArray& ocdArray) {
    DDON_STUB("calcOcdPriority")
    return {};
}

__attribute__((weak)) bool isEndPawnTalkWithPl(uDDOModel& pawn, uDDOModel& player) {
    DDON_STUB("isEndPawnTalkWithPl")
    return {};
}

void requestPawnTalkWithPl(uDDOModel& pawn, uDDOModel& player) {
    if (!pawn.mIsHuman) {
        return;
    }
    u32 t0 = pawn.getActMgrPtr()->getActionNo();
    if ((t0 - 3u) > 1u) {
        if (!static_cast<uHuman*>(&pawn)->isFootWork()) {
            if ((t0 - 242u) > 130u) {
                if (t0 == 382) {
                    if (pawn.mIsPawn) {
                        if (player.mIsHuman) {
                            static_cast<uHuman*>(&pawn)->setPawnTalkTouch(&player);
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(player.getActionRequestPtr()) + 104) = 0;
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(player.getActionRequestPtr()) + 136) = 0;
                            static_cast<uHuman*>(&player)->cancelAutoRun();
                            static_cast<uPawn*>(&pawn)->requestTalkVoice();
                        }
                    }
                }
            } else {
                if (pawn.mIsPawn) {
                    if (player.mIsHuman) {
                        static_cast<uHuman*>(&pawn)->setPawnTalkTouch(&player);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(player.getActionRequestPtr()) + 104) = 0;
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(player.getActionRequestPtr()) + 136) = 0;
                        static_cast<uHuman*>(&player)->cancelAutoRun();
                        static_cast<uPawn*>(&pawn)->requestTalkVoice();
                    }
                }
            }
        } else {
            if (pawn.mIsPawn) {
                if (player.mIsHuman) {
                    static_cast<uHuman*>(&pawn)->setPawnTalkTouch(&player);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(player.getActionRequestPtr()) + 104) = 0;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(player.getActionRequestPtr()) + 136) = 0;
                    static_cast<uHuman*>(&player)->cancelAutoRun();
                    static_cast<uPawn*>(&pawn)->requestTalkVoice();
                }
            }
        }
    } else {
        if (pawn.mIsPawn) {
            if (player.mIsHuman) {
                static_cast<uHuman*>(&pawn)->setPawnTalkTouch(&player);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(player.getActionRequestPtr()) + 104) = 0;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(player.getActionRequestPtr()) + 136) = 0;
                static_cast<uHuman*>(&player)->cancelAutoRun();
                static_cast<uPawn*>(&pawn)->requestTalkVoice();
            }
        }
    }
}

void endPawnTalkWithPl(uDDOModel& pawn, uDDOModel& player) {
    sTalkManager::getInstance()->forceInterrupt();
    if (!pawn.mIsHuman) {
        return;
    }
    if (!player.mIsHuman) {
        return;
    }
    pawn.uDDOModel::requestReleaseTouch(&player, nDDOModel::TOUCH_RELEASE_NONE);
    if (pawn.getActMgrPtr() == nullptr) {
        return;
    }
    if (pawn.getActMgrPtr()->getActionNo() != 382) {
        return;
    }
    pawn.getActMgrPtr()->endActionNoSend();
}

