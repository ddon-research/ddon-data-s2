// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <math.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cPawnActInterface.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "cAIGrid.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cAIPathTrace.h"
#include "cAIRouteInfo.h"
#include "cAITargetInfo.h"
#include "cAction.h"
#include "cComponentManager.h"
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
#include "cJob01Action.h"
#include "cJob02Action.h"
#include "cJob07Action.h"
#include "../../XFramework/cUnit.h"
#include "cpAIPawnEmChecker.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpCorePointCtrl.h"
#include "cpHugeble.h"
#include "cpInput.h"
#include "cpJob02.h"
#include "cpJob03.h"
#include "cpJob05.h"
#include "cpJob06.h"
#include "cpJob07.h"
#include "cpJob08.h"
#include "cpJob09.h"
#include "cpKeyCommand.h"
#include "cpOcdCtrl.h"
#include "cpPathFinding.h"
#include "cpPawnThink.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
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
#include "nPawn.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAIPawnOrder.h"
#include "rAIPawnSkillParam.h"
#include "rPriorityThink.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sContextManager.h"
#include "sGeneralPoint.h"
#include "../../XFramework/sMain.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sSetManager.h"
#include "sShlManager.h"
#include "sWorldOffset.h"
#include "uAimCheck.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uPawn.h"
#include "uPlayer.h"
#include "uShlBase.h"

bool isOnCancelSeq(uCharacter& owner, u32 seq, bool def, MOT_TYPE s) {
    cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
    if (p_seq == nullptr) {
        return def;
    }
    return p_seq->checkSequence(seq, nHuman::SEQ_PAGE_CANCEL_SEQ, s);
}

bool isOnCancelSeqAll(uCharacter& owner) {
    static const u32 tbl[] = {
        nHuman::SEQ_C_MOVE, nHuman::SEQ_C_NORMAL_ATTACK, nHuman::SEQ_C_NORMAL_ATTACK_PRE, nHuman::SEQ_C_JUMP,
        nHuman::SEQ_C_JUMP_PRE, nHuman::SEQ_C_SKILL, nHuman::SEQ_C_SKILL_PRE, nHuman::SEQ_C_EVASION,
        nHuman::SEQ_C_EVASION_PRE, nHuman::SEQ_C_SPECIAL_0, nHuman::SEQ_C_SPECIAL_1, nHuman::SEQ_C_CHG_STAT,
    };
    for (u32 i = 0; i < sizeof(tbl) / sizeof(tbl[0]); i++) {
        if (isOnCancelSeq(owner, tbl[i], true, MOT_BASE)) {
            return true;
        }
    }
    return false;
}
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
MtVector3 calcFrontPos(f32 angleY, const MtVector3& basePos, f32 len);
using f32 = float;
bool calcTraceAngle(stMoveAngleRet* pDst, stMoveAngleCtrl& ctrl, uCharacter& owner, const MtVector3& targetPos, f32 range, bool forceTrace, bool no_use_trace);
using f32 = float;
bool checkAIPawnHpRate(uCharacter& target, f32 minVal, f32 maxVal);
using f32 = float;
bool isAIPawnNearEnemy(uCharacter& target, cPawnActInterIO& param, f32 range);
using u32 = unsigned int;
u32 getAIOwnerActionNo(uDDOModel& owner);
bool isAIPawnActionCatch(uCharacter& owner);
using s32 = int;
bool isAIPawnActionCatch(uCharacter& owner, s32 actNo);
using f32 = float;
f32 getAIPawnStaminaRate(uCharacter& target);
using f32 = float;
f32 getAIPawnWhiteHpRate(uCharacter& target);
bool searchAIPawnIceSpear(MtTypedArray<uShlBase>& dst, uCharacter& owner);
using f32 = float;
bool checkAIPawnStaminaRate(uCharacter& target, f32 minVal, f32 maxVal);
using f32 = float;
bool checkAIPawnWhiteHpRate(uCharacter& target, f32 minVal, f32 maxVal);
using u32 = unsigned int;
u32 getAIPawnCustomSkillLv(uDDOModel& owner, u32 skillId);
using u32 = unsigned int;
cAIPawnSkillParamNode* getAIPawnSkillParamNode(uCharacter& owner, u32 actNo);
using u32 = unsigned int;
u32 getCustomSkillPalletPos(const uCharacter& owner, u32 actNo);
bool isAICircleSaintShiftUse(cAITargetInfoArray* pParty, cAITargetInfoArray* pEnemy);
using cAIPawnOcdArray = nDDOUtility::cArray<unsigned int, 16>;
bool isAIPawnStateCheckOcdOr(uCharacter& target, const cAIPawnOcdArray& ocdArray);
bool isAttackTargetCharacter(uDDOModel& owner, uDDOModel& target);
using s32 = int;
bool isAIPawnActionCatchBegin(uCharacter& owner, s32 actNo);
using s32 = int;
bool isAIPawnOnCircleFromActNo(uCharacter& target, s32 actNo);
bool isAIPawnStateCheckEnchant(uCharacter& target);
bool isTargetEnemyAttackChance(const uDDOModel& target);
bool isAIPawnTouchRecoverTarget(uDDOModel& owner);
bool searchAIPawnLightingAnchor(MtTypedArray<uShlBase>& dst, uCharacter& owner);
bool isAIPawnOnActiveCircleSaint(uCharacter& target);
bool isAIPawnOnActiveCircleShift(uCharacter& target);
bool isAIPawnSituationMasterDead(uCharacter& master);
using s32 = int;
bool isAIPawnOnActiveLightElement(uCharacter& target, s32 actNo);
using f32 = float;
bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, f32 radius, f32 range, const MtVector3* pRayPos);
bool isAIPawnActionGuardCancelTime(uCharacter& owner);
bool isAIPawnOnActiveCircleHealing(uCharacter& target);
bool isAIPawnOnActiveNormalSupport(uCharacter& target);
bool isAIPawnCatchEnableStatusParty(uDDOModel& owner, uDDOModel& target, cAITargetInfoArray& partyList);
using u32 = unsigned int;
u32 getAIPawnJob05ElementLightOcdBad(uCharacter& owner);
bool isAIPawnActionLightingAnchorChain(uCharacter& owner);
bool isAIPawnCatchEnableStatusEmStatus(uDDOModel& owner, uDDOModel& target, const cAIGrid* pDisableArea);
using f32 = float;
bool isAIPawnTargetLightingAnchorRange(const MtVector3& shl_pos, const MtVector3& target_pos, const f32 target_radius, const MtVector3& owner_pos, const bool is_adv);
bool isAIPawnOnActiveNormalSupportBoost(uCharacter& target);
namespace nPawn { extern const MtVector3 EYE_OFS; }

static const stPawnReqActData DirectRequestAction[85] = {
    {242, 8},
    {243, 8},
    {244, 8},
    {245, 8},
    {246, 8},
    {247, 8},
    {248, 8},
    {249, 8},
    {250, 8},
    {251, 8},
    {252, 8},
    {253, 8},
    {254, 8},
    {352, 8},
    {255, 8},
    {256, 8},
    {257, 8},
    {258, 8},
    {259, 8},
    {260, 8},
    {261, 8},
    {262, 8},
    {263, 8},
    {264, 8},
    {265, 8},
    {266, 8},
    {267, 8},
    {268, 8},
    {269, 8},
    {270, 8},
    {271, 8},
    {273, 8},
    {274, 8},
    {275, 8},
    {276, 8},
    {277, 8},
    {278, 8},
    {279, 8},
    {280, 8},
    {281, 8},
    {283, 8},
    {284, 8},
    {285, 8},
    {286, 8},
    {290, 8},
    {291, 8},
    {298, 8},
    {353, 8},
    {302, 8},
    {303, 8},
    {305, 8},
    {307, 8},
    {309, 8},
    {315, 8},
    {317, 8},
    {319, 8},
    {321, 8},
    {323, 8},
    {325, 8},
    {327, 8},
    {329, 8},
    {331, 8},
    {333, 8},
    {335, 8},
    {337, 8},
    {339, 8},
    {341, 8},
    {343, 8},
    {345, 8},
    {16384, 3},
    {16385, 3},
    {16386, 3},
    {16387, 3},
    {16388, 3},
    {16390, 3},
    {16391, 3},
    {16392, 3},
    {16393, 3},
    {16394, 3},
    {4134, 3},
    {8214, 2},
    {8215, 2},
    {378, 2},
    {377, 1},
    {382, 1},
};

bool calcTraceAngle(stMoveAngleRet* pDst, stMoveAngleCtrl& ctrl, uCharacter& owner, const MtVector3& targetPos, f32 range, bool forceTrace, bool no_use_trace) {
    if (pDst == nullptr) {
        return false;
    }
    pDst->clearMvRet();
    if (ctrl.wallChkTime > 0.0f) {
        ctrl.wallChkTime -= owner.getDeltaTime();
    }
    bool on_trace = false;
    if (!no_use_trace) {
        cpPathFinding* p_trace = owner.getPathFindingPtr();
        if (p_trace != nullptr) {
            if (range > 0.0f) {
                p_trace->setTraceRange(range);
            }
            u32 trace_ret = p_trace->trace(targetPos, pDst->nextPos, pDst->nextAngleY);
            if (trace_ret == cAIPathTrace::TRACE_CONTINUE) {
                bool straight = false;
                if (!forceTrace && !p_trace->isRouteInfo()) {
                    MtLineSegment ls;
                    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                    bool col_ret;
                    ls.p0 = owner.getWorldPos() + MtVector3(0.0f, 50.0f, 0.0f);
                    ls.p1 = targetPos + MtVector3(0.0f, 50.0f, 0.0f);
                    param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
                    col_ret = static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, param);
                    if (!col_ret) {
                        straight = true;
                    }
                }
                if (straight && ctrl.forceTraceTime > 0.0f) {
                    ctrl.forceTraceTime -= owner.getDeltaTime();
                    straight = false;
                } else if (!straight) {
                    ctrl.forceTraceTime = 300.0f;
                    straight = false;
                }
                if (!straight && !p_trace->isTraceLink(owner.getWorldPos()) && !nDDOMath::isInSide(owner.getWorldPos(), pDst->nextPos, 3000.0f, -1.0f)) {
                    straight = true;
                    ctrl.forceTraceTime = 0.0f;
                    p_trace->setRouteForceUpdateOn();
                }
                on_trace = true;
                if (!straight) {
                    MtVector3 target_pos;
                    u32 route_info_id = p_trace->getRouteInfo(&target_pos, nullptr, 50.0f);
                    pDst->isFall = route_info_id == 3;
                    pDst->isUseTrace = true;
                } else {
                    pDst->nextAngleY = nDDOMath::calcXZAngle(owner.getWorldPos(), targetPos);
                    pDst->nextPos = targetPos;
                }
            } else if (trace_ret == cAIPathTrace::TRACE_END) {
                on_trace = true;
                pDst->nextAngleY = nDDOMath::calcXZAngle(owner.getWorldPos(), targetPos);
                pDst->nextPos = targetPos;
            }
            pDst->traceRet = trace_ret;
        }
    }
    if (!on_trace) {
        pDst->nextAngleY = nDDOMath::calcXZAngle(owner.getWorldPos(), targetPos);
        pDst->nextPos = targetPos;
        const MtVector3 a_pos = owner.getWorldPos();
        f32 len = nDDOMath::getLength(a_pos, targetPos);
        f32 end_range = 50.0f > range ? 50.0f : range;
        if (len <= end_range) {
            pDst->traceRet = cAIPathTrace::TRACE_END;
        } else {
            pDst->traceRet = cAIPathTrace::TRACE_CONTINUE;
        }
    }
    return true;
}

bool isAttackTargetCharacter(uDDOModel& owner, uDDOModel& target) {
    if (target.isDead()) {
        return false;
    } else {
        uControlEnemy* pEmCtrl = static_cast<uControlEnemy*>(target.getCtrl());
        if (pEmCtrl != nullptr) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pEmCtrl) + 104)) == 32) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pEmCtrl) + 650)) != 0) {
                    return false;
                }
            }
        }
        return true;
    }
}

bool cPawnActInterIO::calcTargetOfsPos(MtVector3* pDstOfsPos, u32 targetIdx) {
    if (targetIdx >= mInParam.mTargetNum) {
        *pDstOfsPos = MtVector3::Zero;
        return false;
    }
    switch (mInParam.mTargetType) {
    case 1:
        *pDstOfsPos = sWorldOffset::getInstance()->getOffsetPos(mInParam.mTargetRealPos[targetIdx]);
        if (mInParam.mActionRequestFlag & (1u << 12)) {
            pDstOfsPos->y += 50.0f;
        }
        break;
    case 2: {
        u32 uid = mInParam.mTargetUID[targetIdx];
        if (uid == 0) {
            return false;
        }
        uBaseModel* p_model = nullptr;
        if (sSetManager::getInstance() != nullptr) {
            p_model = sSetManager::getInstance()->getLayoutUnit(uid);
        }
        if (p_model == nullptr) {
            return false;
        }
        *pDstOfsPos = p_model->getWorldPos();
        pDstOfsPos->y += 50.0f;
        break;
    }
    case 3: {
        cGeneralPoint* p_gp = mInParam.mTargetGeneralPoint[targetIdx];
        if (p_gp == nullptr) {
            return false;
        }
        *pDstOfsPos = p_gp->mPos;
        break;
    }
    default:
        return false;
    }
    return true;
}

cGeneralPoint* cPawnActInterIO::getTargetGeneralPoint(u32 targetIdx) {
    if (targetIdx >= mInParam.mTargetNum) {
        return nullptr;
    }
    u32 target_type = mInParam.mTargetType;
    switch (target_type) {
    case 2: {
        u32 uid = mInParam.mTargetUID[targetIdx];
        uBaseModel* p_model = nullptr;
        if (sSetManager::getInstance() != nullptr) {
            p_model = sSetManager::getInstance()->getLayoutUnit(uid);
        }
        if (p_model == nullptr) {
            p_model = sPlayerManager::getInstance()->getMyPlayer();
        }
        if (p_model->isKindOf(uDDOModel::DTI)) {
            uDDOModel* p_ddo_model = static_cast<uDDOModel*>(p_model);
            cGeneralPoint* p_gp = p_ddo_model->getGeneralPointFast();
            return p_gp;
        }
        break;
    }
    case 3: {
        cGeneralPoint* p_gp = mInParam.mTargetGeneralPoint[targetIdx];
        return p_gp;
    }
    }
    return nullptr;
}

cAITargetInfo* cPawnActInterIO::getNearEnemyTargetInfo(const MtVector3& pos, f32 maxLen) {
    if (mInParam.mpEnemyList != nullptr) {
        return mInParam.mpEnemyList->findNear(pos, maxLen);
    } else {
        return nullptr;
    }
}

bool cPawnActInterIO::checkFunAttack(cAITargetInfo* pTarget, void* pParam) {
    uCharacter* p_char = pTarget->getTargetUnit<uCharacter>();
    bool ret = false;
    if (p_char != nullptr) {
        ret = p_char->isObjStatus(0x2000);
    }
    return ret;
}

bool cPawnActInterIO::checkFunAttackLv(cAITargetInfo* pTarget, void* pParam) {
    u32* p_max_lv = static_cast<u32*>(pParam);
    uCharacter* p_char = pTarget->getTargetUnit<uCharacter>();
    if (p_char == nullptr) {
        return false;
    }
    if (!p_char->isObjStatus(0x2000)) {
        return false;
    }
    const u32 em_lv = p_char->getLv();
    if (em_lv > *p_max_lv) {
        *p_max_lv = em_lv;
        return true;
    }
    return false;
}

MtObject* cPawnActInterBase::MyDTI::newInstance() const {
    return new (16u) cPawnActInterBase;
}

cPawnActInterBase::~cPawnActInterBase() {
}

ACTINTER_CODERET cPawnActInterBase::initInter(cPawnActInterIO& param, uCharacter& owner) {
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterBase::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    return ACTINTER_CODERET_END;
}

void cPawnActInterBase::endInter() {
}

bool cPawnActInterBase::isEnableActInterPre(uCharacter& owner) const {
    return true;
}

bool cPawnActInterBase::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    return true;
}

void cPawnActInterBase::load(MtDataReader& r) {
    nDDOIO::readData(r, mLifeFrame);
    nDDOIO::readData(r, mDisableNotice);
}

void cPawnActInterBase::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mLifeFrame);
    nDDOIO::writeData(w, mDisableNotice);
}

void cPawnActInterBase::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) bool cPawnActInterBase::moveActionGoto(cPawnActInterIO& param, uCharacter& owner, const MtVector3& targetPos, f32 range, f32 speed) {
    DDON_STUB("cPawnActInterBase::moveActionGoto")
    return {};
}

bool cPawnActInterBase::moveActionGotoRouteInfoAction(cPawnActInterIO& param, uCharacter& owner) {
    if (owner.isObjStatus(48)) {
        MtVector3 vec_z(owner.getWorldMatrix(-1).m[2].normalizeFast());
        f32 angle = nDDOMath::getAngleFromVector(vec_z);
        setResultMove(param, owner, angle, 1.0f);
        return true;
    }
    MtVector3 target_pos;
    u32 route_info_id = getRouteInfo(&target_pos, owner);
    if (route_info_id == 0) {
        return false;
    }
    f32 angle = nDDOMath::calcXZAngle(owner.getWorldPos(), target_pos);
    if (route_info_id == 1 || route_info_id == 2) {
        if (owner.isObjStatus(1)) {
            setResultActNo(param, owner, 11, angle);
        } else {
            setResultMove(param, owner, angle, 1.0f);
        }
        return true;
    }
    return false;
}

bool cPawnActInterBase::moveActionGotoLadder(cPawnActInterIO& param, uCharacter& owner, const stMoveAngleRet& ret) {
    u32 act_no = getAIOwnerActionNo(owner);
    switch (act_no) {
    case nHuman::ACT_CATCH_LADDER_BOT:
        param.mOnLadder = cPawnActInterIO::LADDER_CTRL_UP;
        return true;
    case nHuman::ACT_GETOFF_LADDER:
    case nHuman::ACT_GETOFF_LADDER_SUMMIT:
        param.mOnLadder = cPawnActInterIO::LADDER_CTRL_NONE;
        return true;
    case nHuman::ACT_CATCH_LADDER_TOP:
        param.mOnLadder = cPawnActInterIO::LADDER_CTRL_DN;
        return true;
    case nHuman::ACT_CLIMB_LADDER_LOOP:
    case nHuman::ACT_SLIDE_LADDER:
        if (param.mInParam.mThinkBattleStatus == 1) {
            setResultWarp(param, owner, ret.nextPos);
            return true;
        }
        if (param.mOnLadder == cPawnActInterIO::LADDER_CTRL_NONE) {
            bool ladder_up = false;
            cpPathFinding* p_trace = owner.getPathFindingPtr();
            if (p_trace) {
                const cAIRouteInfoParts* p_climb = p_trace->searchTargetRoteInfo(4);
                const cAIRouteInfoParts* p_dismount = p_trace->searchTargetRoteInfo(5);
                if (p_climb && p_dismount) {
                    if (p_climb < p_dismount) {
                        param.mOnLadder = cPawnActInterIO::LADDER_CTRL_UP;
                        return true;
                    }
                } else if (p_climb) {
                    ladder_up = true;
                }
            }
            if (ladder_up) {
                param.mOnLadder = cPawnActInterIO::LADDER_CTRL_UP;
            } else {
                param.mOnLadder = cPawnActInterIO::LADDER_CTRL_DN;
            }
        } else if (param.mOnLadder == cPawnActInterIO::LADDER_CTRL_UP) {
            cpPathFinding* p_trace = owner.getPathFindingPtr();
            if (p_trace) {
                const cAIRouteInfoParts* p_climb = p_trace->searchTargetRoteInfo(4);
                if (p_climb) {
                    param.mAIRetMoveInfo.type = cpInput::MV_RUN;
                    param.mAIRetMoveInfo.speed = 1.0f;
                    param.mAIRetMoveInfo.angle = owner.getAngle().y;
                    param.mAIRetMoveInfo.dir = nDDOMath::calcVelocityXZ(1.0f, param.mAIRetMoveInfo.angle);
                    param.mAIRetMoveInfo.lvLX = 0.0f;
                    param.mAIRetMoveInfo.lvLY = 1.0f;
                    param.mAIRetMoveInfo.lvRX = 0.0f;
                    param.mAIRetMoveInfo.lvRY = 0.0f;
                } else {
                    param.mOnLadder = cPawnActInterIO::LADDER_CTRL_DN;
                }
            } else {
                param.mOnLadder = cPawnActInterIO::LADDER_CTRL_DN;
            }
        } else if (param.mOnLadder == cPawnActInterIO::LADDER_CTRL_DN) {
            if (owner.getWorldPos().y > ret.nextPos.y) {
                cpInput::unBtnInfo btn_on;
                cpInput::unBtnInfo btn_trg;
                btn_on.raw = 0;
                btn_on.touch = 1;
                btn_on.lift = 1;
                btn_trg.raw = 0;
                setResultBtnDirect(param, owner, btn_on, btn_trg);
                param.mAIRetMoveInfo.type = cpInput::MV_RUN;
                param.mAIRetMoveInfo.speed = 1.0f;
                param.mAIRetMoveInfo.angle = nDDOMath::calcAngLimit(owner.getAngle().y - 3.14159298f);
                param.mAIRetMoveInfo.dir = nDDOMath::calcVelocityXZ(1.0f, param.mAIRetMoveInfo.angle);
                param.mAIRetMoveInfo.lvLX = 0.0f;
                param.mAIRetMoveInfo.lvLY = -1.0f;
                param.mAIRetMoveInfo.lvRX = 0.0f;
                param.mAIRetMoveInfo.lvRY = 0.0f;
            } else {
                param.mOnLadder = cPawnActInterIO::LADDER_CTRL_UP;
            }
        }
        return true;
    default:
        return false;
    }
}

bool cPawnActInterBase::moveActionGotoOmBreak(cPawnActInterIO& param, uCharacter& owner, f32 angle) {
    uDDOModel* p_chk_unit = param.mInParam.mpAttackTestHitUnit;
    if (p_chk_unit == nullptr) {
        return false;
    }
    if (!p_chk_unit->isOmModel()) {
        return false;
    }
    uOmModel* p_om = static_cast<uOmModel*>(p_chk_unit);
    u32 check_unit_uid = p_om->getUnitParam();
    if (!sOmManager::getInstance()->isBreakable(check_unit_uid)) {
        return false;
    }
    if (!nDDOMath::isFront(owner.getWorldPos(), p_om->getWorldPos(), angle, 1.57079649f)) {
        return false;
    }
    cpInput* p_input = owner.getInputPtr();
    if (p_input == nullptr) {
        return false;
    }
    
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() == 4) {
        if (p_input->mBtnInfo.old.attack2) {
            return false;
        }
    } else {
        if (p_input->mBtnInfo.old.attack1) {
            return false;
        }
    }
    
    const auto isOnCancelSeq = [](uCharacter& owner, u32 seq, bool def, MOT_TYPE s) {
        cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
        if (p_seq == nullptr) {
            return def;
        }
        return p_seq->checkSequence(seq, nHuman::SEQ_PAGE_CANCEL_SEQ, s);
    };
    if (!isOnCancelSeq(owner, nHuman::SEQ_C_NORMAL_ATTACK, false, MOT_BASE)) {
        return false;
    }
    
    if (context.getJob() == 4) {
        param.mAIRetBtnInfo.attack2 = 1;
    } else {
        param.mAIRetBtnInfo.attack1 = 1;
    }
    if (context.getJob() == 6) {
        MtVector3 om_pos = p_om->getWorldPos();
        owner.setTargetPos(om_pos);
    }
    
    f32 mv_angle = nDDOMath::calcXZAngle(owner.getWorldPos(), p_om->getWorldPos());
    setResultAngle(param, owner, mv_angle);
    return true;
}

f32 cPawnActInterBase::moveActionGotoEscapeLadder(cPawnActInterIO& param, uCharacter& owner, const stMoveAngleRet& ret) {
    uDDOModel* p_chk_unit = param.mInParam.mpCheckHitUnit;
    if (p_chk_unit == nullptr) {
        return ret.nextAngleY;
    }
    if (!p_chk_unit->isOmModel()) {
        return ret.nextAngleY;
    }
    uOmModel* p_om = static_cast<uOmModel*>(p_chk_unit);
    if (!(p_om->mOmComp.mUseComponent & 0x40)) {
        return ret.nextAngleY;
    }
    cpPathFinding* p_trace = owner.getPathFindingPtr();
    if (p_trace != nullptr) {
        const cAIRouteInfoParts* p_climb = p_trace->searchTargetRoteInfo(4);
        if (p_climb != nullptr) {
            return ret.nextAngleY;
        }
        const cAIRouteInfoParts* p_dismount = p_trace->searchTargetRoteInfo(5);
        if (p_dismount != nullptr) {
            return ret.nextAngleY;
        }
    }
    if (!nDDOMath::isFront(owner.getWorldPos(), p_om->getWorldPos(), ret.nextAngleY, 1.5707965f)) {
        return ret.nextAngleY;
    }
    f32 lader_to_angle = nDDOMath::getTargetRadianY(owner.getWorldPos(), p_om->getWorldPos());
    f32 sub_rad = nDDOMath::getRadianDifference(ret.nextAngleY, lader_to_angle);
    f32 angle;
    if (sub_rad > 0.0f) {
        angle = lader_to_angle + 1.5707965f;
    } else {
        angle = lader_to_angle - 1.5707965f;
    }
    return angle;
}

void cPawnActInterBase::setResultMove(cPawnActInterIO& param, uCharacter& owner, f32 angle, f32 speed) {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    cpInput* p_input = static_cast<cpInput*>(owner.getRootComponent()->find(cpInput::DTI, true, true));
    if (p_input == nullptr) {
        return;
    }
    setResultMoveInfo(param, owner, angle, speed);
    if (param.mAIRetMoveInfo.type == cpInput::MV_RUN && speed > 1.0f) {
        if (nDDOMath::getRadianDifference(owner.getAngle().y, angle) < 0.261799425f) {
            param.mAIRetBtnInfo.dash = 1;
        }
    }
    if (!param.mAIRetBtnInfo.dash) {
        u32 act_no = getAIOwnerActionNo(owner);
        if (act_no == nHuman::ACT_DASH) {
            param.mAIRetMoveInfo.speed = 0.0f;
            param.mAIRetMoveInfo.type = cpInput::MV_NONE;
        }
    }
}

bool cPawnActInterBase::calcMoveActionGoto(cPawnActInterIO& param, uCharacter& owner, MtVector3* pDstOfsPos, const cPawnEnableArea& area, f32 range, u32 targetIdx, f32 speed) {
    extern MtVector3 calcFrontPos(f32, const MtVector3&, f32);
    extern bool calcTargetPosAimScr(MtVector3*, const MtVector3&, uDDOModel&, u32);
    MtVector3 center_pos;
    if (!param.calcTargetOfsPos(&center_pos, targetIdx)) {
        return false;
    }
    MtVector3 mv_pos;
    if (!calcTargetPosAimScr(&mv_pos, center_pos, owner, 0)) {
        mv_pos = center_pos;
    }
    if (area.isEnableArea(owner, mv_pos, 0.0f)) {
        return false;
    }
    if (pDstOfsPos != nullptr) {
        f32 min_xz = area.mMinXZ;
        f32 max_xz = area.mMaxXZ;
        if (max_xz - min_xz > range * 2.0f) {
            max_xz -= range;
            min_xz += range;
        }
        f32 to_own_angle = nDDOMath::getTargetRadianY(owner.getWorldPos(), mv_pos);
        f32 move_len = min_xz + (max_xz - min_xz) * 0.5f;
        *pDstOfsPos = calcFrontPos(to_own_angle, mv_pos, move_len);
    }
    return true;
}

bool cPawnActInterBase::moveCmnAngle(cPawnActInterIO& param, uCharacter& owner, const MtVector3& targetPos) {
    if (nDDOMath::isInSideXZ(owner.getWorldPos(), targetPos, 10.0f, -1.0f)) {
        return true;
    }
    if (nDDOMath::isInSideXZ(owner.getWorldPos(), targetPos, 50.0f, -1.0f)) {
        f32 angle = nDDOMath::calcXZAngle(targetPos, owner.getWorldPos());
        setResultMove(param, owner, angle, 1.0f);
    } else {
        if (nDDOMath::isFront(owner.getWorldPos(), targetPos, owner.getAngle().y, 0.261799425f)) {
            return true;
        }
        f32 angle = nDDOMath::calcXZAngle(owner.getWorldPos(), targetPos);
        setResultAngle(param, owner, angle);
    }
    return false;
}

void cPawnActInterBase::setResultAngle(cPawnActInterIO& param, uCharacter& owner, f32 angle) {
    cpInput* p_input = static_cast<cpInput*>(owner.mComponentMgr.getRootComponent()->find(cpInput::DTI, true, true));
    if (p_input != nullptr) {
        param.mAIRetMoveInfo.angle = angle;
        param.mAIRetMoveInfo.dir = nDDOMath::calcVelocityXZ(1.0f, angle);
        param.mAIRetMoveInfo.speed = 0.5f;
        param.mAIRetMoveInfo.type = cpInput::MV_WALK;
        angle -= owner.getAngle().y;
        param.mAIRetMoveInfo.lvLX = sinf(angle);
        param.mAIRetMoveInfo.lvLY = cosf(angle);
    }
}

bool cPawnActInterBase::moveArrowChange(cPawnActInterIO& param, uCharacter& owner, u32 arrowGroup, u32& localRno) {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    extern u32 getAIPawnActGroupFromUseArrow(uCharacter&);
    enum {
        RNO_INIT = 0,
        RNO_CHG = 1,
        RNO_WAIT = 2,
        RNO_CHG2 = 3,
        RNO_WAIT2 = 4,
        RNO_NUM = 5,
    };
    if (!owner.isHuman()) {
        return false;
    }
    const uHuman* pHuman = static_cast<const uHuman*>(&owner);
    if (sPlayerManager::getInstance()->isItemSeal(pHuman)) {
        return false;
    }
    u32 now_arrow_group = getAIPawnActGroupFromUseArrow(owner);
    if (now_arrow_group == arrowGroup) {
        return false;
    }
    u32 act_no;
    switch (localRno) {
    case RNO_INIT:
        if (param.mInParam.mActionArrowChgWaitTimer > 0.0f) {
            return false;
        }
        localRno = RNO_CHG;
    case RNO_CHG:
    case RNO_CHG2:
        act_no = getAIOwnerActionNo(owner);
        if (act_no != nHuman::ACT_JOB_03_ARROW_CHANGE && act_no != nHuman::ACT_JOB_03_ARROW_CHANGE_AIR) {
            setResultActNo(param, owner, nHuman::ACT_JOB_03_ARROW_CHANGE);
            break;
        }
        localRno++;
    case RNO_WAIT:
    case RNO_WAIT2:
        act_no = getAIOwnerActionNo(owner);
        if (act_no != nHuman::ACT_JOB_03_ARROW_CHANGE && act_no != nHuman::ACT_JOB_03_ARROW_CHANGE_AIR) {
            localRno++;
        }
        break;
    default:
        return false;
    }
    return true;
}

f32 cPawnActInterBase::calcMoveSpeed(cPawnActInterIO& param, uCharacter& owner, const MtVector3& targetPos) {
    f32 speed;
    if (calcMoveSpeedFromInParam(&speed, param, owner, targetPos)) {
        return speed;
    }
    u32 act_no = ::getAIOwnerActionNo(owner);
    MtVector3 len_vec = owner.getWorldPos() - targetPos;
    f32 len = len_vec.length();
    f32 stamina_rate = ::getAIPawnStaminaRate(owner);
    cpHugeble* p_hugeble = owner.mpHugeble;
    if (p_hugeble && p_hugeble->isHugeble()) {
        speed = 1.5f;
        if (len < 300.0f) {
            return 1.0f;
        } else if (act_no == 7) {
            if (stamina_rate <= 0.2f) {
                speed = 1.0f;
            }
        } else {
            if (stamina_rate < 0.4f) {
                speed = 1.0f;
            }
        }
    } else if (param.mInParam.mThinkBattleStatus != 1) {
        if (act_no == 7) {
            if (len < 300.0f) {
                speed = 0.5f;
            } else {
                if (stamina_rate <= 0.2f) {
                    speed = 1.0f;
                } else {
                    speed = 1.5f;
                }
            }
        } else {
            if (act_no == 3) {
                if (len < 400.0f) {
                    return 0.5f;
                }
            } else if (len < 300.0f) {
                return 0.5f;
            }
            if (!(stamina_rate >= 0.4f)) {
                speed = 1.0f;
            } else {
                uCharacter* p_master = param.mInParam.mpMasterCharacter;
                speed = 1.0f;
                if (p_master) {
                    u32 master_act_no = ::getAIOwnerActionNo(*p_master);
                    speed = master_act_no == 7 ? 1.5f : 1.0f;
                }
                if (len > 2500.0f) {
                    speed = 1.5f;
                }
            }
        }
    } else if (act_no == 7) {
        if (stamina_rate >= 0.2f) {
            speed = 1.5f;
        } else {
            speed = 1.0f;
        }
    } else if (!(stamina_rate >= 0.4f)) {
        return 1.0f;
    } else {
        uCharacter* p_master = param.mInParam.mpMasterCharacter;
        speed = 1.0f;
        if (p_master) {
            u32 master_act_no = ::getAIOwnerActionNo(*p_master);
            speed = master_act_no == 7 ? 1.5f : 1.0f;
        }
        if (len > 4000.0f) {
            speed = 1.5f;
        }
    }
    return speed;
}

bool cPawnActInterBase::isEnableEmClimbContinue(cPawnActInterIO& param, uCharacter& owner) const {
    extern bool isHaveClimbAttackAction(uDDOModel&);
    extern bool isAIPawnTargetCanYusaburi(uEnemy&);
    uDDOModel* pTarget = param.getTargetUnitDDO(0);
    if (pTarget == nullptr) {
        return false;
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return false;
    }
    if (p_pl_info->mBaseInfo.mStamina_pri < 100.0f) {
        return false;
    }
    if (!isHaveClimbAttackAction(owner)) {
        if (!pTarget->isEnemy()) {
            return false;
        }
        uEnemy* p_em = static_cast<uEnemy*>(pTarget);
        const nEnemy::EM_BASIC_INFO& em_info = nEnemy::emBaseInfoTbl[static_cast<u32>(p_em->mEnemyResID)];
        if (em_info.hangType != nEnemy::HANG_TYPE_CLIMBED) {
            return false;
        }
        if (!p_em->isRageNow()) {
            return false;
        }
        if (!isAIPawnTargetCanYusaburi(*p_em)) {
            return false;
        }
    }
    cpPawnThink* p_pw_think = owner.getPawnThinkPtr();
    if (p_pw_think != nullptr) {
        f32 time = p_pw_think->getTargetClimbYorokeTimer();
        if (time > 0.0f) {
            return false;
        }
    }
    return true;
}

bool cPawnActInterBase::isEnableSkillRange(cPawnActInterIO& param, uCharacter& owner, u32 actNo) const {
    extern cAIPawnSkillParamNode* getAIPawnSkillParamNode(uCharacter&, u32);
    if (actNo == 0xFFFFFFFF) {
        return false;
    }
    cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(owner, actNo);
    if (p_node == nullptr) {
        return false;
    }
    MtVector3 target_pos;
    if (!param.calcTargetOfsPos(&target_pos, 0)) {
        return false;
    }
    f32 range = param.getTargetRange(0);
    return p_node->isInRange(owner.getWorldPos(), target_pos, range, true);
}

void cPawnActInterBase::getActionBtn(cPawnActInterIO& param, uCharacter& owner, u32 actNo, cpInput::unBtnInfo& dstTrg, cpInput::unBtnInfo& dstOn, bool isReady) {
    extern u32 getCustomSkillPalletPos(const uCharacter&, u32);
    cAIPawnSkillParamNode* p_node = ::getAIPawnSkillParamNode(owner, actNo);
    if (p_node == nullptr) {
        return;
    }
    u32 in_info = isReady ? p_node->mInputInfoReady : p_node->mInputInfo;
    switch (in_info) {
    case 4:
        dstTrg.jump = 1;
        dstTrg.catapultCancel = 1;
        dstTrg.actCancel = 1;
        break;
    case 1:
        dstTrg.attack1 = 1;
        break;
    case 2:
        dstTrg.attack2 = 1;
        break;
    case 12:
        dstTrg.touch = 1;
        dstTrg.lift = 1;
        break;
    case 5:
        dstOn.mainWeapon = 1;
        break;
    case 13:
        dstOn.mainWeapon = 1;
        dstTrg.shoot = 1;
        break;
    case 6:
        dstOn.subWeapon = 1;
        break;
    case 7:
        dstOn.subWeapon = 1;
        dstTrg.shoot = 1;
        break;
    case 8:
        dstOn.mainWeapon = 1;
        dstTrg.special0 = 1;
        dstTrg.touch = 1;
        dstTrg.lift = 1;
        dstTrg.catapult = 1;
        break;
    case 9:
        dstOn.subWeapon = 1;
        dstTrg.special1 = 1;
        dstTrg.touch = 1;
        dstTrg.lift = 1;
        break;
    case 10:
        dstOn.mainWeapon = 1;
        dstTrg.special2 = 1;
        dstTrg.jump = 1;
        dstTrg.escape = 1;
        break;
    case 11:
        dstOn.subWeapon = 1;
        dstTrg.special3 = 1;
        dstTrg.jump = 1;
        break;
    case 3:
        if (owner.isHuman()) {
            u32 skill_pos = getCustomSkillPalletPos(owner, actNo);
            switch (skill_pos) {
            case 1:
                dstOn.mainWeapon = 1;
                dstTrg.attack1 = 1;
                dstTrg.customSkill0 = 1;
                break;
            case 2:
                dstOn.mainWeapon = 1;
                dstTrg.attack2 = 1;
                dstTrg.customSkill1 = 1;
                break;
            case 3:
                dstOn.subWeapon = 1;
                dstTrg.attack1 = 1;
                dstTrg.customSkill2 = 1;
                break;
            case 4:
                dstOn.subWeapon = 1;
                dstTrg.attack2 = 1;
                dstTrg.customSkill3 = 1;
                break;
            }
        }
        if (!isReady) {
            getActionBtn(param, owner, actNo, dstTrg, dstOn, true);
        }
        break;
    }
}

void cPawnActInterBase::setResultActNoInput(cPawnActInterIO& param, uCharacter& owner, u32 actNo, f32 angle, bool useAngle, bool isReady, bool isForceOn) {
    cpInput::unBtnInfo btn_on;
    cpInput::unBtnInfo btn_trg;
    cpInput::unBtnInfo btn_trg_tmp;
    btn_on.raw = 0;
    btn_trg_tmp.raw = 0;
    getActionBtn(param, owner, actNo, btn_trg_tmp, btn_on, isReady);
    btn_trg.raw = isForceOn ? btn_trg_tmp.raw : convInputTrg(owner, btn_trg_tmp.raw);
    param.mAIRetBtnInfo.raw = btn_trg.raw | btn_on.raw;
    if (useAngle) {
        setResultMoveInfo(param, owner, angle, 1.0f);
    }
}

void cPawnActInterBase::setResultActNoPos(cPawnActInterIO& param, uCharacter& owner, u32 actNo, const MtVector3& pos, bool isReady, bool isForceOn) {
    extern MtVector3 calcFrontPos(f32, const MtVector3&, f32);
    f32 angle;
    bool use_angle;
    MtVector3 target_pos;
    if (!nDDOMath::isInSideXZ(owner.getWorldPos(), pos, 20.0f, -1.0f)) {
        angle = nDDOMath::calcXZAngle(owner.getWorldPos(), pos);
        use_angle = true;
        target_pos = pos;
    } else {
        angle = owner.getAngle().y;
        use_angle = false;
        target_pos = calcFrontPos(angle, owner.getWorldPos(), 10.0f);
    }
    setResultActNoInput(param, owner, actNo, angle, use_angle, isReady, isForceOn);
    owner.setTargetPos(target_pos);
    cContextInterface& context = owner.getContextInterface();
    context.setTargetPos(target_pos);
}

void cPawnActInterBase::setResultMoveInfo(cPawnActInterIO& param, uCharacter& owner, f32 angle, f32 speed) {
    param.mAIRetMoveInfo.angle = angle;
    param.mAIRetMoveInfo.dir = nDDOMath::calcVelocityXZ(1.0f, angle);
    param.mAIRetMoveInfo.speed = speed < 1.0f ? speed : 1.0f;
    if (speed < 0.3f) {
        param.mAIRetMoveInfo.type = 0;
    } else if (speed < 0.9f) {
        param.mAIRetMoveInfo.type = 1;
    } else {
        param.mAIRetMoveInfo.type = 2;
    }
    f32 relative = angle - owner.getAngle().y;
    param.mAIRetMoveInfo.lvLX = sinf(relative);
    param.mAIRetMoveInfo.lvLY = cosf(relative);
}

MtVector3 cPawnActInterBase::calcBowNetAimPos(cPawnActInterIO& param, uCharacter& owner, const MtVector3& pos) {
    if (!owner.isHuman()) {
        return pos;
    }
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() != nHuman::JOB_ID_03) {
        return pos;
    }
    uHuman* p_hm = static_cast<uHuman*>(&owner);
    MtVector3 aim_pos(p_hm->getBowNetAimPos());
    f32 sub_range = nDDOMath::getLengthXZ(aim_pos, pos);
    if (sub_range <= FLT_EPSILON) {
        return pos;
    }
    if (sub_range > 100000000.0f) {
        return pos;
    }
    cpJob03* p_job03 = p_hm->mpJob03;
    f32 range_spd = p_job03->getRangeSpeed() * owner.getDeltaTime();
    if (range_spd < FLT_EPSILON) {
        return pos;
    }
    if (range_spd > sub_range) {
        return pos;
    }
    MtVector3 sub_pos = pos - aim_pos;
    sub_pos.y = 0.0f;
    if (sub_pos.lengthSq() < FLT_EPSILON) {
        return pos;
    }
    MtVector3 add_pos = sub_pos * sub_range;
    MtVector3 ret_pos = aim_pos + add_pos;
    return ret_pos;
}

void cPawnActInterBase::setResultBowNetAimPos(cPawnActInterIO& param, uCharacter& owner, const MtVector3& pos, bool upShot) {
    if (!owner.isHuman()) {
        return;
    }
    uHuman* p_hm = static_cast<uHuman*>(&owner);
    MtVector3 ret_pos;
    if (param.mBowAimInit) {
        ret_pos = calcBowNetAimPos(param, owner, pos);
    } else {
        ret_pos = pos;
        param.mBowAimInit = true;
    }
    MtVector3 own_pos = owner.getWorldPos();
    MtVector3 sub_pos = ret_pos - own_pos;
    sub_pos.y = 0.0f;
    f32 len_sq = sub_pos.lengthSq();
    if (len_sq < FLT_EPSILON) {
        ret_pos = owner.getWorldPos() + owner.getAngle() * 10.0f;
    }
    p_hm->setBowNetAimPos(ret_pos);
    if (upShot) {
        cContextInterface& context = owner.getContextInterface();
        if (context.getJob() == nHuman::JOB_ID_03) {
            uHuman* p_hm = static_cast<uHuman*>(&owner);
            cpJob03* p_job03 = p_hm->mpJob03;
            f32 old_range = p_job03->getPawnRange();
            f32 now_range = nDDOMath::getLengthXZ(ret_pos, own_pos);
            f32 range_spd = p_job03->getRangeSpeed() * owner.getDeltaTime();
            f32 sub_val;
            if (now_range > old_range) {
                sub_val = now_range - old_range;
                sub_val = sub_val < range_spd ? sub_val : range_spd;
                p_job03->setPawnRange(old_range + sub_val);
            } else if (old_range > now_range) {
                sub_val = old_range - now_range;
                sub_val = sub_val < range_spd ? sub_val : range_spd;
                p_job03->setPawnRange(old_range - sub_val);
            }
        }
    }
}

void cPawnActInterBase::setResultMagLockOnTarget(cPawnActInterIO& param, uCharacter& owner, cGeneralPoint* pTarget) {
    if (pTarget == nullptr) {
        pTarget = param.getTargetGeneralPoint(0);
        if (pTarget == nullptr) {
            return;
        }
    }
    uDDOModel* p_target_chara = pTarget->getDDOModelOwner();
    if (p_target_chara != nullptr) {
        cpShlShotCtrl* p_shl_ctrl = owner.getShlShotCtrlPtr();
        if (p_shl_ctrl != nullptr) {
            p_shl_ctrl->setPawnTargetUId(p_target_chara->getUnitParam());
            p_shl_ctrl->setPawnLockOnIndex(pTarget->mObjectID);
        }
    }
}

MtObject* cPawnActInterDisableMgr::MyDTI::newInstance() const {
    return new (16u) cPawnActInterDisableMgr;
}

void* cPawnActInterDisableMgr::operator new(size_t sz, u32 align) {
    return cPawnActInterDisableMgr::getAllocator()->memAlloc(sz, align, cPawnActInterDisableMgr::DTI.getID());
}

cPawnActInterDisableMgr::cPawnActInterDisableMgr() {
}

void cPawnActInterDisableMgr::updatePawnActInterDisableMgr(f32 deltaTime) {
    for (u32 i = 0; i < 16; i++) {
        updateNode(mNodes[i], deltaTime);
    }
}

void cPawnActInterDisableMgr::updatePtr() {
    for (u32 i = 0; i < 16; i++) {
        nDDOUtility::updateUnitPtr<uCoord>(&mNodes[i].mpTargetUnit);
    }
}

__attribute__((weak)) MtObject* cPawnActInterface::MyDTI::newInstance() const {
    DDON_STUB("cPawnActInterface::MyDTI::newInstance")
    return nullptr;
}

cPawnActInterface::cPawnActInterface() {
    DDON_STUB("cPawnActInterface::cPawnActInterface")
    /* stub */
}

__attribute__((weak)) void cPawnActInterface::resetActInter() {
    DDON_STUB("cPawnActInterface::resetActInter")
    /* stub */
}

cPawnActInterface::~cPawnActInterface() {
}

cPawnActInterBase* cPawnActInterface::getActiveActInter() {
    if (mActInterStep < mActIntersMain.mLength) {
        return static_cast<cPawnActInterBase*>(mActIntersMain.mpArray[mActInterStep]);
    } else {
        return nullptr;
    }
}

void cPawnActInterface::addPawnActInterPre(cPawnActInterBase* pCode) {
    if (pCode == nullptr) {
        return;
    }
    u32 t0 = mActIntersPre.mLength;
    u32 t1 = mActIntersPre.mBufsiz;
    if (t0 < t1) {
        mActIntersPre.mLength = t0 + 1u;
        mActIntersPre.mpArray[t0] = static_cast<MtObject*>(pCode);
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mActIntersPre.mpArray), static_cast<size_t>(mActIntersPre.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mActIntersPre.mpArray));
        mActIntersPre.mpArray = static_cast<MtObject* *>(t2);
        mActIntersPre.mBufsiz = t1 + 32u;
        u32 t3 = mActIntersPre.mLength;
        mActIntersPre.mLength = t3 + 1u;
        mActIntersPre.mpArray[t3] = static_cast<MtObject*>(pCode);
    }
}

void cPawnActInterface::addPawnActInter(cPawnActInterBase* pCode) {
    if (pCode == nullptr) {
        return;
    }
    u32 t0 = mActIntersMain.mLength;
    u32 t1 = mActIntersMain.mBufsiz;
    if (t0 < t1) {
        mActIntersMain.mLength = t0 + 1u;
        mActIntersMain.mpArray[t0] = static_cast<MtObject*>(pCode);
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mActIntersMain.mpArray), static_cast<size_t>(mActIntersMain.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mActIntersMain.mpArray));
        mActIntersMain.mpArray = static_cast<MtObject* *>(t2);
        mActIntersMain.mBufsiz = t1 + 32u;
        u32 t3 = mActIntersMain.mLength;
        mActIntersMain.mLength = t3 + 1u;
        mActIntersMain.mpArray[t3] = static_cast<MtObject*>(pCode);
    }
}

void cPawnActInterface::reqBreakActInter() {
    if (mActInterStep < mActIntersMain.length()) {
        cPawnActInterBase* t0 = static_cast<cPawnActInterBase*>(mActIntersMain.getBuffer()[mActInterStep]);
        if (t0 != nullptr) {
            breakActInterCode(t0);
            disableActIter();
        }
    }
}

void cPawnActInterface::updateActInterface(uCharacter& owner) {
    if (!mActInterUpdate) {
        return;
    }
    cpInput* p_input = owner.getInputPtr();
    if (p_input != nullptr) {
        p_input->mBtnInfo.old.raw = p_input->mBtnInfo.on.raw;
        p_input->resetPadOnTrg();
        p_input->mBtnInfo.on.raw = mActInterIO.mAIRetBtnInfo.raw;
        p_input->mBtnInfo.trg.raw = p_input->mBtnInfo.on.raw & ~p_input->mBtnInfo.old.raw;
        p_input->mBtnInfo.rel.raw = ~p_input->mBtnInfo.on.raw & p_input->mBtnInfo.old.raw;
        p_input->mMoveInfo = mActInterIO.mAIRetMoveInfo;
    
        f32 rel_angle = p_input->mMoveInfo.angle - owner.getAngle().y;
        rel_angle = nDDOMath::clampRadian(rel_angle);
        p_input->mMoveInfo.relativeAngle = rel_angle;
        MtVector3 calcAngleOfsPos(f32 angleY, f32 len);
        p_input->mMoveInfo.relativeDir = calcAngleOfsPos(rel_angle, 1.0f);
    }
    
    if (mActInterIO.mAIRetReqWarp) {
        MtVector3 warp_ofs_pos = sWorldOffset::getInstance()->getOffsetPos(mActInterIO.mAIRetWarpRealPos);
        owner.resetPos(warp_ofs_pos);
        mActInterIO.mAIRetActNoReq = nHuman::ACT_PAWN_FOLLOW_WARP;
    }
    
    u32 req_act = static_cast<u32>(mActInterIO.mAIRetActNoReq);
    if (req_act != 0xffffffff) {
        if (isEnableRequestAction(mActInterIO, owner, req_act)) {
            cpActionRequest* p_act_req = owner.getActionRequestPtr();
            p_act_req->requestAction(req_act);
        }
    }
    
    mActInterUpdate = false;
}

__attribute__((weak)) bool cPawnActInterface::isEnableRequestAction(cPawnActInterIO& param, uCharacter& owner, u32 actNo) {
    DDON_STUB("cPawnActInterface::isEnableRequestAction")
    return {};
}

void cPawnActInterface::updateActInterfaceAfter(uCharacter& owner) {
    resetActInterResult();
    updateBeforeInput(owner);
    updateActInterfacePre(mActInterIO, owner);
    updateActInterfaceCore(mActInterIO, owner);
    updateAutoWeaponMode(mActInterIO, owner);
    updateAfterInput(owner);
    cPawnActInterBase* p_inter = getActiveActInter();
    if (p_inter != nullptr) {
        mActInterIO.mAIRetDisableNotice = p_inter->mDisableNotice;
    }
    if (isActInterEnd()) {
        if (mActInterIO.mInParam.mActionRequestFlag & 0x800) {
            mActInterIO.mAIRetOrderClear = true;
        }
        if (mActInterIO.mInParam.mActionRequestFlag & 0x400) {
            mActInterIO.mAIRetOrderActEnd = true;
        }
    }
    if (updateLifeTimer(owner)) {
        breakActInterCode(getActiveActInter());
        disableActIter();
    }
    mActInterUpdate = true;
}

void cPawnActInterface::updateActInterfacePre(cPawnActInterIO& param, uCharacter& owner) {
    if (mActInterNowCtrl.check(3)) {
        return;
    }
    u32 num = mActIntersPre.size();
    for (u32 i = 0; i < num; i++) {
        cPawnActInterBase* p_inter = mActIntersPre[i];
        if (p_inter == nullptr) {
            return;
        }
        ACTINTER_CODERET ret = p_inter->initInter(param, owner);
        if (ret == ACTINTER_CODERET_CONTINUE) {
            return;
        }
        if (ret == ACTINTER_CODERET_BREAK) {
            breakActInterCode(p_inter);
            disableActIter();
            return;
        }
        ret = p_inter->updateInter(param, owner);
        if (ret == ACTINTER_CODERET_CONTINUE) {
            return;
        }
        if (ret == ACTINTER_CODERET_BREAK) {
            breakActInterCode(p_inter);
            disableActIter();
            return;
        }
        p_inter->endInter();
    }
}

void cPawnActInterface::updateActInterfaceCore(cPawnActInterIO& param, uCharacter& owner) {
    if (mActInterNowCtrl.check(CTRL_FLAG_BREAK)) {
        return;
    }
    
    s32 loop_max = 32;
    do {
        cPawnActInterBase* p_inter = getActiveActInter();
        if (p_inter == nullptr) {
            break;
        }
    
        if (!mActInterNowCtrl.check(CTRL_FLAG_INIT)) {
            ACTINTER_CODERET ret = p_inter->initInter(param, owner);
            if (ret == ACTINTER_CODERET_CONTINUE) {
                return;
            }
            if (ret == ACTINTER_CODERET_BREAK) {
                breakActInterCode(p_inter);
                disableActIter();
                return;
            }
            mActInterNowCtrl.set(CTRL_FLAG_INIT);
        }
    
        if (!mActInterNowCtrl.check(CTRL_FLAG_UPDATE_END)) {
            ACTINTER_CODERET ret = p_inter->updateInter(param, owner);
            if (ret == ACTINTER_CODERET_CONTINUE) {
                return;
            }
            if (ret == ACTINTER_CODERET_BREAK) {
                breakActInterCode(p_inter);
                disableActIter();
                return;
            }
            mActInterNowCtrl.set(CTRL_FLAG_UPDATE_END);
        }
    
        p_inter->endInter();
        resetActInterCode();
        mActInterStep++;
    } while (loop_max-- > 0);
}

void cPawnActInterface::updateAutoWeaponMode(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnOnActiveCircleHealing(uCharacter&);
    extern bool isAIPawnOnActiveFieldAttack(uCharacter&);
    extern bool isAIPawnOnActiveFieldDefence(uCharacter&);
    extern bool isAIPawnOnActiveSoul(uCharacter&);
    if (owner.isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(&owner);
        if (pHuman->getActMgrPtr() != nullptr) {
            u32 act_no = pHuman->getActMgrPtr()->getActionNo();
            if (act_no >= nHuman::ACT_EMOTION_START && act_no <= nHuman::ACT_EMOTION_END) {
                return;
            }
        }
    }
    if (!mActInterOptFlag.check(OPT_FLAG_AUTO_DRAW_SWORD)) {
        if (param.mInParam.mActionRequestFlag & (1u << 8)) {
            mActInterIO.mAIRetDrawnSword = true;
        } else if (param.mInParam.mActionRequestFlag & (1u << 9)) {
            mActInterIO.mAIRetPaySword = true;
        }
        return;
    }
    if (isAIPawnOnActiveCircleHealing(owner)) {
        return;
    }
    if (isAIPawnOnActiveFieldAttack(owner)) {
        return;
    }
    if (isAIPawnOnActiveFieldDefence(owner)) {
        return;
    }
    if (isAIPawnOnActiveSoul(owner)) {
        return;
    }
    if (mActInterOptFlag.check(OPT_FLAG_AUTO_DRAW_SWORD)) {
        if (mActInterIO.mInParam.mThinkBattleStatus == 1) {
            mActInterIO.mAIRetDrawnSword = true;
        } else {
            mActInterIO.mAIRetPaySword = true;
        }
    }
}

void cPawnActInterface::updateAfterInput(uCharacter& owner) {
    cpInput* p_input = owner.getInputPtr();
    if (p_input == nullptr) {
        return;
    }
    if (owner.isObjStatus(1)) {
        if (mActInterIO.mAIRetDrawnSword || mActInterIO.mAIRetPaySword) {
            cContextInterface context = owner.getContextInterface();
            u16 custom_work = context.getCustomWork();
            bool chg_mode = false;
            if ((custom_work & nHuman::CUSTOM_WORK_DRAWING_SWORD) != 0) {
                chg_mode = mActInterIO.mAIRetPaySword;
            } else {
                chg_mode = mActInterIO.mAIRetDrawnSword;
            }
            if (chg_mode) {
                cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
                if ((p_seq != nullptr) ? p_seq->checkSequence(nHuman::SEQ_C_CHG_STAT, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE) : true) {
                    cpInput::unBtnInfo btn_trg;
                    btn_trg.raw = 0;
                    btn_trg.holdWpn = 1;
                    mActInterIO.mAIRetBtnInfo.raw |= btn_trg.raw & ~p_input->mBtnInfo.old.raw;
                    if (mActInterIO.mAIRetMoveInfo.type == cpInput::MV_RUN) {
                        mActInterIO.mAIRetMoveInfo.type = cpInput::MV_WALK;
                        mActInterIO.mAIRetMoveInfo.speed = 0.5f;
                    }
                }
            }
        }
    }
}

void cPawnActInterface::disableActIter() {
    f32 break_time = mActInterIO.mInParam.mActBreakDisableTime;
    if (break_time <= 0.0f) {
        return;
    }
    cPawnActInterDisableMgr* p_act_disable = mActInterIO.mInParam.mpPawnActInterDisableMgr;
    if (p_act_disable == nullptr) {
        return;
    }
    u32 target_idx = 0;
    u32 target_type = mActInterIO.mInParam.mTargetType;
    if (target_type == 2) {
        u32 uid = mActInterIO.mInParam.mTargetUID[target_idx];
        uBaseModel* p_model = nullptr;
        if (sSetManager::getInstance() != nullptr) {
            p_model = sSetManager::getInstance()->getLayoutUnit(uid);
        }
        if (p_model == nullptr) {
            p_model = sPlayerManager::getInstance()->getMyPlayer();
        }
        if (p_model->isKindOf(uDDOModel::DTI)) {
            uDDOModel* p_ddo_model = static_cast<uDDOModel*>(p_model);
            p_act_disable->addDisableActInter(mActInterIO.mInParam.mPawnActionID, p_ddo_model, break_time);
        }
    } else if (target_type == 3) {
        cGeneralPoint* p_gp = mActInterIO.mInParam.mTargetGeneralPoint[target_idx];
        p_act_disable->addDisableActInter(mActInterIO.mInParam.mPawnActionID, p_gp, break_time);
    } else {
        p_act_disable->addDisableActInter(mActInterIO.mInParam.mPawnActionID, break_time);
    }
}

MtObject* cPawnActInterFree::MyDTI::newInstance() const {
    return new (16u) cPawnActInterFree;
}

cPawnActInterFree::~cPawnActInterFree() {
}

MtObject* cPawnActInterMove::MyDTI::newInstance() const {
    return new (16u) cPawnActInterMove;
}

cPawnActInterMove::~cPawnActInterMove() {
}

void cPawnActInterMove::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    mMovePosType = r.readU32();
    mEnableRangeActNo = r.readS32();
    mNearRange = r.readF32();
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(&mOptFlag), t0 * 4u);
}

bool cPawnActInterMove::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    if (mOptFlag.check(10u)) {
        if (owner.uDDOModel::mIsHuman) {
            if (cContextInterface::getJob(owner.mContextInterface.mpContextInstance) == 9) {
                uHuman* pHm = static_cast<uHuman*>(&owner);
                if (pHm->mpJob09 != nullptr) {
                    return pHm->mpJob09->getPawnTargetBurstShl(pTarget) != nullptr;
                }
            }
        }
        return false;
    } else {
        return true;
    }
}

ACTINTER_CODERET cPawnActInterMove::initInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& mUseWire = param.mFreeU32[FREEU32_USE_WIRE];
    u32& mUseGrid = param.mFreeU32[FREEU32_USE_GRID];
    cAIGrid& mGridEnableRange = param.mFreeGrid[FREEGRID_ENABLE_RANGE];
    f32& mMvTgtCnt = param.mFreeF32[FREEF32_MV_TGT_CNT];
    f32& mMoveEndCheckTime = param.mFreeF32[FREEF32_MV_CK_MV_END];
    MtVector3& mMvTgtOldRealPos = param.mFreeRealPos[FREEVEC_MV_TGT_OLD];
    u32& mUseAdvArea = param.mFreeU32[FREEU32_USE_ADV_MOVE_AREA];
    if (mMovePosType == POS_TYPE_TARGET_NEAR_EX || mMovePosType == POS_TYPE_TARGET_NEAR_EX_BASE_ACT || mMovePosType == POS_TYPE_TARGET_NEAR_EX_USE_HEALING) {
        f32 tgt_range = param.getTargetRange(0);
        tgt_range = tgt_range > 50.0f ? tgt_range : 50.0f;
        stSkillRangeXZY atk_range;
        atk_range.MinRangeXZ = 0.0f;
        atk_range.MaxRangeXZ = 100.0f;
        atk_range.MinRangeY = -200.0f;
        atk_range.MaxRangeY = 200.0f;
        u32 act_no = mEnableRangeActNo;
        if (mMovePosType == POS_TYPE_TARGET_NEAR_EX_BASE_ACT || mMovePosType == POS_TYPE_TARGET_NEAR_EX_USE_HEALING) {
            act_no = param.mInParam.mActionBase;
        }
        if (act_no != 0xFFFFFFFF) {
            cAIPawnSkillParamNode* p_node = ::getAIPawnSkillParamNode(owner, act_no);
            if (p_node != nullptr) {
                p_node->calcSkillRange(&atk_range, owner.isObjStatus(1));
            }
        }
        param.mUserEnableArea.mMaxXZ = tgt_range + atk_range.MaxRangeXZ;
        param.mUserEnableArea.mMinXZ = tgt_range + atk_range.MinRangeXZ;
        param.mUserEnableArea.mMinY = atk_range.MinRangeY;
        param.mUserEnableArea.mMaxY = atk_range.MaxRangeY;
        switch (param.getTargetEnableAngleType(0)) {
        case 1:
            param.mUserEnableArea.mRadius = 3.14159298f / 3.0f;
            break;
        case 2:
        case 3:
            param.mUserEnableArea.mRadius = 3.14159298f * 2.0f / 3.0f;
            break;
        case 4:
            param.mUserEnableArea.mRadius = -3.14159298f / 3.0f;
            break;
        case 5:
            param.mUserEnableArea.mRadius = -3.14159298f / 2.0f;
            break;
        case 6:
            param.mUserEnableArea.mRadius = -3.14159298f * 2.0f / 3.0f;
            break;
        default:
            param.mUserEnableArea.mRadius = 0.0f;
            break;
        }
        if ((param.mInParam.mActionRequestFlag & 0x4000) == 0) {
            f32 grid_sz = (param.mUserEnableArea.mMaxXZ + 150.0f) * 2.0f;
            grid_sz = grid_sz < 4500.0f ? grid_sz : 4500.0f;
            mGridEnableRange.initGridLen(grid_sz, grid_sz);
        }
    }
    mUseWire = 0;
    mUseGrid = 0;
    mMvTgtCnt = 0.0f;
    mMvTgtOldRealPos = sWorldOffset::getInstance()->getRealPos(getMoveTargetPos(param, owner));
    mMoveEndCheckTime = 0.0f;
    mUseAdvArea = 0;
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterMove::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterMove::updateInter")
    return {};
}

MtVector3 cPawnActInterMove::calcFollowBattlePos(cPawnActInterIO& param, uCharacter& owner) {
    MtVector3 calcFrontPos(f32 angleY, const MtVector3& basePos, f32 len);
    bool calcTargetPosAimScr(MtVector3* pDstPos, const MtVector3& basePos, f32 upLen, f32 dnLen);
    cPawnEnableArea& follow_area = param.mInParam.mFollowAreaTarget;
    MtVector3 follow_pos = param.mInParam.mFollowAreaOfsPos;
    if (follow_area.isEnableArea(owner, follow_pos, 0.0f)) {
        return owner.getWorldPos();
    }
    
    if (1.1920929e-07f >= follow_area.mMinXZ) {
        return follow_pos;
    }
    
    MtVector3 own_pos = owner.getWorldPos();
    f32 len = nDDOMath::getLengthXZ(own_pos, follow_pos);
    if (len > follow_area.mMinXZ) {
        return follow_pos;
    }
    
    f32 height = own_pos.y - follow_pos.y;
    if (follow_area.mMinY > height || height > follow_area.mMaxY) {
        return follow_pos;
    }
    
    MtVector3 ret_pos;
    f32 angle = nDDOMath::calcXZAngle(follow_pos, own_pos);
    MtVector3 min_pos = calcFrontPos(angle, follow_pos, follow_area.mMinXZ + 75.0f);
    if (calcTargetPosAimScr(&ret_pos, min_pos, follow_area.mMaxY, -follow_area.mMinY)) {
        return ret_pos;
    }
    
    f32 add_xz = (follow_area.mMaxXZ - follow_area.mMinXZ) * 0.5f;
    MtVector3 center_pos = calcFrontPos(angle, follow_pos, follow_area.mMinXZ + add_xz);
    if (calcTargetPosAimScr(&ret_pos, center_pos, follow_area.mMaxY, -follow_area.mMinY)) {
        return ret_pos;
    }
    
    MtVector3 max_pos = calcFrontPos(angle, follow_pos, follow_area.mMaxXZ - 75.0f);
    if (calcTargetPosAimScr(&ret_pos, max_pos, follow_area.mMaxY, -follow_area.mMinY)) {
        return ret_pos;
    }
    
    return min_pos;
}

ACTINTER_CODERET cPawnActInterMove::updateInterEx(cPawnActInterIO& param, uCharacter& owner) {
    extern bool searchAIPawnPartyShl(MtTypedArray<uShlBase>&, u32, cAITargetInfoArray*);
    extern bool getTargetGoldBurstPos(MtVector3&, cPawnActInterIO&, uCharacter&);
    extern u32 getAIOwnerActionNo(uDDOModel&);
    u32& mRno = param.mFreeU32[FREEU32_MV_RNO];
    f32& mMvTimer = param.mFreeF32[FREEF32_MV_TIMER];
    f32& mMoveEndCheckTime = param.mFreeF32[FREEF32_MV_CK_MV_END];
    MtVector3& mGotoRealPos = param.mFreeRealPos[FREEVEC_MV_GOTO_POS];
    cAIGrid& mGridGoto = param.mFreeGrid[FREEGRID_GOTO_GRID];
    cAIGrid& mGridEnableRange = param.mFreeGrid[FREEGRID_ENABLE_RANGE];
    u32& mUseMoveAdvArea = param.mFreeU32[FREEU32_USE_ADV_MOVE_AREA];
    enum {
        ENABLE_VAL = 1,
        QUICK_CHARGE = 2,
        AREA_SUPPORT = 4,
    };
    struct stLocalFunc {
        cAIGrid* mpNoticeGrid;
        MtVector3 mTargetPos;
        f32 mMaxY;
        f32 mMinY;
        bool mConsiderFriend;
        f32 mAwayDistance;
        u32 mUID;
        static bool IsNearChkFunc(cAIGrid* pGrid, s32 gridIdx, s32 gridVal, const MtVector3& aimPos, void* pParam) {
            stLocalFunc* p_param = static_cast<stLocalFunc*>(pParam);
            cAIGrid* p_notice_grid = p_param->mpNoticeGrid;
            if (p_notice_grid == nullptr) {
                return false;
            }
            const s32* p_val = p_notice_grid->getGridValue(gridIdx);
            if (p_val != nullptr) {
                if (*p_val > 0) {
                    return false;
                }
            }
            MtVector3 y_check_pos;
            y_check_pos.x = aimPos.x;
            y_check_pos.y = p_param->mTargetPos.y;
            y_check_pos.z = aimPos.z;
            const f32 y_range = static_cast<sCollisionExt*>(sCollision::getInstance())->checkHeight(y_check_pos, 1, sCollisionExt::SCR_TARGET_FILTER_OBJ, 5000.0f);
            const f32 y_min = p_param->mMinY;
            const f32 y_max = p_param->mMaxY;
            if (y_min > y_range) {
                return false;
            }
            if (y_range > y_max) {
                return false;
            }
            sCollision::TriangleInfo info;
            sCollision::Param col_param(nCollision::cScrCommonFilter::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
            MtLineSegment line;
            line.p0 = p_param->mTargetPos;
            line.p1 = aimPos + ::nPawn::EYE_OFS;
            col_param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
            if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(line, false, &info, col_param) & 4) {
                return false;
            }
            if (p_param->mConsiderFriend) {
                for (u32 i = 0; i < 8; i++) {
                    const cContextInstHm* p_hm = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
                    if (p_hm == nullptr) {
                        continue;
                    }
                    uHuman* p_pl = sPlayerManager::getInstance()->getPlayer(p_hm);
                    if (p_pl == nullptr) {
                        continue;
                    }
                    if (p_pl->getUnitParam() == p_param->mUID) {
                        continue;
                    }
                    if (nDDOMath::isInSideXZ(aimPos, p_pl->getWorldPos(), p_param->mAwayDistance, -1.0f)) {
                        return false;
                    }
                }
            }
            return true;
        }
    };
    MtVector3 tgt_pos;
    if (mOptFlag.check(OPT_FLAG_GOLD_BURST)) {
        if (!getTargetGoldBurstPos(tgt_pos, param, owner)) {
            return ACTINTER_CODERET_BREAK;
        }
    } else {
        if (!param.calcTargetOfsPos(&tgt_pos, 0)) {
            return ACTINTER_CODERET_BREAK;
        }
    }
    const f32 tgt_angle = param.getTargetAngle(0);
    cPawnEnableArea& tmp_area = param.mUserEnableArea;
    MtVector3 owner_pos = owner.getWorldPos();
    MtVector3 mv_ofs_pos;
    updateInterReady(param, owner);
    switch (mRno) {
    case RNO_EX_INIT:
        if (mOptFlag.check(OPT_FLAG_AIR_SKIP) && (owner.mObjStatus & 2ul) != 0) {
            return ACTINTER_CODERET_END;
        }
        mRno = RNO_EX_CALC_ROUTE;
    case RNO_EX_CALC_ROUTE: {
        MtVector3 center_pos(tgt_pos);
        center_pos.y = owner_pos.y;
        mGridEnableRange.moveGridCenter(center_pos, false);
        mGridEnableRange.setGridValue(ENABLE_VAL, 0.0f, tmp_area, tgt_angle, center_pos, 0);
        if (mOptFlag.check(OPT_FLAG_CONSIDER_QUICK_CHARGE)) {
            MtTypedArray<uShlBase> shl_array;
            if (searchAIPawnPartyShl(shl_array, nShlBase::SHL_ID_JOB04_CS12, param.mInParam.mpPartyList)) {
                for (u32 i = 0; i < shl_array.length(); i++) {
                    uShlBase* pShl = shl_array.at(i);
                    if (pShl == nullptr) {
                        continue;
                    }
                    mGridEnableRange.setGridValue(QUICK_CHARGE, 0.0f, MtSphere(pShl->getWorldPos(), 100.0f), 4);
                }
            }
        }
        if (owner.getPawnThinkPtr()->getNowPrioThinkID() == cPrioThkCode::convID("BTL_COM")) {
            MtTypedArray<uShlBase> shl_array;
            if (searchAIPawnPartyShl(shl_array, nShlBase::SHL_ID_JOB10_CS08_BOOST, param.mInParam.mpPartyList)) {
                for (u32 i = 0; i < shl_array.length(); i++) {
                    uShlBase* pShl = shl_array.at(i);
                    if (pShl == nullptr) {
                        continue;
                    }
                    mGridEnableRange.setGridValue(AREA_SUPPORT, 0.0f, MtSphere(pShl->getWorldPos(), 600.0f), 4);
                }
            }
        }
        MtVector3 mv_ofs_pos;
        stLocalFunc local;
        local.mpNoticeGrid = param.mInParam.mpOwnerNoticeGrid;
        local.mTargetPos = tgt_pos;
        local.mMinY = tmp_area.mMinY;
        local.mMaxY = tmp_area.mMaxY;
        if (mOptFlag.check(OPT_FLAG_TGT_AWAY_FROM_FRIEND)) {
            local.mConsiderFriend = true;
            local.mAwayDistance = 300.0f;
            local.mUID = owner.getUnitParam();
        } else {
            local.mConsiderFriend = false;
            local.mAwayDistance = 0.0f;
            local.mUID = owner.getUnitParam();
        }
        if (mMovePosType == POS_TYPE_TARGET_NEAR_EX_USE_HEALING) {
            mv_ofs_pos = tgt_pos;
        } else {
            bool adv_area_found = false;
            if (mOptFlag.check(OPT_FLAG_CONSIDER_QUICK_CHARGE)) {
                adv_area_found = mGridEnableRange.getGridNearPos(&mv_ofs_pos, center_pos, ENABLE_VAL | QUICK_CHARGE, ENABLE_VAL | QUICK_CHARGE, owner, &stLocalFunc::IsNearChkFunc, &local);
            }
            if (!adv_area_found && owner.getPawnThinkPtr()->getNowPrioThinkID() == cPrioThkCode::convID("BTL_COM")) {
                adv_area_found = mGridEnableRange.getGridNearPos(&mv_ofs_pos, center_pos, ENABLE_VAL | AREA_SUPPORT, ENABLE_VAL | AREA_SUPPORT, owner, &stLocalFunc::IsNearChkFunc, &local);
            }
            if (!adv_area_found) {
                if (!mGridEnableRange.getGridNearPos(&mv_ofs_pos, center_pos, ENABLE_VAL, ENABLE_VAL, owner, &stLocalFunc::IsNearChkFunc, &local)) {
                    mv_ofs_pos = tgt_pos;
                }
            }
            mUseMoveAdvArea = adv_area_found;
        }
        if ((param.mInParam.mActionRequestFlag & (1u << 14)) == 0) {
            cAIGrid* p_disable = param.mInParam.mpOwnerTraceDisableGrid;
            if (p_disable != nullptr) {
                if (mMovePosType == POS_TYPE_TARGET_NEAR_EX_USE_HEALING) {
                    cGeneralPointIterator iter;
                    iter.categoryFlag().set(1);
                    for (iter.toBegin(); !iter.isEnd(); iter.toNext()) {
                        cGeneralPoint* p_gp = iter.getGeneralPoint();
                        if (p_gp == nullptr) {
                            continue;
                        }
                        if (!nDDOMath::isInSideXZ(p_gp->mPos, owner_pos, p_gp->mRadius + 2000.0f, -1.0f)) {
                            continue;
                        }
                        if (p_gp->getBaseModelOwner() == &owner) {
                            continue;
                        }
                        p_disable->setGridValue(1, 0.0f, p_gp->mRadius + 20.0f, 0.0f, p_gp->mPos, 0);
                    }
                }
                mGridGoto.createWayGrid(&mv_ofs_pos, owner_pos, mv_ofs_pos, *p_disable, false);
            }
        }
        mGotoRealPos = sWorldOffset::getInstance()->getRealPos(mv_ofs_pos);
        mRno = RNO_EX_ROUTE_END;
        mMvTimer = 0.0f;
    }
    case RNO_EX_ROUTE_LOOP:
    case RNO_EX_ROUTE_END: {
        if ((param.mInParam.mActionRequestFlag & (1u << 12)) == 0) {
            if (mOptFlag.check(OPT_FLAG_ENABLE_HIKIYOSE)) {
                const ACTINTER_CODERET ret = updateInterHikiyose(param, owner, tgt_pos);
                if (ret != ACTINTER_CODERET_NUM) {
                    return ret;
                }
            }
            if (mOptFlag.check(OPT_FLAG_ENABLE_WIRE)) {
                const ACTINTER_CODERET ret = updateInterWire(param, owner, tgt_pos);
                if (ret != ACTINTER_CODERET_NUM) {
                    return ret;
                }
            }
        }
        bool dangerOm = false;
        cAIGrid* pGridDisable = param.mInParam.mpOwnerTraceDisableGrid;
        if (pGridDisable != nullptr) {
            const s32* p_val = pGridDisable->getGridValue(owner.getWorldPos());
            if (p_val != nullptr) {
                dangerOm = *p_val == 2;
            }
        }
        if (mMovePosType != POS_TYPE_TARGET_NEAR_EX_USE_HEALING) {
            if (mUseMoveAdvArea == 0) {
                if (mMoveEndCheckTime <= 0.0f) {
                    mMoveEndCheckTime = 3.0f;
                    if (!dangerOm && tmp_area.isEnableArea(owner, MtVector3(tgt_pos.x, owner_pos.y, tgt_pos.z), tgt_angle)) {
                        sCollision::Param col_param(nCollision::cScrCommonFilter::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                        MtLineSegment line;
                        line.p0 = tgt_pos;
                        line.p1 = owner_pos + ::nPawn::EYE_OFS;
                        col_param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
                        if (!static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(line, col_param)) {
                            return ACTINTER_CODERET_END;
                        }
                    }
                } else {
                    mMoveEndCheckTime -= owner.getDeltaTime();
                }
            }
        } else {
            if (mMoveEndCheckTime <= 0.0f) {
                mMoveEndCheckTime = 5.0f;
                cPawnEnableArea tmp;
                tmp.copy(tmp_area);
                tmp.mMinXZ = 0.0f;
                if (!dangerOm && isEnableHealingArrowTraceEnd(param, owner, tgt_pos, owner_pos) && tmp.isEnableArea(owner, MtVector3(tgt_pos.x, owner_pos.y, tgt_pos.z), tgt_angle)) {
                    sCollision::Param col_param(nCollision::cScrCommonFilter::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                    MtLineSegment line;
                    sCollision::TriangleInfo col_info;
                    line.p0 = tgt_pos;
                    line.p1 = owner_pos + ::nPawn::EYE_OFS;
                    MtSphere sphere;
                    sphere.pos = MtVector3::Zero;
                    sphere.r = 50.0f;
                    col_param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
                    if (sCollision::getInstance()->castConvex(line.p0, line.p1, sphere, &col_info, col_param) == 0) {
                        return ACTINTER_CODERET_END;
                    }
                }
            } else {
                mMoveEndCheckTime -= owner.getDeltaTime();
            }
        }
        mv_ofs_pos = sWorldOffset::getInstance()->getOffsetPos(mGotoRealPos);
        if (moveActionGoto(param, owner, mv_ofs_pos, 50.0f, 1.0f)) {
            if (mRno == RNO_EX_ROUTE_LOOP) {
                mRno = RNO_EX_CALC_ROUTE;
            } else {
                mRno = RNO_EX_MOVE_LINER;
                mMvTimer = 0.0f;
            }
        } else {
            mMvTimer += owner.getDeltaTime();
            if (mMvTimer > 30.0f) {
                mRno = RNO_EX_CALC_ROUTE;
            }
        }
        return ACTINTER_CODERET_CONTINUE;
    }
    case RNO_EX_MOVE_LINER:
        if (tmp_area.isEnableArea(owner, MtVector3(tgt_pos.x, owner_pos.y, tgt_pos.z), tgt_angle)) {
            return ACTINTER_CODERET_END;
        }
        if (moveActionGoto(param, owner, tmp_area, 50.0f, 0, 1.0f)) {
            return ACTINTER_CODERET_END;
        }
        mMvTimer += owner.getDeltaTime();
        if (mMvTimer > 30.0f) {
            return ACTINTER_CODERET_END;
        }
        return ACTINTER_CODERET_CONTINUE;
    case RNO_EX_MOVE_WIRE: {
        cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
        if (!(p_seq != nullptr ? p_seq->checkSequence(0, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE) : true)) {
            return ACTINTER_CODERET_CONTINUE;
        }
        const u32 act_no = getAIOwnerActionNo(owner);
        if (act_no == nHuman::ACT_JOB_02_WIRE_JUMPHIT_KICK) {
            return ACTINTER_CODERET_BREAK;
        }
        mRno = RNO_EX_CALC_ROUTE;
        return ACTINTER_CODERET_CONTINUE;
    }
    case RNO_EX_MOVE_HIKIYOSE: {
        cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
        if (p_seq != nullptr ? p_seq->checkSequence(0, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE) : true) {
            mRno = RNO_EX_CALC_ROUTE;
        }
        return ACTINTER_CODERET_CONTINUE;
    }
    }
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterMove::updateInterHikiyose(cPawnActInterIO& param, uCharacter& owner, const MtVector3& tgtPos) {
    extern bool isAIPawnActionHikiyose(uCharacter&);
    u32& mRno = param.mFreeU32[FREEU32_MV_RNO];
    u32& mUseWire = param.mFreeU32[FREEU32_USE_WIRE];
    if (mUseWire == 0) {
        cContextInterface& context = owner.getContextInterface();
        if (context.getJob() == nHuman::JOB_ID_02) {
            u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB02_CUSTOM04);
            if (isEnableActInterTargetHikiyose(owner, param.getTargetGeneralPoint(0)) && skill_pos != 0) {
                if (isAIPawnActionHikiyose(owner)) {
                    mRno = RNO_EX_MOVE_HIKIYOSE;
                    mUseWire = 1;
                    return ACTINTER_CODERET_CONTINUE;
                }
                if (isEnableSkillRange(param, owner, nHuman::ACT_JOB02_CUSTOM04)) {
                    MtLineSegment ls;
                    sCollision::Param col_prm(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                    bool ret = false;
                    ls.p0 = owner.getWorldPos() + MtVector3(0.0f, 80.0f, 0.0f);
                    ls.p1 = tgtPos;
                    col_prm.setCollisionTarget(1, 0x20070202, 1, true);
                    ret = static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, col_prm);
                    if (!ret) {
                        setResultActNo(param, owner, nHuman::ACT_JOB02_CUSTOM04, tgtPos);
                        return ACTINTER_CODERET_CONTINUE;
                    }
                }
            }
        }
    }
    return ACTINTER_CODERET_NUM;
}

ACTINTER_CODERET cPawnActInterMove::updateInterWire(cPawnActInterIO& param, uCharacter& owner, const MtVector3& tgtPos) {
    extern bool isAIPawnActionWire(uCharacter&);
    u32& mRno = param.mFreeU32[FREEU32_MV_RNO];
    u32& mUseWire = param.mFreeU32[FREEU32_USE_WIRE];
    if (mUseWire == 0) {
        cContextInterface& context = owner.getContextInterface();
        if (context.getJob() == nHuman::JOB_ID_02) {
            if (isAIPawnActionWire(owner)) {
                mRno = RNO_EX_MOVE_WIRE;
                mUseWire = 1;
                return ACTINTER_CODERET_CONTINUE;
            }
            if (isEnableSkillRange(param, owner, nHuman::ACT_JOB_02_WIRE_THROW)) {
                MtLineSegment ls;
                sCollision::Param col_prm(nCollision::cScrCommonFilter::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                ls.p0 = owner.getWorldPos() + MtVector3(0.0f, 80.0f, 0.0f);
                ls.p1 = tgtPos;
                col_prm.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
                bool ret = static_cast<sCollisionExt*>(sCollision::getInstance())->isIntersectEx(ls, col_prm);
                if (!ret) {
                    setResultActNo(param, owner, nHuman::ACT_JOB_02_WIRE_THROW, tgtPos);
                    return ACTINTER_CODERET_CONTINUE;
                }
            }
        }
    }
    return ACTINTER_CODERET_NUM;
}

MtObject* cPawnActInterRot::MyDTI::newInstance() const {
    return new (16u) cPawnActInterRot;
}

cPawnActInterRot::~cPawnActInterRot() {
}

ACTINTER_CODERET cPawnActInterRot::initInter(cPawnActInterIO& param, uCharacter& owner) {
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterRot::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    MtVector3 target_pos;
    if (!param.calcTargetOfsPos(&target_pos, 0)) {
        return ACTINTER_CODERET_BREAK;
    }
    if (moveCmnAngle(param, owner, target_pos)) {
        return ACTINTER_CODERET_END;
    }
    return ACTINTER_CODERET_CONTINUE;
}

MtObject* cPawnActInterActNo::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActNo;
}

cPawnActInterActNo::~cPawnActInterActNo() {
    return;
}

void cPawnActInterActNo::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    mDoActType = r.readU32();
    mDoActNo = r.readU32();
    mDoAutoSituation = r.readU32();
    mDoEndMinFrame = r.readF32();
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(&mOptFlag), t0 * 4u);
}

bool cPawnActInterActNo::isEnableActInterPre(uCharacter& owner) const {
    if (mDoActType == 0) {
        cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(owner, getDoActionNoCore());
        if (p_node != nullptr) {
            if (p_node->mInputInfo == 3) {
                u32 skill_pos = getCustomSkillPalletPos(owner, getDoActionNoCore());
                if (skill_pos != 0) {
                    s32 skill_id = p_node->mNormalSkillId;
                    if (static_cast<unsigned int>(skill_id - 1) <= 9) {
                        if (owner.uDDOModel::mIsHuman) {
                            unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 13376);
                            if (t0 != 0) {
                                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                                    return false;
                                } else {
                                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(static_cast<nHuman::GROW_NORMAL_SKILL_ENUM>(skill_id))) * 4)) + 3176)) != 0) {
                                        return isEnableActInterSpecial(owner);
                                    } else {
                                        return false;
                                    }
                                }
                            } else {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    } else {
                        return isEnableActInterSpecial(owner);
                    }
                } else {
                    return false;
                }
            } else {
                s32 skill_id = p_node->mNormalSkillId;
                if (static_cast<unsigned int>(skill_id - 1) <= 9) {
                    if (owner.uDDOModel::mIsHuman) {
                        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 13376);
                        if (t0 != 0) {
                            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                                return false;
                            } else {
                                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(static_cast<nHuman::GROW_NORMAL_SKILL_ENUM>(skill_id))) * 4)) + 3176)) != 0) {
                                    return isEnableActInterSpecial(owner);
                                } else {
                                    return false;
                                }
                            }
                        } else {
                            return false;
                        }
                    } else {
                        return false;
                    }
                } else {
                    return isEnableActInterSpecial(owner);
                }
            }
        } else {
            return isEnableActInterSpecial(owner);
        }
    } else {
        return isEnableActInterSpecial(owner);
    }
}

bool cPawnActInterActNo::isEnableActInterSpecial(uCharacter& owner) const {
    extern bool isAIPawnAtBoosting(uDDOModel&);
    extern bool isAIPawnSupBoosting(uDDOModel&);
    extern bool isAIPawnOnActiveNormalSupportBoost(uCharacter&);
    extern bool isAIPawnSpiritBarrierCharged(uCharacter&);
    extern bool isAIPawnSpiritBarrierDisped(uCharacter&);
    extern bool isAIPawnEnablImpactForce(uCharacter&);
    if (mOptFlag.check(OPT_FLAG_NOT_AT_BOOST)) {
        if (isAIPawnAtBoosting(owner)) {
            return false;
        }
    }
    if (mOptFlag.check(OPT_FLAG_NOW_SP_BOOST)) {
        if (!isAIPawnSupBoosting(owner)) {
            return false;
        }
    }
    if (mOptFlag.check(OPT_FLAG_SUP_COOLDOWN)) {
        if (!owner.getPawnThinkPtr()->isPawnJob10EnableSupCoolDown()) {
            return false;
        }
        if (isAIPawnOnActiveNormalSupportBoost(owner)) {
            return false;
        }
    }
    if (mOptFlag.check(OPT_FLAG_SPIRIT_BARRIER_CHRARGED)) {
        if (!isAIPawnSpiritBarrierCharged(owner)) {
            return false;
        }
    }
    if (mOptFlag.check(OPT_FLAG_NO_DISP_SPIRIT_BARRIER)) {
        if (isAIPawnSpiritBarrierDisped(owner)) {
            return false;
        }
    }
    if (mOptFlag.check(OPT_FLAG_ENABLE_SPIRIT_ANCHOR)) {
        if (isAIPawnEnablImpactForce(owner)) {
            return false;
        }
    }
    return true;
}

bool cPawnActInterActNo::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    extern bool isTargetEnemyAttackChance(const uDDOModel&);
    if (mOptFlag.check(OPT_FLAG_ONLY_TARGET_DOWN)) {
        if (pTarget == nullptr) {
            return false;
        }
        uDDOModel* p_unit = pTarget->getDDOModelOwner();
        if (p_unit == nullptr) {
            return false;
        }
        if (!p_unit->isObjStatus(0x200)) {
            return false;
        }
    }
    if (mOptFlag.check(OPT_FLAG_NO_TGT_CHANGE_DOWN)) {
        if (pTarget == nullptr) {
            return false;
        }
        uDDOModel* p_unit = pTarget->getDDOModelOwner();
        if (p_unit == nullptr) {
            return false;
        }
        if (isTargetEnemyAttackChance(*p_unit)) {
            return false;
        }
    }
    return true;
}

ACTINTER_CODERET cPawnActInterActNo::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    u32 do_act_no = getDoActionNo(param, owner);
    if (do_act_no != 0xFFFFFFFFu) {
        cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(owner, do_act_no);
        if (p_node != nullptr) {
            param.mFreeU32.elems[2] = 0xFFFFFFFF;
            if (p_node->mInputInfoReady != 0) {
                param.mFreeU32.elems[1] = 0;
            } else {
                param.mFreeU32.elems[1] = 2;
            }
            param.mFreeU32.elems[3] = 0;
            param.mFreeF32.elems[2] = 0.0f;
            return ACTINTER_CODERET_END;
        } else {
            return ACTINTER_CODERET_BREAK;
        }
    } else {
        return ACTINTER_CODERET_BREAK;
    }
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterActNo::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterActNo::updateInter")
    return {};
}

bool cPawnActInterActNo::isEndCheck(cPawnActInterIO& param, uCharacter& owner) {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    static const checkEndSpFunc tbl[] = {
        &cPawnActInterActNo::checkEndCheckSpAttract,
        &cPawnActInterActNo::checkEndCheckSpCatapult,
    };
    u32& mOldActNo = param.mFreeU32[FREEU32_OLD_ACT];
    u32 def_chk = 0;
    for (u32 i = 0; i < 2; i++) {
        checkEndSpFunc func = tbl[i];
        def_chk = (this->*func)(param, owner);
        if (def_chk != 0) {
            break;
        }
    }
    if (def_chk == 1) {
        return true;
    }
    if (def_chk == 2) {
        return false;
    }
    if (mOptFlag.check(OPT_FLAG_LAND_END)) {
        if (owner.isObjStatus(1)) {
            return true;
        }
    }
    u32 do_act_no = getDoActionNo(param, owner);
    u32 act_no = getAIOwnerActionNo(owner);
        if (act_no != 0xffffffff) {
        if (!isFookWorkActionNo(do_act_no, owner) || isFookWorkActionNo(act_no, owner)) {
            if (param.mInParam.mActChgCount != mOldActNo) {
                return true;
            }
        }
    }
    return false;
}

void cPawnActInterActNo::updateMessage(cPawnActInterIO& param, uCharacter& owner, u32 actNo) {
    u32& mMsgOn = param.mFreeU32[FREEU32_MSG_ON];
    if ((param.mInParam.mActionRequestFlag & 0x40u) != 0) {
        return;
    }
    u32 msg_situation = mDoAutoSituation;
    bool enable_message = true;
    if (mOptFlag.check(OPT_FLAG_NO_MSG_TGT_SELF)) {
        uDDOModel* p_model = param.getTargetUnitDDO(0);
        if (&owner == p_model) {
            enable_message = false;
        }
    }
    if (msg_situation != 0 && enable_message && mMsgOn == 0) {
        param.mAIRetPawnSituation = msg_situation;
        mMsgOn = 1;
    }
}

f32 cPawnActInterActNo::getAddChargeTime(cPawnActInterIO& param, uCharacter& owner) {
    cpChargeCtrl* p_charge_trl = owner.getChargeCtrlPtr();
    if (p_charge_trl == nullptr) {
        return 30.0f;
    }
    bool is_just = isJustChargeAct(param, owner);
    if (is_just) {
        return 0.0f;
    }
    f32 no_just = p_charge_trl->getMaxJustTime() - p_charge_trl->getMinJustTime();
    return no_just + 5.0f;
}

bool cPawnActInterActNo::isComboEndCheck(cPawnActInterIO& param, uCharacter& owner) const {
    extern cAIPawnSkillParamNode* getAIPawnSkillParamNode(uCharacter&, u32);
    f32& mComboTimer = param.mFreeF32[FREEF32_COMBO_LOOP_TIME];
    u32 do_act_no = getDoActionNo(param, owner);
    cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(owner, do_act_no);
    if (p_node == nullptr || !p_node->mAIPawnSkillParamFlag.checkOr(5, 6)) {
        return true;
    }
    if (isCompActNo(owner, nHuman::JOB_ID_02, do_act_no, nHuman::ACT_JOB02_CUSTOM02)) {
        if (isOnCancelSeqAll(owner)) {
            return true;
        }
    }
    if (isEnableMove(param, owner)) {
        return true;
    }
    if (!isEnableSkillRange(param, owner, do_act_no)) {
        return true;
    }
    if (p_node->mAIPawnSkillParamFlag.check(6)) {
        mComboTimer -= sMain::getInstance()->getDeltaTime();
        if (mComboTimer <= 0.0f) {
            return true;
        }
    }
    return false;
}

bool cPawnActInterActNo::isChageMagWave(cPawnActInterIO& param, uCharacter& owner, const MtVector3& targetPos) {
    u32 now_chg_lv = 0;
    if (owner.isHuman()) {
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        cpChargeCtrl* p_chg_ctrl = p_hm->getChargeCtrlPtr();
        if (p_chg_ctrl != nullptr) {
            now_chg_lv = p_chg_ctrl->getNowChargeLevel();
        }
    }
    bool chg_on = false;
    if (owner.isPawn()) {
        f32 lv_0_len = sAIPawnSys::getInstance()->getPawnPrmF32("MAGWAV_L0", 200.0f);
        f32 lv_1_len = sAIPawnSys::getInstance()->getPawnPrmF32("MAGWAV_L1", 500.0f);
        f32 lv_2_len = sAIPawnSys::getInstance()->getPawnPrmF32("MAGWAV_L2", 1200.0f);
        f32 tgt_r = param.getTargetRange(0);
        if (nDDOMath::isInSide(owner.getWorldPos(), targetPos, lv_1_len + tgt_r, -1.0f)) {
            if (now_chg_lv >= 1) {
                chg_on = true;
            }
        } else if (nDDOMath::isInSide(owner.getWorldPos(), targetPos, lv_2_len + tgt_r, -1.0f)) {
            if (now_chg_lv >= 2) {
                chg_on = true;
            }
        } else {
            if (now_chg_lv >= 1) {
                chg_on = true;
            }
        }
    } else {
        if (now_chg_lv >= 2) {
            chg_on = true;
        }
    }
    return chg_on;
}

u32 cPawnActInterActNo::getDoActionNo(cPawnActInterIO& param, uCharacter& owner) const {
    if (mDoActType == 2) {
        return param.mInParam.mActionBase;
    } else {
        if (mDoActType == 1) {
            if (mDoActNo <= 3u) {
                return param.mUserU32.elems[mDoActNo];
            } else {
                return 0xFFFFFFFF;
            }
        } else {
            return getDoActionNoCore();
        }
    }
}

u32 cPawnActInterActNo::checkEndCheckSpAttract(cPawnActInterIO& param, uCharacter& owner) {
    extern f32 getTargetEvaPoint(uDDOModel*, uCharacter*, u32);
    extern uDDOModel* getTargetEvaUnit(uCharacter*);
    extern bool isAIPawnActionEva(uCharacter&);
    u32 act_no = getDoActionNo(param, owner);
    if (!isCompActNo(owner, nHuman::JOB_ID_05, act_no, nHuman::ACT_JOB_05_PROVOKE_LOOP_00)) {
        return ENDSP_RET_NONE;
    }
    
    uCharacter* p_char = param.getTargetUnitCharacter(0);
    if (p_char == nullptr) {
        return ENDSP_RET_END;
    }
    
    f32 end_range = sAIPawnSys::getInstance()->getPawnPrmF32("ATTRACT_END_RANGE", 1000.0f);
    if (!nDDOMath::isInSide(owner.getWorldPos(), p_char->getWorldPos(), end_range, -1.0f)) {
        return ENDSP_RET_END;
    }
    
    if (isTargetEnemyAttackChance(*p_char)) {
        return ENDSP_RET_END;
    }
    
    f32 min_action_frame = sAIPawnSys::getInstance()->getPawnPrmF32("ATTRACT_MIN_ACTION_TIME", 3.0f) * 30.0f;
    if (param.mLifeFrameCode < min_action_frame) {
        return ENDSP_RET_CONTINUE;
    }
    
    cEvaluationName::cEvaluation* p_eva = p_char->getEvaluation();
    if (p_eva != nullptr) {
        f32 em_pook = getTargetEvaPoint(&owner, p_char, cEvaluationName::cEvaluationPoint::CAT_PROVO);
        f32 end_pook_me = sAIPawnSys::getInstance()->getPawnPrmF32("ATTRACT_END_ME", 350.0f);
        f32 end_pook_max = sAIPawnSys::getInstance()->getPawnPrmF32("ATTRACT_END_MAX", 400.0f);
        if (em_pook >= end_pook_max) {
            return ENDSP_RET_END;
        }
        uDDOModel* p_chr_target = getTargetEvaUnit(p_char);
        if (p_chr_target == &owner && em_pook >= end_pook_me) {
            return ENDSP_RET_END;
        }
    
        cAIPawnOrderParam* p_order = sAIPawnSys::getInstance()->getPawnOrderFormId(param.mInParam.mAIPawnOaderID[1]);
        bool order_pook = false;
        if (p_order != nullptr) {
            order_pook = (p_order->mOrderAttrFlag & 0x20) != 0;
        }
        if (!order_pook && checkAIPawnStaminaRate(owner, 0.0f, 0.2f)) {
            return ENDSP_RET_END;
        }
    }
    
    if (isAIPawnActionEva(owner)) {
        u32 do_act_no = getDoActionNo(param, owner);
        updateMessage(param, owner, do_act_no);
    }
    
    return ENDSP_RET_CONTINUE;
}

u32 cPawnActInterActNo::checkEndCheckSpCatapult(cPawnActInterIO& param, uCharacter& owner) {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    u32 act_no = getDoActionNo(param, owner);
    if (act_no != nHuman::ACT_CATAPULT) {
        return ACTINTER_CODERET_END;
    }
    MtVector3 target_pos;
    bool on_target = param.calcTargetOfsPos(&target_pos, 0);
    if (!on_target) {
        return ACTINTER_CODERET_BREAK;
    }
    f32 len = nDDOMath::getLengthXZ(owner.getWorldPos(), target_pos);
    f32 catapult_len = sAIPawnSys::getInstance()->getPawnPrmF32("CTP_LEN", 500.0f);
    if (len > catapult_len) {
        return ACTINTER_CODERET_BREAK;
    }
    u32 do_act_no = getDoActionNo(param, owner);
    updateMessage(param, owner, do_act_no);
    if (owner.getMotionNo(0) == nHuman::MOT_CATAPULT_WAIT_REACTION) {
        cAITargetInfoArray* p_party = param.mInParam.mpPartyList;
        if (p_party != nullptr) {
            u32 num = p_party->length();
            for (u32 i = 0; i < num; i++) {
                uCharacter* p_chara = p_party->getHitUnit<uCharacter>(i);
                if (p_chara != nullptr) {
                    if (p_chara->isPlayer()) {
                        if (getAIOwnerActionNo(*p_chara) == nHuman::ACT_CATAPULT_JUMP) {
                            if (param.mInParam.mActionRequestFlag & 0x800) {
                                param.mAIRetOrderClear = true;
                            }
                            return ACTINTER_CODERET_BREAK;
                        }
                    }
                }
            }
        }
    }
    return ACTINTER_CODERET_CONTINUE;
}

bool cPawnActInterActNo::endWaitSpCatapult(cPawnActInterIO& param, uCharacter& owner) const {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    u32 act_no = getAIOwnerActionNo(owner);
    if (act_no == nHuman::ACT_CATAPULT) {
        cpInput::unBtnInfo btn_on;
        cpInput::unBtnInfo btn_trg;
        btn_on.raw = 0;
        btn_trg.raw = 0;
        btn_trg.jump = 1;
        setResultBtnDirect(param, owner, btn_on, btn_trg);
        return true;
    }
    return false;
}

bool cPawnActInterActNo::endWaitSpCatapultJump(cPawnActInterIO& param, uCharacter& owner) const {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    cAIPawnOrderParam* p_order = sAIPawnSys::getInstance()->getPawnOrderFormId(param.mInParam.mAIPawnOaderID[1]);
    if (p_order != nullptr) {
        if (p_order->isOrderFlag(0x1000)) {
            param.mAIRetOrderClear = true;
        }
    }
    u32 act_no = getDoActionNo(param, owner);
    if (act_no != nHuman::ACT_CATAPULT_JUMP) {
        return true;
    }
    f32 height = static_cast<sCollisionExt*>(sCollision::getInstance())->checkHeight(owner.getWorldPos(), 1, 0x20070000, 5000.0f);
    f32 height_y = sAIPawnSys::getInstance()->getPawnPrmF32("CAT_JMP_HEIGHT", 300.0f);
    if (height >= height_y) {
        return true;
    }
    u32 now_act_no = getAIOwnerActionNo(owner);
    if (now_act_no != nHuman::ACT_CATAPULT_JUMP) {
        if (owner.mMoveVelocity.y < 0.0f) {
            return true;
        }
    }
    return false;
}

MtObject* cPawnActInterActRapid::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActRapid;
}

ACTINTER_CODERET cPawnActInterActRapid::initInter(cPawnActInterIO& param, uCharacter& owner) {
    ACTINTER_CODERET ret = cPawnActInterActNo::initInter(param, owner);
    param.mFreeU32.elems[2] = param.mInParam.mActChgCount;
    param.mFreeU32.elems[0] = 0;
    param.mFreeU32.elems[1] = 2;
    return ret;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterActRapid::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterActRapid::updateInter")
    return {};
}

bool cPawnActInterActRapid::isLoopEnd(cPawnActInterIO& param, uCharacter& owner, bool& check_end) {
    u32& mBeginNum = param.mFreeU32[JOB01CT03_BEGIN_NUM];
    u32 loop_cnt = 0;
    u32 loop_max = 0;
    cpActionManager* p_act_mgr = owner.getActMgrPtr();
    if (p_act_mgr != nullptr) {
                cAction* p_act = p_act_mgr->getAction();
        if (p_act != nullptr) {
            u32 do_act_no = getDoActionNo(param, owner);
            cContextInterface& context = owner.getContextInterface();
            switch (context.getJob()) {
            case nHuman::JOB_ID_01:
                switch (do_act_no) {
                case nHuman::ACT_JOB01_CUSTOM03:
                    if (owner.isHuman()) {
                        uHuman* p_hm = static_cast<uHuman*>(&owner);
                        if (mBeginNum == 0) {
                            mBeginNum = p_hm->getActionLoopNum();
                        }
                        loop_max = mBeginNum;
                        loop_cnt = mBeginNum - p_hm->getActionLoopNum();
                    }
                    break;
                case nHuman::ACT_JOB01_CUSTOM05: {
                    cJob01Custom05* p_job_act = static_cast<cJob01Custom05*>(p_act->cast(cJob01Custom05::DTI));
                    if (p_job_act != nullptr) {
                        loop_cnt = p_job_act->getLoopCnt();
                        loop_max = p_job_act->getLoopMax();
                    }
                    break;
                }
                }
                break;
            case nHuman::JOB_ID_02:
                if (do_act_no == nHuman::ACT_JOB_02_BASE_L_00) {
                    cJob02AttackL* p_job_act = static_cast<cJob02AttackL*>(p_act->cast(cJob02AttackL::DTI));
                    if (p_job_act != nullptr) {
                        loop_cnt = p_job_act->getLoopCnt();
                        loop_max = p_job_act->getLoopMax();
                    }
                    cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
                    if (p_near == nullptr) {
                        return true;
                    }
                    if (!nDDOMath::isFront(owner.getWorldPos(), p_near->getTargetUnit<uDDOModel>()->getWorldPos(), owner.getWorldMatrix(-1), 1.57079649f)) {
                        return true;
                    }
                }
                break;
            case nHuman::JOB_ID_03:
                setResultActNo(param, owner, do_act_no);
                switch (p_act_mgr->getActionNo()) {
                case nHuman::ACT_JOB03_CUSTOM14_CATCH_SUCCESS:
                case nHuman::ACT_JOB03_CUSTOM14_CATCH_LOOP:
                    check_end = false;
                    return false;
                case nHuman::ACT_JOB03_CUSTOM14:
                case nHuman::ACT_JOB03_CUSTOM14_CATCH_WAIT:
                case nHuman::ACT_JOB03_CUSTOM14_CATCH_FAILD:
                case nHuman::ACT_JOB03_CUSTOM14_CATCH_END_LOOP: {
                    cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
                    if (p_near != nullptr) {
                        if (nDDOMath::isFront(owner.getWorldPos(), p_near->getTargetUnit<uDDOModel>()->getWorldPos(), owner.getWorldMatrix(-1), 1.57079649f)) {
                            check_end = false;
                            return false;
                        }
                    }
                    break;
                }
                }
                return true;
            case nHuman::JOB_ID_07:
                if (do_act_no == nHuman::ACT_JOB07_CUSTOM10) {
                    cJob07Custom10WindmillSword* p_job_act = static_cast<cJob07Custom10WindmillSword*>(p_act->cast(cJob07Custom10WindmillSword::DTI));
                    if (p_job_act != nullptr) {
                        loop_cnt = p_job_act->getLoopCnt();
                        loop_max = p_job_act->getLoopMax();
                    }
                }
                break;
            case nHuman::JOB_ID_10:
                if (do_act_no == nHuman::ACT_JOB10_CUSTOM03) {
                    if (::isAIPawnNearEnemy(owner, param, 500.0f)) {
                        return true;
                    }
                    check_end = false;
                    return false;
                }
                break;
            }
        }
    }
        if (owner.isHuman()) {
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        if (!p_hm->isBeforeAttackHit() && loop_cnt != 0) {
            return true;
        }
    }
    return loop_cnt >= loop_max;
}

MtObject* cPawnActInterActBindAnchor::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActBindAnchor;
}

ACTINTER_CODERET cPawnActInterActBindAnchor::initInter(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnOnActiveCircleShift(uCharacter&);
    extern bool isAIPawnOnActiveCircleHealing(uCharacter&);
    ACTINTER_CODERET ret = cPawnActInterActNo::initInter(param, owner);
    u32& mRno = param.mFreeU32[FREEU32_RNO];
    u32& mOldActNo = param.mFreeU32[FREEU32_OLD_ACT];
    u32& mOldOrderEnable = param.mFreeU32[FREEU32_OLD_ORDER_ENABLE];
    f32& mHoldCount = param.mFreeF32[FREEF32_HOLD_TIME];
    u32& mSubRno = param.mFreeU32[FREEU32_SUB_RNO];
    u32& mUseHold = param.mFreeU32[FREEU32_ICE_SPEAR_HOLD];
    f32& mLAHoldCount = param.mFreeF32[FREEF32_LA_HOLD_TIME];
    f32& mShoot_wait = param.mFreeF32[FREEF32_IS_SHOOT_WAIT_TIME];
    f32& mLAOutRangeTime = param.mFreeF32[FREEF32_LA_OUT_RANGE_TIME];
    mOldActNo = param.mInParam.mActChgCount;
    mRno = 0;
    mOldOrderEnable = 0;
    mHoldCount = 0.0f;
    mSubRno = 0;
    mUseHold = 0;
    mLAHoldCount = 0.0f;
    mShoot_wait = 0.0f;
    mLAOutRangeTime = 0.0f;
    switch (mType) {
    case TYPE_CIRCLE_SHIFT:
        if (isAIPawnOnActiveCircleShift(owner)) {
            mRno = RNO_ATK;
        }
        break;
    case TYPE_CIRCLE_SHIFT_MASK_POINT:
        if (!isAIPawnOnActiveCircleHealing(owner)) {
            setResultActNo(param, owner, nHuman::ACT_JOB_04_BASE_L);
            ret = ACTINTER_CODERET_CONTINUE;
        }
        break;
    }
    return ret;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterActBindAnchor::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterActBindAnchor::updateInter")
    return {};
}

ACTINTER_CODERET cPawnActInterActBindAnchor::updateContinueCircleShift(cPawnActInterIO& param, uCharacter& owner, u32 actNo) {
    if (!::isAIPawnOnActiveCircleShift(owner)) {
        return ACTINTER_CODERET_END;
    }
    if (::isAIPawnOnActiveCircleSaint(owner)) {
        if (!::isAICircleSaintShiftUse(param.mInParam.mpPartyList, param.mInParam.mpEnemyList)) {
            return ACTINTER_CODERET_END;
        }
    } else if (::isAIPawnOnActiveCircleHealing(owner)) {
        f32 party_hp_rate = param.mInParam.mFreeParamF32[0];
        f32 party_white_rate = param.mInParam.mFreeParamF32[1];
        f32 party_distance_min = param.mInParam.mFreeParamF32[2];
        f32 party_distance_Y_limit = param.mInParam.mFreeParamF32[3];
        cAITargetInfoArray* p_party = param.mInParam.mpPartyList;
        if (p_party == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        u32 party_num = p_party->length();
        bool on_target = false;
        for (u32 i = 0; i < party_num; i++) {
            uCharacter* p_chara = p_party->getHitUnit<uCharacter>(i);
            if (p_chara == nullptr || p_chara == &owner) {
                continue;
            }
            if (party_hp_rate > FLT_EPSILON) {
                if (::checkAIPawnHpRate(*p_chara, party_hp_rate, 1.0f)) {
                    continue;
                }
            }
            if (party_white_rate > FLT_EPSILON) {
                if (::checkAIPawnWhiteHpRate(*p_chara, 0.0f, party_white_rate)) {
                    continue;
                }
            } else {
                if (::getAIPawnWhiteHpRate(*p_chara) < FLT_EPSILON) {
                    continue;
                }
            }
            if (!::checkAIPawnStaminaRate(owner, mStaminaRateMin, mStaminaRateMax)) {
                if (nDDOMath::isInSide(p_chara->getWorldPos(), owner.getWorldPos(), party_distance_min, -1.0f)) {
                    continue;
                }
            }
            if (fabsf(p_chara->getWorldPos().y - owner.getWorldPos().y) > party_distance_Y_limit) {
                continue;
            }
            on_target = true;
            break;
        }
        if (!on_target) {
            return ACTINTER_CODERET_END;
        }
    }
    return ACTINTER_CODERET_CONTINUE;
}

ACTINTER_CODERET cPawnActInterActBindAnchor::updateContinueBindAnchor(cPawnActInterIO& param, uCharacter& owner, u32 actNo) {
    extern bool isAIPawnOnActiveAnchor(uCharacter&);
    extern bool checkAIPawnStaminaRate(uCharacter&, f32, f32);
    extern f32 getAIPawnForcegageRate(uCharacter&);
    MtVector3 target_pos;
    if (!param.calcTargetOfsPos(&target_pos, 0)) {
        return ACTINTER_CODERET_BREAK;
    }
    owner.setTargetPos(target_pos);
    if (isNoneTarget(param, owner)) {
        return ACTINTER_CODERET_BREAK;
    }
    if (!isAIPawnOnActiveAnchor(owner)) {
        return ACTINTER_CODERET_END;
    }
    if (!checkAIPawnStaminaRate(owner, 0.0f, 0.2f)) {
        if (actNo != nHuman::ACT_JOB05_CUSTOM12) {
            return ACTINTER_CODERET_CONTINUE;
        }
        f32 gage_rate = getAIPawnForcegageRate(owner);
        if (!(gage_rate >= 1.0f)) {
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    cpInput::unBtnInfo btn_on;
    cpInput::unBtnInfo btn_trg;
    btn_on.raw = 0;
    btn_trg.raw = 0;
    btn_trg.jump = true;
    setResultBtnDirect(param, owner, btn_on, btn_trg);
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterActBindAnchor::updateContinueLightingAnchor(cPawnActInterIO& param, uCharacter& owner, u32 actNo) {
    f32& mLAOutRangeTime = param.mFreeF32[FREEF32_LA_OUT_RANGE_TIME];
    f32& mLAHoldCount = param.mFreeF32[FREEF32_LA_HOLD_TIME];
    if (!::isAIPawnActionLightingAnchorChain(owner)) {
        return ACTINTER_CODERET_END;
    }
    if (isNoneTarget(param, owner)) {
        return ACTINTER_CODERET_END;
    }
    u32 act_no = ::getAIOwnerActionNo(owner);
    bool is_attack = act_no == nHuman::ACT_JOB06_CUSTOM14_CHAIN_LOOP;
    bool is_end = ::checkAIPawnStaminaRate(owner, 0.0f, 0.2f);
    MtTypedArray<uShlBase> shl_array;
    ::searchAIPawnLightingAnchor(shl_array, owner);
    if (shl_array.length() == 0) {
        return ACTINTER_CODERET_END;
    }
    if (shl_array.at(0) == nullptr) {
        return ACTINTER_CODERET_END;
    }
    MtVector3 shl_pos = shl_array.at(0)->getWorldPos();
    MtVector3 tgt_pos;
    f32 tgt_radius;
    bool is_adv = false;
    if (!param.calcTargetOfsPos(&tgt_pos, 0)) {
        return ACTINTER_CODERET_END;
    }
    tgt_radius = param.getTargetRange(0);
    u32 skill_lv = ::getAIPawnCustomSkillLv(owner, nHuman::CUSTOM_SKILL_ID_14);
    if (skill_lv > 5) {
        is_adv = true;
    }
    if (is_attack && !::isAIPawnTargetLightingAnchorRange(shl_pos, tgt_pos, tgt_radius, MtVector3(owner.getWorldMatrix(8).m[3]), is_adv)) {
        mLAOutRangeTime += 1.0f;
        if (mLAOutRangeTime > 30.0f) {
            is_end = true;
        }
    } else {
        mLAOutRangeTime = 0.0f;
    }
    mLAHoldCount += owner.getDeltaTime();
    if (mLAHoldCount < sAIPawnSys::getInstance()->getPawnPrmF32("LA_HOLD_TIMER", 60.0f)) {
        return ACTINTER_CODERET_CONTINUE;
    }
    if (is_end) {
        cpInput::unBtnInfo btn_on;
        cpInput::unBtnInfo btn_trg;
        btn_on.raw = 0;
        btn_trg.raw = 0;
        btn_trg.jump = true;
        setResultBtnDirect(param, owner, btn_on, btn_trg);
    }
    return ACTINTER_CODERET_CONTINUE;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterActBindAnchor::updateContinueIceSpear(cPawnActInterIO& param, uCharacter& owner, u32 actNo) {
    DDON_STUB("cPawnActInterActBindAnchor::updateContinueIceSpear")
    return {};
}

ACTINTER_CODERET cPawnActInterActBindAnchor::updateContinueAreaSupport(cPawnActInterIO& param, uCharacter& owner, u32 actNo) {
    u32 act_no = ::getAIOwnerActionNo(owner);
    switch (act_no) {
        case nHuman::ACT_JOB10_CUSTOM08: {
            cpChargeCtrl* p_charge_trl = owner.getChargeCtrlPtr();
            bool btn_release = true;
            if (p_charge_trl != nullptr) {
                if (!p_charge_trl->isChargeComplete()) {
                    btn_release = false;
                }
            }
            if (!btn_release) {
                u32 do_act_no = getDoActionNo(param, owner);
                setResultActNoHold(param, owner, do_act_no);
            }
            break;
        }
        case nHuman::ACT_JOB10_CUSTOM08_SHOT_PRE:
            break;
        case nHuman::ACT_JOB10_CUSTOM08_SHOT: {
            bool isRelease = false;
            uHuman* pHuman = static_cast<uHuman*>(&owner);
            cpJob10* pJob10 = pHuman->mpJob10;
            if (pJob10 != nullptr) {
                if (pJob10->getBoostMode() != cpJob10::BOOST_MODE_SUPPORT) {
                    isRelease = true;
                }
                cAITargetInfoArray* p_em_list = param.mInParam.mpEnemyList;
                if (p_em_list != nullptr && p_em_list->getHitPoint(0) != nullptr) {
                    uDDOModel* p_target = p_em_list->getHitPoint(0)->getDDOModelOwner();
                    if (p_target == nullptr || !::isTargetEnemyAttackChance(*p_target)) {
                        isRelease = true;
                    }
                }
                if (isRelease) {
                    cpInput::unBtnInfo btn_on;
                    cpInput::unBtnInfo btn_trg;
                    btn_on.raw = 0;
                    btn_trg.raw = 0;
                    btn_trg.jump = true;
                    btn_trg.actCancel = true;
                    setResultBtnDirect(param, owner, btn_on, btn_trg);
                    return ACTINTER_CODERET_END;
                }
            }
            break;
        }
        default: {
            cpInput::unBtnInfo btn_on;
            cpInput::unBtnInfo btn_trg;
            btn_on.raw = 0;
            btn_trg.raw = 0;
            btn_trg.jump = true;
            btn_trg.actCancel = true;
            setResultBtnDirect(param, owner, btn_on, btn_trg);
            return ACTINTER_CODERET_END;
        }
    }
    return ACTINTER_CODERET_CONTINUE;
}

ACTINTER_CODERET cPawnActInterActBindAnchor::updateContinueCircleShiftMaskPoint(cPawnActInterIO& param, uCharacter& owner, u32 actNo) {
    if (!::isAIPawnOnActiveCircleShift(owner)) {
        return ACTINTER_CODERET_END;
    }
    if (!::isAICircleSaintShiftUse(param.mInParam.mpPartyList, param.mInParam.mpEnemyList)) {
        return ACTINTER_CODERET_END;
    }
    cAITargetInfoArray* p_party = param.mInParam.mpPartyList;
    if (p_party == nullptr) {
        return ACTINTER_CODERET_BREAK;
    }
    u32 party_num = p_party->length();
    bool on_target = false;
    for (u32 i = 0; i < party_num; i++) {
        uCharacter* p_chara = p_party->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr || p_chara == &owner) {
            continue;
        }
        if (fabsf(p_chara->getWorldPos().y - owner.getWorldPos().y) > 500.0f) {
            continue;
        }
        on_target = true;
        break;
    }
    if (!on_target) {
        return ACTINTER_CODERET_END;
    }
    return ACTINTER_CODERET_CONTINUE;
}

bool cPawnActInterActBindAnchor::isEnableActInterPre(uCharacter& owner) const {
    extern bool isAIPawnOnActiveCircle(uCharacter&);
    extern bool isAIPawnOnActiveField(uCharacter&);
    extern bool searchAIPawnIceSpear(MtTypedArray<uShlBase>&, uCharacter&);
    switch (mType) {
    case TYPE_CIRCLE_SHIFT:
        return isEnableActInterPreCircleShift(owner);
    case TYPE_LIGHTING_ANCHOR: {
        cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
        return p_seq != nullptr ? p_seq->checkSequence(0, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE) : true;
    }
    case TYPE_ICE_SPEAR:
    case TYPE_ICE_SPEAR_2: {
        MtTypedArray<uShlBase> shl;
        return searchAIPawnIceSpear(shl, owner);
    }
    case TYPE_AREA_SUPPORT:
        return isEnableActInterPreAreaSupport(owner);
    }
    return true;
}

bool cPawnActInterActBindAnchor::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    if (mType == 0) {
        if (pTarget != nullptr) {
            uDDOModel* t0 = pTarget->getDDOModelOwner();
            if (t0 != nullptr) {
                if ((t0->getCatchCtrlPtr() != nullptr) && ((t0->mObjStatus & 0x40000ul) == 0)) {
                    return t0->getCatchCtrlPtr()->isCatch(static_cast<u8>(10));
                }
            }
            return false;
        } else {
            return false;
        }
    } else {
        return true;
    }
}

void cPawnActInterActBindAnchor::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    mDoActType = r.readU32();
    mDoActNo = r.readU32();
    mDoAutoSituation = r.readU32();
    mDoEndMinFrame = r.readF32();
    cOptFlag* held0 = &mOptFlag;
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(held0), t0 * 4u);
    mType = r.readU32();
    mHoldTime = r.readF32();
    cAIPawnOrderFlag* held1 = &mEnableOrder;
    u32 t1 = r.readU32();
    r.read(static_cast<void*>(held1), t1 * 4u);
    nDDOIO::readData(r, mIsEndDanger);
    nDDOIO::readData(r, mStaminaRateMin);
    nDDOIO::readData(r, mStaminaRateMax);
}

MtObject* cPawnActInterActChargeMove::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActChargeMove;
}

bool cPawnActInterActChargeMove::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    if (pTarget != nullptr) {
        return pTarget->getDDOModelOwner() != nullptr;
    } else {
        return false;
    }
}

ACTINTER_CODERET cPawnActInterActChargeMove::initInter(cPawnActInterIO& param, uCharacter& owner) {
    getDoActionNo(param, owner);
    param.mFreeF32.elems[3] = 0.0f;
    param.mFreeF32.elems[4] = 0.0f;
    param.mFreeU32.elems[5] = 2;
    param.mFreeF32.elems[5] = 0.0f;
    param.mFreeU32.elems[4] = 0;
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterActChargeMove::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterActChargeMove::updateInter")
    return {};
}

void cPawnActInterActChargeMove::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    mDoActType = r.readU32();
    mDoActNo = r.readU32();
    mDoAutoSituation = r.readU32();
    mDoEndMinFrame = r.readF32();
    cOptFlag* held0 = &mOptFlag;
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(held0), t0 * 4u);
    nDDOIO::readData(r, mUseTime);
}

MtObject* cPawnActInterActArrow::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActArrow;
}

ACTINTER_CODERET cPawnActInterActArrow::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    u32 t0 = getDoActionNo(param, owner);
    if (t0 != 0xFFFFFFFFu) {
        cAIPawnSkillParamNode* t1 = getAIPawnSkillParamNode(owner, t0);
        if (t1 != nullptr) {
            param.mFreeU32.elems[2] = 0xFFFFFFFF;
            if (t1->mInputInfoReady != 0) {
                param.mFreeU32.elems[1] = 0;
            } else {
                param.mFreeU32.elems[1] = 2;
            }
            param.mFreeU32.elems[3] = 0;
            param.mFreeF32.elems[2] = 0.0f;
            param.mFreeU32.elems[4] = 0;
            return ACTINTER_CODERET_END;
        } else {
            param.mFreeU32.elems[4] = 0;
            return ACTINTER_CODERET_BREAK;
        }
    } else {
        param.mFreeU32.elems[4] = 0;
        return ACTINTER_CODERET_BREAK;
    }
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterActArrow::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterActArrow::updateInter")
    return {};
}

MtObject* cPawnActInterActChant::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActChant;
}

bool cPawnActInterActChant::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    u32 do_act_no = cPawnActInterActNo::getDoActionNo(baseActNo);
    cContextInterface& context = owner.getContextInterface();
    if (do_act_no == nHuman::ACT_JOB04_CUSTOM04 && context.getJob() == nHuman::JOB_ID_04) {
        cAIPawnSkillParamNode* p_node = ::getAIPawnSkillParamNode(owner, do_act_no);
        if (p_node != nullptr && pTarget != nullptr) {
            uDDOModel* pTargetDDOModel = pTarget->getDDOModelOwner();
            if (pTargetDDOModel != nullptr && pTargetDDOModel->isCharacter()) {
                if (!::isAIPawnStateCheckOcdOr(*static_cast<uCharacter*>(pTargetDDOModel), p_node->mSkillOcd)) {
                    return false;
                }
            }
        }
    }
    if ((mChantFlag & CHANT_FLAG_CHANT_NEXT) != 0) {
        cpPawnThink* p_pw_think = owner.getPawnThinkPtr();
        if (p_pw_think == nullptr) {
            return false;
        }
        if (p_pw_think->mChantNextActNo == 0xffffffff) {
            return false;
        }
    }
    if (do_act_no == nHuman::ACT_JOB06_CUSTOM14 && context.getJob() == nHuman::JOB_ID_06) {
        MtTypedArray<uShlBase> arr;
        if (::searchAIPawnLightingAnchor(arr, owner)) {
            return false;
        }
    } else if (do_act_no == nHuman::ACT_JOB06_CUSTOM13 && context.getJob() == nHuman::JOB_ID_06) {
        MtTypedArray<uShlBase> arr;
        if (::searchAIPawnIceSpear(arr, owner)) {
            return false;
        }
    }
    return cPawnActInterActNo::isEnableActInterTarget(owner, pTarget, baseActNo, pEnableArea, pEnableAreaPos);
}

ACTINTER_CODERET cPawnActInterActChant::initInter(cPawnActInterIO& param, uCharacter& owner) {
    if (mChantFlag & CHANT_FLAG_CHANT_NEXT) {
        u32& mChantNextActNo = param.mFreeU32.elems[FREEU32_CHANT_NEXT_RNO];
        mChantNextActNo = param.mInParam.mChantNextActNo;
    }
    ACTINTER_CODERET ret = cPawnActInterActNo::initInter(param, owner);
    if (mChantFlag & CHANT_FLAG_SAVE_CHANT_ACT) {
        param.mAIRetJob06ChantActNo = getDoActionNo(param, owner);
    }
    u32& mRno = param.mFreeU32.elems[FREEU32_RNO];
    if (mChantFlag & CHANT_FLAG_CHANT_NEXT) {
        mRno = RNO_CHANT_WAIT;
        mLifeFrame = 2000.0f;
    }
    if (mChantFlag & CHANT_FLAG_CHANT_NEXT) {
        const f32 range = param.getTargetRange(0);
        const f32 tgt_range = (range > 50.0f) ? range : 50.0f;
        stSkillRangeXZY atk_range;
        atk_range.MinRangeXZ = 0.0f;
        atk_range.MaxRangeXZ = 100.0f;
        atk_range.MinRangeY = -200.0f;
        atk_range.MaxRangeY = 200.0f;
        const u32 act_no = getDoActionNo(param, owner);
        if (act_no != static_cast<u32>(-1)) {
            cAIPawnSkillParamNode* p_node = ::getAIPawnSkillParamNode(owner, act_no);
            if (p_node != nullptr) {
                p_node->calcSkillRange(&atk_range, owner.isObjStatus(1));
            }
        }
        param.mUserEnableArea.mMaxXZ = tgt_range + atk_range.MaxRangeXZ;
        param.mUserEnableArea.mMinXZ = tgt_range + atk_range.MinRangeXZ;
        param.mUserEnableArea.mMinY = atk_range.MinRangeY;
        param.mUserEnableArea.mMaxY = atk_range.MaxRangeY;
        switch (param.getTargetEnableAngleType(0)) {
        case 1:
            param.mUserEnableArea.mRadius = 60.0f * 0.017453294f;
            break;
        case 2:
        case 3:
            param.mUserEnableArea.mRadius = 120.0f * 0.017453294f;
            break;
        case 4:
            param.mUserEnableArea.mRadius = -60.0f * 0.017453294f;
            break;
        case 5:
            param.mUserEnableArea.mRadius = -90.0f * 0.017453294f;
            break;
        case 6:
            param.mUserEnableArea.mRadius = -120.0f * 0.017453294f;
            break;
        default:
            param.mUserEnableArea.mRadius = 0.0f;
            break;
        }
    }
    bool isAIPawnActionQuickCharge(uCharacter&);
    if (isAIPawnActionQuickCharge(owner) && getDoActionNo(param, owner) == nHuman::ACT_JOB06_CUSTOM11_NEXT_CHANT) {
        mRno = RNO_MAGIC_WAIT;
    }
    return ret;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterActChant::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterActChant::updateInter")
    return {};
}

u32 cPawnActInterActChant::getDoActionNo(cPawnActInterIO& param, uCharacter& owner) const {
    if ((mChantFlag & 4u) != 0) {
        return param.mInParam.mChantNextActNo;
    } else {
        if (mDoActType == 2) {
            return param.mInParam.mActionBase;
        } else {
            if (mDoActType == 1) {
                if (mDoActNo <= 3u) {
                    return param.mUserU32.elems[mDoActNo];
                } else {
                    return 0xFFFFFFFF;
                }
            } else {
                return getDoActionNoCore();
            }
        }
    }
}

void cPawnActInterActChant::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    mDoActType = r.readU32();
    mDoActNo = r.readU32();
    mDoAutoSituation = r.readU32();
    mDoEndMinFrame = r.readF32();
    cOptFlag* held0 = &mOptFlag;
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(held0), t0 * 4u);
    nDDOIO::readData(r, mChantFlag);
}

MtObject* cPawnActInterActElementArrow::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActElementArrow;
}

ACTINTER_CODERET cPawnActInterActElementArrow::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    u32 t0 = getDoActionNo(param, owner);
    if (t0 != 0xFFFFFFFFu) {
        cAIPawnSkillParamNode* t1 = getAIPawnSkillParamNode(owner, t0);
        if (t1 != nullptr) {
            param.mFreeU32.elems[2] = 0xFFFFFFFF;
            if (t1->mInputInfoReady != 0) {
                param.mFreeU32.elems[1] = 0;
            } else {
                param.mFreeU32.elems[1] = 2;
            }
            param.mFreeU32.elems[3] = 0;
            param.mFreeF32.elems[2] = 0.0f;
            return ACTINTER_CODERET_END;
        } else {
            return ACTINTER_CODERET_BREAK;
        }
    } else {
        return ACTINTER_CODERET_BREAK;
    }
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterActElementArrow::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterActElementArrow::updateInter")
    return {};
}

bool cPawnActInterActElementArrow::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    extern cAIPawnSkillParamNode* getAIPawnSkillParamNode(uCharacter&, u32);
    extern bool isAIPawnStateCheckOcdOr(uCharacter&, const cAIPawnOcdArray&);
    extern bool isAIPawnTargetNearActiveCorePoint(cGeneralPoint*);
    u32 do_act_no = getDoActionNo(baseActNo);
    if (do_act_no != nHuman::ACT_JOB08_CUSTOM02) {
        if (pTarget != nullptr && &owner == pTarget->getDDOModelOwner()) {
            return false;
        }
    }else {
        if (pTarget != nullptr) {
            cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(owner, do_act_no);
            if (p_node != nullptr) {
                uDDOModel* pTargetDDOModel = pTarget->getDDOModelOwner();
                if (pTargetDDOModel != nullptr && pTargetDDOModel->isCharacter()) {
                    if (!isAIPawnStateCheckOcdOr(*static_cast<uCharacter*>(pTargetDDOModel), p_node->mSkillOcd)) {
                        return false;
                    }
                }
            }
        }
    }
    if (do_act_no == nHuman::ACT_JOB08_CUSTOM11) {
        bool is_enable = isAIPawnTargetNearActiveCorePoint(pTarget);
        if (!is_enable) {
            return false;
        }
    }
    return true;
}

MtObject* cPawnActInterActCircleCancel::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActCircleCancel;
}

bool cPawnActInterActCircleCancel::isEnableActInterPre(uCharacter& owner) const {
    if (mDoActType != 0) {
        return false;
    } else {
        return isAIPawnOnCircleFromActNo(owner, static_cast<s32>(getDoActionNoCore()));
    }
}

ACTINTER_CODERET cPawnActInterActCircleCancel::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnOnCircleFromActNo(uCharacter& target, s32 actNo);
    u32 actNo = this->getDoActionNo(param, owner);
    if (!isAIPawnOnCircleFromActNo(owner, actNo)) {
        return static_cast<ACTINTER_CODERET>(0);
    }
    setResultActNo(param, owner, actNo);
    return static_cast<ACTINTER_CODERET>(2);
}

MtObject* cPawnActInterActElementChange::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActElementChange;
}

void cPawnActInterActElementChange::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    mDoActType = r.readU32();
    mDoActNo = r.readU32();
    mDoAutoSituation = r.readU32();
    mDoEndMinFrame = r.readF32();
    cOptFlag* held0 = &mOptFlag;
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(held0), t0 * 4u);
    nDDOIO::readData(r, mElementType);
}

bool cPawnActInterActElementChange::isEnableActInterPre(uCharacter& owner) const {
    if (!this->cPawnActInterActNo::isEnableActInterPre(owner)) {
        return false;
    }
    if (!owner.isHuman()) {
        return false;
    }
    extern nDDOGame::ELEMENT_TYPE getAIPawnJob05Element(uCharacter& owner);
    if (getAIPawnJob05Element(owner) == this->mElementType) {
        return false;
    }
    if ((this->mElementType == 5u || this->mElementType == 6u) && owner.isHuman()) {
        return static_cast<uHuman&>(owner).getNormalSkillLv(static_cast<nHuman::GROW_NORMAL_SKILL_ENUM>(1)) != nHuman::HM_SKILL_LV_NONE;
    }
    return true;
}

ACTINTER_CODERET cPawnActInterActElementChange::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    u32 t0 = getDoActionNo(param, owner);
    if (t0 != 0xFFFFFFFFu) {
        cAIPawnSkillParamNode* t1 = getAIPawnSkillParamNode(owner, t0);
        if (t1 != nullptr) {
            param.mFreeU32.elems[2] = 0xFFFFFFFF;
            if (t1->mInputInfoReady != 0) {
                param.mFreeU32.elems[1] = 0;
            } else {
                param.mFreeU32.elems[1] = 2;
            }
            param.mFreeU32.elems[3] = 0;
            param.mFreeF32.elems[2] = 0.0f;
            return ACTINTER_CODERET_END;
        } else {
            return ACTINTER_CODERET_BREAK;
        }
    } else {
        return ACTINTER_CODERET_BREAK;
    }
}

ACTINTER_CODERET cPawnActInterActElementChange::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& mRno = param.mFreeU32[FREEU32_RNO];
    u32& mOldActNo = param.mFreeU32[FREEU32_OLD_ACT];
    u32 do_act_no = getDoActionNo(param, owner);
    if (do_act_no == 0xFFFFFFFF) {
        return ACTINTER_CODERET_BREAK;
    }
    switch (mRno) {
    case RNO_ATK_INIT: {
        cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
        if (!((p_seq != nullptr) ? p_seq->checkSequence(nHuman::SEQ_C_SKILL, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE) : false)) {
            return ACTINTER_CODERET_CONTINUE;
        }
        mOldActNo = param.mInParam.mActChgCount;
        mRno = RNO_ATK;
    }
    case RNO_ATK: {
        updateMessage(param, owner, do_act_no);
        if (!owner.isHuman()) {
            return ACTINTER_CODERET_BREAK;
        }
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        p_hm->mpJob05->setTmpElementType(static_cast<nDDOGame::ELEMENT_TYPE>(mElementType));
        if (p_hm->mpJob05->getElementType() == mElementType) {
            return ACTINTER_CODERET_END;
        }
        setResultActNo(param, owner, do_act_no);
        return ACTINTER_CODERET_CONTINUE;
    }
    }
    return ACTINTER_CODERET_CONTINUE;
}

MtObject* cPawnActInterActLight::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActLight;
}

bool cPawnActInterActLight::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    if (pTarget != nullptr) {
        uDDOModel* p_unit = pTarget->getDDOModelOwner();
        if (p_unit != nullptr) {
            cpOcdCtrl* p_ocd_ctrl = p_unit->getOcdCtrlPtr();
            if (p_ocd_ctrl != nullptr) {
                if (mDoActType != 1) {
                    if (mDoActType != 2) {
                        u32 do_act_no = getDoActionNoCore();
                        cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(owner, do_act_no);
                        unsigned int t0 = p_node->mSkillOcd.elems[0];
                        if (isAIPawnOnActiveLightElement(owner, static_cast<s32>(do_act_no))) {
                            u32 t1 = getAIPawnJob05ElementLightOcdBad(owner);
                            if (p_ocd_ctrl->isOcdActive(t1)) {
                                return false;
                            } else {
                                return p_ocd_ctrl->isOcdApplyAble(t1);
                            }
                        } else {
                            if (p_ocd_ctrl->isOcdActive(t0)) {
                                return false;
                            } else {
                                return p_ocd_ctrl->isOcdApplyAble(t0);
                            }
                        }
                    } else {
                        cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(owner, baseActNo);
                        unsigned int t0 = p_node->mSkillOcd.elems[0];
                        if (isAIPawnOnActiveLightElement(owner, static_cast<s32>(baseActNo))) {
                            u32 t1 = getAIPawnJob05ElementLightOcdBad(owner);
                            if (p_ocd_ctrl->isOcdActive(t1)) {
                                return false;
                            } else {
                                return p_ocd_ctrl->isOcdApplyAble(t1);
                            }
                        } else {
                            if (p_ocd_ctrl->isOcdActive(t0)) {
                                return false;
                            } else {
                                return p_ocd_ctrl->isOcdApplyAble(t0);
                            }
                        }
                    }
                } else {
                    cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(owner, 0xFFFFFFFFu);
                    unsigned int t0 = p_node->mSkillOcd.elems[0];
                    if (isAIPawnOnActiveLightElement(owner, -1)) {
                        u32 t1 = getAIPawnJob05ElementLightOcdBad(owner);
                        if (p_ocd_ctrl->isOcdActive(t1)) {
                            return false;
                        } else {
                            return p_ocd_ctrl->isOcdApplyAble(t1);
                        }
                    } else {
                        if (p_ocd_ctrl->isOcdActive(t0)) {
                            return false;
                        } else {
                            return p_ocd_ctrl->isOcdApplyAble(t0);
                        }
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

ACTINTER_CODERET cPawnActInterActLight::initInter(cPawnActInterIO& param, uCharacter& owner) {
    getDoActionNo(param, owner);
    param.mFreeF32.elems[3] = 0.0f;
    param.mFreeF32.elems[4] = 0.0f;
    param.mFreeU32.elems[5] = 2;
    param.mFreeF32.elems[5] = 0.0f;
    param.mFreeU32.elems[4] = 0;
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterActLight::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterActLight::updateInter")
    return {};
}

void cPawnActInterActLight::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    mDoActType = r.readU32();
    mDoActNo = r.readU32();
    mDoAutoSituation = r.readU32();
    mDoEndMinFrame = r.readF32();
    cOptFlag* held0 = &mOptFlag;
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(held0), t0 * 4u);
    nDDOIO::readData(r, mUseTime);
}

MtObject* cPawnActInterActArrowChange::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActArrowChange;
}

bool cPawnActInterActArrowChange::isEnableActInterPre(uCharacter& owner) const {
    extern u32 getAIPawnActGroupFromUseArrow(uCharacter&);
    extern u32 getAIPawnActGroupFromEquipArrow(uCharacter&, u32);
    if (owner.isHuman()) {
        const uHuman* pHuman = static_cast<const uHuman*>(&owner);
        if (sPlayerManager::getInstance()->isItemSeal(pHuman)) {
            return false;
        }
    } else {
        return false;
    }
    u32 now_arrow_group = getAIPawnActGroupFromUseArrow(owner);
    u32 req_group = mArrowActGroup;
    if (now_arrow_group != req_group) {
        u32 arrow_group;
        if (req_group == 0) {
            return true;
        }
        arrow_group = getAIPawnActGroupFromEquipArrow(owner, 1);
        if (arrow_group == req_group) {
            return true;
        }
        arrow_group = getAIPawnActGroupFromEquipArrow(owner, 2);
        if (arrow_group == req_group) {
            return true;
        }
    }
    return false;
}

void cPawnActInterActArrowChange::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mArrowActGroup);
}

ACTINTER_CODERET cPawnActInterActArrowChange::initInter(cPawnActInterIO& param, uCharacter& owner) {
    if (owner.uDDOModel::mIsHuman) {
        param.mFreeU32.elems[0] = 0;
        return ACTINTER_CODERET_END;
    } else {
        return ACTINTER_CODERET_BREAK;
    }
}

ACTINTER_CODERET cPawnActInterActArrowChange::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    return static_cast<ACTINTER_CODERET>(moveArrowChange(param, owner, mArrowActGroup, param.mFreeU32.elems[0]) * 2);
}

MtObject* cPawnActInterActMedalChange::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActMedalChange;
}

bool cPawnActInterActMedalChange::isEnableActInterPre(uCharacter& owner) const {
    extern u32 getAIPawnActGroupFromUseMedal(uCharacter&);
    extern u32 getAIPawnActGroupFromEquipMedal(uCharacter&, u32);
    if (owner.isHuman()) {
        const uHuman* pHuman = static_cast<const uHuman*>(&owner);
        if (sPlayerManager::getInstance()->isItemSeal(pHuman)) {
            return false;
        }
    } else {
        return false;
    }
    u32 now_medal_group = getAIPawnActGroupFromUseMedal(owner);
    u32 req_group = mMedalActGroup;
    if (now_medal_group != req_group) {
        u32 medal_group;
        if (req_group == 0) {
            return true;
        }
        medal_group = getAIPawnActGroupFromEquipMedal(owner, 1);
        if (medal_group == req_group) {
            return true;
        }
        medal_group = getAIPawnActGroupFromEquipMedal(owner, 2);
        if (medal_group == req_group) {
            return true;
        }
    }
    return false;
}

void cPawnActInterActMedalChange::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mMedalActGroup);
}

ACTINTER_CODERET cPawnActInterActMedalChange::initInter(cPawnActInterIO& param, uCharacter& owner) {
    if (owner.uDDOModel::mIsHuman) {
        param.mFreeU32.elems[0] = 0;
        return ACTINTER_CODERET_END;
    } else {
        return ACTINTER_CODERET_BREAK;
    }
}

ACTINTER_CODERET cPawnActInterActMedalChange::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& mRno = param.mFreeU32[FREEU32_RNO];
    f32& mTime = param.mFreeF32[FREEF32];
    if (moveMedalChange(param, owner, mMedalActGroup, mRno, mTime)) {
        return ACTINTER_CODERET_CONTINUE;
    }
    return ACTINTER_CODERET_END;
}

MtObject* cPawnActInterActProvoke::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActProvoke;
}

ACTINTER_CODERET cPawnActInterActProvoke::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    return ACTINTER_CODERET_END;
}

MtObject* cPawnActInterSearchCorePoint::MyDTI::newInstance() const {
    return new (16u) cPawnActInterSearchCorePoint;
}

bool cPawnActInterSearchCorePoint::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    if (pTarget != nullptr) {
        uDDOModel* p_unit = pTarget->getDDOModelOwner();
        if (p_unit != nullptr) {
            if (p_unit->mIsEnemy) {
                cpAIPawnEmChecker* p_em_chk = reinterpret_cast<cpAIPawnEmChecker*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(p_unit) + 9416));
                if (p_em_chk->isEnableSearchCore()) {
                    cpCorePointCtrl* p_cp_ctrl = reinterpret_cast<cpCorePointCtrl*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(p_unit) + 9920));
                    if (p_cp_ctrl != nullptr) {
                        u32 active_num = p_cp_ctrl->getCorePointActiveNum(nRegionStatus::CORE_POINT_TYPE_ALL);
                        u32 num = p_cp_ctrl->getCorePointColNum(nRegionStatus::CORE_POINT_TYPE_ALL);
                        if (active_num < num) {
                            if (mOptFlag.check(0u) && (active_num != 0)) {
                                return false;
                            }
                            if (cContextInterface::getJob(owner.mContextInterface.mpContextInstance) == 10) {
                                if (!isAIPawnOnActiveNormalSupport(owner) && !isAIPawnOnActiveNormalSupportBoost(owner)) {
                                    return true;
                                }
                                return false;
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

ACTINTER_CODERET cPawnActInterSearchCorePoint::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[1] = getActiveCorePointNum(param, owner);
    param.mFreeU32.elems[2] = 0x7FFFFFFF;
    param.mAIRetPawnSituation = 40;
    return ACTINTER_CODERET_END;
}

u32 cPawnActInterSearchCorePoint::getActiveCorePointNum(cPawnActInterIO& param, uCharacter& owner) {
    uDDOModel* pUnit = param.getTargetUnitDDO(0);
    if (pUnit != nullptr && pUnit->isEnemy()) {
        cpCorePointCtrl* pCtrl = static_cast<uEnemy*>(pUnit)->mpCorePointCtrl;
        if (pCtrl != nullptr) {
            return pCtrl->getCorePointActiveNum(static_cast<nRegionStatus::CORE_POINT_TYPE>(11));
        }
    }
    return 0;
}

ACTINTER_CODERET cPawnActInterSearchCorePoint::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    u8 t0 = cContextInterface::getJob(owner.mContextInterface.mpContextInstance);
    if (t0 != 10) {
        if (t0 == 8) {
            return updateInterJob08(param, owner);
        } else {
            if (t0 == 4) {
                return updateInterJob04(param, owner);
            } else {
                return ACTINTER_CODERET_END;
            }
        }
    } else {
        return updateInterJob10(param, owner);
    }
}

ACTINTER_CODERET cPawnActInterSearchCorePoint::updateInterJob04(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnOnActiveCircleHealing(uCharacter&);
    enum {
        RNO_JOB04_INIT = 0,
        RNO_JOB04_MOVE = 1,
    };
    u32& mRno = param.mFreeU32[FREEU32_MV_RNO];
    MtVector3 tgt_pos;
    if (!param.calcTargetOfsPos(&tgt_pos, 0)) {
        return ACTINTER_CODERET_BREAK;
    }
    if (isEncActionJob04(param, owner)) {
        return ACTINTER_CODERET_END;
    }
    switch (mRno) {
    case RNO_JOB04_INIT:
        if (!isAIPawnOnActiveCircleHealing(owner)) {
            setResultActNo(param, owner, nHuman::ACT_JOB_04_BASE_L);
            return ACTINTER_CODERET_CONTINUE;
        }
        mRno = RNO_JOB04_MOVE;
    case RNO_JOB04_MOVE:
        if (!isAIPawnOnActiveCircleHealing(owner)) {
            return ACTINTER_CODERET_BREAK;
        }
        moveActionGoto(param, owner, tgt_pos, 50.0f, 1.0f);
        return ACTINTER_CODERET_CONTINUE;
    }
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterSearchCorePoint::updateInterJob08(cPawnActInterIO& param, uCharacter& owner) {
    enum {
        RNO_JOB08_DIR = 0,
        RNO_JOB08_LOCK_DO = 1,
        RNO_JOB08_LOCK_WAIT = 2,
        RNO_JOB08_LOCK_END = 3,
    };
    
    u32& mRno = param.mFreeU32[FREEU32_MV_RNO];
    f32& mLockOnTimer = param.mFreeF32[FREEF32_TIMER];
    u32& mLockOnId = param.mFreeU32[FREEU32_LOCKON_ID];
    
    uDDOModel* p_target = param.getTargetUnitDDO(0);
    if (p_target == nullptr) {
        return ACTINTER_CODERET_BREAK;
    }
    
    switch (mRno) {
    case RNO_JOB08_DIR:
        if (!moveCmnAngle(param, owner, p_target->getWorldPos())) {
            return ACTINTER_CODERET_CONTINUE;
        }
        mRno = RNO_JOB08_LOCK_DO;
    case RNO_JOB08_LOCK_DO:
        {
            MtTypedArray<cGeneralPoint> gp_array;
            p_target->getGeneralPointAll(gp_array);
    
            u32 gp_num = gp_array.length();
            if (gp_num == 0) {
                return ACTINTER_CODERET_BREAK;
            }
    
            param.allocFreeGpPtrArray(gp_num);
    
            for (u32 i = 0; i < gp_num - 1; i++) {
                cGeneralPoint* p_gp_i = gp_array[i];
                f32 near_len = nDDOMath::getLength(p_gp_i->mPos, owner.getWorldPos());
                u32 near_idx = i;
                for (u32 j = i + 1; j < gp_num; j++) {
                    cGeneralPoint* p_gp_j = gp_array[j];
                    f32 gp_j_len = nDDOMath::getLength(p_gp_j->mPos, owner.getWorldPos());
                    if (!(gp_j_len > near_len)) {
                        near_len = gp_j_len;
                        near_idx = j;
                    }
                }
                if (near_idx != i) {
                    cGeneralPoint* p_tmp = gp_array[i];
                    gp_array[i] = gp_array[near_idx];
                    gp_array[near_idx] = p_tmp;
                }
            }
    
            for (u32 i = 0; i < gp_num; i++) {
                param.setFreeGpPtr(i, gp_array[i]);
            }
    
            mLockOnId = 0;
            mLockOnTimer = 15.0f;
        }
        mRno = RNO_JOB08_LOCK_WAIT;
    case RNO_JOB08_LOCK_WAIT:
        {
            bool flg_wait = false;
            cpActionManager* p_act_mgr = owner.getActMgrPtr();
            if (p_act_mgr != nullptr) {
                cAction* p_act = p_act_mgr->getAction();
                if (p_act != nullptr) {
                    cPlActWpnBow* p_bow = static_cast<cPlActWpnBow*>(p_act->cast(cPlActWpnBow::DTI));
                    if (p_bow != nullptr) {
                        if (p_bow->getSelectedSkillType() != cPlActWpnBow::SKILL_TYPE_NORMAL_2) {
                            flg_wait = true;
                        }
                    }
                }
            }
    
            if (flg_wait) {
                return ACTINTER_CODERET_CONTINUE;
            }
    
            cGeneralPoint* p_tgt = param.getFreeGpPtr(mLockOnId);
            if (p_tgt != nullptr) {
                setResultActNoReady(param, owner, 0x2001);
                setResultBowNetAimPos(param, owner, p_tgt->mPos, false);
                if (mLockOnTimer > 0.0f) {
                    mLockOnTimer -= owner.getDeltaTime();
                    return ACTINTER_CODERET_CONTINUE;
                }
            }
    
            mLockOnId++;
            mLockOnTimer = 15.0f;
            if (mLockOnId < param.getFreeGpPtrNum()) {
                return ACTINTER_CODERET_CONTINUE;
            }
        }
        break;
    default:
        break;
    }
    
    if (getActiveCorePointNum(param, owner) == 0) {
        return ACTINTER_CODERET_BREAK;
    }
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterSearchCorePoint::updateInterJob10(cPawnActInterIO& param, uCharacter& owner) {
    enum {
        RNO_JOB10_INIT = 0,
        RNO_JOB10_MOVE = 1,
    };
    u32& mRno = param.mFreeU32[FREEU32_MV_RNO];
    MtVector3 tgt_pos;
    if (!param.calcTargetOfsPos(&tgt_pos, 0)) {
        return ACTINTER_CODERET_BREAK;
    }
    if (isEncActionJob04(param, owner)) {
        return ACTINTER_CODERET_END;
    }
    switch (mRno) {
    case RNO_JOB10_INIT:
        mRno = RNO_JOB10_MOVE;
    case RNO_JOB10_MOVE:
        if (!moveActionGoto(param, owner, tgt_pos, 50.0f, 1.0f)) {
            setResultActNo(param, owner, nHuman::ACT_JOB_10_SUPPORT_PRE);
        }
        return ACTINTER_CODERET_CONTINUE;
    }
    return ACTINTER_CODERET_END;
}

bool cPawnActInterSearchCorePoint::isEncActionJob04(cPawnActInterIO& param, uCharacter& owner) {
    u32& mOldNum = param.mFreeU32[FREEU32_OLD_NUM];
    uDDOModel* p_unit = param.getTargetUnitDDO(0);
    if (p_unit == nullptr) {
        return true;
    }
    if (!p_unit->isEnemy()) {
        return true;
    }
    uEnemy* p_em = static_cast<uEnemy*>(p_unit);
    cpCorePointCtrl* p_cp_ctrl = p_em->mpCorePointCtrl;
    if (p_cp_ctrl == nullptr) {
        return true;
    }
    u32 active_num = p_cp_ctrl->getCorePointActiveNum(nRegionStatus::CORE_POINT_TYPE_ALL);
    if (active_num > mOldNum) {
        return true;
    }
    u32 num = p_cp_ctrl->getCorePointColNum(nRegionStatus::CORE_POINT_TYPE_ALL);
    if (active_num >= num) {
        return true;
    }
    return false;
}

void cPawnActInterSearchCorePoint::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(&mOptFlag), t0 * 4u);
}

MtObject* cPawnActInterSearchMaskPoint::MyDTI::newInstance() const {
    return new (16u) cPawnActInterSearchMaskPoint;
}

bool cPawnActInterSearchMaskPoint::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    cContextInterface& context = owner.mContextInterface;
    if (context.getJob() == 10) {
        if (!owner.getPawnThinkPtr()->isPawnJob10EnableSupCoolDown()) {
            return false;
        }
        if (isAIPawnOnActiveNormalSupportBoost(owner) || isAIPawnOnActiveNormalSupport(owner)) {
            return false;
        }
    }
    if (pTarget == nullptr) {
        return false;
    }
    uDDOModel* p_unit = pTarget->getDDOModelOwner();
    if (p_unit == nullptr) {
        return false;
    }
    if (!p_unit->isEnemy()) {
        return false;
    }
    uEnemy* p_em = static_cast<uEnemy*>(p_unit);
    cpAIPawnEmChecker* p_em_chk = p_em->mpAIPawnEmChecker;
    if (!p_em_chk->isEnableSearchCore()) {
        return false;
    }
    cpCorePointCtrl* p_cp_ctrl = p_em->mpCorePointCtrl;
    if (p_cp_ctrl == nullptr) {
        return false;
    }
    u32 active_num = p_cp_ctrl->getCorePointActiveNum(nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL);
    u32 all_num = p_cp_ctrl->getCorePointNum(nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL);
    if (p_em->isErosionEnemy()) {
        if ((p_em->mpErosionEnemy != nullptr) & (active_num > 3)) {
            all_num -= 4;
        }
    }
    return active_num < all_num;
}

ACTINTER_CODERET cPawnActInterSearchMaskPoint::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[1] = getActiveCorePointNum(param, owner);
    param.mFreeU32.elems[2] = 0x7FFFFFFF;
    return ACTINTER_CODERET_END;
}

u32 cPawnActInterSearchMaskPoint::getActiveCorePointNum(cPawnActInterIO& param, uCharacter& owner) {
    uDDOModel* pUnit = param.getTargetUnitDDO(0);
    if (pUnit != nullptr && pUnit->isEnemy()) {
        cpCorePointCtrl* pCtrl = static_cast<uEnemy*>(pUnit)->mpCorePointCtrl;
        if (pCtrl != nullptr) {
            return pCtrl->getCorePointActiveNum(static_cast<nRegionStatus::CORE_POINT_TYPE>(11));
        }
    }
    return 0;
}

ACTINTER_CODERET cPawnActInterSearchMaskPoint::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    u8 t0 = cContextInterface::getJob(owner.mContextInterface.mpContextInstance);
    if (t0 != 10) {
        if (t0 == 8) {
            return updateInterJob08(param, owner);
        } else {
            if (t0 == 4) {
                return updateInterJob04(param, owner);
            } else {
                return ACTINTER_CODERET_END;
            }
        }
    } else {
        return updateInterJob10(param, owner);
    }
}

ACTINTER_CODERET cPawnActInterSearchMaskPoint::updateInterJob04(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnOnActiveCircleHealing(uCharacter&);
    enum {
        RNO_JOB04_INIT = 0,
        RNO_JOB04_MOVE = 1,
    };
    u32& mRno = param.mFreeU32[FREEU32_MV_RNO];
    MtVector3 tgt_pos;
    if (!param.calcTargetOfsPos(&tgt_pos, 0)) {
        return ACTINTER_CODERET_BREAK;
    }
    if (isEncActionJob04(param, owner)) {
        return ACTINTER_CODERET_END;
    }
    switch (mRno) {
    case RNO_JOB04_INIT:
        if (!isAIPawnOnActiveCircleHealing(owner)) {
            setResultActNo(param, owner, nHuman::ACT_JOB_04_BASE_L);
            return ACTINTER_CODERET_CONTINUE;
        }
        mRno = RNO_JOB04_MOVE;
    case RNO_JOB04_MOVE:
        if (!isAIPawnOnActiveCircleHealing(owner)) {
            return ACTINTER_CODERET_BREAK;
        }
        if (moveActionGoto(param, owner, tgt_pos, 50.0f, 1.0f)) {
            if (owner.isObjStatus(1)) {
                setResultActNo(param, owner, 11, owner.getAngle());
            }
        }
        return ACTINTER_CODERET_CONTINUE;
    }
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterSearchMaskPoint::updateInterJob08(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterSearchMaskPoint::updateInterJob08")
    return {};
}

ACTINTER_CODERET cPawnActInterSearchMaskPoint::updateInterJob10(cPawnActInterIO& param, uCharacter& owner) {
    enum {
        RNO_JOB10_INIT = 0,
        RNO_JOB10_MOVE = 1,
    };
    u32& mRno = param.mFreeU32[FREEU32_MV_RNO];
    MtVector3 tgt_pos;
    if (!param.calcTargetOfsPos(&tgt_pos, 0)) {
        return ACTINTER_CODERET_BREAK;
    }
    if (isEncActionJob04(param, owner)) {
        return ACTINTER_CODERET_END;
    }
    switch (mRno) {
    case RNO_JOB10_INIT:
        mRno = RNO_JOB10_MOVE;
    case RNO_JOB10_MOVE:
        if (!moveActionGoto(param, owner, tgt_pos, 50.0f, 1.0f)) {
            setResultActNo(param, owner, nHuman::ACT_JOB_10_SUPPORT_PRE);
        }
        return ACTINTER_CODERET_CONTINUE;
    }
    return ACTINTER_CODERET_END;
}

bool cPawnActInterSearchMaskPoint::isEncActionJob04(cPawnActInterIO& param, uCharacter& owner) {
    uDDOModel* p_unit = param.getTargetUnitDDO(0);
    if (p_unit == nullptr) {
        return true;
    }
    if (!p_unit->isEnemy()) {
        return true;
    }
    uEnemy* p_em = static_cast<uEnemy*>(p_unit);
    cpCorePointCtrl* p_cp_ctrl = p_em->mpCorePointCtrl;
    if (p_cp_ctrl == nullptr) {
        return true;
    }
    u32 active_num = p_cp_ctrl->getCorePointActiveNum(nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL);
    if (active_num >= getActiveCorePointAllNum(param, owner)) {
        return true;
    }
    u32 num = p_cp_ctrl->getCorePointColNum(nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL);
    if (active_num >= num) {
        return true;
    }
    return false;
}

u32 cPawnActInterSearchMaskPoint::getActiveCorePointAllNum(cPawnActInterIO& param, uCharacter& owner) {
    uDDOModel* p_unit = param.getTargetUnitDDO(0);
    if (p_unit != nullptr && p_unit->isEnemy()) {
        uEnemy* p_em = static_cast<uEnemy*>(p_unit);
        cpCorePointCtrl* p_cp_ctrl = p_em->mpCorePointCtrl;
        if (p_cp_ctrl != nullptr) {
            u32 active_num = p_cp_ctrl->getCorePointActiveNum(nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL);
            u32 all_num = p_cp_ctrl->getCorePointNum(nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL);
            return all_num >= active_num ? all_num - active_num : active_num;
        }
    }
    return 0;
}

void cPawnActInterSearchMaskPoint::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
}

MtObject* cPawnActInterIfLen::MyDTI::newInstance() const {
    return new (16u) cPawnActInterIfLen;
}

cPawnActInterIfLen::~cPawnActInterIfLen() {
}

void cPawnActInterIfLen::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    mEnableArea.load(r);
}

ACTINTER_CODERET cPawnActInterIfLen::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    if (isEnableTargetArea(owner.getWorldPos(), param, mEnableArea, 0, false)) {
        return ACTINTER_CODERET_END;
    }
    return ACTINTER_CODERET_BREAK;
}

MtObject* cPawnActInterStandOff::MyDTI::newInstance() const {
    return new (16u) cPawnActInterStandOff;
}

cPawnActInterStandOff::~cPawnActInterStandOff() {
}

void cPawnActInterStandOff::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mStandOffFrame);
}

ACTINTER_CODERET cPawnActInterStandOff::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    param.mFreeF32.elems[0] = 0.0f;
    param.mFreeF32.elems[1] = 0.0f;
    MtVector3 frame56(owner.getAngle());
    param.mFreeF32.elems[2] = frame56.y;
    MtVector3 frame72(sWorldOffset::getInstance()->getRealPos(owner.getWorldPos()));
    param.mFreeRealPos.elems[0].x = frame72.x;
    param.mFreeRealPos.elems[0].y = frame72.y;
    param.mFreeRealPos.elems[0].z = frame72.z;
    param.mFreeRealPos.elems[0].pad_ = 0.0f;
    param.mUserEnableArea.mMinXZ = 0.0f;
    param.mUserEnableArea.mMaxXZ = 300.0f;
    param.mUserEnableArea.mMinY = -300.0f;
    param.mUserEnableArea.mMaxY = 300.0f;
    param.mUserEnableArea.mRadius = 0.0f;
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterStandOff::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterStandOff::updateInter")
    return {};
}

MtVector3 cPawnActInterStandOff::calcStandOffPos(cPawnActInterIO& param, uCharacter& owner) {
    MtVector3 calcFrontPos(f32 angleY, const MtVector3& basePos, f32 len);
    
    f32& mSafeHoldTm = param.mFreeF32[FREEF32_SAFE_HOLD_TM];
    MtVector3& mSafeRealPos = param.mFreeRealPos[FREEVEC_SAFE_HOLD_POS];
    cAIGrid& mGridEnable = param.mFreeGrid[GRID_ENABLE_RANGE];
    
    if (mSafeHoldTm > 0.0f) {
        mSafeHoldTm -= owner.getDeltaTime();
        return sWorldOffset::getInstance()->getOffsetPos(mSafeRealPos);
    }
    
    MtVector3 ret_pos = owner.getWorldPos();
    
    cAIGrid* p_notice_grid = param.mInParam.mpOwnerDangerGrid;
    cAIGrid* p_disable_grid = param.mInParam.mpOwnerTraceDisableGrid;
    if (p_notice_grid != nullptr && p_disable_grid != nullptr) {
        MtVector3 near_safe_pos;
        mGridEnable.clearGrid();
        mGridEnable.moveGridCenter(owner.getWorldPos(), false);
        mGridEnable.onGrid(*p_notice_grid, 1);
        mGridEnable.onGrid(*p_disable_grid, 2);
    
        bool ret_on = mGridEnable.getGridNearPos(&near_safe_pos, owner.getWorldPos(), 0, 0, owner, nullptr, nullptr);
        if (ret_on) {
            ret_pos = near_safe_pos;
        }
        else {
            cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 10000.0f);
            if (p_near != nullptr) {
                const MtVector3& target_pos = p_near->getAITargetInfoOfsPos();
                f32 angle = nDDOMath::calcXZAngle(target_pos, owner.getWorldPos());
                ret_pos = calcFrontPos(angle, owner.getWorldPos(), 1000.0f);
            }
        }
    }
    
    mSafeRealPos = sWorldOffset::getInstance()->getRealPos(ret_pos);
    mSafeHoldTm = 15.0f;
    
    return ret_pos;
}

MtObject* cPawnActInterStandOffHmEm::MyDTI::newInstance() const {
    return new (16u) cPawnActInterStandOffHmEm;
}

cPawnActInterStandOffHmEm::~cPawnActInterStandOffHmEm() {
}

void cPawnActInterStandOffHmEm::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mRoateR);
    nDDOIO::readData(r, mStandOffFrame);
}

ACTINTER_CODERET cPawnActInterStandOffHmEm::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    param.mFreeF32.elems[0] = 0.0f;
    param.mFreeF32.elems[1] = 0.0f;
    param.mUserEnableArea.mMinXZ = 0.0f;
    param.mUserEnableArea.mMaxXZ = 300.0f;
    param.mUserEnableArea.mMinY = -300.0f;
    param.mUserEnableArea.mMaxY = 300.0f;
    param.mUserEnableArea.mRadius = 0.0f;
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterStandOffHmEm::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterStandOffHmEm::updateInter")
    return {};
}

MtObject* cPawnActInterHold::MyDTI::newInstance() const {
    return new (16u) cPawnActInterHold;
}

cPawnActInterHold::~cPawnActInterHold() {
}

bool cPawnActInterHold::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    if (pTarget != nullptr) {
        uDDOModel* p_unit = pTarget->getDDOModelOwner();
        if (p_unit != nullptr) {
            cpCatchCtrl* p_catch = p_unit->getCatchCtrlPtr();
            if (p_catch != nullptr) {
                cpPawnThink* p_pw_think = owner.getPawnThinkPtr();
                if (p_pw_think != nullptr) {
                    if (isAIPawnCatchEnableStatusEmStatus(owner, *p_unit, p_pw_think->getDangerGrid()) && isAIPawnCatchEnableStatusParty(owner, *p_unit, p_pw_think->mPartyList)) {
                        return true;
                    }
                } else {
                    if ((p_unit->mObjStatus & 0x40000ul) == 0) {
                        if (p_catch->isCatch(static_cast<u8>(1))) {
                            return true;
                        }
                    }
                }
                return false;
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

ACTINTER_CODERET cPawnActInterHold::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterHold::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& mRno = param.mFreeU32[FREEU32_RNO];
    mRno = RNO_HOLD;
    cpActionManager* p_act_mgr = owner.getActMgrPtr();
    if (p_act_mgr == nullptr) {
        return ACTINTER_CODERET_BREAK;
    }
    s32 act_no = p_act_mgr->getActionNo();
    if (::isAIPawnActionCatch(owner, act_no)) {
        param.mAIRetPawnSituation = 16;
        return ACTINTER_CODERET_END;
    }
    switch (mRno) {
    case RNO_HOLD:
        if (!::isAIPawnActionCatchBegin(owner, act_no)) {
            MtVector3 target_pos;
            if (!param.calcTargetOfsPos(&target_pos, 0)) {
                return ACTINTER_CODERET_BREAK;
            }
            if (owner.isObjStatus(1)) {
                setResultActNo(param, owner, nHuman::ACT_CATCH_START_LAND, target_pos);
            } else if (owner.isObjStatus(2)) {
                setResultActNo(param, owner, 73u, target_pos);
            } else {
                return ACTINTER_CODERET_BREAK;
            }
        } else {
            mRno = RNO_HOLD_WAIT;
        }
        break;
    case RNO_HOLD_WAIT:
        if (!::isAIPawnActionCatchBegin(owner, act_no)) {
            return ACTINTER_CODERET_BREAK;
        }
        break;
    }
    return ACTINTER_CODERET_CONTINUE;
}

MtObject* cPawnActInterHoldWait::MyDTI::newInstance() const {
    return new (16u) cPawnActInterHoldWait;
}

cPawnActInterHoldWait::~cPawnActInterHoldWait() {
}

ACTINTER_CODERET cPawnActInterHoldWait::initInter(cPawnActInterIO& param, uCharacter& owner) {
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterHoldWait::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    return static_cast<ACTINTER_CODERET>(isAIPawnActionCatch(owner) * 2);
}

bool cPawnActInterHoldWait::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    return isAIPawnActionCatch(owner);
}

MtObject* cPawnActInterEnemyClimb::MyDTI::newInstance() const {
    return new (16u) cPawnActInterEnemyClimb;
}

cPawnActInterEnemyClimb::~cPawnActInterEnemyClimb() {
}

bool cPawnActInterEnemyClimb::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    extern bool isAIPawnActionHang(uCharacter&);
    extern bool isAIPawnTargetTarasukuSBCOn(uDDOModel&);
    extern bool isHaveClimbAttackAction(uDDOModel&);
    extern bool isAIPawnTargetCanYusaburi(uEnemy&);
    if (!owner.isHuman()) {
        return false;
    }
    if (pTarget == nullptr) {
        return false;
    }
    uDDOModel* p_unit = pTarget->getDDOModelOwner();
    if (p_unit == nullptr) {
        return false;
    }
    if (!p_unit->isEnemy()) {
        return false;
    }
    if (owner.isHuman()) {
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        uHuman::cEnemyClimbInfo* p_climb_info = p_hm->getEnemyClimbInfo();
        if (p_unit == p_climb_info->mpModel && isAIPawnActionHang(owner)) {
            return false;
        }
    }
    uEnemy* p_em = static_cast<uEnemy*>(p_unit);
    const nEnemy::EM_BASIC_INFO& em_info = nEnemy::emBaseInfoTbl[static_cast<u32>(p_em->mEnemyResID)];
    if (em_info.hangType != nEnemy::HANG_TYPE_CLIMBED) {
        return false;
    }
    if (isAIPawnTargetTarasukuSBCOn(*p_unit)) {
        return false;
    }
    switch (mEnemyStatus) {
    case ENEMY_STATUS_NONE:
        if (!isHaveClimbAttackAction(owner)) {
            return false;
        }
        break;
    case ENEMY_STATUS_NORMAL:
        if (p_em->isRageNow()) {
            return false;
        }
        break;
    case ENEMY_STATUS_ANGER:
        if (!p_em->isRageNow()) {
            return false;
        }
        if (!isAIPawnTargetCanYusaburi(*p_em)) {
            return false;
        }
        break;
    case ENEMY_STATUS_NOT_CHANCE:
        if (p_em->isStatusRage() && p_em->isObjStatus(0x20200)) {
            return false;
        }
        break;
    }
    cpPawnThink* p_pw_think = owner.getPawnThinkPtr();
    if (p_pw_think != nullptr) {
        if (!p_pw_think->getStateCounterFlag(16)) {
            return false;
        }
    }
    return true;
}

ACTINTER_CODERET cPawnActInterEnemyClimb::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterEnemyClimb::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnActionHang(uCharacter&);
    u32& mRno = param.mFreeU32[FREEU32_RNO];
    cpActionManager* p_act_mgr = owner.getActMgrPtr();
    if (p_act_mgr == nullptr) {
    return ACTINTER_CODERET_BREAK;
    }
    s32 act_no = p_act_mgr->getActionNo();
    switch (mRno) {
    case RNO_HANG:
    if (act_no != nHuman::ACT_CATCH_START_LAND && act_no != nHuman::ACT_CATCH_START_AIR) {
        MtVector3 target_pos;
        if (!param.calcTargetOfsPos(&target_pos, 0)) {
            return ACTINTER_CODERET_BREAK;
        }
        if (owner.isObjStatus(1)) {
            setResultActNo(param, owner, nHuman::ACT_CATCH_START_LAND, target_pos);
        } else if (owner.isObjStatus(2)) {
            setResultActNo(param, owner, nHuman::ACT_CATCH_START_AIR, target_pos);
        } else {
            return ACTINTER_CODERET_END;
        }
    } else {
        mRno = RNO_HANG_WAIT;
    }
    break;
    case RNO_HANG_WAIT:
    if (!isAIPawnActionHang(owner)) {
        if (act_no != nHuman::ACT_CATCH_START_LAND && act_no != nHuman::ACT_CATCH_START_AIR) {
            return ACTINTER_CODERET_BREAK;
        }
    } else {
        if (!owner.isHuman()) {
            return ACTINTER_CODERET_BREAK;
        }
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        uHuman::cEnemyClimbInfo* p_climb_info = p_hm->getEnemyClimbInfo();
        if (p_climb_info->mpModel == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        if (p_climb_info->mpModel != param.getTargetUnitDDO(0)) {
            return ACTINTER_CODERET_BREAK;
        }
        return ACTINTER_CODERET_END;
    }
    break;
    }
    return ACTINTER_CODERET_CONTINUE;
}

void cPawnActInterEnemyClimb::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mEnemyStatus);
}

MtObject* cPawnActInterEnemyClimbMove::MyDTI::newInstance() const {
    return new (16u) cPawnActInterEnemyClimbMove;
}

cPawnActInterEnemyClimbMove::~cPawnActInterEnemyClimbMove() {
    return;
}

bool cPawnActInterEnemyClimbMove::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    extern bool isHaveClimbAttackAction(uDDOModel&);
    extern bool isAIPawnTargetCanYusaburi(uEnemy&);
    extern bool isAIPawnActionHang(uCharacter&);
    if (!isAIPawnActionHang(owner)) {
        return false;
    }
    if (pTarget == nullptr) {
        return false;
    }
    uDDOModel* p_model = pTarget->getDDOModelOwner();
    if (p_model == nullptr) {
        return false;
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return false;
    }
    if (p_pl_info->mBaseInfo.mStamina_pri < 100.0f) {
        return false;
    }
    if (!isHaveClimbAttackAction(owner)) {
        if (!p_model->isEnemy()) {
            return false;
        }
        uEnemy* p_em = static_cast<uEnemy*>(p_model);
        const nEnemy::EM_BASIC_INFO& em_info = nEnemy::emBaseInfoTbl[static_cast<u32>(p_em->mEnemyResID)];
        if (em_info.hangType != nEnemy::HANG_TYPE_CLIMBED) {
            return false;
        }
        if (!p_em->isRageNow()) {
            return false;
        }
        if (!isAIPawnTargetCanYusaburi(*p_em)) {
            return false;
        }
    }
    cpPawnThink* p_pw_think = owner.getPawnThinkPtr();
    if (p_pw_think != nullptr) {
        f32 time = p_pw_think->getTargetClimbYorokeTimer();
        if (time > 0.0f) {
            return false;
        }
    }
    return true;
}

ACTINTER_CODERET cPawnActInterEnemyClimbMove::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeF32.elems[0] = 0.0f;
    param.mFreeF32.elems[1] = 0.0f;
    param.mFreeF32.elems[2] = 0.0f;
    param.mFreeU32.elems[0] = 0;
    param.mFreeRealPos.elems[0].x = 0.0f;
    param.mFreeRealPos.elems[0].y = 0.0f;
    param.mFreeRealPos.elems[0].z = 0.0f;
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterEnemyClimbMove::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterEnemyClimbMove::updateInter")
    return {};
}

ACTINTER_CODERET cPawnActInterEnemyClimbMove::updateMoveInfo(cPawnActInterIO& param, uCharacter& owner, const MtVector3& targetPos) {
    f32& mAdjustFrame = param.mFreeF32[FREEF32_ADJUST_FRAME];
    f32& mShuffleFrame = param.mFreeF32[FREEF32_SHUFFLE_FRAME];
    u32& mOldIsVertical = param.mFreeU32[FREEU32_OLD_IS_V];
    MtVector3& mSendMvInfo = param.mFreeRealPos[FREEVEC_MV_INFO];
    bool is_old_vertical = (mOldIsVertical != 0);
    
    if (!owner.isHuman()) {
        return ACTINTER_CODERET_BREAK;
    }
    
    uHuman* p_hm = static_cast<uHuman*>(&owner);
    uHuman::cEnemyClimbInfo* p_climb_info = p_hm->getEnemyClimbInfo();
    if (p_climb_info->mpModel == nullptr) {
        return ACTINTER_CODERET_BREAK;
    }
    
    cpActionManager* p_act_mgr = owner.getActMgrPtr();
    if (p_act_mgr == nullptr) {
        return ACTINTER_CODERET_BREAK;
    }
    
    cAction* p_act = p_act_mgr->getAction();
    if (p_act == nullptr) {
        return ACTINTER_CODERET_BREAK;
    }
    
    cHumanActEnemyClimb* p_act_climb = static_cast<cHumanActEnemyClimb*>(p_act->cast(cHumanActEnemyClimb::DTI));
    if (p_act_climb == nullptr) {
        if (p_act->isKindOf(cHumanActEnemyClimbBase::DTI)) {
            return ACTINTER_CODERET_CONTINUE;
        }
        return ACTINTER_CODERET_BREAK;
    }
    
    MtVector3 owner_world_pos;
    uModel::Joint* p_jnt = owner.getJointFromNo(0);
    if (p_jnt != nullptr) {
        owner_world_pos = p_jnt->mWmat.pos();
    } else {
        owner_world_pos = owner.getWorldPos();
    }
    
    cpInput::stMoveInfo mv_info;
    if (p_act_climb->isVertical() != is_old_vertical) {
        mAdjustFrame = 0.0f;
        mOldIsVertical = p_act_climb->isVertical();
    }
    if (mAdjustFrame <= 0.0f) {
        if (p_act_climb->isVertical()) {
            MtMatrix mtx;
            MtVector3 owner_pos = owner_world_pos;
            MtVector3 clossest_pt;
            MtVector3 clossest_dir;
            f32 cos_value = 0.0f;
            f32 angle = 0.0f;
            f32 dot_x = 0.0f;
    
            mtx = owner.getWorldMatrix(-1);
    
            MtVector3 target_sub;
            f32 to_n_angle;
            MtVector3 target_n;
    
            target_sub = targetPos - owner_pos;
            to_n_angle = nDDOMath::calcAngle(target_sub, mtx.m[2]);
            target_n = mtx.m[2] * -1.0f;
            cos_value = cosf(to_n_angle);
            clossest_pt = targetPos + (target_n * cos_value) * target_sub.length();
            clossest_dir = clossest_pt - owner_pos;
    
            if (clossest_dir.lengthSq() > 1.1920929e-07f) {
                clossest_dir = clossest_dir.normalize();
                angle = nDDOMath::calcAngle(mtx.m[1], clossest_dir);
                dot_x = clossest_dir.innerProduct(mtx.m[0]);
                if (dot_x > 0.0f) {
                    mv_info.lvLX = -sinf(angle);
                } else {
                    mv_info.lvLX = sinf(angle);
                }
                mv_info.lvLY = cosf(angle);
                mAdjustFrame = 3.0f;
            } else {
                mv_info.lvLY = MtRandom::getInstance().randomF32() * 6.2831855f;
                mv_info.lvLX = sinf(mv_info.lvLY);
                mv_info.lvLY = cosf(mv_info.lvLY);
                mAdjustFrame = 6.0f;
            }
    
            if (mShuffleFrame <= 0.0f) {
                f32 tmp = mv_info.lvLX;
                mv_info.lvLX = mv_info.lvLY;
                mv_info.lvLY = tmp;
                mAdjustFrame = 6.0f;
                mShuffleFrame = 60.0f;
            }
    
            if (p_climb_info->mIsStop[0] || p_climb_info->mIsStop[1]) {
                if (p_climb_info->mIsStop[2]) {
                    mv_info.lvLX = 1.0f;
                } else if (p_climb_info->mIsStop[3]) {
                    mv_info.lvLX = -1.0f;
                } else if (mv_info.lvLX > 0.0f) {
                    mv_info.lvLX = 1.0f;
                } else {
                    mv_info.lvLX = -1.0f;
                }
                mAdjustFrame = 30.0f;
            } else if (p_climb_info->mIsStop[2] || p_climb_info->mIsStop[3]) {
                if (mv_info.lvLY > 0.0f) {
                    mv_info.lvLY = 1.0f;
                } else {
                    mv_info.lvLY = -1.0f;
                }
                mAdjustFrame = 30.0f;
            }
    
            mv_info.angle = 0.0f;
        } else {
            f32 angle = nDDOMath::getTargetRadianY(targetPos, owner_world_pos);
            if (p_climb_info->mIsStop[0]) {
                angle = nDDOMath::clampRadian(angle + 1.5707965f);
                mAdjustFrame = 60.0f;
                mv_info.lvLX = 0.0f;
                mv_info.lvLY = 0.9f;
            } else {
                mAdjustFrame = 3.0f;
                mv_info.lvLX = 0.0f;
                mv_info.lvLY = 0.9f;
                if (mShuffleFrame <= 0.0f) {
                    angle = nDDOMath::clampRadian(angle + 1.5707965f);
                    mAdjustFrame = 6.0f;
                    mShuffleFrame = 60.0f;
                }
            }
            mv_info.angle = angle;
        }
    
        mSendMvInfo.x = mv_info.lvLX;
        mSendMvInfo.y = mv_info.lvLY;
        mSendMvInfo.z = mv_info.angle;
    } else {
        mAdjustFrame -= owner.getDeltaTime();
        mShuffleFrame -= owner.getDeltaTime();
    }
    
    setResultAngle(param, owner, mSendMvInfo.z);
    param.mAIRetMoveInfo.speed = 1.0f;
    param.mAIRetMoveInfo.type = cpInput::MV_RUN;
    param.mAIRetMoveInfo.lvLX = mSendMvInfo.x;
    param.mAIRetMoveInfo.lvLY = mSendMvInfo.y;
    return ACTINTER_CODERET_CONTINUE;
}

bool cPawnActInterEnemyClimbMove::isEnableGoalHangPos(cPawnActInterIO& param, uCharacter& owner, MtVector3& targetPos, f32 range) {
    MtVector3 owner_pos;
    uModel::Joint* p_jnt = owner.getJointFromNo(0);
    if (p_jnt) {
        owner_pos = p_jnt->getWorldMat().pos();
    } else {
        owner_pos = owner.getWorldPos();
    }
    if (!nDDOMath::isInSide(owner_pos, targetPos, range + 25.0f, -1.0f)) {
        return false;
    }
    MtVector3 sub_dir = targetPos - owner_pos;
    if (sub_dir.lengthSq() < 1.1920929e-07f) {
        return true;
    }
    sub_dir = sub_dir.normalizeFast();
    MtVector3 vec = MtVector3::AxisZ;
    if (p_jnt) {
        vec = vec.transformNormal(p_jnt->getWorldMat());
    } else {
        vec = vec.transformNormal(owner.getWorldNullMatrix());
    }
    f32 ip = sub_dir.innerProduct(vec);
    if (ip < 0.707106709f) {
        return false;
    }
    return true;
}

void cPawnActInterEnemyClimbMove::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(&mOptFlag), t0 * 4u);
}

MtObject* cPawnActInterEnemyClimbAttack::MyDTI::newInstance() const {
    return new (16u) cPawnActInterEnemyClimbAttack;
}

cPawnActInterEnemyClimbAttack::~cPawnActInterEnemyClimbAttack() {
}

bool cPawnActInterEnemyClimbAttack::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    extern bool isHaveClimbAttackAction(uDDOModel&);
    extern u32 getAIPawnJob05ElementClimbOcdBad(uCharacter&);
    extern u32 getAIPawnJob05GuardChargeStack(uDDOModel&);
    extern bool isAIPawnTargetCanYusaburi(uEnemy&);
    if (pTarget == nullptr) {
        return false;
    }
    if (mClimbTargetOnly) {
        uDDOModel* p_model = pTarget->getDDOModelOwner();
        if (p_model == nullptr) {
            return false;
        }
        cContextInterface& context = owner.getContextInterface();
        cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
        if (p_pl_info == nullptr) {
            return false;
        }
        if (p_pl_info->mBaseInfo.mStamina_pri < 100.0f) {
            return false;
        }
        if (!isHaveClimbAttackAction(owner)) {
            if (!p_model->isEnemy()) {
                return false;
            }
            uEnemy* p_em = static_cast<uEnemy*>(p_model);
            const nEnemy::EM_BASIC_INFO& em_info = nEnemy::emBaseInfoTbl[static_cast<u32>(p_em->mEnemyResID)];
            if (em_info.hangType != nEnemy::HANG_TYPE_CLIMBED) {
                return false;
            }
            if (!p_em->isRageNow()) {
                return false;
            }
            if (!isAIPawnTargetCanYusaburi(*p_em)) {
                return false;
            }
        }
        cpPawnThink* p_pw_think = owner.getPawnThinkPtr();
        if (p_pw_think != nullptr) {
            f32 time = p_pw_think->getTargetClimbYorokeTimer();
            if (time > 0.0f) {
                return false;
            }
        }
    }
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() == nHuman::JOB_ID_05) {
        if (mType == EM_CLIMB_TYPE_ATK) {
            uDDOModel* p_unit = pTarget->getDDOModelOwner();
            if (p_unit == nullptr) {
                return false;
            }
            cpOcdCtrl* p_ocd_ctrl = p_unit->getOcdCtrlPtr();
            if (p_ocd_ctrl == nullptr) {
                return false;
            }
            u32 ocd_type = getAIPawnJob05ElementClimbOcdBad(owner);
            if (ocd_type == 0) {
                return false;
            }
            if (p_ocd_ctrl->isOcdActive(ocd_type)) {
                return false;
            }
            u32 stack = getAIPawnJob05GuardChargeStack(owner);
            if (stack == 0) {
                return false;
            }
        }
    }
    if (mType == EM_CLIMB_TYPE_SHAC) {
        if (pTarget->getDDOModelOwner() != nullptr && pTarget->getDDOModelOwner()->isEnemy()) {
            uEnemy* p_em = static_cast<uEnemy*>(pTarget->getDDOModelOwner());
            if (p_em != nullptr) {
                if (!isAIPawnTargetCanYusaburi(*p_em)) {
                    return false;
                }
            }
        }
    }
    return true;
}

ACTINTER_CODERET cPawnActInterEnemyClimbAttack::initInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& mRno = param.mFreeU32[0];
    u32& mOldActNo = param.mFreeU32[1];
    f32& mChgTimer = param.mFreeF32[0];
    mRno = 0;
    mOldActNo = 0xffffffff;
    if (mTrgType == 3) {
        cContextInterface& context = owner.mContextInterface;
        u32 lv = cContextInterface::getLv(context.mpContextInstance, context.mpContextCharacter);
        MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("EM_CLM_CHG", MtVector4(0.3f, 0.6f, 0.8f, 1.0f));
        f32 rate;
        if (lv <= 10) {
            rate = val.x;
        } else if (lv <= 20) {
            rate = val.y;
        } else if (lv <= 30) {
            rate = val.z;
        } else {
            rate = val.w;
        }
        f32 lot = MtRandom::instance.randomF32();
        if (lot > rate) {
            mChgTimer = MtRandom::instance.randomF32() * 30.0f + 5.0f;
            return ACTINTER_CODERET_END;
        }
    }
    mChgTimer = 0.0f;
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterEnemyClimbAttack::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterEnemyClimbAttack::updateInter")
    return {};
}

bool cPawnActInterEnemyClimbAttack::isEndClimbAttack(cPawnActInterIO& param, uCharacter& owner) {
    extern u32 getAIPawnJob05ElementClimbOcdBad(uCharacter& owner);
    extern bool checkAIPawnStaminaRate(uCharacter& target, f32 minVal, f32 maxVal);
    extern f32 getAIPawnJob05GuardCharge(uDDOModel& owner);
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() == nHuman::JOB_ID_05 && mType == EM_CLIMB_TYPE_ATK) {
        uDDOModel* p_unit = param.getTargetUnitDDO(0);
        if (p_unit == nullptr) {
            return true;
        }
        cpOcdCtrl* p_ocd_ctrl = p_unit->getOcdCtrlPtr();
        if (p_ocd_ctrl == nullptr) {
            return true;
        }
        u32 ocd_type = getAIPawnJob05ElementClimbOcdBad(owner);
        if (ocd_type == 0) {
            return true;
        }
        if (p_ocd_ctrl->isOcdActive(ocd_type)) {
            return true;
        }
        if (checkAIPawnStaminaRate(owner, 0.0f, 0.2f)) {
            return true;
        }
        f32 val = getAIPawnJob05GuardCharge(owner);
        if (val <= 0.0f) {
            return true;
        }
    }
    return false;
}

void cPawnActInterEnemyClimbAttack::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mType);
    nDDOIO::readData(r, mTrgType);
    nDDOIO::readData(r, mClimbTargetOnly);
    mIsUseUpGradeSkill = r.readU8() != 0;
}

MtObject* cPawnActInterDamage::MyDTI::newInstance() const {
    return new (16u) cPawnActInterDamage;
}

cPawnActInterDamage::~cPawnActInterDamage() {
}

ACTINTER_CODERET cPawnActInterDamage::initInter(cPawnActInterIO& param, uCharacter& owner) {
    if (isUseEngetsu(param, owner)) {
        param.mFreeU32.elems[0] = 1;
    } else {
        if (isUseKamae(param, owner)) {
            param.mFreeU32.elems[0] = 2;
        } else {
            if (isUseTaima(param, owner)) {
                param.mFreeU32.elems[0] = 3;
            } else {
                if (isUseGoldBody(param, owner)) {
                    param.mFreeU32.elems[0] = 4;
                    mLifeFrame = 450.0f;
                } else {
                    if (isUseJob10CS02(param, owner)) {
                        param.mFreeU32.elems[0] = 5;
                    } else {
                        param.mFreeU32.elems[0] = 0;
                    }
                }
            }
        }
    }
    param.mFreeF32.elems[0] = sAIPawnSys::getInstance()->getPawnPrmF32("DMG_CN_FRM", 10.0f);
    param.mFreeU32.elems[1] = 0;
    return ACTINTER_CODERET_END;
}

bool cPawnActInterDamage::isUseEngetsu(cPawnActInterIO& param, uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() != nHuman::JOB_ID_01) {
        return false;
    }
    u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB01_CUSTOM06);
    if (skill_pos == 0) {
        return false;
    }
    u32 skill_lv = getAIPawnCustomSkillLv(owner, nHuman::CUSTOM_SKILL_ID_06);
    if (skill_lv == nHuman::HM_SKILL_LV_NONE) {
        return false;
    }
    if (!checkUseSkillStamina(param, owner)) {
        return false;
    }
    f32 rate = getUseSkillRate(param, owner);
    f32 lot = MtRandom::instance.randomF32();
    if (lot > rate) {
        return false;
    }
    return true;
}

bool cPawnActInterDamage::isUseKamae(cPawnActInterIO& param, uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() != nHuman::JOB_ID_02) {
        return false;
    }
    u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB02_CUSTOM06);
    if (skill_pos == 0) {
        return false;
    }
    u32 skill_lv = getAIPawnCustomSkillLv(owner, nHuman::CUSTOM_SKILL_ID_06);
    if (skill_lv < nHuman::HM_SKILL_LV_06) {
        return false;
    }
    if (!owner.isHuman()) {
        return false;
    }
    uHuman* p_hm = static_cast<uHuman*>(&owner);
    cpJob02* p_job02 = p_hm->mpJob02;
    if (p_job02 == nullptr) {
        return false;
    }
    if (!p_job02->isEnableCustom06()) {
        return false;
    }
    if (!checkUseSkillStamina(param, owner)) {
        return false;
    }
    f32 rate = getUseSkillRate(param, owner);
    f32 lot = MtRandom::instance.randomF32();
    if (lot > rate) {
        return false;
    }
    return true;
}

bool cPawnActInterDamage::isUseTaima(cPawnActInterIO& param, uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() != nHuman::JOB_ID_07) {
        return false;
    }
    u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB07_CUSTOM09);
    if (skill_pos == 0) {
        return false;
    }
    u32 skill_lv = getAIPawnCustomSkillLv(owner, nHuman::CUSTOM_SKILL_ID_09);
    if (skill_lv < nHuman::HM_SKILL_LV_06) {
        return false;
    }
    if (!owner.isHuman()) {
        return false;
    }
    uHuman* p_hm = static_cast<uHuman*>(&owner);
    cpJob07* p_job07 = p_hm->mpJob07;
    if (p_job07 == nullptr) {
        return false;
    }
    if (!p_job07->IsCanAttitudeOfFury()) {
        return false;
    }
    if (p_job07->getFuryLevel() == cpJob07::FURY_LEVEL_2) {
        return false;
    }
    if (!checkUseSkillStamina(param, owner)) {
        return false;
    }
    f32 rate = getUseSkillRate(param, owner);
    f32 lot = MtRandom::instance.randomF32();
    if (lot > rate) {
        return false;
    }
    return true;
}

bool cPawnActInterDamage::isUseGoldBody(cPawnActInterIO& param, uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() != nHuman::JOB_ID_09) {
        return false;
    }
    u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB09_CUSTOM08);
    if (skill_pos == 0) {
        return false;
    }
    cAITargetInfo* p_near = param.getNearEnemyTargetInfoAttack(owner.getWorldPos(), 500.0f);
    if (p_near == nullptr) {
        return false;
    }
    u32 skill_lv = getAIPawnCustomSkillLv(owner, nHuman::CUSTOM_SKILL_ID_08);
    if (skill_lv < nHuman::HM_SKILL_LV_06) {
        return false;
    }
    if (!owner.isHuman()) {
        return false;
    }
    if (!checkUseSkillStamina(param, owner)) {
        return false;
    }
    f32 rate;
    u32 lv = context.getLv();
    MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("DMG_CN_RATE", MtVector4(0.35f, 0.4f, 0.45f, 0.5f));
    if (lv <= 10) {
        rate = val.x;
    } else if (lv <= 20) {
        rate = val.y;
    } else if (lv <= 30) {
        rate = val.z;
    } else {
        rate = val.w;
    }
    f32 lot = MtRandom::instance.randomF32();
    if (lot > rate) {
        return false;
    }
    return true;
}

bool cPawnActInterDamage::isUseJob10CS02(cPawnActInterIO& param, uCharacter& owner) {
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() != nHuman::JOB_ID_10) {
        return false;
    }
    u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB10_CUSTOM02);
    if (skill_pos == 0) {
        return false;
    }
    u32 skill_lv = getAIPawnCustomSkillLv(owner, nHuman::CUSTOM_SKILL_ID_02);
    if (skill_lv == nHuman::HM_SKILL_LV_NONE) {
        return false;
    }
    if (!checkUseSkillStamina(param, owner)) {
        return false;
    }
    f32 rate = getUseSkillRate(param, owner);
    f32 lot = MtRandom::instance.randomF32();
    if (lot > rate) {
        return false;
    }
    return true;
}

ACTINTER_CODERET cPawnActInterDamage::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnDamageAction(uDDOModel&);
    u32& mActType = param.mFreeU32[FREEU32_ACT_TYPE];
    f32& mActWaitFrame = param.mFreeF32[FREEF32_WAIT_FRAME];
    if (isAIPawnDamageAction(owner)) {
        if (mActWaitFrame > 0.0f) {
            if (owner.isObjStatus(1)) {
                mActWaitFrame -= owner.getDeltaTime();
            }
        }
        if (mActWaitFrame <= 0.0f) {
            switch (mActType) {
            case ACT_TYPE_ENGETSU:
            case ACT_TYPE_KAMAE:
                updateInterEngetsu(param, owner);
                break;
            case ACT_TYPE_TAIMA:
                updateInterTaima(param, owner);
                break;
            case ACT_TYPE_GOLD_BODY:
                updateInterGoldBody(param, owner);
                break;
            case ACT_TYPE_JOB10CS02:
                updateInterJob10CS02(param, owner);
                break;
            }
        } else {
            if (isUseUkemi(param, owner)) {
                updateInterUkemi(param, owner);
            }
        }
        return ACTINTER_CODERET_CONTINUE;
    }
    if (mActType == ACT_TYPE_GOLD_BODY) {
        updateInterGoldBody(param, owner);
        if (param.mFreeU32[FREEU32_ACT_TYPE_FREE] != ACT_FREE_GOLD_BODY_END) {
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    return ACTINTER_CODERET_END;
}

void cPawnActInterDamage::updateInterGoldBody(cPawnActInterIO& param, uCharacter& owner) {
    u32& mActType = param.mFreeU32[0];
    u32& mActTypeFree = param.mFreeU32[1];
    if (!owner.isHuman()) {
        mActType = 0;
        mActTypeFree = 2;
        return;
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        mActType = 0;
        mActTypeFree = 2;
        return;
    }
    switch (mActTypeFree) {
    case 0: {
        bool angle_in = true;
        f32 angle = 0.0f;
        cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
        if (p_near == nullptr) {
            mActTypeFree = 2;
            break;
        }
        const MtVector3& target_pos = p_near->getAITargetInfoOfsPos();
        f32 chk_angle = getGuardActCheckAngleY(param, owner);
        u32 act_no = getAIOwnerActionNo(owner);
        angle_in = nDDOMath::isFront(owner.getWorldPos(), target_pos, chk_angle, 0.52359885f);
        angle = nDDOMath::calcXZAngle(owner.getWorldPos(), target_pos);
        if (act_no != 0x1015) {
            if (!angle_in) {
                setResultActNo(param, owner, 0x1015, angle);
            } else {
                setResultActNo(param, owner, 0x1015);
            }
        } else {
            mActTypeFree = 1;
        }
        break;
    }
    case 1: {
        s32 flag = getNoticeFlag(param, owner, owner.getWorldPos());
        bool is_end = true;
        if (!(flag & 4)) {
            if (param.mLifeFrameCode < 90.0f) {
                break;
            }
            cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
            if (p_near != nullptr && p_pl_info->getStamina() >= 300.0f && !(param.mLifeFrameCode > 300.0f)) {
                is_end = false;
            }
        }
        if (!is_end) {
            break;
        }
        setResultActNo(param, owner, 0x1018);
        mActTypeFree = 2;
    }
    case 2:
        mActType = 0;
        break;
    }
}

bool cPawnActInterDamage::isUseUkemi(cPawnActInterIO& param, uCharacter& owner) {
    if ((owner.mObjStatus & 8ul) != 0) {
        if (owner.uDDOModel::mIsHuman) {
            u8 t0 = cContextInterface::getJob(owner.mContextInterface.mpContextInstance);
            if (t0 == 7) {
                unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 13376);
                if (t1 != 0) {
                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)) + 255) > 9) {
                        return false;
                    } else {
                        u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)));
                        if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t1 + (static_cast<unsigned long>(t3) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(nHuman::GROW_NORMAL_SKILL_ID_03)) * 4)) + 3176)) <= 0) {
                            return false;
                        } else {
                            return true;
                        }
                    }
                } else {
                    return false;
                }
            } else {
                if (t0 == 1) {
                    unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&owner) + 13376);
                    if (t2 != 0) {
                        if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)) + 255) > 9) {
                            return false;
                        } else {
                            u32 t4 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 40)));
                            if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t2 + (static_cast<unsigned long>(t4) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(nHuman::GROW_NORMAL_SKILL_ID_03)) * 4)) + 3176)) > 0) {
                                return true;
                            } else {
                                return false;
                            }
                        }
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

MtObject* cPawnActInterEscapeNotice::MyDTI::newInstance() const {
    return new (16u) cPawnActInterEscapeNotice;
}

cPawnActInterEscapeNotice::~cPawnActInterEscapeNotice() {
}

ACTINTER_CODERET cPawnActInterEscapeNotice::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeF32.elems[0] = 0.0f;
    param.mFreeF32.elems[1] = 0.0f;
    param.mFreeU32.elems[2] = 0;
    param.mFreeU32.elems[3] = 0;
    param.mFreeU32.elems[0] = 0;
    param.mFreeU32.elems[1] = 0;
    param.mFreeRealPos.elems[0] = MtVector3::Zero;
    param.mFreeF32.elems[2] = 0.0f;
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterEscapeNotice::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnEnableChantBackStep(uCharacter&);
    u32& mActTypeOld = param.mFreeU32[FREEU32_ACT_TYPE_OLD];
    f32& mNoticeCnt = param.mFreeF32[FREEF32_NOTICE_CNT];
    f32& mJumpNGTime = param.mFreeF32[FREEU32_JUMP_CHECK_NG_TIMER];
    u32 type = calcEscapeType(param, owner);
    mNoticeCnt += owner.getDeltaTime();
    if (type == ACT_TYPE_NONE) {
        if (mNoticeCnt < 15.0f) {
            type = mActTypeOld;
        }
    } else {
        mActTypeOld = type;
    }
    param.mAIRetEscapeThink = true;
    cContextInterface& context = owner.getContextInterface();
    if (context.getJob() == nHuman::JOB_ID_06) {
        bool use_chant_cancel = true;
        if (type == ACT_TYPE_BACKSTEP) {
            if (isAIPawnEnableChantBackStep(owner)) {
                use_chant_cancel = false;
            }
        }
        if (use_chant_cancel && owner.isObjStatus(0x100)) {
            cpInput::unBtnInfo btn_on;
            cpInput::unBtnInfo btn_trg;
            btn_on.raw = 0;
            btn_trg.raw = 0;
            btn_trg.jump = 1;
            btn_trg.actCancel = 1;
            setResultBtnDirect(param, owner, btn_on, btn_trg);
            cpPawnThink* p_pw_think = owner.getPawnThinkPtr();
            if (p_pw_think != nullptr) {
                p_pw_think->clearNextChantAction();
            }
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    switch (type) {
    case ACT_TYPE_MOVE:
        updateTypeMove(param, owner);
        break;
    case ACT_TYPE_DASH:
        updateTypeDash(param, owner);
        break;
    case ACT_TYPE_JUMP:
        if (mJumpNGTime <= 0.0f) {
            updateTypeJump(param, owner);
        } else {
            updateTypeMove(param, owner);
        }
        break;
    case ACT_TYPE_GUARD:
        updateTypeGuard(param, owner);
        break;
    case ACT_TYPE_JUST_GUARD:
        updateTypeJustGuard(param, owner);
        break;
    case ACT_TYPE_EVASION:
        updateTypeEvasion(param, owner);
        break;
    case ACT_TYPE_BACKSTEP:
        updateTypeBackStep(param, owner);
        break;
    case ACT_TYPE_SORASHI_KIRI:
        updateTypeSorashiKiri(param, owner);
        break;
    case ACT_TYPE_KAESHI_KERI:
        updateTypeKaeshiKiri(param, owner);
        break;
    case ACT_TYPE_CENTURION_SPIKE:
        updateTypeCenturionSpike(param, owner);
        break;
    case ACT_TYPE_CHARIOT_MOVE:
        updateTypeChariotMove(param, owner);
        break;
    case ACT_TYPE_STUN_SHIELD:
        updateTypeStunShield(param, owner);
        break;
    case ACT_TYPE_SHIELD_DODGE:
        updateTypeShieldDodge(param, owner);
        break;
    case ACT_TYPE_ENDURE:
        updateTypeEndure(param, owner);
        break;
    case ACT_TYPE_KAWASHI_KIRI:
        updateTypeKawashiKiri(param, owner);
        break;
    case ACT_TYPE_MUSHIN_KIRI:
        updateTypeMushinKiri(param, owner);
        break;
    case ACT_TYPE_TAIMA:
        updateTypeTaima(param, owner);
        break;
    case ACT_TYPE_NAGASHI_ANSATSU:
        updateTypeNagashiAnsatsu(param, owner);
        break;
    case ACT_TYPE_AVOID_ALCHEMY:
        updateTypeAvoidAlchemy(param, owner);
        break;
    case ACT_TYPE_GOLD_BODY:
        updateTypeGoldBody(param, owner);
        break;
    case ACT_TYPE_JOB01_CS14:
        updateTypeShoryutate(param, owner);
        break;
    case ACT_TYPE_JOB05_CS13:
        updateTypeGuardImpact(param, owner);
        break;
    case ACT_TYPE_AIR_TRAP:
        updateTypeDolsTrap(param, owner);
        break;
    case ACT_TYPE_JOB10KAIHI:
        updateTypeEvasion(param, owner);
        break;
    default:
        return ACTINTER_CODERET_END;
    }
    return ACTINTER_CODERET_CONTINUE;
}

u32 cPawnActInterEscapeNotice::calcEscapeType(cPawnActInterIO& param, uCharacter& owner) {
    s32 flag = getNoticeFlag(param, owner, owner.getWorldPos());
    if (flag == 0) {
        u32& mActType = param.mFreeU32[FREEU32_ACT_TYPE];
        switch (mActType) {
        case ACT_TYPE_CENTURION_SPIKE:
            if (!isEndTypeCenturionSpike(param, owner)) {
                return mActType;
            }
            break;
        case ACT_TYPE_KAWASHI_KIRI:
            if (!isEndTypeKawashiKiri(param, owner)) {
                return mActType;
            }
            break;
        case ACT_TYPE_GOLD_BODY:
            if (!isEndTypeGoldBody(param, owner)) {
                return mActType;
            }
            break;
        case ACT_TYPE_JOB01_CS14:
            if (!isEndTypeShoryutate(param, owner)) {
                return mActType;
            }
            break;
        case ACT_TYPE_JOB05_CS13:
            if (!isEndGuardImpact(param, owner)) {
                return mActType;
            }
            break;
        }
        return ACT_TYPE_NONE;
    }
    u32 act_type;
    if (flag & 2) {
        act_type = calcEscapeTypeNotice2(param, owner, flag);
    } else {
        act_type = calcEscapeTypeNotice1(param, owner, flag);
    }
    return act_type;
}

__attribute__((weak)) bool cPawnActInterEscapeNotice::updateTypeJump(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterEscapeNotice::updateTypeJump")
    return {};
}

__attribute__((weak)) void cPawnActInterEscapeNotice::updateTypeGuard(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterEscapeNotice::updateTypeGuard")
    /* stub */
}

void cPawnActInterEscapeNotice::updateTypeEvasion(cPawnActInterIO& param, uCharacter& owner) {
    MtVector3 safe_pos(MtVector3::Zero);
    calcEscapeSafePos(param, owner, safe_pos, false, false);
    f32 angle = nDDOMath::calcXZAngle(owner.getWorldPos(), safe_pos);
    cContextInterface& context = owner.getContextInterface();
    u32 owner_job = context.getJob();
    switch (owner_job) {
    case nHuman::JOB_ID_02:
        setResultActNo(param, owner, nHuman::ACT_JOB_02_BASE_EVASION_00, angle);
        break;
    case nHuman::JOB_ID_10:
        setResultActNo(param, owner, nHuman::ACT_JOB_10_DODGE, angle);
        break;
    default:
        setResultActNo(param, owner, nHuman::ACT_JOB_02_BASE_EVASION_00, angle);
        break;
    }
}

void cPawnActInterEscapeNotice::updateTypeBackStep(cPawnActInterIO& param, uCharacter& owner) {
    MtVector3 safe_pos(MtVector3::Zero);
    calcEscapeSafePos(param, owner, safe_pos, false, false);
    f32 angle = nDDOMath::calcXZAngle(owner.getWorldPos(), safe_pos);
    angle = nDDOMath::clampRadian(angle + 3.14159298f);
    cContextInterface& context = owner.getContextInterface();
    u32 owner_job = context.getJob();
    switch (owner_job) {
    case nHuman::JOB_ID_03:
        setResultActNo(param, owner, nHuman::ACT_JOB03_CUSTOM09, angle);
        break;
    case nHuman::JOB_ID_06:
        setResultActNo(param, owner, nHuman::ACT_JOB_06_BACKSTEP, angle);
        break;
    }
}

void cPawnActInterEscapeNotice::updateTypeCenturionSpike(cPawnActInterIO& param, uCharacter& owner) {
    u32& mActType = param.mFreeU32[FREEU32_ACT_TYPE];
    u32& mActTypeFree = param.mFreeU32[FREEU32_ACT_TYPE_FREE];
    
    if (!owner.isHuman()) {
        return;
    }
    
    u32 act_no = getAIOwnerActionNo(owner);
    uHuman* p_hm = static_cast<uHuman*>(&owner);
    
    bool angle_in = true;
    f32 angle = 0.0f;
    cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
    if (p_near == nullptr) {
        return;
    }
    
    const MtVector3& target_pos = p_near->getAITargetInfoOfsPos();
    f32 chk_angle = getGuardActCheckAngleY(param, owner);
    angle_in = nDDOMath::isFront(owner.getWorldPos(), target_pos, chk_angle, 0.52359885f);
    angle = nDDOMath::calcXZAngle(owner.getWorldPos(), target_pos);
    
    switch (mActTypeFree) {
    case ACT_FREE_CENTURION_BEGIN:
        if (act_no != nHuman::ACT_JOB01_CUSTOM05) {
            if (angle_in) {
                setResultActNo(param, owner, nHuman::ACT_JOB01_CUSTOM05);
            } else {
                setResultMove(param, owner, angle, 1.0f);
            }
        } else {
            mActTypeFree = ACT_FREE_CENTURION_STEP2;
        }
        break;
    case ACT_FREE_CENTURION_STEP2: {
        if (p_hm->isBeforeAttackHit()) {
            setResultActNo(param, owner, nHuman::ACT_JOB01_CUSTOM05, target_pos);
        }
        cpActionManager* p_act_mgr = owner.getActMgrPtr();
        if (p_act_mgr == nullptr) {
            mActTypeFree = ACT_FREE_CENTURION_END;
            break;
        }
        cAction* p_act = p_act_mgr->getAction();
        if (p_act == nullptr) {
            mActTypeFree = ACT_FREE_CENTURION_END;
            break;
        }
        cJob01Custom05* p_job_act = static_cast<cJob01Custom05*>(p_act->cast(cJob01Custom05::DTI));
        if (p_job_act == nullptr) {
            mActTypeFree = ACT_FREE_CENTURION_END;
            break;
        }
        u32 loop_cnt = p_job_act->getLoopCnt();
        u32 loop_max = p_job_act->getLoopMax();
        if (loop_max <= loop_cnt) {
            mActTypeFree = ACT_FREE_CENTURION_END;
        }
        break;
    }
    case ACT_FREE_CENTURION_END:
        mActType = ACT_TYPE_NONE;
        break;
    default:
        break;
    }
}

__attribute__((weak)) void cPawnActInterEscapeNotice::updateTypeKawashiKiri(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterEscapeNotice::updateTypeKawashiKiri")
    /* stub */
}

void cPawnActInterEscapeNotice::updateTypeGoldBody(cPawnActInterIO& param, uCharacter& owner) {
    u32& mActType = param.mFreeU32[FREEU32_ACT_TYPE];
    u32& mActTypeFree = param.mFreeU32[FREEU32_ACT_TYPE_FREE];
    f32& mNoticeCnt = param.mFreeF32[FREEF32_NOTICE_CNT];
    if (!owner.isHuman()) {
        mActTypeFree = 2;
        mActType = ACT_TYPE_NONE;
        return;
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    u32 act_no = getAIOwnerActionNo(owner);
    if (p_pl_info == nullptr) {
        mActTypeFree = 2;
        mActType = ACT_TYPE_NONE;
        return;
    }
    switch (mActTypeFree) {
    case 0: {
        bool angle_in = true;
        f32 angle = 0.0f;
        cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
        if (p_near == nullptr) {
            break;
        }
        const MtVector3& target_pos = p_near->getAITargetInfoOfsPos();
        f32 chk_angle = getGuardActCheckAngleY(param, owner);
        angle_in = nDDOMath::isFront(owner.getWorldPos(), target_pos, chk_angle, 0.52359885f);
        angle = nDDOMath::calcXZAngle(owner.getWorldPos(), target_pos);
        if (act_no != nHuman::ACT_JOB09_CUSTOM08) {
            if (!angle_in) {
                setResultActNo(param, owner, nHuman::ACT_JOB09_CUSTOM08, angle);
            } else {
                setResultActNo(param, owner, nHuman::ACT_JOB09_CUSTOM08);
            }
        } else {
            mActTypeFree = 1;
        }
        break;
    }
    case 1: {
        s32 flag = getNoticeFlag(param, owner, owner.getWorldPos());
        if (!(flag & 4)) {
            if (param.mLifeFrameCode < 90.0f) {
                break;
            }
            bool is_end = true;
            cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
            if (p_near != nullptr && p_pl_info->getStamina() >= 300.0f && !(param.mLifeFrameCode > 300.0f)) {
                is_end = false;
            }
            if (!is_end) {
                break;
            }
        }
        setResultActNo(param, owner, nHuman::ACT_JOB09_CUSTOM08_END);
        mActTypeFree = 2;
    }
    case 2:
        mActType = ACT_TYPE_NONE;
        break;
    }
}

__attribute__((weak)) void cPawnActInterEscapeNotice::updateTypeShoryutate(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterEscapeNotice::updateTypeShoryutate")
    /* stub */
}

void cPawnActInterEscapeNotice::updateTypeGuardImpact(cPawnActInterIO& param, uCharacter& owner) {
    u32& mActType = param.mFreeU32[FREEU32_ACT_TYPE];
    u32& mActTypeFree = param.mFreeU32[FREEU32_ACT_TYPE_FREE];
    f32& mNoticeCnt = param.mLifeFrameCode;
    
    if (!owner.isHuman()) {
        return;
    }
    
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    u32 act_no = getAIOwnerActionNo(owner);
    
    if (p_pl_info == nullptr) {
        return;
    }
    
    switch (mActTypeFree) {
    case ACT_FREE_GUARD_IMPACT_BEGIN: {
        bool angle_in = true;
        f32 angle = 0.0f;
        cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
        if (p_near != nullptr) {
            const MtVector3& target_pos = p_near->getAITargetInfoOfsPos();
            f32 chk_angle = getGuardActCheckAngleY(param, owner);
            angle_in = nDDOMath::isFront(owner.getWorldPos(), target_pos, chk_angle, 0.52359885f);
            angle = nDDOMath::calcXZAngle(owner.getWorldPos(), target_pos);
        }
        if (angle_in) {
            setResultActNo(param, owner, nHuman::ACT_JOB05_CUSTOM13);
        } else {
            setResultActNo(param, owner, nHuman::ACT_JOB05_CUSTOM13, angle);
        }
        mActTypeFree = ACT_FREE_GUARD_IMPACT_ACTION_WAIT;
        break;
    }
    case ACT_FREE_GUARD_IMPACT_ACTION_WAIT: {
        setResultActNoHold(param, owner, nHuman::ACT_JOB05_CUSTOM13);
        if (act_no == nHuman::ACT_JOB05_CUSTOM13) {
            mActTypeFree = ACT_FREE_GUARD_IMPACT_CONTINUE;
        }
        break;
    }
    case ACT_FREE_GUARD_IMPACT_CONTINUE: {
        bool is_end = false;
        if (mNoticeCnt > 240.0f) {
            is_end = true;
        }
        s32 flag = getNoticeFlag(param, owner, owner.getWorldPos());
        if ((flag & 0x4) != 0) {
            is_end = true;
        }
        bool isAdvanceAttack = false;
        if (context.getJob() == nHuman::JOB_ID_05) {
            uHuman* p_hm = static_cast<uHuman*>(&owner);
            cpJob05* p_job05 = p_hm->mpJob05;
            isAdvanceAttack = p_job05->isCS13AdvAttack();
        }
        cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
        if (p_near != nullptr) {
            owner.setTargetPos(p_near->getAITargetInfoOfsPos());
            context.setTargetPos(p_near->getAITargetInfoOfsPos());
            if (isAdvanceAttack) {
                if (p_pl_info->getStamina() >= 300.0f) {
                    is_end = true;
                }
            }
        }
        if (is_end) {
            mActTypeFree = ACT_FREE_GUARD_IMPACT_END;
        } else {
            setResultActNoHold(param, owner, nHuman::ACT_JOB05_CUSTOM13);
        }
        break;
    }
    case ACT_FREE_GUARD_IMPACT_END: {
        mActType = ACT_TYPE_NONE;
        break;
    }
    default:
        break;
    }
}

u32 cPawnActInterEscapeNotice::calcEscapeTypeNotice1(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    u32& mActType = param.mFreeU32[FREEU32_ACT_TYPE];
    u32& mActTypeFree = param.mFreeU32[FREEU32_ACT_TYPE_FREE];
    u32& mActNotice = param.mFreeU32[FREEU32_IS_ACT_NOTICE];
    f32& mNoticeCnt = param.mFreeF32[FREEF32_NOTICE_CNT];
    u32 ret = ACT_TYPE_NONE;
    bool chg_type = true;
    if (mActType != ACT_TYPE_NONE && mActNotice == ACT_NOTICE_01) {
        chg_type = false;
    }
    if (mActType == ACT_TYPE_GOLD_BODY || mActType == ACT_TYPE_JOB05_CS13) {
        chg_type = false;
    }
    if (chg_type) {
        if (owner.isPawn() && param.mInParam.mThinkBattleStatus != 1 && param.mInParam.mFlgEscapeThink != 0.0f) {
            ret = calcEscaleTypeNotice1Dash(param, owner, noticeFlag);
            if (ret == ACT_TYPE_NONE) {
                ret = ACT_TYPE_MOVE;
            }
        } else if (owner.isNpc() || param.mInParam.mThinkBattleStatus == 1) {
            ret = calcEscaleTypeNotice1BackStep(param, owner, noticeFlag);
            if (ret == ACT_TYPE_NONE) {
                ret = calcEscaleTypeNotice1CenturionSpike(param, owner, noticeFlag);
            }
            if (ret == ACT_TYPE_NONE) {
                ret = calcEscaleTypeNotice1MushinKiri(param, owner, noticeFlag);
            }
            if (ret == ACT_TYPE_NONE) {
                ret = calcEscapeTypeNotice1GuardImpact(param, owner, noticeFlag);
            }
            if (ret == ACT_TYPE_NONE) {
                ret = calcEscaleTypeNotice1Dash(param, owner, noticeFlag);
            }
        } else {
            ret = ACT_TYPE_MOVE;
        }
        if (ret == ACT_TYPE_NONE) {
            ret = ACT_TYPE_MOVE;
        }
        mActType = ret;
        mActTypeFree = 0;
        mActNotice = ACT_NOTICE_01;
        mNoticeCnt = 0.0f;
    }
    return mActType;
}

__attribute__((weak)) u32 cPawnActInterEscapeNotice::calcEscapeTypeNotice2(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    DDON_STUB("cPawnActInterEscapeNotice::calcEscapeTypeNotice2")
    return {};
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice1Dash(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    MtVector3 safe_pos(MtVector3::Zero);
    calcEscapeSafePos(param, owner, safe_pos, false, false);
    bool is_dash = false;
    bool is_water = false;
    cpActionManager* p_act_mgr = owner.getActMgrPtr();
    if (p_act_mgr != nullptr) {
        s32 act_no = p_act_mgr->getActionNo();
        is_dash = act_no == nHuman::ACT_DASH;
    }
    if (owner.isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(&owner);
        if (pHuman->isUseMoveRateInWate()) {
            is_water = true;
        }
    }
    f32 check_length;
    if (is_water) {
        check_length = is_dash ? 100.0f * 100.0f : 200.0f * 200.0f;
    } else {
        check_length = is_dash ? 200.0f * 200.0f : 400.0f * 400.0f;
    }
    MtVector3 sub = owner.getWorldPos() - safe_pos;
    if (sub.lengthSq() > check_length) {
        return ACT_TYPE_DASH;
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice1BackStep(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    u32 owner_job = context.getJob();
    switch (owner_job) {
    case nHuman::JOB_ID_03: {
        u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB03_CUSTOM09);
        if (skill_pos != 0) {
            MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("ESC_BACKSTEP", MtVector4(0.3f, 0.6f, 0.8f, 1.0f));
            if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                return ACT_TYPE_BACKSTEP;
            }
        }
        break;
    }
    case nHuman::JOB_ID_06: {
        if (!owner.isHuman()) {
            return ACT_TYPE_NONE;
        }
        uHuman* pHuman = static_cast<uHuman*>(&owner);
        if (!pHuman->checkSkillLevel(nHuman::ACT_JOB_06_BACKSTEP, nHuman::HM_SKILL_LV_01)) {
            return ACT_TYPE_NONE;
        }
        MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("ESC_BACKSTEP", MtVector4(0.3f, 0.6f, 0.8f, 1.0f));
        if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
            return ACT_TYPE_BACKSTEP;
        }
        break;
    }
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice1CenturionSpike(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    if (!owner.isHuman()) {
        return ACT_TYPE_NONE;
    }
    cContextInterface& context = owner.getContextInterface();
    u32 owner_job = context.getJob();
    if (owner_job != nHuman::JOB_ID_01) {
        return ACT_TYPE_NONE;
    }
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    if ((noticeFlag & 4u) != 0) {
        return ACT_TYPE_NONE;
    }
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    cAITargetInfo* p_near = param.getNearEnemyTargetInfoAttack(owner.getWorldPos(), 500.0f);
    if (p_near == nullptr) {
        return ACT_TYPE_NONE;
    }
    MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("ESC_CENTURION", MtVector4(0.35f, 0.4f, 0.45f, 0.5f));
    u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB01_CUSTOM05);
    if (skill_pos != 0) {
        if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
            return ACT_TYPE_CENTURION_SPIKE;
        }
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice1MushinKiri(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    cContextInterface& context = owner.getContextInterface();
    u32 owner_job = context.getJob();
    if (owner_job != nHuman::JOB_ID_07) {
        return ACT_TYPE_NONE;
    }
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    if ((noticeFlag & 4u) != 0) {
        return ACT_TYPE_NONE;
    }
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    cAITargetInfo* p_near = param.getNearEnemyTargetInfoAttack(owner.getWorldPos(), 500.0f);
    if (p_near == nullptr) {
        return ACT_TYPE_NONE;
    }
    MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("ESC_MUSHIN", MtVector4(0.35f, 0.4f, 0.45f, 0.5f));
    u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB07_CUSTOM07);
    if (skill_pos != 0) {
        if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
            return ACT_TYPE_MUSHIN_KIRI;
        }
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscapeTypeNotice1GuardImpact(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    extern bool isAIPawnSituationMasterDead(uCharacter&);
    cContextInterface& context = owner.getContextInterface();
    u32 owner_job = context.getJob();
    if (owner_job == nHuman::JOB_ID_05) {
        uCharacter* p_master = param.mInParam.mpMasterCharacter;
        if (p_master != nullptr) {
            if (isAIPawnSituationMasterDead(*p_master)) {
                return ACT_TYPE_NONE;
            }
        }
        if (noticeFlag & 4) {
            return ACT_TYPE_NONE;
        }
        cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
        if (p_pl_info == nullptr) {
            return ACT_TYPE_NONE;
        }
        if (p_pl_info->getStamina() < 300.0f) {
            return ACT_TYPE_NONE;
        }
        f32 rand = MtRandom::instance.randomF32();
        if (rand > 0.7) {
            return ACT_TYPE_NONE;
        }
        u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB05_CUSTOM13);
        if (skill_pos == 0) {
            return ACT_TYPE_NONE;
        }
        return ACT_TYPE_JOB05_CS13;
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice2GoldBody(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    if ((noticeFlag & 4u) != 0) {
        return ACT_TYPE_NONE;
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    cAITargetInfo* p_near = param.getNearEnemyTargetInfoAttack(owner.getWorldPos(), 500.0f);
    if (p_near == nullptr) {
        return ACT_TYPE_NONE;
    }
    MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("ESC_GOLD_BODY", MtVector4(0.35f, 0.4f, 0.45f, 0.5f));
    u32 owner_job = context.getJob();
    switch (owner_job) {
    case nHuman::JOB_ID_09: {
        u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB09_CUSTOM08);
        if (skill_pos != 0) {
            if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                mLifeFrame = 450.0f;
                return ACT_TYPE_GOLD_BODY;
            }
        }
        break;
    }
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice2Counter(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    cAITargetInfo* p_near = param.getNearEnemyTargetInfoAttack(owner.getWorldPos(), 500.0f);
    if (p_near == nullptr) {
        return ACT_TYPE_NONE;
    }
    // workaround
    auto isOnCancelSeq = [](uCharacter& owner, u32 seq, bool def, MOT_TYPE s) -> bool {
        cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
        if (p_seq == nullptr) {
            return def;
        }
        return p_seq->checkSequence(seq, nHuman::SEQ_PAGE_CANCEL_SEQ, s);
    };
    bool flg_cancel_skill = isOnCancelSeq(owner, nHuman::SEQ_C_SKILL_PRE, true, MOT_BASE) || isOnCancelSeq(owner, nHuman::SEQ_C_SKILL, true, MOT_BASE);
    MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("ESC_COUNTER", MtVector4(0.35f, 0.4f, 0.45f, 0.5f));
    u32 owner_job = context.getJob();
    switch (owner_job) {
    case nHuman::JOB_ID_01: {
        if (flg_cancel_skill) {
            u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB01_CUSTOM07);
            if (skill_pos != 0) {
                if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                    return ACT_TYPE_SORASHI_KIRI;
                }
            }
        }
        break;
    }
    case nHuman::JOB_ID_02: {
        if (flg_cancel_skill) {
            u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB02_CUSTOM03);
            if (skill_pos != 0) {
                if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                    return ACT_TYPE_KAESHI_KERI;
                }
            }
        }
        break;
    }
    case nHuman::JOB_ID_07: {
        if (flg_cancel_skill) {
            u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB07_CUSTOM04);
            if (skill_pos != 0) {
                if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                    return ACT_TYPE_KAWASHI_KIRI;
                }
            }
        }
        break;
    }
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice2Taima(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    if ((noticeFlag & 4u) != 0) {
        return ACT_TYPE_NONE;
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    extern bool checkAIPawnHpRate(uCharacter& target, f32 minVal, f32 maxVal);
    if (checkAIPawnHpRate(owner, 0.0f, 0.5f)) {
        return ACT_TYPE_NONE;
    }
    cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
    if (p_near == nullptr) {
        return ACT_TYPE_NONE;
    }
    u32 owner_job = context.getJob();
    switch (owner_job) {
    case nHuman::JOB_ID_07: {
        u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB07_CUSTOM09);
        if (skill_pos != 0) {
            if (lotUseSkill(context.getLv(), 0.2f, 0.4f, 0.6f, 0.8f, param.mInParam.mUseNpcAvoid)) {
                return ACT_TYPE_TAIMA;
            }
        }
        break;
    }
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice2Atemi(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return 0;
        }
    }
    if ((noticeFlag & 4) != 0) {
        return 0;
    }
    cContextInterface& context = owner.mContextInterface;
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return 0;
    }
    if (p_pl_info->mBaseInfo.mStamina_pri < 500.0f) {
        return 0;
    }
    cAITargetInfo* p_near = param.getNearEnemyTargetInfoAttack(owner.getWorldPos(), 500.0f);
    if (p_near == nullptr) {
        return 0;
    }
    u32 owner_job = context.getJob();
    MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("ESC_ATEMI", MtVector4(0.2f, 0.35f, 0.5f, 0.75f));
    switch (owner_job) {
    case 1: {
        u32 skill_pos = getCustomSkillPalletPos(owner, 0x101F);
        if (skill_pos != 0) {
            if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                return 12;
            }
        }
        skill_pos = getCustomSkillPalletPos(owner, 0x102D);
        if (skill_pos != 0) {
            if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                return 21;
            }
        }
        break;
    }
    case 2: {
        u32 skill_pos = getCustomSkillPalletPos(owner, 0x1023);
        if (skill_pos != 0) {
            if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                return 13;
            }
        }
        break;
    }
    case 5: {
        u32 skill_pos = getCustomSkillPalletPos(owner, 0x1022);
        if (skill_pos != 0) {
            if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                return 14;
            }
        }
        break;
    }
    }
    return 0;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice2GardCustom(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    if ((noticeFlag & 4u) != 0) {
        return ACT_TYPE_NONE;
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 500.0f);
    if (p_near == nullptr) {
        return ACT_TYPE_NONE;
    }
    u32 owner_job = context.getJob();
    switch (owner_job) {
    case nHuman::JOB_ID_01: {
        u32 skill_pos = getCustomSkillPalletPos(owner, nHuman::ACT_JOB01_CUSTOM09);
        if (skill_pos != 0) {
            MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("ESC_ATEMI", MtVector4(0.2f, 0.35f, 0.5f, 0.75f));
            if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
                return ACT_TYPE_CHARIOT_MOVE;
            }
        }
        break;
    }
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice2GardNormal(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    if ((noticeFlag & 4u) != 0) {
        return ACT_TYPE_NONE;
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    u32 owner_job = context.getJob();
    f32 len = sAIPawnSys::getInstance()->getPawnPrmF32("ESC_GUARD_LEN0", 1000.0f);
    if (owner_job == nHuman::JOB_ID_01) {
        len = sAIPawnSys::getInstance()->getPawnPrmF32("ESC_GUARD_LEN1", 500.0f);
    }
    cAITargetInfo* p_near = param.getNearEnemyTargetInfoAttackLv(owner.getWorldPos(), len);
    if (p_near == nullptr) {
        return ACT_TYPE_NONE;
    }
    uCharacter* p_char = p_near->getTargetUnit<uCharacter>();
    if (p_char == nullptr) {
        return ACT_TYPE_NONE;
    }
    s32 add_lv = static_cast<s32>(sAIPawnSys::getInstance()->getPawnPrmF32("ESC_GUARD_LV", 5.0f));
    u32 lv = context.getLv() + add_lv;
    u32 em_lv = p_char->getLv();
    if (em_lv > lv) {
        return ACT_TYPE_NONE;
    }
    if (isEnableGuard(param, owner)) {
        MtVector4 val = sAIPawnSys::getInstance()->getPawnPrmVec4("ESC_GUARD_RT", MtVector4(0.5f, 0.7f, 0.85f, 1.0f));
        if (lotUseSkill(context.getLv(), val.x, val.y, val.z, val.w, param.mInParam.mUseNpcAvoid)) {
            return ACT_TYPE_GUARD;
        }
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice2NormalSp(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    extern bool isAIPawnSituationMasterDead(uCharacter&);
    extern bool checkAIPawnHpRate(uCharacter&, f32, f32);
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if (p_master != nullptr) {
        if (isAIPawnSituationMasterDead(*p_master)) {
            return ACT_TYPE_NONE;
        }
    }
    cContextInterface& context = owner.getContextInterface();
    cContextPlayerInfo* p_pl_info = context.getContextPlayerInfo();
    if (p_pl_info == nullptr) {
        return ACT_TYPE_NONE;
    }
    if (p_pl_info->getStamina() < 300.0f) {
        return ACT_TYPE_NONE;
    }
    if (noticeFlag & 4) {
        return ACT_TYPE_NONE;
    }
    if (checkAIPawnHpRate(owner, 0.0f, 0.5f)) {
        return ACT_TYPE_NONE;
    }
    u32 owner_job = context.getJob();
    if (owner_job == nHuman::JOB_ID_07) {
        if (owner.isHuman()) {
            uHuman* pHu = static_cast<uHuman*>(&owner);
            if (pHu->mpJob07->getFuryLevel() == 2) {
                return ACT_TYPE_NONE;
            }
        }
        if (lotUseSkill(context.getLv(), 0.2f, 0.4f, 0.6f, 0.8f, param.mInParam.mUseNpcAvoid)) {
            return ACT_TYPE_ENDURE;
        }
    }
    return ACT_TYPE_NONE;
}

u32 cPawnActInterEscapeNotice::calcEscaleTypeNotice2DolsTrap(cPawnActInterIO& param, uCharacter& owner, u32 noticeFlag) {
    uCharacter* p_master = param.mInParam.mpMasterCharacter;
    if ((p_master != nullptr) && isAIPawnSituationMasterDead(*p_master)) {
        return 0;
    }
    cContextPlayerInfo* p_pl_info = cContextInterface::getContextPlayerInfo(owner.mContextInterface.mpContextInstance);
    if (p_pl_info != nullptr) {
        if (300.0f > p_pl_info->mBaseInfo.mStamina_pri) {
            return 0;
        } else {
            if ((owner.mObjStatus & 2ul) != 0) {
                if (owner.uDDOModel::mIsHuman) {
                    if (cContextInterface::getJob(owner.mContextInterface.mpContextInstance) == 9) {
                        uHuman* pHuman = static_cast<uHuman*>(&owner);
                        if (pHuman->mpJob09 != nullptr) {
                            u32 skill_pos = getCustomSkillPalletPos(owner, 4131u);
                            if (skill_pos != 0) {
                                if (!pHuman->mpJob09->checkCndEnableAirCS10()) {
                                    return 0;
                                } else {
                                    return 23;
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
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

bool cPawnActInterEscapeNotice::calcEscapeSafePos(cPawnActInterIO& param, uCharacter& owner, MtVector3& tar_pos, bool check_jump, bool is_dush_now) {
    extern MtVector3 calcFrontPos(f32, const MtVector3&, f32);
    extern bool isAIPawnJumpEnablePos(const MtVector3&, f32, f32, f32, bool);
    f32& mSafeHoldTm = param.mFreeF32[FREEF32_SAFE_HOLD_TM];
    MtVector3& mSafeRealPos = param.mFreeRealPos[FREEVEC_SAFE_HOLD_POS];
    f32& mJumpNGTime = param.mFreeF32[FREEU32_JUMP_CHECK_NG_TIMER];
    mSafeHoldTm -= owner.getDeltaTime();
    if (mSafeHoldTm > 0.0f && !check_jump) {
        tar_pos = sWorldOffset::getInstance()->getOffsetPos(mSafeRealPos);
        return true;
    }
    MtVector3 ret_pos = owner.getWorldPos();
    cAIGrid* p_notice_grid = param.mInParam.mpOwnerNoticeGrid;
    if (p_notice_grid != nullptr) {
        MtVector3 near_safe_pos;
        bool ret_on = p_notice_grid->getGridNearPos(&near_safe_pos, owner.getWorldPos(), 0, 0, owner, nullptr, nullptr);
        if (ret_on) {
            ret_pos = near_safe_pos;
        } else {
            cAITargetInfo* p_near = param.getNearEnemyTargetInfoAttack(owner.getWorldPos(), 10000.0f);
            if (p_near == nullptr) {
                p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 10000.0f);
            }
            if (p_near != nullptr) {
                const MtVector3& target_pos = p_near->getAITargetInfoOfsPos();
                f32 angle = nDDOMath::calcXZAngle(target_pos, owner.getWorldPos());
                ret_pos = calcFrontPos(angle, owner.getWorldPos(), 1000.0f);
            }
        }
    }
    MtLineSegment sg;
    sg.p0 = owner.getWorldPos();
    sg.p1 = ret_pos;
    sg.p0.y += 200.0f;
    sg.p1.y += 200.0f;
    sCollision::TriangleInfo info;
    sCollision::Param obj_param(nCollision::cScrCommonFilter::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    obj_param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
    u32 hit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, obj_param);
    if (hit & 4) {
        MtVector3 hitpos(info.hit_pos);
        MtVector3 tmp = owner.getWorldPos() - hitpos;
        tmp.setLength(40.0f);
        hitpos += tmp;
        if (!p_notice_grid->checkSafePos(hitpos, 0, 0, owner, nullptr, nullptr)) {
            param.mAiRetUseNoAvoidPos = true;
            param.mAIRetNoAvoidPos = ret_pos;
            return false;
        }
    }
    if (check_jump) {
        f32 angY = nDDOMath::calcXZAngle(owner.getWorldPos(), ret_pos);
        if (!isAIPawnJumpEnablePos(owner.getWorldPos(), angY, 500.0f, 1400.0f, is_dush_now)) {
            mJumpNGTime = 15.0f;
            return false;
        }
    }
    mSafeRealPos = sWorldOffset::getInstance()->getRealPos(ret_pos);
    mSafeHoldTm = 15.0f;
    tar_pos = ret_pos;
    return true;
}

void cPawnActInterEscapeNotice::updateTypeActCommon(cPawnActInterIO& param, uCharacter& owner, u32 actNo) {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    u32 act_no = getAIOwnerActionNo(owner);
    if (act_no != actNo) {
        bool angle_in = true;
        f32 angle = 0.0f;
        cAITargetInfo* p_near = param.getNearEnemyTargetInfoAttack(owner.getWorldPos(), 10000.0f);
        if (p_near != nullptr) {
            const MtVector3& target_pos = p_near->getAITargetInfoOfsPos();
            f32 chk_angle = owner.getAngle().y;
            angle_in = nDDOMath::isFront(owner.getWorldPos(), target_pos, chk_angle, 0.52359885f);
            angle = nDDOMath::calcXZAngle(owner.getWorldPos(), target_pos);
        }
        if (!angle_in) {
            setResultActNo(param, owner, actNo, angle);
        } else {
            setResultActNo(param, owner, actNo);
        }
    }
}

void cPawnActInterEscapeNotice::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mNoticeFlag);
}

MtObject* cPawnActInterMoveJump::MyDTI::newInstance() const {
    return new (16u) cPawnActInterMoveJump;
}

ACTINTER_CODERET cPawnActInterMoveJump::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    param.mFreeF32.elems[0] = 0.0f;
    param.mFreeU32.elems[1] = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&owner) + 8944)) >> 1) & 1u;
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterMoveJump::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnActionGuard(uCharacter& owner);
    extern bool isAIPawnJumpEnablePos(const MtVector3& ownerOfsPos, f32 angleY, f32 upLen, f32 dnLen, bool isdash);
    
    u32& mFlag = param.mFreeU32[FREEU32_FLAG_AIR];
    u32& mAirStart = param.mFreeU32[FREEU32_AIR_START];
    f32& mTimer = param.mFreeF32[FREEF32_TIMER];
    
    if (isAIPawnActionGuard(owner)) {
        if (60.0f > param.mLifeFrameCode) {
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    
    u32 act_no = getAIOwnerActionNo(owner);
    if (act_no == 7) {
        return ACTINTER_CODERET_CONTINUE;
    }
    
    f32 angle_y = calcTargetAngle(owner.getWorldPos(), param, -1.0f, 0);
    
    if ((mJumpFlag & JUMP_FLAG_BACK) != 0) {
        angle_y = nDDOMath::calcAngLimit(angle_y + 3.14159298f);
    }
    
    if ((mJumpFlag & JUMP_FLAG_GRAND_NO_CHECK) == 0) {
        if (!isAIPawnJumpEnablePos(owner.getWorldPos(), angle_y, 500.0f, 1400.0f, false)) {
            if ((mJumpFlag & JUMP_FLAG_GRAND_CHECK_NEXT_ACTION) != 0) {
                return ACTINTER_CODERET_END;
            }
            return ACTINTER_CODERET_BREAK;
        }
    }
    
    if ((mJumpFlag & JUMP_FLAG_END_HEIGHT_NEAR) != 0) {
        MtVector3 tar_pos;
        if (param.calcTargetOfsPos(&tar_pos, 0)) {
            f32 deltaY = tar_pos.y - owner.getWorldPos().y;
            if (deltaY <= mHeightCheckHigh && deltaY >= mHeightCheckLow) {
                return ACTINTER_CODERET_END;
            }
        }
    }
    
    param.mAIRetEnableFall = true;
    
    if (owner.isObjStatus(2)) {
        mFlag = FLAG_ON;
        if ((mJumpFlag & JUMP_FLAG_DISMOUNT) == 0 || 20.0f > mTimer) {
            setResultMove(param, owner, angle_y, 1.0f);
        }
        if ((mJumpFlag & JUMP_FLAG_AIR_END) != 0) {
            if (mTimer > 3.0f || mAirStart == FLAG_ON) {
                return ACTINTER_CODERET_END;
            }
        }
        mTimer += owner.getDeltaTime();
    } else {
        if (mFlag == FLAG_ON) {
            return ACTINTER_CODERET_END;
        }
        if (owner.isObjStatus(1)) {
            setResultActNo(param, owner, 11, angle_y);
        }
    }
    
    return ACTINTER_CODERET_CONTINUE;
}

void cPawnActInterMoveJump::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mJumpFlag);
    nDDOIO::readData(r, mHeightCheckLow);
    nDDOIO::readData(r, mHeightCheckHigh);
}

MtObject* cPawnActInterGuard::MyDTI::newInstance() const {
    return new (16u) cPawnActInterGuard;
}

ACTINTER_CODERET cPawnActInterGuard::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern MtVector3 calcFrontPos(f32, const MtVector3&, f32);
    if (param.mLifeFrameCode >= mMinGuardTime) {
        return ACTINTER_CODERET_END;
    }
    
    MtVector3 target_pos;
    if (!param.calcTargetOfsPos(&target_pos, 0)) {
        target_pos = calcFrontPos(owner.getAngle().y, owner.getWorldPos(), 200.0f);
    }
    
    bool angle_in = true;
    f32 angle = 0.0f;
    f32 chk_angle = getGuardActCheckAngleY(param, owner);
    angle_in = nDDOMath::isFront(owner.getWorldPos(), target_pos, chk_angle, 0.52359885f);
    angle = nDDOMath::calcXZAngle(owner.getWorldPos(), target_pos);
    
    s32 act_no = getGuardActNo(param, owner);
    
    if (!angle_in) {
        setResultMove(param, owner, angle, 1.0f);
        return ACTINTER_CODERET_CONTINUE;
    }
    
    if (act_no != -1) {
        if (isGuardAction(param, owner) && !mOptFlag.check(OPT_FLAG_MOVE)) {
            setResultActNo(param, owner, act_no);
        } else {
            setResultActNo(param, owner, act_no, angle);
        }
        param.mAIRetNormalGuard = mOptFlag.check(OPT_FLAG_NML_GUARD);
        param.mAIRetJustGuard = mOptFlag.check(OPT_FLAG_JUST_GUARD);
    }
    return ACTINTER_CODERET_CONTINUE;
}

void cPawnActInterGuard::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    cOptFlag* held0 = &mOptFlag;
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(held0), t0 * 4u);
    nDDOIO::readData(r, mMinGuardTime);
}

MtObject* cPawnActInterGuardCancel::MyDTI::newInstance() const {
    return new (16u) cPawnActInterGuardCancel;
}

ACTINTER_CODERET cPawnActInterGuardCancel::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    param.mFreeU32.elems[1] = calcGcActType(param, owner);
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) u32 cPawnActInterGuardCancel::calcGcActType(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterGuardCancel::calcGcActType")
    return {};
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterGuardCancel::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterGuardCancel::updateInter")
    return {};
}

ACTINTER_CODERET cPawnActInterGuardCancel::updateTypeGCHate(cPawnActInterIO& param, uCharacter& owner) {
    u32& mStep = param.mFreeU32[0];
    MtVector3 target_pos;
    if (!param.calcTargetOfsPos(&target_pos, 0)) {
        return ACTINTER_CODERET_BREAK;
    }
    s32 act_no = getGuardActNo(param, owner);
    setResultActNo(param, owner, act_no);
    if (mStep < 5) {
        mStep++;
        return ACTINTER_CODERET_CONTINUE;
    }
    if (mStep == 5) {
        if (::isAIPawnActionGuardCancelTime(owner)) {
            param.mAIRetActNoReq = nHuman::ACT_JOB_05_GC_HATE_ATTACK;
            mStep++;
        }
    }
    if (isOnCancelSeqAll(owner)) {
        return ACTINTER_CODERET_END;
    }
    return ACTINTER_CODERET_CONTINUE;
}

ACTINTER_CODERET cPawnActInterGuardCancel::updateTypeGCBackStep(cPawnActInterIO& param, uCharacter& owner) {
    u32& mStep = param.mFreeU32[0];
    MtVector3 target_pos;
    if (!param.calcTargetOfsPos(&target_pos, 0)) {
        return ACTINTER_CODERET_BREAK;
    }
    s32 act_no = getGuardActNo(param, owner);
    setResultActNo(param, owner, act_no);
    if (mStep < 5) {
        mStep++;
        return ACTINTER_CODERET_CONTINUE;
    }
    if (mStep == 5) {
        if (::isAIPawnActionGuardCancelTime(owner)) {
            param.mAIRetActNoReq = nHuman::ACT_JOB_05_GC_BACK_STEP;
            mStep++;
        }
    }
    if (isOnCancelSeqAll(owner)) {
        return ACTINTER_CODERET_END;
    }
    return ACTINTER_CODERET_CONTINUE;
}

MtObject* cPawnActInterEscape::MyDTI::newInstance() const {
    return new (16u) cPawnActInterEscape;
}

ACTINTER_CODERET cPawnActInterEscape::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    return ACTINTER_CODERET_END;
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterEscape::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterEscape::updateInter")
    return {};
}

void cPawnActInterEscape::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mAngle);
}

MtObject* cPawnActInterClimbBegin::MyDTI::newInstance() const {
    return new (16u) cPawnActInterClimbBegin;
}

ACTINTER_CODERET cPawnActInterClimbBegin::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    if (owner.isObjStatus(0x10) || owner.isObjStatus(0x20)) {
        return ACTINTER_CODERET_END;
    }
    f32 angle = calcTargetAngle(owner.getWorldPos(), param, -1.0f, 0);
    if (owner.isObjStatus(0x1)) {
        if (param.mFreeU32[0] == 1) {
            return ACTINTER_CODERET_BREAK;
        }
        u32 act_no = getAIOwnerActionNo(owner);
        if (act_no != nHuman::ACT_JUMP) {
            setResultActNo(param, owner, nHuman::ACT_JUMP, angle);
        }
    } else {
        param.mFreeU32[0] = 1;
        setResultMove(param, owner, angle, 1.0f);
    }
    return ACTINTER_CODERET_CONTINUE;
}

MtObject* cPawnActInterCliffClimb::MyDTI::newInstance() const {
    return new (16u) cPawnActInterCliffClimb;
}

ACTINTER_CODERET cPawnActInterCliffClimb::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    if (!owner.isObjStatus(0x30)) {
        return ACTINTER_CODERET_END;
    }
    MtVector3 vec_z(owner.getWorldMatrix(-1).m[2].normalizeFast());
    f32 angle = nDDOMath::getAngleFromVector(vec_z);
    setResultMove(param, owner, angle, 1.0f);
    return ACTINTER_CODERET_CONTINUE;
}

MtObject* cPawnActInterAutoMotion::MyDTI::newInstance() const {
    return new (16u) cPawnActInterAutoMotion;
}

bool cPawnActInterAutoMotion::isEnableActInterPre(uCharacter& owner) const {
    u32 mot_situation = mAutoMotSituation;
    if (mot_situation - 1u > 8u) {
        return false;
    }
    u32 act_emot_no = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkMotioin(&owner, mot_situation, nullptr);
    return act_emot_no != static_cast<u32>(-1);
}

ACTINTER_CODERET cPawnActInterAutoMotion::initInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& mRno0 = param.mFreeU32[FREEU32_RNO0];
    u32& mLotMot = param.mFreeU32[FREEU32_LOT_MOT];
    u32& mLotMv = param.mFreeU32[FREEU32_LOT_MV];
    u32& mLotUID = param.mFreeU32[FREEU32_LOT_UID];
    f32& mLoopCnt = param.mFreeF32[FREEF32_LOOP_CNT];
    if ((param.mInParam.mActionRequestFlag & 0x40u) != 0) {
        return ACTINTER_CODERET_END;
    }
    u32 mot_situation = mAutoMotSituation;
    if (mot_situation == 0 || mot_situation >= 10) {
        return ACTINTER_CODERET_END;
    }
    if (!owner.isHuman()) {
        return ACTINTER_CODERET_BREAK;
    }
    if (mSetEmotion) {
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        if (!p_hm->isCanSetEmotion()) {
            return ACTINTER_CODERET_BREAK;
        }
    }
    mRno0 = RNO_INIT;
    mLotMv = 0;
    mLotMot = sAIPawnTalkMgr::getInstance()->lotAIPawnTalkMotioin(&owner, mot_situation, &mLotMv);
    if (mLotMot == 0xFFFFFFFF) {
        return ACTINTER_CODERET_BREAK;
    }
    if (mot_situation == 1) {
        mLotMv = 6;
    }
    if (!mSetEmotion) {
        mLotMot = 0xFFFFFFFF;
    }
    mLotUID = 0;
    mLoopCnt = 0.0f;
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterAutoMotion::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& mRno0 = param.mFreeU32[FREEU32_RNO0];
    u32& mLotMot = param.mFreeU32[FREEU32_LOT_MOT];
    u32& mLotMv = param.mFreeU32[FREEU32_LOT_MV];
    f32& mLoopCnt = param.mFreeF32[FREEF32_LOOP_CNT];
    switch (mRno0) {
    case RNO_INIT:
    case RNO_MV:
    case RNO_ANGLE: {
        ACTINTER_CODERET update_ret = ACTINTER_CODERET_END;
        switch (mLotMv) {
        case 3:
            update_ret = updateInterPlRange(param, owner, 500.0f);
            break;
        case 4:
            update_ret = updateInterPlRange(param, owner, 300.0f);
            break;
        case 5:
            update_ret = updateInterArea(param, owner);
            break;
        case 6:
            update_ret = updateInterFindParty(param, owner);
            break;
        }
        if (update_ret != ACTINTER_CODERET_END) {
            return update_ret;
        }
        mRno0 = RNO_ACT;
    }
    case RNO_ACT:
        param.mAIRetActNoReq = mLotMot;
        param.mAIRetPawnSituation = sAIPawnTalkMgr::getInstance()->convTalkSituationFromMot(mAutoMotSituation);
        if (mSetEmotion) {
            cContextInterface& context = owner.getContextInterface();
            context.setPawnTalkSituationFlag(param.mAIRetPawnSituation, true);
        }
        mRno0 = RNO_LOOP;
    case RNO_LOOP:
        if (mLotMv == 2) {
            if (mLoopCnt < 600.0f) {
                mLoopCnt += owner.getDeltaTime();
                return ACTINTER_CODERET_CONTINUE;
            }
            if (MtRandom::instance.randomF32() > 0.5f) {
                mLoopCnt -= 150.0f;
                return ACTINTER_CODERET_CONTINUE;
            }
            setResultAngle(param, owner, owner.getAngle().y);
        }
        break;
    }
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterAutoMotion::updateInterPlRange(cPawnActInterIO& param, uCharacter& owner, f32 range) {
    u32& mRno0 = param.mFreeU32[0];
    u32& mLotUID = param.mFreeU32[3];
    f32& mMvAngle = param.mFreeF32[0];
    switch (mRno0) {
    case 0: {
        uCharacter* p_target_chara = lotPartyPlayer(param, owner);
        if (p_target_chara == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        uCharacter* p_master = param.mInParam.mpMasterCharacter;
        if (p_master == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        MtVector3 center_pos = p_master->getWorldPos();
        MtVector3 target_pos;
        if (!::calcMoveActionGotoRangeRndPos(&target_pos, owner, p_target_chara->getWorldPos(), 0.0f, 0.0f, range, &center_pos)) {
            return ACTINTER_CODERET_BREAK;
        }
        mMvAngle = nDDOMath::calcXZAngle(p_target_chara->getWorldPos(), target_pos);
        mLotUID = p_target_chara->getUnitParam();
        mRno0 = 1;
    }
    case 1: {
        uBaseModel* p_model = sSetManager::getInstance()->getLayoutUnit(mLotUID);
        if (p_model == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        MtVector3 mv_ofs_pos = ::calcFrontPos(mMvAngle, p_model->getWorldPos(), range);
        if (!param.mInParam.mFollowAreaEnable.isEnableArea(param.mInParam.mFollowAreaOfsPos, mv_ofs_pos, param.mInParam.mFollowAreaAngle)) {
            mRno0 = 0;
            return ACTINTER_CODERET_CONTINUE;
        }
        if (!moveActionGoto(param, owner, mv_ofs_pos, 50.0f, 0.5f)) {
            return ACTINTER_CODERET_CONTINUE;
        }
        mRno0 = 2;
    }
    case 2: {
        uBaseModel* p_model = sSetManager::getInstance()->getLayoutUnit(mLotUID);
        if (p_model == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        if (nDDOMath::isFront(owner.getWorldPos(), p_model->getWorldPos(), owner.getAngle().y, 0.261799425f)) {
            return ACTINTER_CODERET_END;
        }
        f32 angle = nDDOMath::calcXZAngle(owner.getWorldPos(), p_model->getWorldPos());
        setResultAngle(param, owner, angle);
        return ACTINTER_CODERET_CONTINUE;
    }
    }
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterAutoMotion::updateInterArea(cPawnActInterIO& param, uCharacter& owner) {
    extern bool calcMoveActionGotoRangeRndPos(MtVector3*, uDDOModel&, const MtVector3&, f32, const cPawnEnableArea&, const MtVector3*);
    u32& mRno0 = param.mFreeU32[FREEU32_RNO0];
    MtVector3& mGotoRealPos = param.mFreeRealPos[FREEVEC_POS];
    switch (mRno0) {
    case RNO_INIT: {
        uCharacter* p_master = param.mInParam.mpMasterCharacter;
        if (p_master == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        MtVector3 center_pos = p_master->getWorldPos();
        MtVector3 target_pos;
        bool ret = calcMoveActionGotoRangeRndPos(&target_pos, owner, param.mInParam.mFollowAreaOfsPos, param.mInParam.mFollowAreaAngle, param.mInParam.mFollowAreaEnable, &center_pos);
        if (!ret) {
            return ACTINTER_CODERET_BREAK;
        }
        mGotoRealPos = sWorldOffset::getInstance()->getRealPos(target_pos);
        mRno0 = RNO_MV;
    }
    case RNO_MV: {
        MtVector3 mv_ofs_pos = sWorldOffset::getInstance()->getOffsetPos(mGotoRealPos);
        if (!param.mInParam.mFollowAreaEnable.isEnableArea(param.mInParam.mFollowAreaOfsPos, mv_ofs_pos, param.mInParam.mFollowAreaAngle)) {
            mRno0 = RNO_INIT;
            break;
        }
        if (moveActionGoto(param, owner, mv_ofs_pos, 50.0f, 0.5f)) {
            return ACTINTER_CODERET_END;
        }
        break;
    }
    }
    return ACTINTER_CODERET_CONTINUE;
}

ACTINTER_CODERET cPawnActInterAutoMotion::updateInterFindParty(cPawnActInterIO& param, uCharacter& owner) {
    u32& mRno0 = param.mFreeU32[FREEU32_RNO0];
    u32& mLotUID = param.mFreeU32[FREEU32_LOT_UID];
    switch (mRno0) {
    case RNO_INIT: {
        uCharacter* p_target = lotPartyFindParty(param, owner);
        if (p_target == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        mLotUID = p_target->getUnitParam();
        mRno0 = RNO_MV;
    }
    case RNO_MV: {
        uBaseModel* p_model = sSetManager::getInstance()->getLayoutUnit(mLotUID);
        if (p_model == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        f32 range = sAIPawnSys::getInstance()->getPawnPrmF32("TALK_PL_MV_LEN", 200.0f);
        if (!moveActionGoto(param, owner, p_model->getWorldPos(), range, 1.0f)) {
            return ACTINTER_CODERET_CONTINUE;
        }
        mRno0 = RNO_ANGLE;
    }
    case RNO_ANGLE: {
        uBaseModel* p_model = sSetManager::getInstance()->getLayoutUnit(mLotUID);
        if (p_model == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        if (nDDOMath::isFront(owner.getWorldPos(), p_model->getWorldPos(), owner.getAngle().y, 0.261799425f)) {
            return ACTINTER_CODERET_END;
        }
        f32 angle = nDDOMath::calcXZAngle(owner.getWorldPos(), p_model->getWorldPos());
        setResultAngle(param, owner, angle);
        return ACTINTER_CODERET_CONTINUE;
    }
    }
    return ACTINTER_CODERET_END;
}

uCharacter* cPawnActInterAutoMotion::lotPartyPlayer(cPawnActInterIO& param, uCharacter& owner) {
    cAITargetInfoArray* p_party = param.mInParam.mpPartyList;
    if (p_party == nullptr) {
        return nullptr;
    }
    nDDOUtility::cArray<uCharacter*, 8> pl_list;
    u32 pl_list_num = 0;
    u32 party_num = p_party->length();
    for (u32 i = 0; i < party_num; i++) {
        uCharacter* p_chara = p_party->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        if (!p_chara->isPlayer()) {
            continue;
        }
        if (!param.mInParam.mFollowAreaEnable.isEnableArea(param.mInParam.mFollowAreaOfsPos, p_chara->getWorldPos(), param.mInParam.mFollowAreaAngle)) {
            continue;
        }
        pl_list[pl_list_num] = p_chara;
        pl_list_num++;
        if (pl_list_num >= 8) {
            break;
        }
    }
    if (pl_list_num == 0) {
        return nullptr;
    }
    u32 idx = MtRandom::instance.randomU32() % pl_list_num;
    return pl_list[idx];
}

uCharacter* cPawnActInterAutoMotion::lotPartyFindParty(cPawnActInterIO& param, uCharacter& owner) {
    extern bool isAIPawnTalkSituationFindPartyCharTarget(uCharacter&, uCharacter&);
    cAITargetInfoArray* p_party = param.mInParam.mpPartyList;
    if (p_party == nullptr) {
        return nullptr;
    }
    u32 num = p_party->length();
    f32 find_range = sAIPawnSys::getInstance()->getPawnPrmF32("TALK_PL_FIND_LEN", 500.0f);
    uCharacter* p_ret = nullptr;
    f32 ret_len_sq = find_range * find_range;
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_char = p_party->getHitUnit<uCharacter>(i);
        if (p_char != nullptr) {
            if (isAIPawnTalkSituationFindPartyCharTarget(owner, *p_char)) {
                MtVector3 sub_pos = owner.getWorldPos() - p_char->getWorldPos();
                f32 len_sq = sub_pos.lengthSq();
                if (len_sq > ret_len_sq) {
                    continue;
                }
                ret_len_sq = len_sq;
                p_ret = p_char;
            }
        }
    }
    return p_ret;
}

void cPawnActInterAutoMotion::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mAutoMotSituation);
    nDDOIO::readData(r, mSetEmotion);
}

MtObject* cPawnActInterAtkHerald::MyDTI::newInstance() const {
    return new (16u) cPawnActInterAtkHerald;
}

cPawnActInterAtkHerald::~cPawnActInterAtkHerald() {
}

ACTINTER_CODERET cPawnActInterAtkHerald::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterAtkHerald::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    extern bool isOnCancelSeqAll(uCharacter&);
    u32& mRno = param.mFreeU32[FREEU32_RNO0];
    u32 act_no = getAIOwnerActionNo(owner);
    u32 do_act_no = mDoActNo;
    MtVector3 ofs_pos;
    if (param.calcTargetOfsPos(&ofs_pos, 0)) {
        f32 angle = nDDOMath::calcXZAngle(owner.getWorldPos(), ofs_pos);
        setResultAngle(param, owner, angle);
    }
    switch (mRno) {
    case RNO_REQ_ACT:
        if (do_act_no != act_no) {
            param.mAIRetActNoReq = do_act_no;
            return ACTINTER_CODERET_CONTINUE;
        }
        mRno = RNO_WAIT;
    case RNO_WAIT:
        if (isOnCancelSeqAll(owner)) {
            return ACTINTER_CODERET_END;
        }
        return ACTINTER_CODERET_CONTINUE;
    }
    return ACTINTER_CODERET_END;
}

void cPawnActInterAtkHerald::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mDoActNo);
}

MtObject* cPawnActInterWarp::MyDTI::newInstance() const {
    return new (16u) cPawnActInterWarp;
}

cPawnActInterWarp::~cPawnActInterWarp() {
}

ACTINTER_CODERET cPawnActInterWarp::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    param.mFreeF32.elems[0] = 0.0f;
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterWarp::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& rno = param.mFreeU32.elems[FREEU32_RNO];
    f32& time = param.mFreeF32.elems[FREEF32_TIME];
    if (rno == RNO_MOVE) {
        MtVector3 target_pos;
        if (param.calcTargetOfsPos(&target_pos, 0)) {
            setResultWarp(param, owner, target_pos);
            return ACTINTER_CODERET_END;
        }
        return ACTINTER_CODERET_BREAK;
    } else if (rno == RNO_WAIT) {
        time = owner.getDeltaTime() + time;
        if (time > 5.0f) {
            rno = RNO_MOVE;
        }
        return ACTINTER_CODERET_CONTINUE;
    }
    return ACTINTER_CODERET_BREAK;
}

MtObject* cPawnActInterReload::MyDTI::newInstance() const {
    return new (16u) cPawnActInterReload;
}

cPawnActInterReload::~cPawnActInterReload() {
}

bool cPawnActInterReload::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    cpComponent* t0 = owner.mComponentMgr.getRootComponent()->find(cpJob03::DTI, true, true);
    if (t0 != nullptr) {
        if ((owner.uDDOModel::mUnitId & 1152u) != 0) {
            cpJob03* p_job03 = static_cast<cpJob03*>(t0);
            u32 arrow_num = p_job03->getArrowNum();
            if (arrow_num == p_job03->mArrowNumMax_Gi) {
                return false;
            }
        }
        return true;
    } else {
        return false;
    }
}

ACTINTER_CODERET cPawnActInterReload::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    param.mFreeF32.elems[0] = 0.0f;
    u32 t0 = mReloadType;
    float t1 = 15.0f;
    if (t0 != 1) {
        if (t0 == 2) {
            cContextInstance* t2 = owner.mContextInterface.mpContextInstance;
            cContextCharacter* t3 = owner.mContextInterface.mpContextCharacter;
            u32 lv = cContextInterface::getLv(t2, t3);
            if (lv <= 10u) {
                sAIPawnSys* t4 = sAIPawnSys::getInstance();
                float t5 = 0.2f;
                f32 t11 = t4->getPawnPrmF32("RELOAD_RATE_LV10", t5);
                u32 t12 = MtRandom::instance.nrand();
                float t13 = 2.3283064e-10f;
                float t14 = 15.0f;
                if ((t13 * static_cast<float>(t12)) > t11) {
                    float t15 = 24.0f;
                    param.mFreeF32.elems[1] = t15;
                    return ACTINTER_CODERET_END;
                } else {
                    param.mFreeF32.elems[1] = t14;
                    return ACTINTER_CODERET_END;
                }
            } else {
                if (lv <= 20u) {
                    sAIPawnSys* t6 = sAIPawnSys::getInstance();
                    float t7 = 0.35f;
                    f32 t11 = t6->getPawnPrmF32("RELOAD_RATE_LV20", t7);
                    u32 t12 = MtRandom::instance.nrand();
                    float t13 = 2.3283064e-10f;
                    float t14 = 15.0f;
                    if ((t13 * static_cast<float>(t12)) > t11) {
                        float t15 = 24.0f;
                        param.mFreeF32.elems[1] = t15;
                        return ACTINTER_CODERET_END;
                    } else {
                        param.mFreeF32.elems[1] = t14;
                        return ACTINTER_CODERET_END;
                    }
                } else {
                    sAIPawnSys* t8 = sAIPawnSys::getInstance();
                    if (lv <= 30u) {
                        float t9 = 0.5f;
                        f32 t11 = t8->getPawnPrmF32("RELOAD_RATE_LV30", t9);
                        u32 t12 = MtRandom::instance.nrand();
                        float t13 = 2.3283064e-10f;
                        float t14 = 15.0f;
                        if ((t13 * static_cast<float>(t12)) > t11) {
                            float t15 = 24.0f;
                            param.mFreeF32.elems[1] = t15;
                            return ACTINTER_CODERET_END;
                        } else {
                            param.mFreeF32.elems[1] = t14;
                            return ACTINTER_CODERET_END;
                        }
                    } else {
                        float t10 = 0.75f;
                        f32 t11 = t8->getPawnPrmF32("RELOAD_RATE_LVMAX", t10);
                        u32 t12 = MtRandom::instance.nrand();
                        float t13 = 2.3283064e-10f;
                        float t14 = 15.0f;
                        if ((t13 * static_cast<float>(t12)) > t11) {
                            float t15 = 24.0f;
                            param.mFreeF32.elems[1] = t15;
                            return ACTINTER_CODERET_END;
                        } else {
                            param.mFreeF32.elems[1] = t14;
                            return ACTINTER_CODERET_END;
                        }
                    }
                }
            }
        } else {
            float t15 = 24.0f;
            param.mFreeF32.elems[1] = t15;
            return ACTINTER_CODERET_END;
        }
    } else {
        param.mFreeF32.elems[1] = t1;
        return ACTINTER_CODERET_END;
    }
}

ACTINTER_CODERET cPawnActInterReload::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    f32& mReloadTime = param.mFreeF32[FREEF32_RELOAD_TIME];
    f32& mReloadTiming = param.mFreeF32[FREEF32_RELOAD_TIMING];
    u32& mReloadOn = param.mFreeU32[FREEU32_DO_CMD];
    cpJob03* p_job03 = static_cast<cpJob03*>(owner.getRootComponent()->find(cpJob03::DTI, true, true));
    if (p_job03 == nullptr) {
        return ACTINTER_CODERET_BREAK;
    }
    if (owner.isPawn()) {
        u32 arrow_num = p_job03->getArrowNum();
        u32 arrow_max = p_job03->getArrowNumMax();
        if (arrow_num >= arrow_max) {
            return ACTINTER_CODERET_END;
        }
    }
    extern u32 getAIOwnerActionNo(uDDOModel&);
    u32 act_no = getAIOwnerActionNo(owner);
    if (owner.isHumanEnemy() || owner.isNpc()) {
        if (mReloadOn == 1) {
            return ACTINTER_CODERET_END;
        }
    }
    if (act_no != 8200) {
        setResultActNo(param, owner, 8200);
        mReloadTime = 0.0f;
    } else {
        mReloadTime += owner.getDeltaTime();
        if (mReloadTime >= mReloadTiming) {
            setResultActNo(param, owner, 8200);
            mReloadOn = 1;
        }
    }
    return ACTINTER_CODERET_CONTINUE;
}

void cPawnActInterReload::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mReloadType);
}

MtObject* cPawnActInterWait::MyDTI::newInstance() const {
    return new (16u) cPawnActInterWait;
}

cPawnActInterWait::~cPawnActInterWait() {
}

ACTINTER_CODERET cPawnActInterWait::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterWait::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern bool calcMoveActionGotoRangeRndPosAwayFromNowPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, const cPawnEnableArea& area, const MtVector3& nowPos, const f32 away_range, const MtVector3* pRayPos);
    
    u32& mRno = param.mFreeU32[FREEU32_RNO];
    MtVector3& mGotoRealPos = param.mFreeRealPos[FREEVEC_MV_GOTO_POS];
    
    switch (mRno) {
    case RNO_WAIT:
        if (owner.isHuman()) {
            uHuman* pHuman = static_cast<uHuman*>(&owner);
            if (pHuman->isRecevedDamage()) {
                uCharacter* p_master = param.mInParam.mpMasterCharacter;
                if (p_master == nullptr) {
                    return ACTINTER_CODERET_BREAK;
                }
                MtVector3 center_pos = p_master->getWorldPos();
                MtVector3 target_pos;
                bool ret = calcMoveActionGotoRangeRndPosAwayFromNowPos(&target_pos, owner, param.mInParam.mFollowAreaOfsPos, param.mInParam.mFollowAreaAngle, param.mInParam.mFollowAreaEnable, owner.getWorldPos(), 300.0f, &center_pos);
                if (!ret) {
                    return ACTINTER_CODERET_BREAK;
                }
                mGotoRealPos = sWorldOffset::getInstance()->getRealPos(target_pos);
                mRno = RNO_MOVE;
            }
        }
        break;
    case RNO_MOVE: {
        MtVector3 mv_ofs_pos = sWorldOffset::getInstance()->getOffsetPos(mGotoRealPos);
        if (moveActionGoto(param, owner, mv_ofs_pos, 50.0f, 1.0f)) {
            mRno = RNO_WAIT;
        }
        break;
    }
    }
    
    if (mWaitTime > -1.0f) {
        mWaitTime -= sMain::getInstance()->getDeltaTime();
    }
    
    if (mWaitTime <= 0.0f) {
        if (param.mInParam.mFollowAreaEnable.isEnableArea(param.mInParam.mFollowAreaOfsPos, owner.getWorldPos(), param.mInParam.mFollowAreaAngle)) {
            return ACTINTER_CODERET_CONTINUE;
        }
    } else {
        if (mWaitTime > param.mLifeFrameCode) {
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    
    param.mAIRetOrderClear = mOrderClear;
    return ACTINTER_CODERET_END;
}

void cPawnActInterWait::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mOrderClear);
    nDDOIO::readData(r, mWaitTime);
}

MtObject* cPawnActInterRecover::MyDTI::newInstance() const {
    return new (16u) cPawnActInterRecover;
}

cPawnActInterRecover::~cPawnActInterRecover() {
}

bool cPawnActInterRecover::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    if (pTarget != nullptr) {
        uDDOModel* p_owner = pTarget->getDDOModelOwner();
        if ((p_owner != nullptr) && ((p_owner->mObjStatus & 32ul) == 0)) {
            return isAIPawnTouchRecoverTarget(*p_owner);
        }
        return false;
    } else {
        return false;
    }
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterRecover::initInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterRecover::initInter")
    return {};
}

__attribute__((weak)) ACTINTER_CODERET cPawnActInterRecover::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    DDON_STUB("cPawnActInterRecover::updateInter")
    return {};
}

void cPawnActInterRecover::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mIsTargetErosion);
}

MtObject* cPawnActInterLantern::MyDTI::newInstance() const {
    return new (16u) cPawnActInterLantern;
}

cPawnActInterLantern::~cPawnActInterLantern() {
}

bool cPawnActInterLantern::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    cpOcdCtrl* p_ocd_ctrl = owner.getOcdCtrlPtr();
    if (p_ocd_ctrl == nullptr) {
        return false;
    }
    if (mOnLantern == p_ocd_ctrl->isOcdActive(12291u)) {
        return false;
    }
    if (mOnLantern) {
        // workaround
        const u8* t1 = reinterpret_cast<const u8*>(&owner);
        cContextInstance* t2;
        memcpy(&t2, &t1[0x1fa0 + 0x8], sizeof(t2));
        cEquipData equipData = cContextInterface::getContextEquip(t2);
        return equipData.isLanternEquip();
    }
    return true;
}

ACTINTER_CODERET cPawnActInterLantern::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    if (mOnLantern) {
        owner.catchAbnormalCondition(12291u, nObjCondition::OCD_REASON_NONE, -1.0f, false);
    } else {
        owner.recoverAbnormalCondition(12291u);
    }
    return ACTINTER_CODERET_END;
}

void cPawnActInterLantern::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    nDDOIO::readData(r, mOnLantern);
}

MtObject* cPawnActInterMoveEnergySpot::MyDTI::newInstance() const {
    return new (16u) cPawnActInterMoveEnergySpot;
}

ACTINTER_CODERET cPawnActInterMoveEnergySpot::initInter(cPawnActInterIO& param, uCharacter& owner) {
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterMoveEnergySpot::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    f32 getAIPawnStaminaRate(uCharacter& target);
    f32 mWaitTime = param.mFreeF32[FREEF32_WAIT_FRAME];
    f32 stamina_rate = param.mInParam.mFreeParamF32[1];
    if (stamina_rate < 1.1920929e-07f) {
        stamina_rate = 1.0f;
    }
    if (stamina_rate > getAIPawnStaminaRate(owner)) {
        MtVector3 mv_pos;
        if (!calcMovePos(mv_pos, param, owner)) {
            return ACTINTER_CODERET_BREAK;
        }
        if (!nDDOMath::isInSideXZ(owner.getWorldPos(), mv_pos, 150.0f, -1.0f)) {
            return moveActionGoto(param, owner, mv_pos, 50.0f, 1.0f) ? ACTINTER_CODERET_END : ACTINTER_CODERET_CONTINUE;
        }
        {
            if (mWaitTime < 1.1920929e-07f) {
                cAITargetInfo* p_near = param.getNearEnemyTargetInfo(owner.getWorldPos(), 10000.0f);
                if (p_near) {
                    const MtVector3& target_pos = p_near->getAITargetInfoOfsPos();
                    bool angle_in = nDDOMath::isFront(owner.getWorldPos(), target_pos, owner.getAngle().y, 0.52359885f);
                    if (!angle_in) {
                        f32 chk_angle = nDDOMath::calcXZAngle(owner.getWorldPos(), target_pos);
                        setResultAngle(param, owner, chk_angle);
                    }
                }
            }
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    return ACTINTER_CODERET_END;
}

bool cPawnActInterMoveEnergySpot::calcMovePos(MtVector3& dst, cPawnActInterIO& param, uCharacter& owner) {
    extern bool searchAIPawnPartyShl(MtTypedArray<uShlBase>&, u32, cAITargetInfoArray*);
    extern uShlBase* searchAIPawnShlNear(MtTypedArray<uShlBase>&, const MtVector3&, f32, const cPawnEnableArea*, const MtVector3&, f32);
    MtTypedArray<uShlBase> shl_array;
    if (!searchAIPawnPartyShl(shl_array, 35, param.mInParam.mpPartyList)) {
        return false;
    }
    f32 len = param.mInParam.mFreeParamF32[0] + 100.0f;
    if (!(param.mInParam.mFreeParamF32[0] > 500.0f)) {
        len = 600.0f;
    }
    uShlBase* p_near_shl = searchAIPawnShlNear(shl_array, owner.getWorldPos(), len, &param.mInParam.mFollowAreaEnable, param.mInParam.mFollowAreaOfsPos, param.mInParam.mFollowAreaAngle);
    if (!p_near_shl) {
        return false;
    }
    dst = p_near_shl->getWorldPos();
    return true;
}

MtObject* cPawnActInterMoveAlchemyTrap::MyDTI::newInstance() const {
    return new (16u) cPawnActInterMoveAlchemyTrap;
}

ACTINTER_CODERET cPawnActInterMoveAlchemyTrap::initInter(cPawnActInterIO& param, uCharacter& owner) {
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterMoveAlchemyTrap::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    MtVector3 mv_pos;
    if (!calcMovePos(mv_pos, param, owner)) {
        return ACTINTER_CODERET_BREAK;
    }
    return moveActionGoto(param, owner, mv_pos, 50.0f, 1.0f) ? ACTINTER_CODERET_END : ACTINTER_CODERET_CONTINUE;
}

bool cPawnActInterMoveAlchemyTrap::calcMovePos(MtVector3& dst, cPawnActInterIO& param, uCharacter& owner) {
    extern bool searchAIPawnPartyShl(MtTypedArray<uShlBase>&, u32, cAITargetInfoArray*);
    extern uShlBase* searchAIPawnShlNear(MtTypedArray<uShlBase>&, const MtVector3&, f32, const cPawnEnableArea*, const MtVector3&, f32);
    extern MtVector3 calcFrontPos(f32, const MtVector3&, f32);
    extern bool calcTargetPosAimScr(MtVector3*, const MtVector3&, f32, f32);
    MtTypedArray<uShlBase> shl_array;
    if (!searchAIPawnPartyShl(shl_array, nShlBase::SHL_ID_JOB09_CS07, param.mInParam.mpPartyList)) {
        return false;
    }
    MtVector3 target_pos(MtVector3::Zero);
    if (!param.calcTargetOfsPos(&target_pos, 0)) {
        return false;
    }
    uShlBase* p_near_shl = searchAIPawnShlNear(shl_array, target_pos, 1200.0f, &param.mInParam.mFollowAreaEnable, param.mInParam.mFollowAreaOfsPos, param.mInParam.mFollowAreaAngle);
    if (p_near_shl == nullptr) {
        return false;
    }
    MtVector3 shl_pos = p_near_shl->getWorldPos();
    f32 angle = nDDOMath::calcXZAngle(shl_pos, target_pos);
    f32 range_tmp = 500.0f;
    f32 range_add = 100.0f;
    MtVector3 tmp_pos;
    bool ret = false;
    for (u32 i = 0; i < 4; i++) {
        tmp_pos = calcFrontPos(angle, shl_pos, range_tmp);
        MtVector3 aim_pos;
        if (calcTargetPosAimScr(&aim_pos, tmp_pos, 300.0f, 200.0f)) {
            dst = aim_pos;
            ret = true;
            break;
        }
        range_tmp += range_add;
    }
    return ret;
}

MtObject* cPawnActInterMoveReksElement::MyDTI::newInstance() const {
    return new (16u) cPawnActInterMoveReksElement;
}

ACTINTER_CODERET cPawnActInterMoveReksElement::initInter(cPawnActInterIO& param, uCharacter& owner) {
    return ACTINTER_CODERET_END;
}

bool cPawnActInterMoveReksElement::isEnableActInterPre(uCharacter& owner) const {
    if (isAIPawnStateCheckEnchant(owner)) {
        return false;
    } else {
        if ((owner.getSequenceCtrlPtr() != nullptr) && !owner.getSequenceCtrlPtr()->checkSequence(0u, 1u, MOT_BASE)) {
            return false;
        }
        return true;
    }
}

ACTINTER_CODERET cPawnActInterMoveReksElement::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    MtVector3 mv_pos;
    if (!calcMovePos(mv_pos, param, owner)) {
        return ACTINTER_CODERET_BREAK;
    }
    return moveActionGoto(param, owner, mv_pos, 50.0f, 1.0f) ? ACTINTER_CODERET_END : ACTINTER_CODERET_CONTINUE;
}

bool cPawnActInterMoveReksElement::calcMovePos(MtVector3& dst, cPawnActInterIO& param, uCharacter& owner) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB09_CS05, &shl_array, nullptr);
    if (shl_array.length() == 0) {
        return false;
    }
    for (u32 i = 0; i < shl_array.length(); i++) {
        uShlBase* pShl = shl_array.at(i);
        if (pShl == nullptr) {
            continue;
        }
        if (nDDOMath::isInSide(pShl->getWorldPos(), owner.getWorldPos(), sAIPawnSys::getInstance()->getPawnPrmF32("JOB09_CS05_DIS", 1000.0f), -1.0f)) {
            dst = pShl->getWorldPos();
            return true;
        }
    }
    return false;
}

MtObject* cPawnActInterMoveLightingAnchor::MyDTI::newInstance() const {
    return new (16u) cPawnActInterMoveLightingAnchor;
}

ACTINTER_CODERET cPawnActInterMoveLightingAnchor::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeF32.elems[0] = 0.0f;
    param.mFreeRealPos.elems[0] = MtVector3::Zero;
    param.mFreeU32.elems[0] = 0;
    return ACTINTER_CODERET_END;
}

ACTINTER_CODERET cPawnActInterMoveLightingAnchor::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& mRno = param.mFreeU32[FREEU32_MV_RNO];
    cAIGrid& mGridGoto = param.mFreeGrid[FREEGRID_GOTO_GRID];
    MtVector3& mGotoRealPos = param.mFreeRealPos[FREEVEC_MV_GOTO_POS];
    MtVector3& mTargetPos = param.mFreeRealPos[FREEVEC_MV_TARGET_POS];
    f32& mTargetUpdateTime = param.mFreeF32[FREEF32_TARGET_UPDATE_TIME];
    if (mTargetUpdateTime <= 0.0f) {
        mTargetUpdateTime = 30.0f;
        u32 result = calcMovePos(mTargetPos, param, owner);
        if (result == RESULT_FIND_FINISH) {
            return ACTINTER_CODERET_END;
        } else if (result == RESULT_FIND_FAILED) {
            param.mAIRetCanNotLightingAnchorEle = true;
            return ACTINTER_CODERET_BREAK;
        }
        mRno = 0;
    } else {
        mTargetUpdateTime -= owner.getDeltaTime();
    }
    MtVector3 mv_ofs_pos;
    MtVector3 owner_pos = owner.getWorldPos();
    MtVector3 tgt_pos;
    if (!param.calcTargetOfsPos(&tgt_pos, 0)) {
        return ACTINTER_CODERET_END;
    }
    switch (mRno) {
    case 0: {
        cAIGrid* p_disable = param.mInParam.mpOwnerTraceDisableGrid;
        mGridGoto.createWayGrid(&mv_ofs_pos, owner_pos, mTargetPos, *p_disable, false);
        mGotoRealPos = sWorldOffset::getInstance()->getRealPos(mv_ofs_pos);
        mRno = 1;
        break;
    }
    case 1:
        mv_ofs_pos = sWorldOffset::getInstance()->getOffsetPos(mGotoRealPos);
        if (moveActionGoto(param, owner, mv_ofs_pos, 50.0f, 1.0f)) {
            return ACTINTER_CODERET_END;
        }
        break;
    default:
        return ACTINTER_CODERET_END;
    }
    return ACTINTER_CODERET_CONTINUE;
}

u32 cPawnActInterMoveLightingAnchor::calcMovePos(MtVector3& dst, cPawnActInterIO& param, uCharacter& owner) {
    extern bool searchAIPawnLightingAnchor(MtTypedArray<uShlBase>&, uCharacter&);
    extern bool isAIPawnTargetLightingAnchorRange(const MtVector3&, const MtVector3&, f32, const MtVector3&, bool);
    enum {
        TRY_NUM = 4,
    };
    MtTypedArray<uShlBase> shl_array;
    searchAIPawnLightingAnchor(shl_array, owner);
    if (shl_array.size() == 0 || shl_array.at(0) == nullptr) {
        return RESULT_FIND_FAILED;
    }
    MtVector3 shl_pos = shl_array.at(0)->getWorldPos();
    MtVector3 tgt_pos;
    if (!param.calcTargetOfsPos(&tgt_pos, 0)) {
        return RESULT_FIND_FAILED;
    }
    f32 tgt_radius = param.getTargetRange(0);
    u32 skill_lv = ::getAIPawnCustomSkillLv(owner, 14);
    bool is_adv = skill_lv > 5;
    if (isAIPawnTargetLightingAnchorRange(shl_pos, tgt_pos, tgt_radius, MtVector3(owner.getWorldMatrix(8).m[3]), is_adv)) {
        return RESULT_FIND_FINISH;
    }
    f32 length = (shl_pos - tgt_pos).length();
    MtVector3 vec_2_tgt = (tgt_pos - shl_pos).normalizeFast();
    f32 delta_distance = 2000.0f - length;
    if (delta_distance < 500.0f) {
        return RESULT_FIND_FAILED;
    }
    delta_distance = (delta_distance - 500.0f) / (TRY_NUM + 1);
    MtVector3 next_pos = MtVector3::Zero;
    bool found = false;
    for (u32 i = 0; i < TRY_NUM; i++) {
        MtVector3 tmp = shl_pos + vec_2_tgt * (length + delta_distance * i + 500.0f);
        sCollision::TriangleInfo info;
        sCollision::Param scr_param(nCollision::cScrCommonFilter::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
        MtLineSegment line;
        line.p0 = tmp + MtVector3(0.0f, 500.0f, 0.0f);
        line.p1 = tmp + MtVector3(0.0f, -2000.0f, 0.0f);
        scr_param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
        u32 intercect = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(line, false, &info, scr_param);
        if (intercect & 1) {
            tmp = info.hit_pos;
            line.p0 = tmp + ::nPawn::EYE_OFS;
            line.p1 = shl_pos;
            scr_param.setCollisionTarget(1, sCollisionExt::SCR_TARGET_FILTER_PAWN, 1, true);
            intercect = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(line, false, &info, scr_param);
            if (!(intercect & 4)) {
                next_pos = tmp;
                found = true;
                break;
            }
        }
    }
    dst = next_pos;
    return found ? RESULT_FIND_SUCCESS : RESULT_FIND_FAILED;
}

MtObject* cPawnActInterCommon::MyDTI::newInstance() const {
    return new (16u) cPawnActInterCommon;
}

cPawnActInterCommon::cPawnActInterCommon() {
}

ACTINTER_CODERET cPawnActInterCommon::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    extern u32 getAIOwnerActionNo(uDDOModel&);
    extern bool isAIPawnActionCatch(uCharacter&);
    extern bool isAIPawnActionHang(uCharacter&);
    extern bool isAIPawnOnActiveCircleShift(uCharacter&);
    extern bool isAIPawnOnActiveLight(uCharacter&);
    extern bool isAIPawnOnActiveAnchor(uCharacter&);
    extern bool isAIPawnActionJob01ChargeAttack(uCharacter&);
    extern bool isAIPawnActionHandOfGod(uCharacter&);
    extern bool isAIPawnActionQuickCharge(uCharacter&);
    extern bool isAIPawnActionLightingAnchorChain(uCharacter&);
    extern bool isAIPawnActionIceSpear(uCharacter&);
    extern bool isAIPawnActionAreaSupport(uCharacter&);
    if (mCancelFlag.check(0)) {
        cContextInterface& context = owner.getContextInterface();
        if (context.getJob() != nHuman::JOB_ID_06) {
            if (owner.isObjStatus(256) || isAIPawnOnActiveLight(owner) || isAIPawnOnActiveAnchor(owner)) {
                cpInput::unBtnInfo btn_on = {};
                cpInput::unBtnInfo btn_trg = {};
                btn_trg.jump = 1;
                btn_trg.actCancel = 1;
                setResultBtnDirect(param, owner, btn_on, btn_trg);
                return ACTINTER_CODERET_CONTINUE;
            }
        }
    }
    if (mCancelFlag.check(15)) {
        cContextInterface& context = owner.getContextInterface();
        if (context.getJob() == nHuman::JOB_ID_06 && owner.isObjStatus(256)) {
            cpInput::unBtnInfo btn_on = {};
            cpInput::unBtnInfo btn_trg = {};
            btn_trg.jump = 1;
            btn_trg.actCancel = 1;
            setResultBtnDirect(param, owner, btn_on, btn_trg);
            cpPawnThink* p_pw_think = owner.getPawnThinkPtr();
            if (p_pw_think != nullptr) {
                p_pw_think->clearNextChantAction();
            }
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    if ((mCancelFlag.check(8) && isAIPawnOnActiveCircleShift(owner)) ||
        (mCancelFlag.check(10) && isAIPawnActionQuickCharge(owner)) ||
        (mCancelFlag.check(9) && isAIPawnActionHandOfGod(owner))) {
        cpInput::unBtnInfo btn_on = {};
        cpInput::unBtnInfo btn_trg = {};
        btn_trg.jump = 1;
        btn_trg.actCancel = 1;
        setResultBtnDirect(param, owner, btn_on, btn_trg);
        return ACTINTER_CODERET_CONTINUE;
    }
    bool is_em_climb = isAIPawnActionHang(owner);
    if (mCancelFlag.check(4) && is_em_climb) {
        cpInput::unBtnInfo btn_on = {};
        cpInput::unBtnInfo btn_trg = {};
        btn_trg.jump = 1;
        btn_trg.actCancel = 1;
        setResultBtnDirect(param, owner, btn_on, btn_trg);
        return ACTINTER_CODERET_CONTINUE;
    }
    if (mCancelFlag.check(1) && !is_em_climb) {
        if (owner.isObjStatus(32)) {
            cpInput::unBtnInfo btn_on = {};
            cpInput::unBtnInfo btn_trg = {};
            btn_on.touch = 1;
            btn_on.lift = 1;
            btn_trg.jump = 1;
            btn_trg.actCancel = 1;
            setResultBtnDirect(param, owner, btn_on, btn_trg);
            return ACTINTER_CODERET_CONTINUE;
        }
        if (owner.isObjStatus(16)) {
            MtVector3 vec_z(owner.getWorldMatrix(-1).m[2].normalizeFast());
            f32 angle = nDDOMath::getAngleFromVector(vec_z);
            setResultMove(param, owner, angle, 1.0f);
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    if ((mCancelFlag.check(2) && owner.isObjStatus(32768)) ||
        (mCancelFlag.check(3) && isAIPawnActionCatch(owner))) {
        cpInput::unBtnInfo btn_on = {};
        cpInput::unBtnInfo btn_trg = {};
        btn_trg.jump = 1;
        btn_trg.actCancel = 1;
        setResultBtnDirect(param, owner, btn_on, btn_trg);
        return ACTINTER_CODERET_CONTINUE;
    }
    if (mCancelFlag.check(5)) {
        cpActionManager* p_act_mgr = owner.getActMgrPtr();
        if (p_act_mgr != nullptr) {
            cAction* p_act = p_act_mgr->getAction();
            if (p_act != nullptr && p_act->isKindOf(cHumanActEmotionLoop::DTI)) {
                setResultAngle(param, owner, owner.getAngle().y);
                return ACTINTER_CODERET_CONTINUE;
            }
        }
    }
    if (mCancelFlag.check(7)) {
        u32 act_no = getAIOwnerActionNo(owner);
        if (act_no == nHuman::ACT_CATAPULT) {
            cpInput::unBtnInfo btn_on = {};
            cpInput::unBtnInfo btn_trg = {};
            btn_trg.jump = 1;
            btn_trg.catapultCancel = 1;
            setResultBtnDirect(param, owner, btn_on, btn_trg);
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    if (mCancelFlag.check(11)) {
        cContextInterface& context = owner.getContextInterface();
        nHuman::JOB_ENUM owner_job = static_cast<nHuman::JOB_ENUM>(context.getJob());
        u32 act_no = getAIOwnerActionNo(owner);
        if (act_no == 0x100d && owner_job == nHuman::JOB_ID_09) {
            cpInput::unBtnInfo btn_on = {};
            cpInput::unBtnInfo btn_trg = {};
            btn_trg.jump = 1; btn_trg.actCancel = 1;
            setResultBtnDirect(param, owner, btn_on, btn_trg);
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    if (mCancelFlag.check(12)) {
        cContextInterface& context = owner.getContextInterface();
        nHuman::JOB_ENUM owner_job = static_cast<nHuman::JOB_ENUM>(context.getJob());
        u32 act_no = getAIOwnerActionNo(owner);
        if ((act_no == 0x1015 || act_no == 0x1017) && owner_job == nHuman::JOB_ID_09) {
            cpInput::unBtnInfo btn_on = {}; cpInput::unBtnInfo btn_trg = {};
            btn_trg.jump = 1; btn_trg.actCancel = 1;
            setResultBtnDirect(param, owner, btn_on, btn_trg);
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    if (mCancelFlag.check(13) && isAIPawnActionJob01ChargeAttack(owner)) {
        cpInput::unBtnInfo btn_on = {}; cpInput::unBtnInfo btn_trg = {};
        btn_trg.jump = 1; btn_trg.actCancel = 1;
        setResultBtnDirect(param, owner, btn_on, btn_trg);
        return ACTINTER_CODERET_CONTINUE;
    }
    if (mCancelFlag.check(14)) {
        cContextInterface& context = owner.getContextInterface();
        nHuman::JOB_ENUM owner_job = static_cast<nHuman::JOB_ENUM>(context.getJob());
        u32 act_no = getAIOwnerActionNo(owner);
        if ((act_no == nHuman::ACT_JOB_05_ELEMENT_CHANGE_LOOP_A || act_no == nHuman::ACT_JOB_05_ELEMENT_CHANGE_AIR_LOOP_A || act_no == nHuman::ACT_JOB_05_ELEMENT_CHANGE_LOOP_B || act_no == nHuman::ACT_JOB_05_ELEMENT_CHANGE_AIR_LOOP_B || act_no == nHuman::ACT_JOB_05_ELEMENT_CHANGE_LAND_A || act_no == nHuman::ACT_JOB_05_ELEMENT_CHANGE_LAND_B) && owner_job == nHuman::JOB_ID_05) {
            cpInput::unBtnInfo btn_on = {}; cpInput::unBtnInfo btn_trg = {};
            btn_trg.jump = 1; btn_trg.actCancel = 1;
            setResultBtnDirect(param, owner, btn_on, btn_trg);
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    if (mCancelFlag.check(16)) {
        cContextInterface& context = owner.getContextInterface();
        nHuman::JOB_ENUM owner_job = static_cast<nHuman::JOB_ENUM>(context.getJob());
        u32 act_no = getAIOwnerActionNo(owner);
        if ((act_no == 0x1010 || act_no == 0x1011 || act_no == 0x1012 || act_no == 0x1013 || act_no == 0x1014 || act_no == 0x1015 || act_no == 0x101b) && owner_job == nHuman::JOB_ID_03) {
            cpInput::unBtnInfo btn_on = {}; cpInput::unBtnInfo btn_trg = {};
            btn_trg.jump = 1; btn_trg.actCancel = 1;
            setResultBtnDirect(param, owner, btn_on, btn_trg);
            return ACTINTER_CODERET_CONTINUE;
        }
    }
    if ((mCancelFlag.check(17) && isAIPawnActionLightingAnchorChain(owner)) ||
        (mCancelFlag.check(18) && isAIPawnActionIceSpear(owner))) {
        cpInput::unBtnInfo btn_on = {}; cpInput::unBtnInfo btn_trg = {};
        btn_trg.jump = 1; btn_trg.actCancel = 1;
        setResultBtnDirect(param, owner, btn_on, btn_trg);
        return ACTINTER_CODERET_CONTINUE;
    }
    if (mCancelFlag.check(19) && isAIPawnActionAreaSupport(owner)) {
        cpInput::unBtnInfo btn_on = {}; cpInput::unBtnInfo btn_trg = {};
        btn_trg.jump = 1; btn_trg.actCancel = 1;
        setResultBtnDirect(param, owner, btn_on, btn_trg);
        return ACTINTER_CODERET_CONTINUE;
    }
    return ACTINTER_CODERET_END;
}

void cPawnActInterCommon::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
}

MtObject* cPawnActInterWaitFootwork::MyDTI::newInstance() const {
    return new (16u) cPawnActInterWaitFootwork;
}

cPawnActInterWaitFootwork::cPawnActInterWaitFootwork() {
}

ACTINTER_CODERET cPawnActInterWaitFootwork::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    if (owner.uDDOModel::mIsHuman) {
        if (static_cast<uHuman*>(&owner)->isFootWork()) {
            return ACTINTER_CODERET_END;
        } else {
            return ACTINTER_CODERET_CONTINUE;
        }
    } else {
        return ACTINTER_CODERET_END;
    }
}

MtObject* cPawnActInterBreak::MyDTI::newInstance() const {
    return new (16u) cPawnActInterBreak;
}

cPawnActInterBreak::cPawnActInterBreak() {
    mComOrderID = 0;
}

ACTINTER_CODERET cPawnActInterBreak::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    bool isAIDeadCharacter(uDDOModel& target);
    bool isAIPawnTouchCatapult(uDDOModel& owner);
    bool isAIPawnDoCustomCancelAct(uCharacter& owner);
    uDDOModel* p_target = param.getTargetUnitDDO(0);
    if (mComFlag.check(0)) {
        if (p_target == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        if (isAIDeadCharacter(*p_target)) {
            return ACTINTER_CODERET_BREAK;
        }
    }
    if (mComFlag.check(1)) {
        if (p_target == nullptr) {
            return ACTINTER_CODERET_BREAK;
        }
        if (!isAIPawnCatchEnableStatusEmStatus(owner, *p_target, param.mInParam.mpOwnerDangerGrid)) {
            return ACTINTER_CODERET_BREAK;
        }
        if (!isAIPawnCatchEnableStatusParty(owner, *p_target, *param.mInParam.mpPartyList)) {
            return ACTINTER_CODERET_BREAK;
        }
    }
    if (mComFlag.check(2)) {
        if ((param.mInParam.mActionRequestFlag & 0x400) != 0) {
            if (param.mInParam.mAIPawnOaderID[1] != mComOrderID) {
                return ACTINTER_CODERET_BREAK;
            }
        }
    }
    if (mComFlag.check(3) && p_target != nullptr) {
        if (!isAIPawnTouchCatapult(*p_target)) {
            return ACTINTER_CODERET_BREAK;
        }
    }
    if (mComFlag.check(4) && p_target != nullptr) {
        if (p_target->isCharacter()) {
            uCharacter* p_char = static_cast<uCharacter*>(p_target);
            if (getAIPawnWhiteHpRate(*p_char) <= 0.0f) {
                return ACTINTER_CODERET_BREAK;
            }
        }
    }
    if (mComFlag.check(5)) {
        uCharacter* p_master = param.mInParam.mpMasterCharacter;
        if (p_master != nullptr) {
            if (!isAIPawnSituationMasterDead(*p_master)) {
                return ACTINTER_CODERET_BREAK;
            }
        }
    }
    if (mComFlag.check(6)) {
        if (isAIPawnDoCustomCancelAct(owner)) {
            setResultActNo(param, owner, 4110);
            return ACTINTER_CODERET_BREAK;
        }
    }
    return ACTINTER_CODERET_END;
}

MtObject* cPawnActInterActEnchant::MyDTI::newInstance() const {
    return new (16u) cPawnActInterActEnchant;
}

bool cPawnActInterActEnchant::isEnableActInterPre(uCharacter& owner) const {
    if (!cPawnActInterActNo::isEnableActInterPre(owner)) {
        return false;
    }
    if (!owner.isHuman()) {
        return false;
    }
    if (mEnchantType == ENCHANT_TYPE_USE_ELEMENT_TYPE) {
        switch (mElementType) {
        case nDDOGame::ELEMENT_TYPE_HOLY:
        case nDDOGame::ELEMENT_TYPE_DARK: {
            uHuman* p_hm = static_cast<uHuman*>(&owner);
            switch (p_hm->getJob()) {
            case nHuman::JOB_ID_05:
                if (p_hm->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_01) == nHuman::HM_SKILL_LV_NONE) {
                    return false;
                }
                break;
            case nHuman::JOB_ID_09:
                if (::getAIPawnCustomSkillLv(owner, 5) < 6) {
                    return false;
                }
                break;
            default:
                return false;
            }
            break;
        }
        }
    }
    return true;
}

bool cPawnActInterActEnchant::isEnableActInterTarget(uCharacter& owner, cGeneralPoint* pTarget, u32 baseActNo, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    if ((owner.getPawnThinkPtr() != nullptr) && (owner.getPawnThinkPtr()->mEnemyList.mLength == 0)) {
        return false;
    }
    return true;
}

ACTINTER_CODERET cPawnActInterActEnchant::initInter(cPawnActInterIO& param, uCharacter& owner) {
    param.mFreeU32.elems[0] = 0;
    u32 t0 = getDoActionNo(param, owner);
    if (t0 != 0xFFFFFFFFu) {
        cAIPawnSkillParamNode* t1 = getAIPawnSkillParamNode(owner, t0);
        if (t1 != nullptr) {
            param.mFreeU32.elems[2] = 0xFFFFFFFF;
            if (t1->mInputInfoReady != 0) {
                param.mFreeU32.elems[1] = 0;
            } else {
                param.mFreeU32.elems[1] = 2;
            }
            param.mFreeU32.elems[3] = 0;
            param.mFreeF32.elems[2] = 0.0f;
            return ACTINTER_CODERET_END;
        } else {
            return ACTINTER_CODERET_BREAK;
        }
    } else {
        return ACTINTER_CODERET_BREAK;
    }
}

ACTINTER_CODERET cPawnActInterActEnchant::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    u32& mRno = param.mFreeU32[FREEU32_RNO];
    f32& mTime = param.mFreeF32[FREEF32_TIME];
    u32 do_act_no = getDoActionNo(param, owner);
    updateMessage(param, owner, do_act_no);
    if (updateEnchantSelect(param, owner, mRno, mTime)) {
        return ACTINTER_CODERET_END;
    }
    return ACTINTER_CODERET_CONTINUE;
}

bool cPawnActInterActEnchant::updateEnchantSelectSubJob05(cPawnActInterIO& param, uHuman& owner, u32& rno, f32& time) {
    enum RNO
    {
        RNO_INIT = 0,
        RNO_ELEMENT_PRECHANGE = 1,
        RNO_ELEMENT_CHANGE = 2,
        RNO_ENCHANT = 3,
    };
    // workaround
    extern u32 getAIOwnerActionNo(uDDOModel& owner);
    // workaround
    auto isOnCancelSeq = [](uCharacter& owner, u32 seq, bool def, MOT_TYPE s) -> bool {
        cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
        if (p_seq == nullptr) {
            return def;
        }
        return p_seq->checkSequence(seq, nHuman::SEQ_PAGE_CANCEL_SEQ, s);
    };
    if (owner.mpJob05 == nullptr) {
        return true;
    }
    u32& enchant_type = param.mFreeU32[FREEU32_ENCHANT];
    switch (rno) {
    case RNO_INIT:
        rno = RNO_ELEMENT_PRECHANGE;
        enchant_type = getUseElementType(param, owner);
        if (enchant_type == owner.mpJob05->mEnchantType) {
            rno = RNO_ENCHANT;
            break;
        }
    case RNO_ELEMENT_PRECHANGE:
        if (!isOnCancelSeq(owner, nHuman::SEQ_C_NORMAL_ATTACK, false, MOT_BASE)) {
            break;
        }
        rno = RNO_ELEMENT_CHANGE;
    case RNO_ELEMENT_CHANGE:
        owner.mpJob05->setTmpElementType(static_cast<nDDOGame::ELEMENT_TYPE>(enchant_type));
        if (enchant_type == owner.mpJob05->mEnchantType) {
            rno = RNO_ENCHANT;
            break;
        }
        updateMessage(param, owner, nHuman::ACT_JOB_05_ELEMENT_CHANGE_LOOP_A);
        setResultActNo(param, owner, nHuman::ACT_JOB_05_ELEMENT_CHANGE_LOOP_A);
        break;
    case RNO_ENCHANT: {
        u32 act_no = getAIOwnerActionNo(owner);
        u32 do_act_no = getDoActionNo(param, owner);
        if (do_act_no == 0xFFFFFFFF) {
            return true;
        }
        setResultActNo(param, owner, do_act_no);
        return act_no == nHuman::ACT_JOB_05_ELEMENT_ENCHANT || act_no == nHuman::ACT_JOB_05_ELEMENT_ENCHANT_WEEK;
    }
    default:
        break;
    }
    return false;
}

bool cPawnActInterActEnchant::updateEnchantSelectSubJob09(cPawnActInterIO& param, uHuman& owner, u32& rno, f32& time) {
    enum RNO
    {
        RNO_INIT = 0,
        RNO_SELECT_ELEMENT = 1,
        RNO_END = 2,
    };
    switch (rno) {
    case RNO_INIT: {
        cpSequenceCtrl* p_seq = owner.getSequenceCtrlPtr();
        if ((p_seq != nullptr) ? p_seq->checkSequence(nHuman::SEQ_C_SKILL, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE) : false) {
            setResultActNo(param, owner, nHuman::ACT_JOB09_CUSTOM05);
            rno = RNO_SELECT_ELEMENT;
            time = 0.0f;
        }
        return false;
    }
    case RNO_SELECT_ELEMENT:
        time += owner.getDeltaTime();
        if (time < 30.0f) {
            return false;
        }
        if (owner.mpJob09 != nullptr) {
            owner.mpJob09->setTmpElementType(getUseElementType(param, owner));
            setResultActNo(param, owner, nHuman::ACT_JOB09_CUSTOM05);
            rno = RNO_END;
            return false;
        }
        break;
    }
    return true;
}

__attribute__((weak)) nDDOGame::ELEMENT_TYPE cPawnActInterActEnchant::getUseElementType(cPawnActInterIO& param, uHuman& owner) {
    DDON_STUB("cPawnActInterActEnchant::getUseElementType")
    return {};
}

void cPawnActInterActEnchant::load(MtDataReader& r) {
    mLifeFrame = r.readF32();
    mDisableNotice = r.readU32();
    mDoActType = r.readU32();
    mDoActNo = r.readU32();
    mDoAutoSituation = r.readU32();
    mDoEndMinFrame = r.readF32();
    cOptFlag* held0 = &mOptFlag;
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(held0), t0 * 4u);
    nDDOIO::readData(r, mEnchantType);
    nDDOIO::readData(r, mElementType);
}

MtObject* cPawnActInterTalkToPl::MyDTI::newInstance() const {
    return new (16u) cPawnActInterTalkToPl;
}

ACTINTER_CODERET cPawnActInterTalkToPl::updateInter(cPawnActInterIO& param, uCharacter& owner) {
    if (owner.getActMgrPtr() != nullptr) {
        if (owner.getActMgrPtr()->getActionNo() != 382) {
            param.mAIRetActNoReq = 382;
        }
        return ACTINTER_CODERET_END;
    } else {
        return ACTINTER_CODERET_BREAK;
    }
}

const MtDTI& cPawnActInterBase::getDTI() const {
    return cPawnActInterBase::DTI;
}

const MtDTI& cPawnActInterface::getDTI() const {
    return cPawnActInterface::DTI;
}

const MtDTI& cPawnActInterFree::getDTI() const {
    return cPawnActInterFree::DTI;
}

const MtDTI& cPawnActInterMove::getDTI() const {
    return cPawnActInterMove::DTI;
}

const MtDTI& cPawnActInterRot::getDTI() const {
    return cPawnActInterRot::DTI;
}

const MtDTI& cPawnActInterActNo::getDTI() const {
    return cPawnActInterActNo::DTI;
}

const MtDTI& cPawnActInterActRapid::getDTI() const {
    return cPawnActInterActRapid::DTI;
}

const MtDTI& cPawnActInterActBindAnchor::getDTI() const {
    return cPawnActInterActBindAnchor::DTI;
}

const MtDTI& cPawnActInterActChargeMove::getDTI() const {
    return cPawnActInterActChargeMove::DTI;
}

const MtDTI& cPawnActInterActArrow::getDTI() const {
    return cPawnActInterActArrow::DTI;
}

const MtDTI& cPawnActInterActChant::getDTI() const {
    return cPawnActInterActChant::DTI;
}

const MtDTI& cPawnActInterActElementArrow::getDTI() const {
    return cPawnActInterActElementArrow::DTI;
}

const MtDTI& cPawnActInterActCircleCancel::getDTI() const {
    return cPawnActInterActCircleCancel::DTI;
}

const MtDTI& cPawnActInterActElementChange::getDTI() const {
    return cPawnActInterActElementChange::DTI;
}

const MtDTI& cPawnActInterActLight::getDTI() const {
    return cPawnActInterActLight::DTI;
}

const MtDTI& cPawnActInterActArrowChange::getDTI() const {
    return cPawnActInterActArrowChange::DTI;
}

const MtDTI& cPawnActInterActMedalChange::getDTI() const {
    return cPawnActInterActMedalChange::DTI;
}

const MtDTI& cPawnActInterActProvoke::getDTI() const {
    return cPawnActInterActProvoke::DTI;
}

const MtDTI& cPawnActInterSearchCorePoint::getDTI() const {
    return cPawnActInterSearchCorePoint::DTI;
}

const MtDTI& cPawnActInterSearchMaskPoint::getDTI() const {
    return cPawnActInterSearchMaskPoint::DTI;
}

const MtDTI& cPawnActInterIfLen::getDTI() const {
    return cPawnActInterIfLen::DTI;
}

const MtDTI& cPawnActInterStandOff::getDTI() const {
    return cPawnActInterStandOff::DTI;
}

const MtDTI& cPawnActInterStandOffHmEm::getDTI() const {
    return cPawnActInterStandOffHmEm::DTI;
}

const MtDTI& cPawnActInterHold::getDTI() const {
    return cPawnActInterHold::DTI;
}

const MtDTI& cPawnActInterHoldWait::getDTI() const {
    return cPawnActInterHoldWait::DTI;
}

const MtDTI& cPawnActInterEnemyClimb::getDTI() const {
    return cPawnActInterEnemyClimb::DTI;
}

const MtDTI& cPawnActInterEnemyClimbMove::getDTI() const {
    return cPawnActInterEnemyClimbMove::DTI;
}

const MtDTI& cPawnActInterEnemyClimbAttack::getDTI() const {
    return cPawnActInterEnemyClimbAttack::DTI;
}

const MtDTI& cPawnActInterDamage::getDTI() const {
    return cPawnActInterDamage::DTI;
}

const MtDTI& cPawnActInterEscapeNotice::getDTI() const {
    return cPawnActInterEscapeNotice::DTI;
}

const MtDTI& cPawnActInterMoveJump::getDTI() const {
    return cPawnActInterMoveJump::DTI;
}

const MtDTI& cPawnActInterGuard::getDTI() const {
    return cPawnActInterGuard::DTI;
}

const MtDTI& cPawnActInterGuardCancel::getDTI() const {
    return cPawnActInterGuardCancel::DTI;
}

const MtDTI& cPawnActInterEscape::getDTI() const {
    return cPawnActInterEscape::DTI;
}

const MtDTI& cPawnActInterClimbBegin::getDTI() const {
    return cPawnActInterClimbBegin::DTI;
}

const MtDTI& cPawnActInterCliffClimb::getDTI() const {
    return cPawnActInterCliffClimb::DTI;
}

const MtDTI& cPawnActInterAutoMotion::getDTI() const {
    return cPawnActInterAutoMotion::DTI;
}

const MtDTI& cPawnActInterAtkHerald::getDTI() const {
    return cPawnActInterAtkHerald::DTI;
}

const MtDTI& cPawnActInterWarp::getDTI() const {
    return cPawnActInterWarp::DTI;
}

const MtDTI& cPawnActInterReload::getDTI() const {
    return cPawnActInterReload::DTI;
}

const MtDTI& cPawnActInterWait::getDTI() const {
    return cPawnActInterWait::DTI;
}

const MtDTI& cPawnActInterRecover::getDTI() const {
    return cPawnActInterRecover::DTI;
}

const MtDTI& cPawnActInterLantern::getDTI() const {
    return cPawnActInterLantern::DTI;
}

const MtDTI& cPawnActInterMoveEnergySpot::getDTI() const {
    return cPawnActInterMoveEnergySpot::DTI;
}

const MtDTI& cPawnActInterMoveAlchemyTrap::getDTI() const {
    return cPawnActInterMoveAlchemyTrap::DTI;
}

const MtDTI& cPawnActInterMoveReksElement::getDTI() const {
    return cPawnActInterMoveReksElement::DTI;
}

const MtDTI& cPawnActInterMoveLightingAnchor::getDTI() const {
    return cPawnActInterMoveLightingAnchor::DTI;
}

const MtDTI& cPawnActInterCommon::getDTI() const {
    return cPawnActInterCommon::DTI;
}

const MtDTI& cPawnActInterWaitFootwork::getDTI() const {
    return cPawnActInterWaitFootwork::DTI;
}

const MtDTI& cPawnActInterBreak::getDTI() const {
    return cPawnActInterBreak::DTI;
}

const MtDTI& cPawnActInterActEnchant::getDTI() const {
    return cPawnActInterActEnchant::DTI;
}

const MtDTI& cPawnActInterTalkToPl::getDTI() const {
    return cPawnActInterTalkToPl::DTI;
}

const MtDTI& cPawnActInterDisableMgr::getDTI() const {
    return cPawnActInterDisableMgr::DTI;
}

inline cPawnActInterBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterBase::MyDTI cPawnActInterBase::DTI("cPawnActInterBase", &::MtObject::DTI, 16ul, 0u, 0u);

inline cPawnActInterDisableMgr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterDisableMgr::MyDTI cPawnActInterDisableMgr::DTI("cPawnActInterDisableMgr", &::cAIObject::DTI, 520ul, 0u, 0u);

inline cPawnActInterface::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterface::MyDTI cPawnActInterface::DTI("cPawnActInterface", &::cAIObject::DTI, 1216ul, 0u, 0u);

inline cPawnActInterFree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterFree::MyDTI cPawnActInterFree::DTI("cPawnActInterFree", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterMove::MyDTI cPawnActInterMove::DTI("cPawnActInterMove", &::cPawnActInterBase::DTI, 32ul, 0u, 0u);

inline cPawnActInterRot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterRot::MyDTI cPawnActInterRot::DTI("cPawnActInterRot", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterActNo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActNo::MyDTI cPawnActInterActNo::DTI("cPawnActInterActNo", &::cPawnActInterBase::DTI, 40ul, 0u, 0u);

inline cPawnActInterActRapid::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActRapid::MyDTI cPawnActInterActRapid::DTI("cPawnActInterActRapid", &::cPawnActInterActNo::DTI, 40ul, 0u, 0u);

inline cPawnActInterActBindAnchor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActBindAnchor::MyDTI cPawnActInterActBindAnchor::DTI("cPawnActInterActBindAnchor", &::cPawnActInterActNo::DTI, 88ul, 0u, 0u);

inline cPawnActInterActChargeMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActChargeMove::MyDTI cPawnActInterActChargeMove::DTI("cPawnActInterActChargeMove", &::cPawnActInterActNo::DTI, 40ul, 0u, 0u);

inline cPawnActInterActArrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActArrow::MyDTI cPawnActInterActArrow::DTI("cPawnActInterActArrow", &::cPawnActInterActNo::DTI, 40ul, 0u, 0u);

inline cPawnActInterActChant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActChant::MyDTI cPawnActInterActChant::DTI("cPawnActInterActChant", &::cPawnActInterActNo::DTI, 40ul, 0u, 0u);

inline cPawnActInterActElementArrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActElementArrow::MyDTI cPawnActInterActElementArrow::DTI("cPawnActInterActElementArrow", &::cPawnActInterActNo::DTI, 40ul, 0u, 0u);

inline cPawnActInterActCircleCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActCircleCancel::MyDTI cPawnActInterActCircleCancel::DTI("cPawnActInterActCircleCancel", &::cPawnActInterActNo::DTI, 40ul, 0u, 0u);

inline cPawnActInterActElementChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActElementChange::MyDTI cPawnActInterActElementChange::DTI("cPawnActInterActElementChange", &::cPawnActInterActNo::DTI, 40ul, 0u, 0u);

inline cPawnActInterActLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActLight::MyDTI cPawnActInterActLight::DTI("cPawnActInterActLight", &::cPawnActInterActNo::DTI, 40ul, 0u, 0u);

inline cPawnActInterActArrowChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActArrowChange::MyDTI cPawnActInterActArrowChange::DTI("cPawnActInterActArrowChange", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterActMedalChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActMedalChange::MyDTI cPawnActInterActMedalChange::DTI("cPawnActInterActMedalChange", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterActProvoke::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActProvoke::MyDTI cPawnActInterActProvoke::DTI("cPawnActInterActProvoke", &::cPawnActInterActNo::DTI, 40ul, 0u, 0u);

inline cPawnActInterSearchCorePoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterSearchCorePoint::MyDTI cPawnActInterSearchCorePoint::DTI("cPawnActInterSearchCorePoint", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterSearchMaskPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterSearchMaskPoint::MyDTI cPawnActInterSearchMaskPoint::DTI("cPawnActInterSearchMaskPoint", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterIfLen::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterIfLen::MyDTI cPawnActInterIfLen::DTI("cPawnActInterIfLen", &::cPawnActInterBase::DTI, 48ul, 0u, 0u);

inline cPawnActInterStandOff::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterStandOff::MyDTI cPawnActInterStandOff::DTI("cPawnActInterStandOff", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterStandOffHmEm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterStandOffHmEm::MyDTI cPawnActInterStandOffHmEm::DTI("cPawnActInterStandOffHmEm", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterHold::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterHold::MyDTI cPawnActInterHold::DTI("cPawnActInterHold", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterHoldWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterHoldWait::MyDTI cPawnActInterHoldWait::DTI("cPawnActInterHoldWait", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterEnemyClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterEnemyClimb::MyDTI cPawnActInterEnemyClimb::DTI("cPawnActInterEnemyClimb", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterEnemyClimbMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterEnemyClimbMove::MyDTI cPawnActInterEnemyClimbMove::DTI("cPawnActInterEnemyClimbMove", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterEnemyClimbAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterEnemyClimbAttack::MyDTI cPawnActInterEnemyClimbAttack::DTI("cPawnActInterEnemyClimbAttack", &::cPawnActInterBase::DTI, 32ul, 0u, 0u);

inline cPawnActInterDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterDamage::MyDTI cPawnActInterDamage::DTI("cPawnActInterDamage", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterEscapeNotice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterEscapeNotice::MyDTI cPawnActInterEscapeNotice::DTI("cPawnActInterEscapeNotice", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterMoveJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterMoveJump::MyDTI cPawnActInterMoveJump::DTI("cPawnActInterMoveJump", &::cPawnActInterBase::DTI, 32ul, 0u, 0u);

inline cPawnActInterGuard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterGuard::MyDTI cPawnActInterGuard::DTI("cPawnActInterGuard", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterGuardCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterGuardCancel::MyDTI cPawnActInterGuardCancel::DTI("cPawnActInterGuardCancel", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterEscape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterEscape::MyDTI cPawnActInterEscape::DTI("cPawnActInterEscape", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterClimbBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterClimbBegin::MyDTI cPawnActInterClimbBegin::DTI("cPawnActInterClimbBegin", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterCliffClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterCliffClimb::MyDTI cPawnActInterCliffClimb::DTI("cPawnActInterCliffClimb", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterAutoMotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterAutoMotion::MyDTI cPawnActInterAutoMotion::DTI("cPawnActInterAutoMotion", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterAtkHerald::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterAtkHerald::MyDTI cPawnActInterAtkHerald::DTI("cPawnActInterAtkHerald", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterWarp::MyDTI cPawnActInterWarp::DTI("cPawnActInterWarp", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterReload::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterReload::MyDTI cPawnActInterReload::DTI("cPawnActInterReload", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterWait::MyDTI cPawnActInterWait::DTI("cPawnActInterWait", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterRecover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterRecover::MyDTI cPawnActInterRecover::DTI("cPawnActInterRecover", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterLantern::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterLantern::MyDTI cPawnActInterLantern::DTI("cPawnActInterLantern", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterMoveEnergySpot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterMoveEnergySpot::MyDTI cPawnActInterMoveEnergySpot::DTI("cPawnActInterMoveEnergySpot", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterMoveAlchemyTrap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterMoveAlchemyTrap::MyDTI cPawnActInterMoveAlchemyTrap::DTI("cPawnActInterMoveAlchemyTrap", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterMoveReksElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterMoveReksElement::MyDTI cPawnActInterMoveReksElement::DTI("cPawnActInterMoveReksElement", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterMoveLightingAnchor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterMoveLightingAnchor::MyDTI cPawnActInterMoveLightingAnchor::DTI("cPawnActInterMoveLightingAnchor", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterCommon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterCommon::MyDTI cPawnActInterCommon::DTI("cPawnActInterCommon", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterWaitFootwork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterWaitFootwork::MyDTI cPawnActInterWaitFootwork::DTI("cPawnActInterWaitFootwork", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline cPawnActInterBreak::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterBreak::MyDTI cPawnActInterBreak::DTI("cPawnActInterBreak", &::cPawnActInterBase::DTI, 24ul, 0u, 0u);

inline cPawnActInterActEnchant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterActEnchant::MyDTI cPawnActInterActEnchant::DTI("cPawnActInterActEnchant", &::cPawnActInterActNo::DTI, 48ul, 0u, 0u);

inline cPawnActInterTalkToPl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnActInterTalkToPl::MyDTI cPawnActInterTalkToPl::DTI("cPawnActInterTalkToPl", &::cPawnActInterBase::DTI, 16ul, 0u, 0u);

inline void cPawnActInterEscapeNotice::updateTypeChariotMove(cPawnActInterIO& param, uCharacter& owner) {
    updateTypeActCommon(param, owner, 0x1018);
}

inline void cPawnActInterEscapeNotice::updateTypeEndure(cPawnActInterIO& param, uCharacter& owner) {
    updateTypeActCommon(param, owner, nHuman::ACT_JOB_07_ENDURE);
}

inline void cPawnActInterEscapeNotice::updateTypeKaeshiKiri(cPawnActInterIO& param, uCharacter& owner) {
    updateTypeActCommon(param, owner, 0x1005);
}

inline void cPawnActInterEscapeNotice::updateTypeMushinKiri(cPawnActInterIO& param, uCharacter& owner) {
    updateTypeActCommon(param, owner, 0x100F);
}

inline void cPawnActInterEscapeNotice::updateTypeShieldDodge(cPawnActInterIO& param, uCharacter& owner) {
    updateTypeActCommon(param, owner, 0x101F);
}

inline void cPawnActInterEscapeNotice::updateTypeStunShield(cPawnActInterIO& param, uCharacter& owner) {
    updateTypeActCommon(param, owner, 0x1022);
}

inline void cPawnActInterEscapeNotice::updateTypeTaima(cPawnActInterIO& param, uCharacter& owner) {
    updateTypeActCommon(param, owner, 0x1012);
}

template MtTypedArray<cPawnActInterBase>::~MtTypedArray();

template MtTypedArray<cGeneralPoint>::~MtTypedArray();

