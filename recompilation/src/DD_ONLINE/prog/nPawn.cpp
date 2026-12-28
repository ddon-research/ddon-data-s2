// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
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
namespace nPawn { extern const MtVector3 EYE_OFS; }

namespace nPawn {
extern const MtVector3 EYE_OFS(0.0f, 150.0f, 0.0f);
}

inline cPawnEnableArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnEnableArea::MyDTI cPawnEnableArea::DTI("cPawnEnableArea", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cPawnEnableArea::MyDTI::newInstance() const {
    return new (16u) cPawnEnableArea;
}

void cPawnEnableArea::operator delete(void* p_addr) {
    cPawnEnableArea::getAllocator()->memFree(p_addr);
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

bool cPawnEnableArea::isEnableArea(uCoord& owner, const MtVector3& targetOfsPos, f32 angle) const {
    return isEnableArea(owner.getWorldPos(), targetOfsPos, angle);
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

void cPawnEnableArea::copy(const cPawnEnableArea& src) {
    mMinXZ = src.mMinXZ;
    mMaxXZ = src.mMaxXZ;
    mMinY = src.mMinY;
    mMaxY = src.mMaxY;
    mRadius = src.mRadius;
}

void cPawnEnableArea::load(MtDataReader& r) {
    nDDOIO::readData(r, mMinXZ);
    nDDOIO::readData(r, mMaxXZ);
    nDDOIO::readData(r, mMinY);
    nDDOIO::readData(r, mMaxY);
    nDDOIO::readData(r, mRadius);
}

bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, f32 up, f32 dn, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3* pRayPos) {
    enum { TRY_NUM = 4 };
    f32 angle_tmp;
    f32 angle_min;
    f32 angle_max;
    f32 angle_add;
    if (radius <= 0.0f || radius >= 6.2831855f) {
        angle_min = 0.0f;
        angle_max = 6.2831855f;
        angle_add = 6.2831855f / TRY_NUM;
        angle_tmp = MtRandom::getInstance().randomF32() * 6.2831855f;
    } else {
        f32 tmp_radius;
        f32 tmp_angle;
        if (radius >= 0.0f) {
            tmp_radius = radius;
            tmp_angle = centerAngle;
        } else {
            tmp_radius = -radius;
            tmp_angle = -centerAngle;
        }
        angle_min = tmp_angle - tmp_radius * 0.5f;
        angle_max = tmp_radius + angle_min;
        angle_add = tmp_radius * 0.25f;
        angle_tmp = angle_min + MtRandom::getInstance().randomF32() * tmp_radius;
    }
    MtVector3 tmp_pos;
    bool ret = false;
    for (u32 i = 0; i < TRY_NUM; i++) {
        tmp_pos = calcFrontPos(angle_tmp, centerPos, range);
        MtVector3 aim_pos;
        if (calcTargetPosAimScr(&aim_pos, tmp_pos, up, dn)) {
            bool enable_ray = true;
            MtLineSegment line;
            if (pRayPos != nullptr) {
                sCollision::TriangleInfo info;
                sCollision::Param param(0x7fffffffu, 0x3fffffffu, nullptr, 0, 10, nullptr, true, 1, 0, true);
                line.p0 = *pRayPos + ::nPawn::EYE_OFS;
                line.p1 = tmp_pos + ::nPawn::EYE_OFS;
                param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
                u32 intercect = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(line, false, &info, param);
                if ((intercect & (sCollision::HIT_GROUND | sCollision::HIT_SLOPE | sCollision::HIT_WALL)) != 0) {
                    enable_ray = false;
                }
            }
            if (enable_ray) {
                *pDstPos = aim_pos;
                ret = true;
                break;
            }
        }
        angle_tmp += angle_add;
        if (angle_tmp > angle_max) {
            angle_tmp = angle_min + (angle_tmp - angle_max);
        }
    }
    return ret;
}

MtVector3 calcFrontPos(f32 angleY, const MtVector3& basePos, f32 len) {
    MtVector3 ofs_pos = calcAngleOfsPos(angleY, len);
    return ofs_pos + basePos;
}

bool calcTargetPosAimScr(MtVector3* pDstPos, const MtVector3& basePos, f32 upLen, f32 dnLen) {
    bool ret = false;
    MtVector3 tmp;
    if (pDstPos == nullptr) {
        pDstPos = &tmp;
    }
    f32 up = upLen > 0.001f ? upLen : 200.0f;
    f32 down = dnLen > 0.001f ? -dnLen : -100.0f;
    MtLineSegment sg;
    sCollision::TriangleInfo tri;
    sCollision::Param param(0x7fffffffu, 0x3fffffffu, nullptr, 0, 10, nullptr, true, 1, 0, true);
    sg.p0 = basePos;
    sg.p1 = basePos;
    sg.p0.y += up;
    sg.p1.y += down;
    param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
    u32 hit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &tri, param);
    if ((hit & sCollision::HIT_GROUND) != 0) {
        *pDstPos = tri.hit_pos;
        ret = true;
    }
    return ret;
}

__attribute__((weak)) bool calcMoveActionGotoRangeRndPosAwayFromNowPos(MtVector3* pDstPos, f32 up, f32 dn, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3& nowPos, const f32 away_range, const MtVector3* pRayPos) {
    DDON_STUB("calcMoveActionGotoRangeRndPosAwayFromNowPos")
    return {};
}

bool calcMoveActionGotoRangeRndPosAwayFromNowPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, const cPawnEnableArea& area, const MtVector3& nowPos, const f32 away_range, const MtVector3* pRayPos) {
    f32 r_max = area.mMaxXZ;
    f32 r_min = area.mMinXZ;
    f32 range = r_min + MtRandom::getInstance().randomF32() * (r_max - r_min);
    f32 radius = area.mRadius;
    f32 angle = centerAngle;
    if (radius < 0.0f) {
        radius = -radius;
        angle = nDDOMath::clampRadian(angle + 3.14159274f);
    }
    f32 up = 250.0f;
    f32 dn = 250.0f;
    bool ret = calcMoveActionGotoRangeRndPosAwayFromNowPos(pDstPos, up, dn, centerPos, angle, radius, range, nowPos, away_range, pRayPos);
    return ret;
}

bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3* pRayPos) {
    return ::calcMoveActionGotoRangeRndPos(pDstPos, 250.0f, 250.0f, centerPos, centerAngle, radius, range, pRayPos);
}

bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, const cPawnEnableArea& area, const MtVector3* pRayPos) {
    f32 r_max = area.mMaxXZ;
    f32 r_min = area.mMinXZ;
    f32 range = MtRandom::getInstance().randomF32() * (r_max - r_min) + r_min;
    f32 radius = area.mRadius;
    f32 angle = centerAngle;
    if (radius < 0.0f) {
        radius = -radius;
        angle = nDDOMath::clampRadian(angle + 3.14159274f);
    }
    bool ret = calcMoveActionGotoRangeRndPos(pDstPos, owner, centerPos, angle, radius, range, pRayPos);
    return ret;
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

MtVector3 calcAngleOfsPos(f32 angleY, f32 len) {
    MtVector3 ret;
    f32 a_y = nDDOMath::calcAngLimit(angleY);
    ret.x = sinf(a_y) * len;
    ret.y = 0.0f;
    ret.z = cosf(a_y) * len;
    return ret;
}

u32 getAIOwnerActionNo(uDDOModel& owner) {
    if (owner.getActMgrPtr() != nullptr) {
        return owner.getActMgrPtr()->getActionNo();
    } else {
        return 0xFFFFFFFF;
    }
}

f32 getTargetEvaPoint(uDDOModel* pOwner, uCharacter* pTarget, u32 category) {
    cEvaluationName::cEvaluation* p_eva = pTarget->getEvaluation();
    if (p_eva == nullptr) {
        return 0.0f;
    }
    f32 total = 0.0f;
    for (u32 i = 0; i < 16; i++) {
        cEvaluationName::cEvaluationData& eva_data = p_eva->mEvaList[i];
        if (eva_data.mpObject == nullptr) {
            continue;
        }
        if (eva_data.mpObject != pOwner) {
            continue;
        }
        for (u32 j = 0; j < 32; j++) {
            cEvaluationName::cEvaluationPoint& eva_pt = eva_data.mEvaPointList[j];
            if (eva_pt.mCategory == category) {
                total += eva_pt.mAddValue;
            }
        }
    }
    return total;
}

uDDOModel* getTargetEvaUnit(uCharacter* pTarget) {
    cEvaluationName::cEvaluation* p_eva = pTarget->getEvaluation();
    if (p_eva == nullptr) {
        return nullptr;
    }
    uDDOModel* p_em_target = p_eva->getEvaHighUnit();
    return p_em_target;
}

void updatePawnAIActComCheckFlag(cPawnAIActComCheckFlag& dst, uDDOModel* pTarget) {
    dst.clear();
    for (u32 i = 0; i < 10; i++) {
        if (isPawnAIActComCheckFlag(pTarget, i)) {
            dst.set(i);
        }
    }
}

bool isPawnAIActComCheckFlag(uDDOModel* pTarget, u32 chkFlag) {
    struct Local {
        static inline bool isAIPawnHaveArrow(uCharacter& owner) {
            if (!owner.isHuman()) {
                return false;
            }
            cContextInterface& context = owner.getContextInterface();
            if (context.getJob() != nHuman::JOB_ID_03) {
                return false;
            }
            uHuman* p_hm = static_cast<uHuman*>(&owner);
            cpJob03* p_job03 = p_hm->mpJob03;
            if (p_job03 != nullptr) {
                if (p_job03->getArrowNum() != 0) {
                    return true;
                }
            }
            return false;
        }
    };
    if (pTarget == nullptr) {
        return false;
    }
    switch (chkFlag) {
    case 0:
        return pTarget->isObjStatus(1);
    case 1:
        return pTarget->isObjStatus(2);
    case 2:
        if (pTarget->isCharacter()) {
            return isAIPawnOnActiveCircleHealing(*static_cast<uCharacter*>(pTarget));
        }
        break;
    case 7:
        if (pTarget->isCharacter()) {
            return isAIPawnOnActiveCircleSaint(*static_cast<uCharacter*>(pTarget));
        }
        break;
    case 4:
        return static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea();
    case 5:
        return pTarget->isNpc() || pTarget->isHumanEnemy();
    case 3:
        if (pTarget->isCharacter()) {
            return isAIPawnOnActiveBakuensen(*static_cast<uCharacter*>(pTarget));
        }
        break;
    case 6:
        if (pTarget->isCharacter()) {
            return isAIPawnOnActiveFieldIron(*static_cast<uCharacter*>(pTarget));
        }
        break;
    case 8:
        if (pTarget->isCharacter()) {
            return isAIPawnOnActiveKaengoromo(*static_cast<uCharacter*>(pTarget));
        }
        break;
    case 9:
        if (pTarget->isCharacter()) {
            return Local::isAIPawnHaveArrow(*static_cast<uCharacter*>(pTarget));
        }
        break;
    default:
        break;
    }
    return false;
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

bool isAIPawnOnActiveKaengoromo(uCharacter& target) {
    bool ret = false;
    if (target.isHuman()) {
        uHuman* p_hm = static_cast<uHuman*>(&target);
        cpJob02* p_job02 = p_hm->mpJob02;
        if (p_job02 != nullptr) {
            if (p_job02->isActive()) {
                ret = p_job02->isKaenKoromoEnable();
            }
        }
    }
    return ret;
}

u32 getCustomSkillPalletPos(const uCharacter& owner, u32 actNo) {
    if (owner.getOcdCtrlPtr() != nullptr) {
        if (owner.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_SEAL)) {
            return 0;
        }
    }
    if (!owner.isHuman()) {
        return 0;
    }
    uHuman* p_hm = static_cast<uHuman*>(const_cast<uCharacter*>(&owner));
    nHuman::CUSTOM_SKILL_ENUM tmp_skill_enm;
    u32 tmp_act_no;
    cContextInterface& context = p_hm->getContextInterface();
    nHuman::JOB_ENUM owner_job = static_cast<nHuman::JOB_ENUM>(context.getJob());
    for (u32 i = 0; i < 2; i++) {
        tmp_skill_enm = p_hm->getCustomSkillPalletR(static_cast<nHuman::CUSTOM_SKILL_PALLET>(i), nHuman::CSUTOM_SKILL_GROUP_CURRENT);
        if (nHuman::isEnableCustomSkillId(tmp_skill_enm)) {
            tmp_act_no = cHumanActId::getCustomSkillActNo(tmp_skill_enm, owner_job);
            if (tmp_act_no == actNo) {
                return i == 0 ? 1 : 2;
            }
        }
        tmp_skill_enm = p_hm->getCustomSkillPalletL(static_cast<nHuman::CUSTOM_SKILL_PALLET>(i), nHuman::CSUTOM_SKILL_GROUP_CURRENT);
        if (nHuman::isEnableCustomSkillId(tmp_skill_enm)) {
            tmp_act_no = cHumanActId::getCustomSkillActNo(tmp_skill_enm, owner_job);
            if (tmp_act_no == actNo) {
                return i == 0 ? 3 : 4;
            }
        }
    }
    return 0;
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

bool isAIPawnStateCheckHuruwaseArrow(uCharacter& target) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB08_CS09, &shl_array, nullptr);
    if (shl_array.length() == 0) {
        return false;
    }
    u32 num = shl_array.length();
    for (u32 i = 0; i < num; i++) {
        uShlBase* p_shl = shl_array[i];
        if (p_shl == nullptr) {
            continue;
        }
        uShlFollowMove* p_shl_follow = static_cast<uShlFollowMove*>(p_shl->cast(uShlFollowMove::DTI));
        if (p_shl_follow == nullptr) {
            continue;
        }
        const uDDOModel* p_hit_target = p_shl_follow->getConstOwner();
        if (&target == p_hit_target) {
            return true;
        }
    }
    return false;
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
    switch (actNo) {
    case nHuman::ACT_CATCH_START_LAND:
    case nHuman::ACT_CATCH_START_AIR:
    case nHuman::ACT_CATCH_START_AIR_NEAR_GROUND:
    case nHuman::ACT_CATCH_WAIT_BEAR_DOWN:
    case nHuman::ACT_CATCH_SUCCESS_BEAR_DOWN:
    case nHuman::ACT_CATCH_LOOP_BEAR_DOWN:
        return true;
    default:
        break;
    }
    return false;
}

bool isAIPawnActionCatch(uCharacter& owner) {
    cpActionManager* p_act_mgr = owner.getActMgrPtr();
    if (p_act_mgr == nullptr) {
        return false;
    }
    return isAIPawnActionCatch(owner, p_act_mgr->getActionNo());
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

bool isAIPawnOrder(const cAIPawnOrderGroupArray& orderArray, const cAIPawnOrderFlag& orderFlag) {
    for (u32 i = 0; i < 3; i++) {
        if (orderFlag.check(orderArray[i])) {
            return true;
        }
    }
    return false;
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

bool isAIPawnCatchEnableStatusParty(uDDOModel& owner, uDDOModel& target, cAITargetInfoArray& partyList) {
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return false;
    }
    bool party_ok = false;
    u32 num = partyList.length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = partyList.getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        if (!p_chara->isPlayer()) {
            continue;
        }
        if (nDDOMath::isInSide(target.getWorldPos(), p_chara->getWorldPos(), 600.0f, -1.0f)) {
            party_ok = true;
            break;
        }
    }
    return party_ok;
}

bool isAIPawnDamageAction(uDDOModel& owner) {
    return (owner.mObjStatus & 0x1000004ul) != 0;
}

bool isAIPawnJumpEnablePos(const MtVector3& ownerOfsPos, f32 angleY, f32 upLen, f32 dnLen, bool isdash) {
    f32 up = upLen > 0.001f ? upLen : 200.0f;
    f32 dn = dnLen > 0.001f ? -dnLen : -100.0f;
    MtLineSegment sg;
    MtLineSegment sg2;
    sCollision::TriangleInfo info;
    sCollision::Param param(0x7fffffffu, 0x3fffffffu, nullptr, 0, 10, nullptr, true, 1, 0, true);
    u32 intercect;
    param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
    f32 mid_length = 250.0f;
    f32 length = 500.0f;
    if (!isdash) {
        mid_length = 175.0f;
        length = 350.0f;
    }
    MtVector3 chk_pos_center = calcFrontPos(angleY, ownerOfsPos, mid_length);
    sg.p0 = chk_pos_center;
    sg.p1 = chk_pos_center;
    sg.p0.y += up;
    sg.p1.y += dn;
    intercect = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, param);
    if ((intercect & sCollision::HIT_GROUND) == 0) {
        return false;
    }
    MtVector3 chk_pos_max = calcFrontPos(angleY, ownerOfsPos, length);
    sg2.p0 = chk_pos_max;
    sg2.p1 = chk_pos_max;
    sg2.p0.y += up;
    sg2.p1.y += dn;
    intercect = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg2, false, &info, param);
    if ((intercect & sCollision::HIT_GROUND) == 0) {
        return false;
    }
    param.setCollisionTarget(sCollisionExt::COLLISION_TYPE_SCR, sCollisionExt::SCR_TARGET_FILTER_WATER_DEPTH_CHECK, 1, true);
    intercect = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg2, false, &info, param);
    if (intercect != 0) {
        if ((info.getUserAttribute(0) & (sCollisionExt::SCR_ATTR_0_INSTANTDEATH | sCollisionExt::SCR_ATTR_0_FALLINSTANTDEATH)) != 0) {
            return false;
        }
        if ((info.getAttribute() & (sCollisionExt::SCR_FILTER_HUGEBLUE | sCollisionExt::SCR_FILTER_FORCE_HUGEBLUE)) != 0) {
            return false;
        }
    }
    intercect = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg2, false, &info, param);
    if (intercect != 0) {
        if ((info.getUserAttribute(0) & (sCollisionExt::SCR_ATTR_0_INSTANTDEATH | sCollisionExt::SCR_ATTR_0_FALLINSTANTDEATH)) != 0) {
            return false;
        }
        if ((info.getAttribute() & (sCollisionExt::SCR_FILTER_HUGEBLUE | sCollisionExt::SCR_FILTER_FORCE_HUGEBLUE)) != 0) {
            return false;
        }
    }
    return true;
}

bool searchAIPawnPartyShl(MtTypedArray<uShlBase>& dst, u32 shlId, cAITargetInfoArray* pPartyArray) {
    struct Local {
        static inline bool isAIPawnPartyShl(uShlBase* pShl, cAITargetInfoArray* pPartyArray) {
            u32 num = pPartyArray->length();
            for (u32 i = 0; i < num; i++) {
                uCharacter* p_chr = pPartyArray->getHitUnit<uCharacter>(i);
                if (p_chr == pShl->getOwner()) {
                    return true;
                }
            }
            return false;
        }
    };
    if (pPartyArray == nullptr) {
        return false;
    }
    sShlManager::getInstance()->searchShlFromShlId(static_cast<nShlBase::SHL_ID>(shlId), &dst, nullptr);
    s32 start_idx = dst.length();
    for (s32 i = start_idx; i > 0; i--) {
        uShlBase* p_shl = dst[i - 1];
        if (p_shl != nullptr) {
            if (Local::isAIPawnPartyShl(p_shl, pPartyArray)) {
                continue;
            }
        }
        dst.erase(i - 1);
    }
    return dst.length() != 0;
}

bool searchAIPawnTargetShl(MtTypedArray<uShlBase>& dst, u32 shlId, u32 unitParm) {
    sShlManager::getInstance()->searchShlFromShlId(static_cast<nShlBase::SHL_ID>(shlId), &dst, nullptr);
    s32 start_idx = dst.length();
    for (s32 i = start_idx; i > 0; i--) {
        uShlBase* p_shl = dst[i - 1];
        if (p_shl != nullptr && p_shl->getOwner() != nullptr) {
            if (p_shl->getOwner()->getUnitParam() == unitParm) {
                continue;
            }
        }
        dst.erase(i - 1);
    }
    return dst.length() != 0;
}

uShlBase* searchAIPawnShlNear(MtTypedArray<uShlBase>& src, const MtVector3& ownPos, f32 maxLen, const cPawnEnableArea* pArea, const MtVector3& areaPos, f32 angle) {
    u32 num = src.length();
    f32 near_len = maxLen > 100.0f ? maxLen : 100.0f;
    uShlBase* p_near_shl = nullptr;
    for (u32 i = 0; i < num; i++) {
        uShlBase* p_shl = src[i];
        if (p_shl != nullptr) {
            f32 len = nDDOMath::getLength(ownPos, p_shl->getWorldPos());
            if (!(len >= near_len)) {
                if (pArea == nullptr || pArea->isEnableArea(areaPos, p_shl->getWorldPos(), angle)) {
                    near_len = len;
                    p_near_shl = p_shl;
                }
            }
        }
    }
    return p_near_shl;
}

f32 getAIPawnHpRate(uCharacter& target) {
    cContextInterface& context = target.getContextInterface();
    f32 hp = context.getHp(0);
    f32 hp_max = context.getHpMax(0);
    f32 hp_rate = 1.0f;
    if (hp_max > FLT_EPSILON) {
        hp_rate = hp / hp_max;
    }
    hp_rate = 0.0f > hp_rate ? 0.0f : hp_rate;
    hp_rate = 1.0f < hp_rate ? 1.0f : hp_rate;
    return hp_rate;
}

f32 getAIPawnWhiteHpRate(uCharacter& target) {
    cContextInterface& context = target.getContextInterface();
    f32 hp = context.getHpWhite() - context.getHp(0);
    f32 hp_max = context.getHpMax(0);
    f32 hp_rate = 1.0f;
    if (hp_max > FLT_EPSILON) {
        hp_rate = hp / hp_max;
    }
    hp_rate = 0.0f > hp_rate ? 0.0f : hp_rate;
    hp_rate = 1.0f < hp_rate ? 1.0f : hp_rate;
    return hp_rate;
}

f32 getAIPawnStaminaRate(uCharacter& target) {
    f32 stamina_rate = 1.0f;
    cContextInterface& context = target.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info != nullptr) {
        f32 stamina = p_pl_info->getStamina();
        f32 stamina_max = p_pl_info->getFinalMaxStamina();
        if (stamina_max > FLT_EPSILON) {
            stamina_rate = stamina / stamina_max;
        }
    }
    stamina_rate = 0.0f > stamina_rate ? 0.0f : stamina_rate;
    stamina_rate = 1.0f < stamina_rate ? 1.0f : stamina_rate;
    return stamina_rate;
}

f32 getAIPawnForcegageRate(uCharacter& target) {
    if (target.isHuman()) {
        cContextInterface& context = target.getContextInterface();
        if (context.getJob() == nHuman::JOB_ID_05) {
            uHuman* p_hm = static_cast<uHuman*>(&target);
            cpJob05* p_job05 = p_hm->mpJob05;
            if (p_job05 != nullptr) {
                f32 gage_now = p_job05->getGuardCharge();
                f32 gage_max = p_job05->getGuardChargeMax();
                f32 gage_rate = 1.0f;
                if (gage_max > FLT_EPSILON) {
                    gage_rate = gage_now / gage_max;
                }
                gage_rate = 0.0f > gage_rate ? 0.0f : gage_rate;
                gage_rate = 1.0f < gage_rate ? 1.0f : gage_rate;
                return gage_rate;
            }
        }
    }
    return 0.0f;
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

bool checkAIPawnHpRate(uCharacter& target, f32 minVal, f32 maxVal) {
    f32 hp_rate = getAIPawnHpRate(target);
    if (hp_rate < minVal) {
        return false;
    }
    if (hp_rate > maxVal) {
        return false;
    }
    return true;
}

bool checkAIPawnWhiteHpRate(uCharacter& target, f32 minVal, f32 maxVal) {
    f32 hp_rate = getAIPawnWhiteHpRate(target);
    if (hp_rate < minVal) {
        return false;
    }
    if (hp_rate > maxVal) {
        return false;
    }
    return true;
}

bool checkAIPawnStaminaRate(uCharacter& target, f32 minVal, f32 maxVal) {
    f32 stamina_rate = getAIPawnStaminaRate(target);
    if (stamina_rate < minVal) {
        return false;
    }
    if (stamina_rate > maxVal) {
        return false;
    }
    return true;
}

bool isAIPawnTalkSituationFindPartyCharTarget(uCharacter& owner, uCharacter& target) {
    if (&owner == &target) {
        return false;
    }
    if (!target.isPlayer()) {
        return false;
    }
    cContextInterface& char_context = target.getContextInterface();
    u32 char_id = char_context.getPlCharacterId();
    if (char_id == 0) {
        return false;
    }
    cContextInterface& own_context = owner.getContextInterface();
    if (own_context.getPawnType() == cContextInstHm::PAWN_TYPE_MAIN) {
        if (sGame::getInstance()->isMySelfCharacterId(char_id)) {
            return false;
        }
    }
    for (u32 i = 0; i < 8; i++) {
        u32 fined_char_id = own_context.getPawnTalkCharId(i);
        if (fined_char_id == char_id) {
            return false;
        }
    }
    f32 find_range = sAIPawnSys::getInstance()->getPawnPrmF32("TALK_PL_FIND_LEN", 500.0f);
    f32 len = nDDOMath::getLength(owner.getWorldPos(), target.getWorldPos());
    if (len > find_range) {
        return false;
    }
    return true;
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

u32 getAIPawnJob05GuardChargeStack(uDDOModel& owner) {
    if (owner.isHuman()) {
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        cpJob05* p_job05 = p_hm->mpJob05;
        if (p_job05 != nullptr) {
            u32 num = p_job05->getGuardChargeStock();
            return num;
        }
    }
    return 0;
}

f32 getAIPawnJob05GuardCharge(uDDOModel& owner) {
    if (owner.isHuman()) {
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        cpJob05* p_job05 = p_hm->mpJob05;
        if (p_job05 != nullptr) {
            f32 val = p_job05->getGuardCharge();
            return val;
        }
    }
    return 0.0f;
}

bool isAIPawnTouchRecoverTarget(uDDOModel& owner) {
    if (!owner.isCharacter()) {
        return false;
    }
    uCharacter* p_ch = static_cast<uCharacter*>(&owner);
    bool ret = false;
    cpOcdCtrl* p_ocd_ctrl = p_ch->getOcdCtrlPtr();
    if (p_ocd_ctrl != nullptr) {
        ret = p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SPREAD)
            || p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_SLEEP)
            || p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_FAINT)
            || p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_FREEZE)
            || p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV1)
            || p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV2)
            || p_ocd_ctrl->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV3);
    }
    u32 act_no = getAIOwnerActionNo(*p_ch);
    ret |= act_no == nHuman::ACT_STAMINA_REFRESH_FROM_FOOTWORK;
    ret |= act_no == nHuman::ACT_STAMINA_REFRESH_FROM_DASH;
    return ret;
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
    if (!target.isEnemy()) {
        return false;
    }
    uEnemy* p_em = static_cast<uEnemy*>(&target);
    nEnemy::ENEMY_ID em_res_id = p_em->getEnemyEnumID();
    u32 em_cl_type = nEnemy::emBaseInfoTbl[static_cast<u32>(em_res_id)].classType;
    bool ret = false;
    ret |= em_cl_type == nEnemy::EM_CLASS_PEACE || em_cl_type == nEnemy::EM_CLASS_WEAK;
    ret |= em_cl_type == nEnemy::EM_CLASS_WEAK_AGGRESSIVE;
    if (nEnemy::isEnemyGroup(nEnemy::EM_GRP_SLIME, em_res_id)) {
        ret = false;
    }
    return ret;
}

bool isAIPawnAnimalEnemy(uDDOModel& target, uDDOModel& master, uDDOModel& owner) {
    if (!isAIPawnAnimal(target)) {
        return false;
    }
    uEnemy* p_em = static_cast<uEnemy*>(&target);
    u32 em_res_id = p_em->getEnemyEnumID();
    u32 em_cl_type = nEnemy::emBaseInfoTbl[em_res_id].classType;
    if (em_cl_type == nEnemy::EM_CLASS_PEACE) {
        return false;
    }
    if (em_cl_type == nEnemy::EM_CLASS_WEAK_AGGRESSIVE) {
        f32 target_range = sAIPawnSys::getInstance()->getPawnPrmF32("ANIMAL_PROT_R", 500.0f);
        if (nDDOMath::isInSide(master.getWorldPos(), target.getWorldPos(), target_range, -1.0f)) {
            return true;
        }
        if (nDDOMath::isInSide(owner.getWorldPos(), target.getWorldPos(), target_range, -1.0f)) {
            return true;
        }
        return false;
    }
    bool ret = p_em->getThinkMode() == nEnemy::EM_THINK_MODE_BATTLE;
    return ret;
}

bool isAIPawnOnCircleFromActNo(uCharacter& target, s32 actNo) {
    struct Local {
        static inline bool isAIPawnOnActiveGuardBit(uCharacter& target) {
            bool ret = false;
            if (target.isHuman()) {
                uHuman* p_hm = static_cast<uHuman*>(&target);
                cpJob04* p_job04 = p_hm->mpJob04;
                if (p_job04 != nullptr) {
                    if (p_job04->isActive()) {
                        ret = p_job04->isGuardBits();
                    }
                }
            }
            return ret;
        }
    };
    bool ret = false;
    switch (actNo) {
    case nHuman::ACT_JOB_04_BASE_L_ARIA:
    case nHuman::ACT_JOB_04_BASE_PRE_L:
    case nHuman::ACT_JOB_04_BASE_L:
        ret = isAIPawnOnActiveCircleHealing(target);
        break;
    case nHuman::ACT_JOB_04_SAINT_CIRCLE:
    case nHuman::ACT_JOB_04_SAINT_CIRCLE_SHOT_PRE:
    case nHuman::ACT_JOB_04_SAINT_CIRCLE_SHOT:
        ret = isAIPawnOnActiveCircleSaint(target);
        break;
    case nHuman::ACT_JOB04_CUSTOM01:
        ret = isAIPawnOnActiveFieldAttack(target);
        break;
    case nHuman::ACT_JOB04_CUSTOM02:
        ret = isAIPawnOnActiveFieldDefence(target);
        break;
    case nHuman::ACT_JOB04_CUSTOM07:
        ret = Local::isAIPawnOnActiveGuardBit(target);
        break;
    case nHuman::ACT_JOB04_CUSTOM08:
        ret = isAIPawnOnActiveSoul(target);
        break;
    case nHuman::ACT_JOB04_CUSTOM09:
    case nHuman::ACT_JOB04_CUSTOM09_SHOT_PRE:
    case nHuman::ACT_JOB04_CUSTOM09_SHOT:
        ret = isAIPawnOnActiveFieldIron(target);
        break;
    case nHuman::ACT_JOB04_CUSTOM13:
    case nHuman::ACT_JOB04_CUSTOM13_SHOT_PRE:
    case nHuman::ACT_JOB04_CUSTOM13_SHOT:
        ret = isAIPawnOnActiveFieldSorace(target);
        break;
    case nHuman::ACT_JOB04_CUSTOM14:
        ret = isAIPawnOnActiveBlastOption(target);
        break;
    default:
        break;
    }
    return ret;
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

bool isAIPawnOnActiveCircle(uCharacter& target) {
    bool ret = false;
    ret = isAIPawnOnActiveCircleHealing(target)
        || isAIPawnOnActiveCircleSaint(target);
    return ret;
}

bool isAIPawnOnActiveCircleShift(uCharacter& target) {
    cContextInterface& context = target.getContextInterface();
    u32 act_no = getAIOwnerActionNo(target);
    if (context.getJob() == nHuman::JOB_ID_04) {
        switch (act_no) {
        case nHuman::ACT_JOB_04_CIRCLE_SHIFT_BEGIN:
        case nHuman::ACT_JOB_04_CIRCLE_SHIFT:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnOnActiveField(uCharacter& target) {
    bool ret = false;
    ret = isAIPawnOnActiveFieldAttack(target)
        || isAIPawnOnActiveFieldDefence(target)
        || isAIPawnOnActiveFieldIron(target)
        || isAIPawnOnActiveFieldSorace(target);
    return ret;
}

bool isAIPawnOnActiveSpot(uCharacter& target) {
    struct Local {
        static inline bool isAIPawnOnActiveSpotCure(uCharacter& target) {
            bool ret = false;
            if (target.isHuman()) {
                uHuman* p_hm = static_cast<uHuman*>(&target);
                cpJob04* p_job04 = p_hm->mpJob04;
                if (p_job04 != nullptr) {
                    if (p_job04->isActive()) {
                        ret = p_job04->getIsCureSpot();
                    }
                }
            }
            return ret;
        }
    };
    bool ret = false;
    ret = isAIPawnOnActiveSpotHeal(target)
        || Local::isAIPawnOnActiveSpotCure(target)
        || isAIPawnOnActiveSpotEnergy(target);
    return ret;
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

bool isAIPawnOnActiveLight(uCharacter& target) {
    cContextInterface& context = target.getContextInterface();
    u32 act_no = getAIOwnerActionNo(target);
    if (context.getJob() == nHuman::JOB_ID_05) {
        switch (act_no) {
        case nHuman::ACT_JOB05_CUSTOM03:
        case nHuman::ACT_JOB05_CUSTOM03_LOOP:
        case nHuman::ACT_JOB05_CUSTOM03_LOOP_FORCE:
        case nHuman::ACT_JOB05_CUSTOM04:
        case nHuman::ACT_JOB05_CUSTOM04_LOOP:
        case nHuman::ACT_JOB05_CUSTOM04_LOOP_FORCE:
        case nHuman::ACT_JOB05_CUSTOM14:
        case nHuman::ACT_JOB05_CUSTOM14_LOOP:
        case nHuman::ACT_JOB05_CUSTOM14_LOOP_FORCE:
            return true;
        default:
            break;
        }
        if (isAIPawnOnActiveLightElement(target, act_no)) {
            return true;
        }
    }
    return false;
}

bool isAIPawnOnActiveLightElement(uCharacter& target, s32 actNo) {
    cContextInterface& context = target.getContextInterface();
    if (context.getJob() == nHuman::JOB_ID_05) {
        switch (actNo) {
        case nHuman::ACT_JOB05_CUSTOM09:
        case nHuman::ACT_JOB05_CUSTOM09_LOOP:
        case nHuman::ACT_JOB05_CUSTOM09_LOOP_FORCE:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnOnActiveAnchor(uCharacter& target) {
    struct Local {
        static inline bool isAIPawnOnActiveBindAnchor(uCharacter& target) {
            cContextInterface& context = target.getContextInterface();
            u32 act_no = getAIOwnerActionNo(target);
            if (context.getJob() == nHuman::JOB_ID_05) {
                switch (act_no) {
                case nHuman::ACT_JOB05_CUSTOM08:
                case nHuman::ACT_JOB05_CUSTOM08_PRE:
                case nHuman::ACT_JOB05_CUSTOM08_SHOT:
                case nHuman::ACT_JOB05_CUSTOM08_CATCH_WAIT:
                case nHuman::ACT_JOB05_CUSTOM08_CATCH_SUCCESS:
                case nHuman::ACT_JOB05_CUSTOM08_CATCH_LOOP:
                    return true;
                default:
                    break;
                }
            }
            return false;
        }
        static inline bool isAIPawnOnActiveEnergyAnchor(uCharacter& target) {
            cContextInterface& context = target.getContextInterface();
            u32 act_no = getAIOwnerActionNo(target);
            if (context.getJob() == nHuman::JOB_ID_05) {
                switch (act_no) {
                case nHuman::ACT_JOB05_CUSTOM12:
                case nHuman::ACT_JOB05_CUSTOM12_PRE:
                case nHuman::ACT_JOB05_CUSTOM12_SHOT:
                case nHuman::ACT_JOB05_CUSTOM12_FAILED:
                case nHuman::ACT_JOB05_CUSTOM12_SUCCESS:
                case nHuman::ACT_JOB05_CUSTOM12_LOOOOOP:
                    return true;
                default:
                    break;
                }
            }
            return false;
        }
    };
    if (Local::isAIPawnOnActiveBindAnchor(target)) {
        return true;
    }
    if (Local::isAIPawnOnActiveEnergyAnchor(target)) {
        return true;
    }
    return false;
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
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_04) {
        switch (act_no) {
        case nHuman::ACT_JOB04_CUSTOM01:
        case nHuman::ACT_JOB04_CUSTOM01_SHOT_PRE:
        case nHuman::ACT_JOB04_CUSTOM01_SHOT:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnActionFieldDefence(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_04) {
        switch (act_no) {
        case nHuman::ACT_JOB04_CUSTOM02:
        case nHuman::ACT_JOB04_CUSTOM02_SHOT_PRE:
        case nHuman::ACT_JOB04_CUSTOM02_SHOT:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnActionFieldSorace(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_04) {
        switch (act_no) {
        case nHuman::ACT_JOB04_CUSTOM13:
        case nHuman::ACT_JOB04_CUSTOM13_SHOT_PRE:
        case nHuman::ACT_JOB04_CUSTOM13_SHOT:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnActionGuard(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    switch (context.getJob()) {
    case nHuman::JOB_ID_01:
        switch (act_no) {
        case nHuman::ACT_JOB_01_GUARD_START:
        case nHuman::ACT_JOB_01_GUARD_END:
        case nHuman::ACT_JOB_01_GUARD_JUMP:
        case nHuman::ACT_JOB_01_GUARD_LAND:
        case nHuman::ACT_JOB_01_GUARD:
        case nHuman::ACT_JOB_01_GUARD_AIR_START:
        case nHuman::ACT_JOB_01_GUARD_AIR_END:
        case nHuman::ACT_JOB_01_GUARD_REACTION:
        case nHuman::ACT_JOB_01_GUARD_AIR_REACTION:
        case nHuman::ACT_JOB_01_GUARD_COUNTER:
        case nHuman::ACT_JOB_01_GUARD_COUNTER_AIR:
            return true;
        default:
            break;
        }
        break;
    case nHuman::JOB_ID_05:
        switch (act_no) {
        case nHuman::ACT_JOB_05_GUARD_START:
        case nHuman::ACT_JOB_05_GUARD_END:
        case nHuman::ACT_JOB_05_GUARD_JUMP:
        case nHuman::ACT_JOB_05_GUARD_LAND:
        case nHuman::ACT_JOB_05_GUARD:
        case nHuman::ACT_JOB_05_GUARD_AIR_START:
        case nHuman::ACT_JOB_05_GUARD_AIR_END:
        case nHuman::ACT_JOB_05_GUARD_AIR_REACTION:
        case nHuman::ACT_JOB_05_GUARD_AUTO_REACTION:
        case nHuman::ACT_JOB_05_GUARD_AUTO_AIR_REACTION:
        case nHuman::ACT_JOB_05_GUARD_AIR:
        case nHuman::ACT_JOB_05_GUARD_JUST_AIR_REACTION:
            return true;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return false;
}

bool isAIPawnActionGuardReaction(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    switch (context.getJob()) {
    case nHuman::JOB_ID_01:
        switch (act_no) {
        case nHuman::ACT_JOB_01_GUARD_REACTION:
        case nHuman::ACT_JOB_01_GUARD_AIR_REACTION:
        case nHuman::ACT_JOB_01_GUARD_COUNTER:
        case nHuman::ACT_JOB_01_GUARD_COUNTER_AIR:
            return true;
        default:
            break;
        }
        break;
    case nHuman::JOB_ID_05:
        switch (act_no) {
        case nHuman::ACT_JOB_05_GUARD_AIR_REACTION:
        case nHuman::ACT_JOB_05_GUARD_AUTO_REACTION:
        case nHuman::ACT_JOB_05_GUARD_AUTO_AIR_REACTION:
        case nHuman::ACT_JOB_05_GUARD_JUST_AIR_REACTION:
            return true;
        default:
            break;
        }
        if (isAIPawnActionGuardCancelTime(owner)) {
            return true;
        }
        break;
    default:
        break;
    }
    return false;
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
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_02) {
        switch (act_no) {
        case nHuman::ACT_JOB_02_WIRE_READY:
        case nHuman::ACT_JOB_02_WIRE_READY_AIR:
        case nHuman::ACT_JOB_02_WIRE_WAIT:
        case nHuman::ACT_JOB_02_WIRE_WAIT_AIT:
        case nHuman::ACT_JOB_02_WIRE_THROW:
        case nHuman::ACT_JOB_02_WIRE_THROW_AIR:
        case nHuman::ACT_JOB_02_WIRE_JUMP:
        case nHuman::ACT_JOB_02_WIRE_JUMP_AIR:
        case nHuman::ACT_JOB_02_WIRE_READY_END:
        case nHuman::ACT_JOB_02_WIRE_LAND:
        case nHuman::ACT_JOB_02_WIRE_JUMPHIT_KICK:
        case nHuman::ACT_JOB_02_WIRE_JUMPHIT_LAND:
        case nHuman::ACT_JOB_02_WIRE_JUMPNO_HIT_LAND:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnActionHikiyose(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_02) {
        switch (act_no) {
        case nHuman::ACT_JOB02_CUSTOM04:
        case nHuman::ACT_JOB02_CUSTOM04_PULL_UP:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnActionJob01ChargeAttack(uCharacter& target) {
    cContextInterface& context = target.getContextInterface();
    u32 act_no = getAIOwnerActionNo(target);
    if (context.getJob() == nHuman::JOB_ID_01) {
        switch (act_no) {
        case nHuman::ACT_JOB_01_BASE_L_CHARGE_BEGIN:
        case nHuman::ACT_JOB_01_BASE_L_CHARGE_LOOP:
            return true;
        default:
            break;
        }
    }
    return false;
}

u32 convAIPawnElementGroupFlagToEnum(const cAIPawnActionGroupFlag& flag) {
    static const u32 tbl[5] = {6, 7, 8, 9, 10};
    for (u32 i = 0; i < 5; i++) {
        u32 tmp = tbl[i];
        if (flag.check(tmp)) {
            return tmp;
        }
    }
    return 0;
}

u32 convAIPawnElementTypeToActGroup(nDDOGame::ELEMENT_TYPE type) {
    struct stLocal {
        nDDOGame::ELEMENT_TYPE from;
        u32 to;
    };
    static const stLocal tbl[5] = {
        {nDDOGame::ELEMENT_TYPE_FIRE, 6},
        {nDDOGame::ELEMENT_TYPE_ICE, 7},
        {nDDOGame::ELEMENT_TYPE_THUNDER, 8},
        {nDDOGame::ELEMENT_TYPE_HOLY, 9},
        {nDDOGame::ELEMENT_TYPE_DARK, 10},
    };
    for (u32 i = 0; i < 5; i++) {
        const stLocal& tmp = tbl[i];
        if (tmp.from == type) {
            return tmp.to;
        }
    }
    return 0;
}

bool isAIPawnSituationMasterDead(uCharacter& master) {
    return cContextInterface::isInjured(reinterpret_cast<const cContextInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&master) + 8104)), reinterpret_cast<const cContextCharacter*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&master) + 8112)));
}

bool isAIDeadCharacter(uDDOModel& target) {
    if (target.isDead()) {
        return true;
    }
    f32 hp = static_cast<f32>(target.getHpRoot());
    return hp <= 0.0f;
}

__attribute__((weak)) bool isAIPawnNoFollowOcd(uDDOModel& target) {
    DDON_STUB("isAIPawnNoFollowOcd")
    return {};
}

bool isAIPawnTargetNearActiveCorePoint(cGeneralPoint* pTarget) {
    if (pTarget == nullptr) {
        return false;
    }
    MtObject* p_owner = pTarget->mpOwner;
    if (p_owner == nullptr) {
        return false;
    }
    uEnemy* p_em = static_cast<uEnemy*>(p_owner->cast(uEnemy::DTI));
    if (p_em == nullptr) {
        return false;
    }
    cpCorePointCtrl* p_cp_ctrl = p_em->mpCorePointCtrl;
    if (p_cp_ctrl == nullptr) {
        return false;
    }
    bool ret = false;
    u32 num = p_cp_ctrl->getActiveCorePointArrayNum();
    MtVector3 gp_pos = pTarget->mPos;
    for (u32 i = 0; i < num; i++) {
        const cCorePointInfo* p_info = p_cp_ctrl->getActiveCorePointFromIndex(i);
        if (p_info == nullptr) {
            continue;
        }
        MtVector3 core_pos = p_cp_ctrl->getActiveCorePointPos(p_info);
        if (nDDOMath::isInSide(gp_pos, core_pos, 100.0f, -1.0f)) {
            ret = true;
            break;
        }
    }
    return ret;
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

bool isAICircleSaintShiftUse(cAITargetInfoArray* pParty, cAITargetInfoArray* pEnemy) {
    if (pParty == nullptr || pEnemy == nullptr) {
        return false;
    }
    if (pEnemy->length() == 0) {
        return false;
    }
    u32 num = pParty->length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = pParty->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        bool use = false;
        cContextInterface& context = p_chara->getContextInterface();
        switch (context.getJob()) {
        case nHuman::JOB_ID_01:
        case nHuman::JOB_ID_02:
        case nHuman::JOB_ID_05:
        case nHuman::JOB_ID_07:
        case nHuman::JOB_ID_09:
            return true;
        default:
            break;
        }
        if (isAIPawnActionHang(*p_chara)) {
            use = true;
        }
        if (use) {
            return true;
        }
    }
    return false;
}

__attribute__((weak)) bool isAIPawnDoCustomCancelAct(uCharacter& owner) {
    DDON_STUB("isAIPawnDoCustomCancelAct")
    return {};
}

bool setTargetEnemyWeakGroupFlg(cAITargetInfoArray& target_array, cAIPawnActionGroupFlag& flg) {
    flg.clear();
    u32 num = target_array.length();
    uCharacter* p_ret = nullptr;
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = target_array.getHitUnit<uCharacter>(i);
        if (p_chara != nullptr) {
            p_ret = p_chara;
            break;
        }
    }
    if (p_ret == nullptr) {
        return false;
    }
    cpAIPawnEmChecker* pEmChecker = p_ret->mpAIPawnEmChecker;
    if (pEmChecker == nullptr) {
        return false;
    }
    MtTypedArray<cAIPawnEmNode> arr_em_node;
    pEmChecker->getActiveAIPawnEmPrmNode(arr_em_node);
    for (u32 i = 0; i < arr_em_node.length(); i++) {
        cAIPawnEmNode* pTmp_node = arr_em_node.at(i);
        if (pTmp_node == nullptr) {
            continue;
        }
        if (pTmp_node->mAddPrio < 0) {
            continue;
        }
        if (pTmp_node->mFlgDefaultAttr) {
            continue;
        }
        flg.set(pTmp_node->mWeakAttrFlag);
    }
    return true;
}

bool isAttackChanceToTargetEnemy(const cPrioThkIO& io) {
    cAITargetInfoArray* p_array = io.mpEnemyInfoArray;
    if (p_array == nullptr) {
        return false;
    }
    u32 num = p_array->length();
    uCharacter* p_ret = nullptr;
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
        if (p_chara != nullptr) {
            p_ret = p_chara;
            break;
        }
    }
    if (p_ret == nullptr) {
        return false;
    }
    if (isTargetEnemyAttackChance(*p_ret)) {
        return true;
    }
    cpAIPawnEmChecker* pEmChecker = p_ret->mpAIPawnEmChecker;
    if (pEmChecker != nullptr) {
        MtTypedArray<cAIPawnEmNode> arr_em_node;
        pEmChecker->getActiveAIPawnEmPrmNode(arr_em_node);
        for (u32 i = 0; i < arr_em_node.length(); i++) {
            cAIPawnEmNode* pTmp_node = arr_em_node.at(i);
            if (pTmp_node == nullptr) {
                continue;
            }
            if (pTmp_node->mAddPrio < 0) {
                continue;
            }
            if (pTmp_node->mAttackNoInterval) {
                return true;
            }
        }
    }
    return false;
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

bool isHaveClimbAttackAction(uDDOModel& owner) {
    if (!owner.isHuman()) {
        return false;
    }
    uHuman* pHuman = static_cast<uHuman*>(&owner);
    u8 job = pHuman->getContextInterface().getJob();
    if (job != nHuman::JOB_ID_04 && job != nHuman::JOB_ID_05 && job != nHuman::JOB_ID_06 && job != nHuman::JOB_ID_08) {
        if (job != nHuman::JOB_ID_03) {
            return true;
        }
        u32 no = getCustomSkillPalletPos(*pHuman, nHuman::ACT_JOB03_CUSTOM14);
        if (no != 0) {
            return true;
        }
    }
    return false;
}

bool isAIPawnStateCheckHealArrow(uCharacter& target) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB08_CS01, &shl_array, nullptr);
    if (shl_array.length() == 0) {
        return false;
    }
    u32 num = shl_array.length();
    for (u32 i = 0; i < num; i++) {
        uShlBase* p_shl = shl_array[i];
        if (p_shl == nullptr) {
            continue;
        }
        uShlFollowMove* p_shl_follow = static_cast<uShlFollowMove*>(p_shl->cast(uShlFollowMove::DTI));
        if (p_shl_follow == nullptr) {
            continue;
        }
        const uDDOModel* p_hit_target = p_shl_follow->getConstOwner();
        if (&target == p_hit_target) {
            return true;
        }
    }
    return false;
}

bool isAIPawnStateCheckCureArrow(uCharacter& target) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB08_CS02, &shl_array, nullptr);
    if (shl_array.length() == 0) {
        return false;
    }
    u32 num = shl_array.length();
    for (u32 i = 0; i < num; i++) {
        uShlBase* p_shl = shl_array[i];
        if (p_shl == nullptr) {
            continue;
        }
        uShlFollowMove* p_shl_follow = static_cast<uShlFollowMove*>(p_shl->cast(uShlFollowMove::DTI));
        if (p_shl_follow == nullptr) {
            continue;
        }
        const uDDOModel* p_hit_target = p_shl_follow->getConstOwner();
        if (&target == p_hit_target) {
            return true;
        }
    }
    return false;
}

bool isAIPawnStateCheckCureArrowMe(uCharacter& target) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB08_CS02, &shl_array, &target);
    u32 num = shl_array.length();
    for (u32 i = 0; i < num; i++) {
        uShlBase* p_shl = shl_array[i];
        if (p_shl != nullptr) {
            const cGeneralPoint* p_gp = p_shl->getLockOnTarget();
            if (p_gp == nullptr) {
                if (nDDOMath::isInSide(target.getWorldPos(), p_shl->getWorldPos(), 100.0f, -1.0f)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool isAIPawnActionIronField(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_04) {
        switch (act_no) {
        case nHuman::ACT_JOB04_CUSTOM09:
        case nHuman::ACT_JOB04_CUSTOM09_SHOT_PRE:
        case nHuman::ACT_JOB04_CUSTOM09_SHOT:
            return true;
        default:
            break;
        }
    }
    return false;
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

bool isAIPawnStateCheckNearJob08CSShlConst(const cGeneralPoint* pGp) {
    if (pGp == nullptr) {
        return false;
    }
    MtTypedArray<uShlBase> shl_list;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB08_CS11_CONST, &shl_list, nullptr);
    const uDDOModel* p_gp_em = pGp->getDDOModelOwner();
    MtVector3 gp_pos = pGp->mPos;
    u32 num = shl_list.length();
    for (u32 shl_idx = 0; shl_idx < num; shl_idx++) {
        uShlBase* p_shl = shl_list[shl_idx];
        if (p_shl == nullptr) {
            continue;
        }
        const nShlStick::cStickObjectCtrl& stick_obj_ctrl = p_shl->getStickObjCtrl();
        const uDDOModel* p_stick_obj = stick_obj_ctrl.getStickModel();
        if (p_stick_obj == nullptr || p_gp_em != p_stick_obj) {
            continue;
        }
        if (nDDOMath::isInSide(p_shl->getWorldPos(), gp_pos, 100.0f, -1.0f)) {
            return true;
        }
    }
    return false;
}

bool isAIPawnActionHandOfGod(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_05) {
        switch (act_no) {
        case nHuman::ACT_JOB05_CUSTOM11:
        case nHuman::ACT_JOB05_CUSTOM11_PRE:
        case nHuman::ACT_JOB05_CUSTOM11_SHOT:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnActionQuickCharge(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_04) {
        switch (act_no) {
        case nHuman::ACT_JOB04_CUSTOM12:
        case nHuman::ACT_JOB04_CUSTOM12_SHOT_PRE:
        case nHuman::ACT_JOB04_CUSTOM12_SHOT:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnTargetOnActiveAlchemyPile(uCharacter& target, uCharacter& owner) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB09_CS03, &shl_array, &owner);
    if (shl_array.length() == 0) {
        return false;
    }
    u32 num = shl_array.length();
    for (u32 i = 0; i < num; i++) {
        uShlBase* p_shl = shl_array[i];
        if (p_shl == nullptr) {
            continue;
        }
        if (!p_shl->isKindOf(uShlAlchemyCS03::DTI)) {
            continue;
        }
        uShlAlchemyCS03* p_shl_stick = static_cast<uShlAlchemyCS03*>(p_shl->cast(uShlAlchemyCS03::DTI));
        if (p_shl_stick == nullptr) {
            continue;
        }
        const uDDOModel* p_hit_target = p_shl_stick->getStickObjCtrl().getStickModel();
        if (p_hit_target != &target) {
            continue;
        }
        if (p_shl_stick->canDamageAlchemy()) {
            return true;
        }
    }
    return false;
}

bool isAIPawnTargetShlNearly(uCharacter& target, const u32 shl_id, const f32 distance_sq) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(static_cast<nShlBase::SHL_ID>(shl_id), &shl_array, nullptr);
    if (shl_array.length() == 0) {
        return false;
    }
    for (u32 i = 0; i < shl_array.length(); i++) {
        uShlBase* pShl = shl_array.at(i);
        if (pShl == nullptr) {
            continue;
        }
        MtVector3 shl_pos = pShl->getWorldPos();
        f32 dis_sq = (shl_pos - target.getWorldPos()).lengthSq();
        if (dis_sq > distance_sq) {
            continue;
        }
        return true;
    }
    return false;
}

bool isAIPawnHaveShlCreateBySelf(uCharacter& owner, const u32 shl_id) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(static_cast<nShlBase::SHL_ID>(shl_id), &shl_array, &owner);
    if (shl_array.length() != 0) {
        return true;
    }
    return false;
}

bool isAIPawnOrderAttrGroupFlg(const cPrioThkIO& io, const cAIPawnActionGroupFlag& flg) {
    u32 active_id = io.mActiveOrderId;
    cAIPawnOrderParam* pOrder = sAIPawnSys::getInstance()->getPawnOrderFormId(active_id);
    if (pOrder != nullptr) {
        if (pOrder->mOrderAttrActGroup.checkAnd(flg)) {
            return true;
        }
    }
    return false;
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
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_06) {
        switch (act_no) {
        case nHuman::ACT_JOB06_CUSTOM14_START_CHAIN:
        case nHuman::ACT_JOB06_CUSTOM14_CHAIN_LOOP:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool searchAIPawnLightingAnchor(MtTypedArray<uShlBase>& dst, uCharacter& owner) {
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB06_CS14, &dst, nullptr);
    s32 start_idx = dst.length();
    for (s32 i = start_idx; i > 0; i--) {
        uShlBase* p_shl = dst[i - 1];
        if (p_shl != nullptr) {
            if (p_shl->getOwner() == &owner) {
                continue;
            }
        }
        dst.erase(i - 1);
    }
    return dst.length() != 0;
}

bool isAIPawnTargetLightingAnchorRange(const MtVector3& shl_pos, const MtVector3& target_pos, const f32 target_radius, const MtVector3& owner_pos, const bool is_adv) {
        f32 check_dist_sphere = is_adv ? 240.0f : 120.0f;
        f32 check_dist_capsule = 80.0f;
        if (nDDOMath::isInSide(target_pos, shl_pos, check_dist_sphere + target_radius, -1.0f)) {
            return true;
        }
        MtVector3 vec_to_target = target_pos - owner_pos;
        MtVector3 vec_to_shl = shl_pos - owner_pos;
        f32 inner = vec_to_target.normalizeFast().innerProduct(vec_to_shl.normalizeFast());
        f32 angle = acosf(inner);
        if (angle >= 1.308997f) {
            return false;
        }
        f32 length_to_target = vec_to_target.length();
        f32 dis = length_to_target * sinf(angle);
        if (dis > target_radius + check_dist_capsule) {
            return false;
        }
        f32 cos_value = length_to_target * cosf(angle);
    if (nDDOMath::Sq(cos_value) > (shl_pos - owner_pos).lengthSq() || cos_value < 0.0f) {
        return false;
    }
    return true;
}

bool isAIPawnActionIceSpear(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_06) {
        switch (act_no) {
        case nHuman::ACT_JOB06_CUSTOM13_SHOT:
        case nHuman::ACT_JOB06_CUSTOM13_SPEAR_POSE:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool searchAIPawnIceSpear(MtTypedArray<uShlBase>& dst, uCharacter& owner) {
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB06_CS13, &dst, nullptr);
    s32 start_idx = dst.length();
    for (s32 i = start_idx; i > 0; i--) {
        uShlBase* p_shl = dst[i - 1];
        if (p_shl != nullptr) {
            if (p_shl->getOwner() == &owner) {
                continue;
            }
        }
        dst.erase(i - 1);
    }
    return dst.length() != 0;
}

bool getTargetGoldBurstPos(MtVector3& tar_pos, cPawnActInterIO& param, uCharacter& owner) {
    if (owner.getContextInterface().getJob() != nHuman::JOB_ID_09) {
        return false;
    }
    if (!owner.isHuman()) {
        return false;
    }
    uHuman* pHuman = static_cast<uHuman*>(&owner);
    if (pHuman->mpJob09 == nullptr) {
        return false;
    }
    uShlAlchemy* pShl = nullptr;
    if (param.mInParam.mTargetType == 2) {
        u32 uid = param.mInParam.mTargetUID[0];
        if (uid == 0) {
            return false;
        }
        uBaseModel* pModel = nullptr;
        if (sSetManager::getInstance() != nullptr) {
            pModel = sSetManager::getInstance()->getLayoutUnit(uid);
        }
        if (pModel == nullptr) {
            return false;
        }
        pShl = pHuman->mpJob09->getPawnTargetBurstShl(pModel);
    } else if (param.mInParam.mTargetType == 3) {
        cGeneralPoint* p_gp = param.mInParam.mTargetGeneralPoint[0];
        if (p_gp == nullptr) {
            return false;
        }
        pShl = pHuman->mpJob09->getPawnTargetBurstShl(p_gp);
    } else {
        return false;
    }
    if (pShl == nullptr) {
        return false;
    }
    tar_pos = pShl->getWorldPos();
    return true;
}

bool isAIPawnTargetCanYusaburi(uEnemy& enemy) {
    cpAIPawnEmChecker* pEmChecker = enemy.mpAIPawnEmChecker;
    if (pEmChecker == nullptr) {
        return false;
    }
    MtTypedArray<cAIPawnEmNode> arr_em_node;
    pEmChecker->getActiveAIPawnEmPrmNode(arr_em_node);
    return pEmChecker->isWeakAttr(47);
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

bool isDoActReceiveErosionRescue(cAITargetInfoArray* pParty, uDDOModel& owner, u32 level) {
    if (pParty == nullptr) {
        return false;
    }
    if (!owner.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV1)
        && !owner.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV2)
        && !owner.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV3)) {
        return false;
    }
    bool distanceCheck = false;
    bool erosionPrioCheck = true;
    u32 num = pParty->length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = pParty->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        if (p_chara->getUnitParam() == owner.getUnitParam()) {
            continue;
        }
        if (p_chara->getOcdCtrlPtr() == nullptr || owner.getOcdCtrlPtr() == nullptr) {
            continue;
        }
        f32 targetDistance = 5000.0f;
        if (level == 2) {
            targetDistance = 1500.0f;
        } else if (level != 3) {
            targetDistance = 300.0f;
        }
        if ((p_chara->getWorldPos() - owner.getWorldPos()).length() < targetDistance) {
            distanceCheck = true;
        }
        if (owner.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV1)) {
            if (p_chara->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV2)
                || p_chara->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV3)) {
                erosionPrioCheck = false;
            }
            if (p_chara->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV1)) {
                if (p_chara->isPawn()) {
                    if (!isReceiveErosionHighPrio(pParty, owner, level)) {
                        erosionPrioCheck = false;
                    }
                } else {
                    erosionPrioCheck = false;
                }
            }
        } else if (owner.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV2)) {
            if (p_chara->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV3)) {
                erosionPrioCheck = false;
            }
            if (p_chara->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV2)) {
                if (p_chara->isPawn()) {
                    if (!isReceiveErosionHighPrio(pParty, owner, level)) {
                        erosionPrioCheck = false;
                    }
                } else {
                    erosionPrioCheck = false;
                }
            }
        } else if (owner.getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV3)) {
            if (p_chara->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_EROSION_LV3)) {
                if (p_chara->isPawn()) {
                    if (!isReceiveErosionHighPrio(pParty, owner, level)) {
                        erosionPrioCheck = false;
                    }
                } else {
                    erosionPrioCheck = false;
                }
            }
        }
    }
    if (distanceCheck && erosionPrioCheck) {
        return true;
    }
    return false;
}

bool isReceiveErosionHighPrio(cAITargetInfoArray* pParty, uDDOModel& owner, u32 level) {
    u32 num = pParty->length();
    bool ret = true;
    for (u32 j = 0; j < num; j++) {
        uCharacter* p_chara = pParty->getHitUnit<uCharacter>(j);
        if (p_chara == nullptr) {
            continue;
        }
        if (p_chara->getUnitParam() == owner.getUnitParam()) {
            continue;
        }
        if (p_chara->getOcdCtrlPtr() == nullptr || owner.getOcdCtrlPtr() == nullptr) {
            continue;
        }
        if (isSameBadStatus(owner, *p_chara, nObjCondition::OCD_BAD_EROSION_LV1)
            || isSameBadStatus(owner, *p_chara, nObjCondition::OCD_BAD_EROSION_LV2)
            || isSameBadStatus(owner, *p_chara, nObjCondition::OCD_BAD_EROSION_LV3)) {
            if (owner.getUnitParam() < p_chara->getUnitParam()) {
                ret = false;
            }
        }
    }
    return ret;
}

bool isSameBadStatus(uDDOModel& mod1, uDDOModel& mod2, nObjCondition::OCD_BAD_TYPE type) {
    if (mod1.getOcdCtrlPtr()->isOcdActive(static_cast<u32>(type)) && mod2.getOcdCtrlPtr()->isOcdActive(static_cast<u32>(type))) {
        return true;
    }
    return false;
}

bool isAIPawnEnableReqBoost(uDDOModel& target) {
    if (target.isHuman()) {
        uHuman* p_hu = static_cast<uHuman*>(&target);
        if (p_hu->getJob() == nHuman::JOB_ID_10 && !p_hu->mpJob10->isBoosting()) {
            if (p_hu->mpJob10->canReqBoost()
                && p_hu->isObjStatus(1)
                && nHumanActUtility::cheakSequence(*p_hu, nHuman::SEQ_C_MOVE, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)) {
                return true;
            }
        }
    }
    return false;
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

bool isAIPawnOnActiveNormalSupport(uCharacter& target) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_NORMAL_SUPPORT, &shl_array, &target);
    if (shl_array.length() != 0) {
        return true;
    }
    return false;
}

bool isAIPawnOnActiveNormalSupportBoost(uCharacter& target) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_NORMAL_SUPPORT_BOOST, &shl_array, &target);
    if (shl_array.length() != 0) {
        return true;
    }
    return false;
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

bool isAIPawnNearEnemy(uCharacter& target, cPawnActInterIO& param, f32 range) {
    cAITargetInfo* p_near = param.getNearEnemyTargetInfo(target.getWorldPos(), range);
    if (p_near != nullptr) {
        return nDDOMath::getLengthXZ(target.getWorldPos(), p_near->getTargetUnit<uDDOModel>()->getWorldPos()) == 0.0f;
    }
    return true;
}

bool isAIPawnActionAreaSupport(uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    u32 act_no = getAIOwnerActionNo(owner);
    if (context.getJob() == nHuman::JOB_ID_10) {
        switch (act_no) {
        case nHuman::ACT_JOB10_CUSTOM08:
        case nHuman::ACT_JOB10_CUSTOM08_SHOT_PRE:
        case nHuman::ACT_JOB10_CUSTOM08_SHOT:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool isAIPawnStateCheckJob10CS07(uCharacter& target) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_CS07_CONST_BOOST, &shl_array, nullptr);
    if (shl_array.length() == 0) {
        return false;
    }
    u32 num = shl_array.length();
    for (u32 i = 0; i < num; i++) {
        uShlBase* p_shl = shl_array[i];
        if (p_shl == nullptr) {
            continue;
        }
        uShlFollowMove* p_shl_follow = static_cast<uShlFollowMove*>(p_shl->cast(uShlFollowMove::DTI));
        if (p_shl_follow == nullptr) {
            continue;
        }
        const uDDOModel* p_hit_target = p_shl_follow->getConstOwner();
        if (&target == p_hit_target) {
            return true;
        }
    }
    return false;
}

bool isAIPawnTargetFollowMoveShlConst(uCharacter& target, const u32 shl_id) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(static_cast<nShlBase::SHL_ID>(shl_id), &shl_array, nullptr);
    if (shl_array.length() == 0) {
        return false;
    }
    for (u32 i = 0; i < shl_array.length(); i++) {
        uShlBase* pShl = shl_array.at(i);
        if (pShl == nullptr) {
            continue;
        }
        uShlFollowMove* p_shl_follow = static_cast<uShlFollowMove*>(pShl->cast(uShlFollowMove::DTI));
        if (p_shl_follow == nullptr) {
            continue;
        }
        const uDDOModel* p_hit_target = p_shl_follow->getConstOwner();
        if (&target == p_hit_target) {
            return true;
        }
    }
    return false;
}

bool isAIPawnInBadStatusZone(uHuman& target) {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&target) + 13736)) & 2) >> 1);
}

bool isAIPawnIsInTarasukuSBCArea(uDDOModel& owner, f32 distance) {
    MtVector3 pos = owner.getWorldPos();
    for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
        uDDOModel* pEm = sEnemyManager::getInstance()->getUnit<uDDOModel>(i);
        if (pEm == nullptr) {
            continue;
        }
        if (isAIPawnTargetTarasukuSBCOn(*pEm)) {
            if (distance < 0.0f) {
                return true;
            }
            MtVector3 tmp = pEm->getWorldPos() - pos;
            tmp.y = 0.0f;
            if (tmp.lengthSq() < nDDOMath::Sq(distance)) {
                return true;
            }
        }
    }
    return false;
}

bool isAIPawnTargetTarasukuSBCOn(uDDOModel& target) {
    if (!target.isKindOf(uEm015720::DTI)) {
        return false;
    } else {
        return static_cast<uEm015720*>(&target)->isSbcOn();
    }
}

bool convertAIPawnActGroupToOcd(const cAIPawnActionGroupFlag& actGroup, cAIPawnOcdArray& ocdArray) {
    ocdArray.fill(0);
    u32 ocd_index = 0;
    if (actGroup.checkOr(6, 19)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SPREAD;
    }
    if (actGroup.checkOr(7, 20)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_FREEZE;
    }
    if (actGroup.checkOr(8, 21)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_ELECTRIC;
    }
    if (actGroup.checkOr(9, 22)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_HOLY_ABSORP;
    }
    if (actGroup.checkOr(10, 23)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_BLIND;
    }
    if (actGroup.check(11)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_POISON;
    }
    if (actGroup.check(12)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SLOW;
    }
    if (actGroup.check(13)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SLEEP;
    }
    if (actGroup.check(14)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_FAINT;
    }
    if (actGroup.check(15)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SEAL;
    }
    if (actGroup.check(16)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SOFT_BODY;
    }
    if (actGroup.check(17)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_STONE;
    }
    if (actGroup.check(18)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_GOLD;
    }
    return ocd_index != 0;
}

bool convertAIPawnActGroupOCDToOcd(const cAIPawnActionGroupFlag& actGroup, cAIPawnOcdArray& ocdArray) {
    ocdArray.fill(0);
    u32 ocd_index = 0;
    if (actGroup.check(19)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SPREAD;
    }
    if (actGroup.check(20)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_FREEZE;
    }
    if (actGroup.check(21)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_ELECTRIC;
    }
    if (actGroup.check(22)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_HOLY_ABSORP;
    }
    if (actGroup.check(23)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_BLIND;
    }
    if (actGroup.check(11)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_POISON;
    }
    if (actGroup.check(12)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SLOW;
    }
    if (actGroup.check(13)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SLEEP;
    }
    if (actGroup.check(14)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_FAINT;
    }
    if (actGroup.check(15)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SEAL;
    }
    if (actGroup.check(16)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_SOFT_BODY;
    }
    if (actGroup.check(17)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_STONE;
    }
    if (actGroup.check(18)) {
        ocdArray[ocd_index++] = nObjCondition::OCD_BAD_GOLD;
    }
    return ocd_index != 0;
}

s32 calcOcdPriority(uCharacter& target, const cAIPawnOcdArray& ocdArray) {
    s32 result_prio = -99;
    for (u32 i = 0; i < 16; i++) {
        u32 ocd_uid = ocdArray[i];
        if (ocd_uid == 0) {
            continue;
        }
        s32 ocd_prio = 0;
        cpOcdCtrl* p_ocd_ctrl = target.getOcdCtrlPtr();
        if (p_ocd_ctrl->isOcdActive(ocd_uid)) {
            continue;
        }
        cOcdImmuneParam* pImmuneParam = p_ocd_ctrl->getImmuneParam(ocd_uid);
        if (pImmuneParam == nullptr) {
            continue;
        }
        switch (pImmuneParam->getImmuneLv()) {
        case 0:
            ocd_prio = 3;
            break;
        case 1:
            ocd_prio = -2;
            break;
        case 2:
            ocd_prio = -4;
            break;
        default:
            ocd_prio = -6;
            break;
        }
        u32 per = 0;
        f32 cur = p_ocd_ctrl->getOcdEndurance(ocd_uid);
        f32 max = p_ocd_ctrl->getOcdEnduranceMax(ocd_uid);
        if (max > 0.0f) {
            per = static_cast<u32>((1.0f - cur / max) * 100.0f);
            per /= 25;
        }
        switch (per) {
        case 0:
            break;
        case 1:
            ocd_prio += 1;
            break;
        case 2:
            ocd_prio += 3;
            break;
        default:
            ocd_prio += 5;
            break;
        }
        if (result_prio < ocd_prio) {
            result_prio = ocd_prio;
        }
    }
    return result_prio;
}

bool isEndPawnTalkWithPl(uDDOModel& pawn, uDDOModel& player) {
    if (sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE) {
        return true;
    }
    if (!nDDOMath::isInSide(pawn.getWorldPos(), player.getWorldPos(), sAIPawnSys::getInstance()->getPawnPrmF32("PAWN_TALK_MAX_DISTANCE", 600.0f), -1.0f)) {
        return true;
    }
    if (isAIDeadCharacter(pawn)) {
        return true;
    }
    if (isAIDeadCharacter(player)) {
        return true;
    }
    if (isAIPawnDamageAction(pawn)) {
        return true;
    }
    u32 act_no = getAIOwnerActionNo(pawn);
    if (act_no == nHuman::ACT_HUGEBLE || act_no == nHuman::ACT_HUGEBLE_DOWN) {
        return true;
    }
    if (pawn.isObjStatus(0x200)) {
        return true;
    }
    return false;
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

const MtDTI& cPawnEnableArea::getDTI() const {
    return cPawnEnableArea::DTI;
}

