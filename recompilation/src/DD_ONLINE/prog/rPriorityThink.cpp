// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <system_error>
#include "rPriorityThink.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCRC.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "cAIGrid.h"
#include "../../XFramework/cAIObject.h"
#include "cAITargetInfo.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEquipData.h"
#include "cEvaluation.h"
#include "cGeneralPoint.h"
#include "cOcdBase.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "../../XFramework/cUnit.h"
#include "cpAIPawnEmChecker.h"
#include "cpComponent.h"
#include "cpCorePointCtrl.h"
#include "cpHugeble.h"
#include "cpInput.h"
#include "cpJob02.h"
#include "cpJob03.h"
#include "cpJob04.h"
#include "cpJob05.h"
#include "cpJob09.h"
#include "cpOcdCtrl.h"
#include "cpPathFinding.h"
#include "cpjob10.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nOcdMsg.h"
#include "nPawn.h"
#include "nShlStick.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAIPawnEmParam.h"
#include "rAIPawnOrder.h"
#include "rAIPawnSkillParam.h"
#include "rPawnAI.h"
#include "rTbl2.h"
#include "sAIPawnSys.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "sGeneralPoint.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sShlManager.h"
#include "sTalkManager.h"
#include "sWorldOffset.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uOmModel.h"
#include "uShlAlchemy.h"
#include "uShlBakuensen.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cPrioThkCode>::allocData(unsigned int);
#endif

using f32 = float;
MtVector3 calcFrontPos(f32 angleY, const MtVector3& basePos, f32 len);
bool execPrioThink(rPriorityThink* pRes, cPrioThkIO& io, uDDOModel& owner);
bool isSameBadStatus(uDDOModel& mod1, uDDOModel& mod2, nObjCondition::OCD_BAD_TYPE type);
using u32 = unsigned int;
bool addSortFuncHpMax(const cGeneralPoint* pA, const cGeneralPoint* pB, u32);
using u32 = unsigned int;
bool addSortFuncHpMin(const cGeneralPoint* pA, const cGeneralPoint* pB, u32);
using f32 = float;
bool checkAIPawnHpRate(uCharacter& target, f32 minVal, f32 maxVal);
bool execPrioThinkCore(cPrioThkCode* pCode, cPrioThkIO& io, uDDOModel& owner);
using u32 = unsigned int;
u32 getAIOwnerActionNo(uDDOModel& owner);
using u32 = unsigned int;
bool calcTargetPosAimScr(MtVector3* pDstPos, const MtVector3& basePos, uDDOModel& owner, u32 type);
using f32 = float;
uShlBase* searchAIPawnShlNear(MtTypedArray<uShlBase>& src, const MtVector3& ownPos, f32 maxLen, const cPawnEnableArea* pArea, const MtVector3& areaPos, f32 angle);
using u32 = unsigned int;
bool addSortFuncHpMstPlPw(const cGeneralPoint* pA, const cGeneralPoint* pB, u32 uid);
using f32 = float;
f32 getAIPawnWhiteHpRate(uCharacter& target);
bool isAIPawnOnActiveSpot(uCharacter& target);
using u32 = unsigned int;
bool searchAIPawnPartyShl(MtTypedArray<uShlBase>& dst, u32 shlId, cAITargetInfoArray* pPartyArray);
bool isAIPawnOnActiveField(uCharacter& target);
using f32 = float;
bool checkAIPawnStaminaRate(uCharacter& target, f32 minVal, f32 maxVal);
using f32 = float;
bool checkAIPawnWhiteHpRate(uCharacter& target, f32 minVal, f32 maxVal);
using f32 = float;
f32 getAIPawnForcegageRate(uCharacter& target);
bool isAIPawnOnActiveCircle(uCharacter& target);
using u32 = unsigned int;
bool addSortFuncRescueErosion(const cGeneralPoint* pA, const cGeneralPoint* pB, u32 uid);
bool isAIPawnStateCheckElmGuard(uCharacter& target);
bool isAIPawnOnActiveBlastOption(uCharacter& target);
using u32 = unsigned int;
u32 getAIPawnActGroupFromUseArrow(uCharacter& owner);
using u32 = unsigned int;
u32 getAIPawnActGroupFromUseMedal(uCharacter& owner);
using u32 = unsigned int;
u32 getAIPawnJob05GuardChargeStack(uDDOModel& owner);
bool isAIPawnTargetCanErosionRescue(uCharacter& owner);

bool addSortFuncHpMin(const cGeneralPoint* pA, const cGeneralPoint* pB, u32) {
    uDDOModel* p_a = const_cast<uDDOModel*>(pA->getDDOModelOwner());
    cContextInterface& context_a = p_a->getContextInterface();
    uDDOModel* p_b = const_cast<uDDOModel*>(pB->getDDOModelOwner());
    cContextInterface& context_b = p_b->getContextInterface();
    if (context_a.getHp(0) == context_b.getHp(0)) {
        return p_b->getUnitParam() < p_a->getUnitParam();
    }
    return context_a.getHp(0) > context_b.getHp(0);
}

bool addSortFuncHpMax(const cGeneralPoint* pA, const cGeneralPoint* pB, u32) {
    uDDOModel* p_a = const_cast<uDDOModel*>(pA->getDDOModelOwner());
    cContextInterface& context_a = p_a->getContextInterface();
    uDDOModel* p_b = const_cast<uDDOModel*>(pB->getDDOModelOwner());
    cContextInterface& context_b = p_b->getContextInterface();
    if (context_a.getHp(0) == context_b.getHp(0)) {
        return p_b->getUnitParam() < p_a->getUnitParam();
    }
    return context_a.getHp(0) < context_b.getHp(0);
}

bool addSortFuncHpMstPlPw(const cGeneralPoint* pA, const cGeneralPoint* pB, u32 uid) {
    uDDOModel* p_a = const_cast<uDDOModel*>(pA->getDDOModelOwner());
    uDDOModel* p_b = const_cast<uDDOModel*>(pB->getDDOModelOwner());
    if (p_b->isMyPlayer()) {
        return true;
    }
        if (p_a->isPawn() && p_b->isPlayer()) {
        return true;
    }
    if (p_a->isPawn() && p_b->isPawn() && p_b->getUnitParam() == uid) {
        return true;
    }
    return p_b->getUnitParam() < p_a->getUnitParam();
}

bool addSortFuncRescueErosion(const cGeneralPoint* pA, const cGeneralPoint* pB, u32 uid) {
    const uDDOModel* t0 = pA->getDDOModelOwner();
    const uDDOModel* t1 = pB->getDDOModelOwner();
    if (t1->isMaster() && t1->mIsPlayer) {
        return true;
    }
    if (t0->getOcdCtrlPtr()->isOcdActive(4123u) && t1->getOcdCtrlPtr()->isOcdActive(4124u)) {
        return true;
    }
    if (t0->getOcdCtrlPtr()->isOcdActive(4123u) && t1->getOcdCtrlPtr()->isOcdActive(4125u)) {
        return true;
    }
    if (t0->getOcdCtrlPtr()->isOcdActive(4124u) && t1->getOcdCtrlPtr()->isOcdActive(4125u)) {
        return true;
    }
    if (t0->mIsPawn && t1->mIsPlayer) {
        return true;
    }
    return t0->getUnitParam() < (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(t1) + 12));
}

MtObject* cPrioThkIO::MyDTI::newInstance() const {
    return new (16u) cPrioThkIO;
}

void cPrioThkIO::operator delete(void* p_addr) {
    cPrioThkIO::getAllocator()->memFree(p_addr);
}

bool execPrioThinkCore(cPrioThkCode* pCode, cPrioThkIO& io, uDDOModel& owner) {
    if (pCode == nullptr) {
        return false;
    }
    if (io.mCtrlPrioThinkPrio >= pCode->mPrio) {
        return false;
    }
    cAIPawnOrderParam* p_order = sAIPawnSys::getInstance()->getPawnOrderFormId(io.mActiveOrderId);
    if (p_order != nullptr) {
        if (pCode->mDisableOrder.check(io.mActiveOrderId)) {
            return false;
        }
        if (pCode->mDisableTypeFlag.check(p_order->mOrderType)) {
            return false;
        }
        if (pCode->getDisablePlDead()) {
            uCharacter* p_master = io.mpMasterCharacter;
            if (p_master != nullptr) {
                extern bool isAIPawnSituationMasterDead(uCharacter& master);
                if (isAIPawnSituationMasterDead(*p_master)) {
                    return false;
                }
            }
        }
    }
    u32 ret = pCode->check(io, owner);
    switch (ret) {
    case 0:
    case 2:
        return false;
    default:
        break;
    }
    io.mCtrlPrioThinkPrio = pCode->mPrio;
    return true;
}

__attribute__((weak)) bool execPrioThink(rPriorityThink* pRes, cPrioThkIO& io, uDDOModel& owner) {
    DDON_STUB("execPrioThink")
    return {};
}

MtObject* cPrioThkCmd::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmd;
}

cPrioThkCmd::~cPrioThkCmd() {
}

u32 cPrioThkCmd::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return 0;
}

void cPrioThkCmd::load(MtDataReader&) {
}

void cPrioThkCmd::save(MtDataWriter&) {
}

void cPrioThkCmd::addEnableActID(cPrioThkIO& io, uDDOModel& owner, cPrioThkCmd::cTmpResultIO& dst, cPawnAIAction* pAct, cGeneralPoint* pTarget, s32 prio, const cAIPawnActionGroupFlag* pFlag) {
    if (dst.mPrio > prio) {
        return;
    }
    s32 rate = pAct->getEnableActInterRate(static_cast<uCharacter&>(owner), pTarget, nullptr, &io.mResultFollowAreaEnable, &io.mResultFollowOfsPos);
    if (rate <= 0) {
        return;
    }
    cTmpResult* p_ret = new (16u) cTmpResult;
    if (p_ret == nullptr) {
        return;
    }
    if (dst.mPrio < prio) {
        dst.mResult.erase();
    }
    p_ret->mRate = rate;
    p_ret->mpTarget = pTarget;
    p_ret->mpPawnAct = pAct;
    if (pFlag != nullptr) {
        p_ret->mActGroupFlag = *pFlag;
    }
    dst.mResult.add(p_ret);
    dst.mPrio = prio;
}

__attribute__((weak)) void cPrioThkCmd::calcDoAction(cPrioThkIO& io, uCharacter& owner, cPrioThkCmd::cTmpResultIO& dst, MtTypedArray<cPawnAIAction>& actTbl, bool isSupport) {
    DDON_STUB("cPrioThkCmd::calcDoAction")
    /* stub */
}

void cPrioThkCmd::getProperTarget(cPrioThkIO& io, uCharacter& owner, MtTypedArray<uCharacter>& dst, cPawnAIAction* pAct, bool isSupport) {
    bool isAIPawnStateCheckEnchant(uCharacter&);
    bool isAIPawnStateCheckElmCover(uCharacter&);
    bool isAIPawnStateCheckHealArrow(uCharacter&);
    bool isAIPawnStateCheckHuruwaseArrow(uCharacter&);
    bool isAIPawnStateCheckJob10CS07(uCharacter&);
    bool is_sel_target = false;
    if (isSupport) {
        switch (pAct->mProperTargetType) {
        case 2:
            dst.add(io.mpMasterCharacter);
            is_sel_target = true;
            break;
        case 3:
            dst.add(&owner);
            is_sel_target = true;
            break;
        case 4:
            getProperTargetTarget(io, owner, dst, isAIPawnStateCheckEnchant);
            is_sel_target = true;
            break;
        case 5:
            getProperTargetTarget(io, owner, dst, isAIPawnStateCheckElmCover);
            is_sel_target = true;
            break;
        case 6:
            getProperTargetTarget(io, owner, dst, isAIPawnStateCheckHealArrow);
            is_sel_target = true;
            break;
        case 7:
            getProperTargetTarget(io, owner, dst, isAIPawnStateCheckHuruwaseArrow);
            is_sel_target = true;
            break;
        case 8: {
            u32 length_old = dst.length();
            getProperTargetTarget(io, owner, dst, isAIPawnStateCheckEnchant);
            if (length_old == dst.length()) {
                dst.add(io.mpMasterCharacter);
            }
            is_sel_target = true;
            break;
        }
        case 9:
            getProperTargetTarget(io, owner, dst, isAIPawnStateCheckJob10CS07);
            is_sel_target = true;
            break;
        default:
            break;
        }
    }
    if (!is_sel_target) {
        u32 tgt_num = io.mResultTarget.length();
        for (u32 i = 0; i < tgt_num; i++) {
            cGeneralPoint* p_gp = io.mResultTarget[i];
            if (p_gp == nullptr) {
                continue;
            }
            if (!p_gp->isActive()) {
                continue;
            }
            uCharacter* p_target = getGeneralPointOwnerCharacter(p_gp);
            dst.add(p_target);
        }
    }
}

__attribute__((weak)) bool cPrioThkCmd::isEnableActInterSupportAfter(cPrioThkIO& io, uCharacter& owner, cPawnAIAction* pPwAct, uCharacter* pTarget) const {
    DDON_STUB("cPrioThkCmd::isEnableActInterSupportAfter")
    return {};
}

bool cPrioThkCmd::isEnablePrioThkStatusFlag(const cPrioThkStatusFlag& flag, uDDOModel& target) {
    bool isAIPawnActionHang(uCharacter&);
    bool isAIPawnOnActiveCircleHealing(uCharacter&);
    bool isAIPawnOnActiveCircleSaint(uCharacter&);
    bool isAIPawnOnActiveFieldIron(uCharacter&);
    bool isAIPawnActionCatchLoop(uCharacter&);
    bool isAIPawnTouchRecoverTarget(uDDOModel&);
    bool isAIPawnActionGuardReaction(uCharacter&);
    bool isAIPawnOnActiveSpotHeal(uCharacter&);
    bool isAIPawnOnActiveSoul(uCharacter&);
    bool isAIPawnOnActiveSpotEnergy(uCharacter&);
    bool isAIPawnOnActiveKaengoromo(uCharacter&);
    bool isAIPawnOnActiveBlastOption(uCharacter&);
    u32 getAIOwnerActionNo(uDDOModel&);
    bool isAIPawnTargetShlNearly(uCharacter&, const u32, const f32);
    bool isAIPawnActionIceSpear(uCharacter&);
    bool isAIPawnEnableReqBoost(uDDOModel&);
    bool isAIPawnTargetFollowMoveShlConst(uCharacter&, const u32);
    bool isAIPawnInBadStatusZone(uHuman&);
    bool ret = false;
    if (flag.check(3) && target.isCharacter()) {
        ret = isAIPawnActionHang(static_cast<uCharacter&>(target));
    }
    if (flag.check(0)) {
        ret = ret || target.isObjStatus(16);
    }
    if (flag.check(1) && target.isHuman()) {
        ret = ret || isAIPawnOnActiveCircleHealing(static_cast<uCharacter&>(target));
    }
    if (flag.check(13) && target.isHuman()) {
        ret = ret || isAIPawnOnActiveCircleSaint(static_cast<uCharacter&>(target));
    }
    if (flag.check(12) && target.isHuman()) {
        ret = ret || isAIPawnOnActiveFieldIron(static_cast<uCharacter&>(target));
    }
    if (flag.check(2) && target.isCharacter()) {
        ret = ret || isAIPawnActionCatchLoop(static_cast<uCharacter&>(target));
    }
    if (flag.check(4)) {
        cpHugeble* p_hugeble = target.mpHugeble;
        if (p_hugeble) {
            ret = ret || p_hugeble->isHugeble();
        }
    }
    if (flag.check(5) && isAIPawnTouchRecoverTarget(target)) {
        ret = ret || target.getTouchType() == nDDOModel::TOUCH_STAMINA_RESCUE;
    }
    if (flag.check(6) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        f32 hp_rate = getAIPawnWhiteHpRate(*p_char);
        ret = ret || hp_rate > 0.0f;
    }
    if (flag.check(7) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnActionGuardReaction(*p_char);
    }
    if (flag.check(14) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnOnActiveSpotHeal(*p_char);
    }
    if (flag.check(9) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        u32 scr_attr = p_char->getOcdFromScrAttr();
        bool on = (scr_attr & 0x80000) != 0;
        ret = ret || on;
    }
    if (flag.check(10) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        u32 scr_attr = p_char->getOcdFromScrAttr();
        bool on = (scr_attr & 0x100000) != 0;
        ret = ret || on;
    }
    if (flag.check(11) && target.isEnemy()) {
        uEnemy* p_em = static_cast<uEnemy*>(&target);
        cpAIPawnEmChecker* p_em_chk = p_em->mpAIPawnEmChecker;
        if (p_em_chk && p_em_chk->isEnableSearchCore()) {
            cpCorePointCtrl* p_cp_ctrl = p_em->mpCorePointCtrl;
            if (p_cp_ctrl) {
                u32 active_num = p_cp_ctrl->getCorePointActiveNum(nRegionStatus::CORE_POINT_TYPE_ALL);
                ret = ret || active_num == 0;
            }
        }
    }
    if (flag.check(17)) {
        cContextInterface& context = target.getContextInterface();
        ret = ret || context.getStateLive() != cState::STATE_ALIVE;
    }
    if (flag.check(8) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnOnActiveSoul(*p_char);
    }
    if (flag.check(15) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnOnActiveSpotEnergy(*p_char);
    }
    if (flag.check(16) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnOnActiveKaengoromo(*p_char);
    }
    if (flag.check(18)) {
        cContextInterface& context = target.getContextInterface();
        if (context.getJob() == nHuman::JOB_ID_06) {
            u32 act_no = getAIOwnerActionNo(target);
            ret = ret || target.isObjStatus(256) || act_no == 0x2011;
        }
    }
    if (flag.check(19) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnOnActiveBlastOption(*p_char);
    }
    if (flag.check(20) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnTargetShlNearly(*p_char, nShlBase::SHL_ID_JOB06_CS14, 4000000.0f);
    }
    if (flag.check(21) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnActionIceSpear(*p_char);
    }
    if (flag.check(22) && target.isCharacter()) {
        bool result = false;
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        MtTypedArray<uShlBase> shl_array;
        sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB09_CS05, &shl_array, nullptr);
        for (u32 i = 0; i < shl_array.length(); i++) {
            uShlBase* pShl = shl_array.at(i);
            if (pShl && nDDOMath::isInSide(pShl->getWorldPos(), p_char->getWorldPos(), sAIPawnSys::getInstance()->getPawnPrmF32("JOB09_CS05_DIS", 1000.0f), -1.0f)) {
                result = true;
                break;
            }
        }
        ret = ret || result;
    }
    if (flag.check(24) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnEnableReqBoost(*p_char);
    }
    if (flag.check(25) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnTargetFollowMoveShlConst(*p_char, nShlBase::SHL_ID_JOB10_CS07_CONST);
    }
    if (flag.check(26) && target.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&target);
        ret = ret || isAIPawnTargetFollowMoveShlConst(*p_char, nShlBase::SHL_ID_JOB10_CS07_CONST_BOOST);
    }
    if (flag.check(27) && target.isCharacter()) {
        uHuman* p_char = static_cast<uHuman*>(&target);
        ret = ret || isAIPawnInBadStatusZone(*p_char);
    }
    if (flag.check(28) && target.isCharacter()) {
        ret = ret || !target.isObjStatus(2);
    }
    return ret;
}

bool cPrioThkCmd::isEnableActInterSupportPre(cPrioThkIO& io, uCharacter& owner, cPawnAIAction* pPwAct) const {
    if (!checkAIPawnHpRate(owner, pPwAct->mSupportHpRateMin, pPwAct->mSupportHpRateMax)) { return false; }
    if (!checkAIPawnStaminaRate(owner, pPwAct->mStaminaRateMin, pPwAct->mStaminaRateMax)) { return false; }
    if (pPwAct->mSupportPawnActFlag.check(0) && !isEnableActInterSupportNearEm(io, owner, pPwAct)) { return false; }
    if (pPwAct->mSupportPawnActFlag.check(2)) {
        u32 num = ::getAIPawnJob05GuardChargeStack(owner);
        if (!num) { return false; }
    }
    if (pPwAct->mSupportPawnActFlag.check(16)) {
        cContextInterface& context = owner.getContextInterface();
        if (context.getJob() != nHuman::JOB_ID_04) { return false; }
        bool ret = ::isAIPawnOnActiveCircle(owner);
        if (ret) { return false; }
    }
    if (pPwAct->mSupportPawnActFlag.check(3)) {
        cContextInterface& context = owner.getContextInterface();
        if (context.getJob() != nHuman::JOB_ID_04) { return false; }
        bool ret = ::isAIPawnOnActiveField(owner);
        if (ret) { return false; }
    }
    if (pPwAct->mSupportPawnActFlag.check(4)) {
        cContextInterface& context = owner.getContextInterface();
        if (context.getJob() != nHuman::JOB_ID_04) { return false; }
        bool ret = ::isAIPawnOnActiveSpot(owner);
        if (ret) { return false; }
    }
    if (pPwAct->mSupportPawnActFlag.check(15) && !isEnableActInterSupportMeGuardBits(io, owner, pPwAct)) { return false; }
    if (pPwAct->mSupportPawnActFlag.check(17)) {
        cContextInterface& context = owner.getContextInterface();
        if (context.getJob() != nHuman::JOB_ID_05) { return false; }
        f32 gage_rate = ::getAIPawnForcegageRate(owner);
        f32 chk_percent = sAIPawnSys::getInstance()->getPawnPrmF32("SUP_EANC_P", 0.3f);
        if (!(gage_rate <= chk_percent)) { return false; }
    }
    if (pPwAct->mSupportPawnActFlag.check(5) && ::isAIPawnStateCheckElmGuard(owner)) { return false; }
    if (pPwAct->mSupportPawnActFlag.check(14)) {
        if (io.mArrowChgIntervalTimer > 0.0f) { return false; }
        if (owner.isHuman()) {
            const uHuman* pHuman = static_cast<const uHuman*>(&owner);
            if (sPlayerManager::getInstance()->isItemSeal(pHuman)) { return false; }
        }
        u32 arrow_group = ::getAIPawnActGroupFromUseArrow(owner);
        if (arrow_group) { if (pPwAct->mGroup.check(46)) { return false; } }
        else { if (!pPwAct->mGroup.check(46)) { return false; } }
    }
    if (pPwAct->mSupportPawnActFlag.check(6) && !isEnableActInterSupportPartyNoEnchant(io, owner, pPwAct)) { return false; }
    if (pPwAct->mSupportPawnActFlag.check(7) && !isEnableActInterSupportPartyNoElmC(io, owner, pPwAct)) { return false; }
    if (pPwAct->mSupportPawnActFlag.check(12) && !isEnableActInterSupportOrderNoAttackOff(io, owner, pPwAct)) { return false; }
    if (pPwAct->mSupportPawnActFlag.check(18)) {
        if (io.mActionMedalChgWaitTimer > 0.0f) { return false; }
        if (owner.isHuman()) {
            const uHuman* pHuman = static_cast<const uHuman*>(&owner);
            if (sPlayerManager::getInstance()->isItemSeal(pHuman)) { return false; }
        }
        u32 medal_group = ::getAIPawnActGroupFromUseMedal(owner);
        if (medal_group) { if (pPwAct->mGroup.check(49)) { return false; } }
        else { if (!pPwAct->mGroup.check(49)) { return false; } }
    }
    if (pPwAct->mSupportPawnActFlag.check(26) && ::isAIPawnOnActiveBlastOption(owner)) { return false; }
    return true;
}

bool cPrioThkCmd::isEnableActInterSupportNearEm(cPrioThkIO& io, uCharacter& owner, cPawnAIAction* pPwAct) const {
    cAITargetInfoArray* p_array = io.mpEnemyInfoArray;
    if (p_array != nullptr) {
        u32 num = p_array->length();
        u32 em_num = 0;
        f32 range = sAIPawnSys::getInstance()->getPawnPrmF32("SUP_NER_EM_LEN", 500.0f);
        u32 on_em_num = static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("SUP_NER_EM_NUM", 0.0f));
        for (u32 i = 0; i < num; i++) {
            uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
            if (p_chara == nullptr) {
                continue;
            }
            if (nDDOMath::isInSideXZ(owner.getWorldPos(), p_chara->getWorldPos(), range, -1.0f)) {
                em_num++;
                if (em_num >= on_em_num) {
                    break;
                }
            }
        }
        if (on_em_num > em_num) {
            return false;
        }
    }
    return true;
}

bool cPrioThkCmd::isEnableActInterSupportPartyNoEnchant(cPrioThkIO& io, uCharacter& owner, cPawnAIAction* pPwAct) const {
    cAITargetInfoArray* p_array = io.mpPartyInfoArray;
    if (p_array != nullptr) {
        u32 num = p_array->length();
        u32 pl_num = sAIPawnSys::getInstance()->getPawnPrmF32("SUP_PL_NUM", 0.0f);
        u32 on_pl_num = 0;
        for (u32 i = 0; i < num; i++) {
            uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
            if (p_chara == nullptr) {
                continue;
            }
            cpOcdCtrl* p_ocd_ctrl = p_chara->getOcdCtrlPtr();
            if (p_ocd_ctrl == nullptr) {
                continue;
            }
            if (p_ocd_ctrl->isOcdActive(0x2001) || p_ocd_ctrl->isOcdActive(0x2002) || p_ocd_ctrl->isOcdActive(0x2003) || p_ocd_ctrl->isOcdActive(0x2004) || p_ocd_ctrl->isOcdActive(0x2005)) {
                continue;
            }
            on_pl_num++;
            if (on_pl_num >= pl_num) {
                break;
            }
        }
        if (pl_num > on_pl_num) {
            return false;
        }
    }
    return true;
}

bool cPrioThkCmd::isEnableActInterSupportPartyNoElmC(cPrioThkIO& io, uCharacter& owner, cPawnAIAction* pPwAct) const {
    extern bool isAIPawnStateCheckElmCover(uCharacter&);
    cAITargetInfoArray* p_array = io.mpPartyInfoArray;
    if (p_array != nullptr) {
        u32 num = p_array->length();
        u32 pl_num = 0;
        u32 on_pl_num = static_cast<u32>(sAIPawnSys::getInstance()->getPawnPrmF32("SUP_PL_NUM", 0.0f));
        for (u32 i = 0; i < num; i++) {
            uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
            if (p_chara == nullptr) {
                continue;
            }
            if (isAIPawnStateCheckElmCover(*p_chara)) {
                continue;
            }
            pl_num++;
            if (pl_num >= on_pl_num) {
                break;
            }
        }
        if (on_pl_num > pl_num) {
            return false;
        }
    }
    return true;
}

bool cPrioThkCmd::isEnableActInterSupportSameElemWithOrder(cPrioThkIO& io, uCharacter& owner, cPawnAIAction* pPwAct) const {
    cAIPawnOrderParam* p_order = sAIPawnSys::getInstance()->getPawnOrderFormId(io.mActiveOrderId);
    if (p_order == nullptr) {
        return true;
    }
    if (!p_order->mOrderAttrActGroup.check(6) && !p_order->mOrderAttrActGroup.check(7) && !p_order->mOrderAttrActGroup.check(8) && !p_order->mOrderAttrActGroup.check(9) && !p_order->mOrderAttrActGroup.check(10)) {
        return true;
    }
    if (!p_order->isOrderFlag(512)) {
        return true;
    }
    cAIPawnActionGroupFlag group_flag = pPwAct->mGroup;
    if (!pPwAct->mGroup.check(36)) {
        cpOcdCtrl* p_ocd_ctrl = owner.getOcdCtrlPtr();
        if (p_ocd_ctrl != nullptr) {
            if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_ENCHANT_FIRE)) {
                group_flag.set(6);
            }
            if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_ENCHANT_ICE)) {
                group_flag.set(7);
            }
            if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_ENCHANT_THUNDER)) {
                group_flag.set(8);
            }
            if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_ENCHANT_HOLY)) {
                group_flag.set(9);
            }
            if (p_ocd_ctrl->isOcdActive(nObjCondition::OCD_ENCHANT_DARK)) {
                group_flag.set(10);
            }
        }
    }
    return group_flag.checkOr(p_order->mOrderAttrActGroup);
}

void cPrioThkCmd::getProperTargetTarget(cPrioThkIO& io, uCharacter& owner, MtTypedArray<uCharacter>& dst, bool(*checkFunc)(uCharacter&)) {
    uCharacter* p_master = io.mpMasterCharacter;
    if (p_master && !checkFunc(*p_master)) {
        dst.add(p_master);
    }
    MtTypedArray<uCharacter> target;
    searchPartyOtherPlayer(io, owner, target);
    u32 target_num = target.length();
    if (target_num) {
        nDDOUtility::arraySuffle(target, 0, -1);
        for (u32 i = 0; i < target_num; i++) {
            uCharacter* p_ch = target[i];
            if (!checkFunc(*p_ch)) {
                dst.add(p_ch);
            }
        }
    }
    searchPartyPawn(io, owner, target);
    target.add(&owner);
    target_num = target.length();
    if (target_num) {
        nDDOUtility::arraySuffle(target, 0, -1);
        for (u32 i = 0; i < target_num; i++) {
            uCharacter* p_ch = target[i];
            if (!checkFunc(*p_ch)) {
                dst.add(p_ch);
            }
        }
    }
}

void cPrioThkCmd::searchPartyOtherPlayer(cPrioThkIO& io, uCharacter& owner, MtTypedArray<uCharacter>& dst) {
    cAITargetInfoArray* p_array = io.mpPartyInfoArray;
    if (p_array != nullptr) {
        dst.erase();
        dst.reserve(8);
        uDDOModel* p_master = io.mpMasterCharacter;
        u32 party_num = p_array->length();
        for (u32 i = 0; i < party_num; i++) {
            uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
            if (p_chara != nullptr && p_chara->isPlayer() && p_chara != p_master) {
                dst.add(p_chara);
            }
        }
    }
}

void cPrioThkCmd::searchPartyPawn(cPrioThkIO& io, uCharacter& owner, MtTypedArray<uCharacter>& dst) {
    cAITargetInfoArray * p_array = io.mpPartyInfoArray;
    if (p_array == nullptr) {
        return;
    }
    dst.erase();
    dst.reserve(8);
    u32 party_num = p_array->length();
    for (u32 i = 0; i < party_num; i++) {
        uCharacter * p_chara = static_cast<uCharacter*>(p_array->getHitUnit<uCharacter>(i));
        if (p_chara != nullptr) {
            if (p_chara->mIsPawn && p_chara != &owner) {
                dst.add(p_chara);
            }
        }
    }
}

MtObject* cPrioThkCode::MyDTI::newInstance() const {
    return new (16u) cPrioThkCode;
}

cPrioThkCode::~cPrioThkCode() {
}

u32 cPrioThkCode::check(cPrioThkIO& io, uDDOModel& owner) {
    u32 num = mCommands.size();
    u32 b2_0;
    if (num == 0) {
        b2_0 = 0;
    } else {
        io.clearResultCode();
        for (unsigned int i0_11 = 0;;) {
            MtObject* t0 = mCommands.getBuffer()[static_cast<int>(i0_11)];
            if (t0 != nullptr) {
                cPrioThkCmd* p_code = static_cast<cPrioThkCmd*>(t0);
                t0->getDTI();
                u32 code_ret = static_cast<cPrioThkCmd*>(t0)->check(io, owner, *this);
                if (code_ret != 1) {
                    b2_0 = code_ret;
                    break;
                }
            }
            if ((i0_11 + 1u) < num) {
                i0_11 += 1u;
            } else {
                b2_0 = 1;
                break;
            }
        }
    }
    return b2_0;
}

void cPrioThkIO::clearResultCode() {
    mResultType = 0;
    if (mResultTarget.mAutoDelete) {
        u32 v3_0;
        if (mResultTarget.mLength != 0) {
            u32 v0_0 = mResultTarget.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mResultTarget.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mResultTarget.mpArray[i0_3];
                    v1_0 = mResultTarget.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = v1_0;
        } else {
            v3_0 = 0;
        }
        memset(static_cast<void*>(mResultTarget.mpArray), 0, static_cast<size_t>(v3_0) * 8);
    }
    mResultTarget.mLength = 0;
    mResultTargetRealPos.x = MtVector3::Zero.x;
    mResultTargetRealPos.y = MtVector3::Zero.y;
    mResultTargetRealPos.z = MtVector3::Zero.z;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 380) = 0x42C8000000000000;
    mResultOrderAction = false;
    mResultActEndOrderClear = false;
    mResultActBreakDisableTime = 0.0f;
    mResultActInterID = 0;
    mResultTargetFrame = 0.0f;
    if (mResultFailedTarget.mAutoDelete) {
        u32 v8_0;
        if (mResultFailedTarget.mLength != 0) {
            u32 v5_0 = mResultFailedTarget.mLength;
            unsigned int i5_3 = 0;
            u32 v6_0;
            for (;;) {
                if (mResultFailedTarget.mpArray[i5_3] == nullptr) {
                    v6_0 = v5_0;
                } else {
                    delete mResultFailedTarget.mpArray[i5_3];
                    v6_0 = mResultFailedTarget.mLength;
                }
                if ((i5_3 + 1u) < v6_0) {
                    v5_0 = v6_0;
                    i5_3 += 1u;
                } else {
                    break;
                }
            }
            v8_0 = v6_0;
        } else {
            v8_0 = 0;
        }
        memset(static_cast<void*>(mResultFailedTarget.mpArray), 0, static_cast<size_t>(v8_0) * 8);
    }
    mResultFailedTarget.mLength = 0;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 456) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 448) = 0;
    mResultReqFlag = 0;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 444) = 0;
}

u32 cPrioThkCode::convID(MT_CTSTR name) {
    return MtCRC::getCRC(name, 0xFFFFFFFFu);
}

MtObject* rPriorityThink::MyDTI::newInstance() const {
    return new (16u) rPriorityThink;
}

bool rPriorityThink::loadData(MtDataReader& in, cPrioThkCode* pData) {
    nDDOIO::readMtArrayEx(in, pData->mCommands);
    pData->mPrio = in.readS32();
    pData->mID = in.readU32();
    cAIPawnOrderFlag* held0 = &pData->mDisableOrder;
    u32 t0 = in.readU32();
    cAIPawnOrderTypeFlag* held1 = &pData->mDisableTypeFlag;
    in.read(static_cast<void*>(held0), t0 * 4u);
    u32 t1 = in.readU32();
    in.read(static_cast<void*>(held1), t1 * 4u);
    nDDOIO::readData(in, pData->mCodeFlag);
    return true;
}

bool rPriorityThink::loadCore(MtDataReader& r) {
    u32 magic_act = r.readU32();
    return rTbl2<cPrioThkCode>::loadCore(r);
}

MtObject* cPrioThkCmdAddBase::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddBase;
}

u32 cPrioThkCmdAddBase::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return 1;
}

void cPrioThkCmdAddBase::addResultAllEnemy(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cAITargetInfoArray* p_array = io.mpEnemyInfoArray;
    if (p_array == nullptr) {
        return;
    }
    u32 num = p_array->length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        cGeneralPoint* p_gp = p_chara->getGeneralPointFast();
        if (p_gp == nullptr) {
            continue;
        }
        io.mResultTarget.add(p_gp);
    }
}

void cPrioThkCmdAddBase::load(MtDataReader& r) {
    nDDOIO::readData(r, mFilter);
}

MtObject* cPrioThkCmdAddHiPrioEnemy::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddHiPrioEnemy;
}

u32 cPrioThkCmdAddHiPrioEnemy::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cAITargetInfoArray* p_array = io.mpEnemyInfoArray;
    if (p_array == nullptr) {
        return 0;
    }
    u32 num = p_array->length();
    uDDOModel* p_ret = nullptr;
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        if (mRemoveFlgs == 1) {
            if (p_chara->isEnemy()) {
                uEnemy* p_enemy = static_cast<uEnemy*>(p_chara);
                if (p_enemy->isErosionEnemy() || p_enemy->isErosionSuperEnemy()) {
                    continue;
                }
            }
        } else if (mRemoveFlgs == 2) {
            if (p_chara->isEnemy()) {
                uEnemy* p_enemy = static_cast<uEnemy*>(p_chara);
                if (!p_enemy->isErosionSuperEnemy()) {
                    continue;
                }
                cpAIPawnEmChecker* p_em_chk = p_chara->mpAIPawnEmChecker;
                if (!p_em_chk->isEnableSearchCore()) {
                    continue;
                }
            } else if (p_chara->isHumanEnemy()) {
                continue;
            }
        }
        p_ret = p_chara;
        break;
    }
    if (p_ret != nullptr) {
        cGeneralPoint* p_gp = p_ret->getGeneralPointFast();
        if (p_gp != nullptr) {
            io.mResultTarget.add(p_gp);
        }
    } else {
        if (mRemoveFlgs == 1 || mRemoveFlgs == 2) {
            return 0;
        }
    }
    return 1;
}

void cPrioThkCmdAddHiPrioEnemy::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mRemoveFlgs = t6;
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mRemoveFlgs = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mRemoveFlgs = t6;
    }
}

MtObject* cPrioThkCmdAddEnemy::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddEnemy;
}

u32 cPrioThkCmdAddEnemy::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cAITargetInfoArray* p_array = io.mpEnemyInfoArray;
    if (p_array == nullptr) {
        return 1;
    }
    u32 num = p_array->length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        cGeneralPoint* p_gp = p_chara->getGeneralPointFast();
        if (p_gp == nullptr) {
            continue;
        }
        if (!checkAIPawnHpRate(*p_chara, mHpRateMin, mHpRateMax)) {
            continue;
        }
        if (mLenXZMin > FLT_EPSILON) {
            if (nDDOMath::isInSideXZ(owner.getWorldPos(), p_chara->getWorldPos(), mLenXZMin + p_gp->mRadius, -1.0f)) {
                continue;
            }
        }
        if (mLenXZMax > FLT_EPSILON) {
            if (!nDDOMath::isInSideXZ(owner.getWorldPos(), p_chara->getWorldPos(), mLenXZMax + p_gp->mRadius, -1.0f)) {
                continue;
            }
        }
        io.mResultTarget.add(p_gp);
    }
    if (mAddSortType == 4) {
        io.mResultTarget.sort(addSortFuncHpMax, 0);
    } else if (mAddSortType == 3) {
        io.mResultTarget.sort(addSortFuncHpMin, 0);
    }
    return 1;
}

void cPrioThkCmdAddEnemy::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            f32 t6 = r.readF32();
            mHpRateMin = t6;
            f32 t7 = r.readF32();
            mHpRateMax = t7;
            f32 t8 = r.readF32();
            mLenXZMin = t8;
            f32 t9 = r.readF32();
            mLenXZMax = t9;
            u32 t10 = r.readU32();
            mAddSortType = t10;
        } else {
            mFilter = false;
            f32 t6 = r.readF32();
            mHpRateMin = t6;
            f32 t7 = r.readF32();
            mHpRateMax = t7;
            f32 t8 = r.readF32();
            mLenXZMin = t8;
            f32 t9 = r.readF32();
            mLenXZMax = t9;
            u32 t10 = r.readU32();
            mAddSortType = t10;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        f32 t6 = r.readF32();
        mHpRateMin = t6;
        f32 t7 = r.readF32();
        mHpRateMax = t7;
        f32 t8 = r.readF32();
        mLenXZMin = t8;
        f32 t9 = r.readF32();
        mLenXZMax = t9;
        u32 t10 = r.readU32();
        mAddSortType = t10;
    }
}

MtObject* cPrioThkCmdAddEnemyRange::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddEnemyRange;
}

u32 cPrioThkCmdAddEnemyRange::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cAITargetInfoArray* p_array = io.mpEnemyInfoArray;
    if (p_array == nullptr) {
        return 0;
    }
    u32 num = p_array->length();
    uDDOModel* p_ret = nullptr;
    cGeneralPoint* p_ret_gp = nullptr;
    f32 ret_val = 0.0f;
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        cGeneralPoint* p_gp = p_chara->getGeneralPointFast();
        if (p_gp == nullptr) {
            continue;
        }
        f32 eva = nDDOMath::getLengthXZ(owner.getWorldPos(), p_chara->getWorldPos()) - p_gp->mRadius;
        if (p_ret == nullptr || mIsFar != (ret_val >= eva)) {
            ret_val = eva;
            p_ret_gp = p_gp;
            p_ret = p_chara;
        }
    }
    if (p_ret != nullptr) {
        io.mResultTarget.add(p_ret_gp);
    }
    return 1;
}

void cPrioThkCmdAddEnemyRange::load(MtDataReader& r) {
    this->cPrioThkCmdAddBase::load(r);
    nDDOIO::readData(r, mIsFar);
}

MtObject* cPrioThkCmdAddEnemyHp::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddEnemyHp;
}

u32 cPrioThkCmdAddEnemyHp::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cAITargetInfoArray* p_array = io.mpEnemyInfoArray;
    if (p_array == nullptr) {
        return 0;
    }
    u32 num = p_array->length();
    uDDOModel* p_ret = nullptr;
    f32 ret_val = 0.0f;
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        f32 eva = p_chara->getHpRoot();
        if (p_ret != nullptr) {
            if (mIsMax == (ret_val > eva)) {
                continue;
            }
        }
        ret_val = eva;
        p_ret = p_chara;
    }
    if (p_ret != nullptr) {
        cGeneralPoint* p_gp = p_ret->getGeneralPointFast();
        if (p_gp != nullptr) {
            io.mResultTarget.add(p_gp);
        }
    }
    return 1;
}

void cPrioThkCmdAddEnemyHp::load(MtDataReader& r) {
    this->cPrioThkCmdAddBase::load(r);
    nDDOIO::readData(r, mIsMax);
}

MtObject* cPrioThkCmdAddEnemyClimb::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddEnemyClimb;
}

u32 cPrioThkCmdAddEnemyClimb::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnActionHang(uCharacter&);
    if (!owner.isHuman()) {
        return 0;
    }
    uHuman* p_hm = static_cast<uHuman*>(&owner);
    if (!isAIPawnActionHang(*p_hm)) {
        return 0;
    }
    uHuman::cEnemyClimbInfo* p_climb_info = p_hm->getEnemyClimbInfo();
    uDDOModel* p_ret = p_climb_info->mpModel;
    if (p_ret == nullptr) {
        return 0;
    }
    cGeneralPoint* p_gp = p_ret->getGeneralPointFast();
    if (p_gp != nullptr) {
        io.mResultTarget.add(p_gp);
    }
    return 1;
}

MtObject* cPrioThkCmdAddParty::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddParty;
}

u32 cPrioThkCmdAddParty::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool addSortFuncHpMin(const cGeneralPoint*, const cGeneralPoint*, u32);
    extern bool addSortFuncHpMax(const cGeneralPoint*, const cGeneralPoint*, u32);
    extern bool addSortFuncHpMstPlPw(const cGeneralPoint*, const cGeneralPoint*, u32);
    extern bool addSortFuncRescueErosion(const cGeneralPoint*, const cGeneralPoint*, u32);
    cAITargetInfoArray* p_array = io.mpPartyInfoArray;
    if (p_array == nullptr) {
        return 1;
    }
    u32 num = p_array->length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
        checkSub(io, owner, code, p_chara);
    }
    checkSub(io, owner, code, io.mpNpc);
    switch (mAddSortType) {
    case 3:
        io.mResultTarget.sort(addSortFuncHpMin, 0);
        break;
    case 4:
        io.mResultTarget.sort(addSortFuncHpMax, 0);
        break;
    case 5:
        io.mResultTarget.sort(addSortFuncHpMstPlPw, owner.getUnitParam());
        break;
    case 6:
        io.mResultTarget.sort(addSortFuncRescueErosion, owner.getUnitParam());
        break;
    }
    return 1;
}

void cPrioThkCmdAddParty::checkSub(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code, uCharacter* pChar) {
    if (!isTargetParty(pChar, io, owner)) {
        return;
    }
    f32 range = mTargetRange;
    if (range > FLT_EPSILON) {
        if (!nDDOMath::isInSide(owner.getWorldPos(), pChar->getWorldPos(), range, -1.0f)) {
            return;
        }
    }
    if (!checkEx(pChar, io, owner, code)) {
        return;
    }
    cGeneralPoint* p_gp = pChar->getGeneralPointFast();
    if (!p_gp) {
        return;
    }
    io.mResultTarget.add(p_gp);
}

u32 cPrioThkCmdAddParty::checkEx(uCharacter* pChar, cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return 1;
}

void cPrioThkCmdAddParty::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mTargetPartyFlag = t6;
        f32 t8 = r.readF32();
        mTargetRange = t8;
        u32 t9 = r.readU32();
        mAddSortType = t9;
    }
}

MtObject* cPrioThkCmdAddPartyHp::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddPartyHp;
}

u32 cPrioThkCmdAddPartyHp::checkEx(uCharacter* pChar, cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if ((mTargetDistanceMin > 0.0f) && nDDOMath::isInSide(pChar->getWorldPos(), owner.getWorldPos(), mTargetDistanceMin, -1.0f)) {
        return 0;
    }
    if ((mTargetDistanceY > 0.0f) && (__builtin_fabsf(pChar->mWmat.m[3].y - owner.mWmat.m[3].y) > mTargetDistanceY)) {
        return 0;
    }
    bool t0 = mWhiteNoZero;
    bool t1 = checkAIPawnHpRate(*pChar, mHpRateMin, mHpRateMax);
    if (t0) {
        if (t1) {
            return getAIPawnWhiteHpRate(*pChar) > 0.0f;
        }
    } else {
        if (t1) {
            return checkAIPawnWhiteHpRate(*pChar, mWhiteHpRateMin, mWhiteHpRateMax);
        }
    }
    return 0;
}

void cPrioThkCmdAddPartyHp::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            f32 t11 = r.readF32();
            mHpRateMin = t11;
            f32 t12 = r.readF32();
            mHpRateMax = t12;
            f32 t13 = r.readF32();
            mWhiteHpRateMin = t13;
            f32 t14 = r.readF32();
            mWhiteHpRateMax = t14;
            u32 t15 = r.mSeekPt;
            u32 t16 = r.mBufsiz;
            if (t15 >= t16) {
                if (r.refill()) {
                    u32 t18 = r.mSeekPt;
                    u8* t19 = r.mBuffer;
                    u8 t20 = t19[r.mSeekPt];
                    r.mSeekPt = t18 + 1u;
                    mWhiteNoZero = t20 != 0;
                    f32 t21 = r.readF32();
                    mTargetDistanceMin = t21;
                    f32 t23 = r.readF32();
                    mTargetDistanceY = t23;
                } else {
                    mWhiteNoZero = false;
                    f32 t21 = r.readF32();
                    mTargetDistanceMin = t21;
                    f32 t23 = r.readF32();
                    mTargetDistanceY = t23;
                }
            } else {
                u8* t19 = r.mBuffer;
                u8 t20 = t19[r.mSeekPt];
                r.mSeekPt = t15 + 1u;
                mWhiteNoZero = t20 != 0;
                f32 t21 = r.readF32();
                mTargetDistanceMin = t21;
                f32 t23 = r.readF32();
                mTargetDistanceY = t23;
            }
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            f32 t11 = r.readF32();
            mHpRateMin = t11;
            f32 t12 = r.readF32();
            mHpRateMax = t12;
            f32 t13 = r.readF32();
            mWhiteHpRateMin = t13;
            f32 t14 = r.readF32();
            mWhiteHpRateMax = t14;
            u32 t15 = r.mSeekPt;
            u32 t16 = r.mBufsiz;
            if (t15 >= t16) {
                if (r.refill()) {
                    u32 t18 = r.mSeekPt;
                    u8* t19 = r.mBuffer;
                    u8 t20 = t19[r.mSeekPt];
                    r.mSeekPt = t18 + 1u;
                    mWhiteNoZero = t20 != 0;
                    f32 t21 = r.readF32();
                    mTargetDistanceMin = t21;
                    f32 t23 = r.readF32();
                    mTargetDistanceY = t23;
                } else {
                    mWhiteNoZero = false;
                    f32 t21 = r.readF32();
                    mTargetDistanceMin = t21;
                    f32 t23 = r.readF32();
                    mTargetDistanceY = t23;
                }
            } else {
                u8* t19 = r.mBuffer;
                u8 t20 = t19[r.mSeekPt];
                r.mSeekPt = t15 + 1u;
                mWhiteNoZero = t20 != 0;
                f32 t21 = r.readF32();
                mTargetDistanceMin = t21;
                f32 t23 = r.readF32();
                mTargetDistanceY = t23;
            }
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mTargetPartyFlag = t6;
        f32 t8 = r.readF32();
        mTargetRange = t8;
        u32 t9 = r.readU32();
        mAddSortType = t9;
        f32 t11 = r.readF32();
        mHpRateMin = t11;
        f32 t12 = r.readF32();
        mHpRateMax = t12;
        f32 t13 = r.readF32();
        mWhiteHpRateMin = t13;
        f32 t14 = r.readF32();
        mWhiteHpRateMax = t14;
        u32 t15 = r.mSeekPt;
        u32 t16 = r.mBufsiz;
        if (t15 >= t16) {
            if (r.refill()) {
                u32 t18 = r.mSeekPt;
                u8* t19 = r.mBuffer;
                u8 t20 = t19[r.mSeekPt];
                r.mSeekPt = t18 + 1u;
                mWhiteNoZero = t20 != 0;
                f32 t21 = r.readF32();
                mTargetDistanceMin = t21;
                f32 t23 = r.readF32();
                mTargetDistanceY = t23;
            } else {
                mWhiteNoZero = false;
                f32 t21 = r.readF32();
                mTargetDistanceMin = t21;
                f32 t23 = r.readF32();
                mTargetDistanceY = t23;
            }
        } else {
            u8* t19 = r.mBuffer;
            u8 t20 = t19[r.mSeekPt];
            r.mSeekPt = t15 + 1u;
            mWhiteNoZero = t20 != 0;
            f32 t21 = r.readF32();
            mTargetDistanceMin = t21;
            f32 t23 = r.readF32();
            mTargetDistanceY = t23;
        }
    }
}

MtObject* cPrioThkCmdAddPartyHpForShift::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddPartyHpForShift;
}

u32 cPrioThkCmdAddPartyHpForShift::checkEx(uCharacter* pChar, cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (!owner.isCharacter()) {
        return 0;
    }
    uCharacter* pChara = static_cast<uCharacter*>(&owner);
    if (!checkAIPawnStaminaRate(*pChara, mStaminaRateMin, mStaminaRateMax)) {
        if (mTargetDistanceMin > 0.0f) {
            if (nDDOMath::isInSide(pChar->getWorldPos(), owner.getWorldPos(), mTargetDistanceMin, -1.0f)) {
                return 0;
            }
        }
    }
    if (mTargetDistanceY > 0.0f) {
        if (fabsf(pChar->mWmat.m[3].y - owner.mWmat.m[3].y) > mTargetDistanceY) {
            return 0;
        }
    }
    if (mWhiteNoZero) {
        return checkAIPawnHpRate(*pChar, mHpRateMin, mHpRateMax) && getAIPawnWhiteHpRate(*pChar) > 0.0f;
    }
    return checkAIPawnHpRate(*pChar, mHpRateMin, mHpRateMax) && checkAIPawnWhiteHpRate(*pChar, mWhiteHpRateMin, mWhiteHpRateMax);
}

void cPrioThkCmdAddPartyHpForShift::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            f32 t11 = r.readF32();
            mHpRateMin = t11;
            f32 t12 = r.readF32();
            mHpRateMax = t12;
            f32 t13 = r.readF32();
            mWhiteHpRateMin = t13;
            f32 t14 = r.readF32();
            mWhiteHpRateMax = t14;
            u32 t15 = r.mSeekPt;
            u32 t16 = r.mBufsiz;
            if (t15 >= t16) {
                if (r.refill()) {
                    u32 t18 = r.mSeekPt;
                    u8* t19 = r.mBuffer;
                    u8 t20 = t19[r.mSeekPt];
                    r.mSeekPt = t18 + 1u;
                    mWhiteNoZero = t20 != 0;
                    f32 t21 = r.readF32();
                    mTargetDistanceMin = t21;
                    f32 t22 = r.readF32();
                    mTargetDistanceY = t22;
                    f32 t23 = r.readF32();
                    mStaminaRateMin = t23;
                    f32 t25 = r.readF32();
                    mStaminaRateMax = t25;
                } else {
                    mWhiteNoZero = false;
                    f32 t21 = r.readF32();
                    mTargetDistanceMin = t21;
                    f32 t22 = r.readF32();
                    mTargetDistanceY = t22;
                    f32 t23 = r.readF32();
                    mStaminaRateMin = t23;
                    f32 t25 = r.readF32();
                    mStaminaRateMax = t25;
                }
            } else {
                u8* t19 = r.mBuffer;
                u8 t20 = t19[r.mSeekPt];
                r.mSeekPt = t15 + 1u;
                mWhiteNoZero = t20 != 0;
                f32 t21 = r.readF32();
                mTargetDistanceMin = t21;
                f32 t22 = r.readF32();
                mTargetDistanceY = t22;
                f32 t23 = r.readF32();
                mStaminaRateMin = t23;
                f32 t25 = r.readF32();
                mStaminaRateMax = t25;
            }
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            f32 t11 = r.readF32();
            mHpRateMin = t11;
            f32 t12 = r.readF32();
            mHpRateMax = t12;
            f32 t13 = r.readF32();
            mWhiteHpRateMin = t13;
            f32 t14 = r.readF32();
            mWhiteHpRateMax = t14;
            u32 t15 = r.mSeekPt;
            u32 t16 = r.mBufsiz;
            if (t15 >= t16) {
                if (r.refill()) {
                    u32 t18 = r.mSeekPt;
                    u8* t19 = r.mBuffer;
                    u8 t20 = t19[r.mSeekPt];
                    r.mSeekPt = t18 + 1u;
                    mWhiteNoZero = t20 != 0;
                    f32 t21 = r.readF32();
                    mTargetDistanceMin = t21;
                    f32 t22 = r.readF32();
                    mTargetDistanceY = t22;
                    f32 t23 = r.readF32();
                    mStaminaRateMin = t23;
                    f32 t25 = r.readF32();
                    mStaminaRateMax = t25;
                } else {
                    mWhiteNoZero = false;
                    f32 t21 = r.readF32();
                    mTargetDistanceMin = t21;
                    f32 t22 = r.readF32();
                    mTargetDistanceY = t22;
                    f32 t23 = r.readF32();
                    mStaminaRateMin = t23;
                    f32 t25 = r.readF32();
                    mStaminaRateMax = t25;
                }
            } else {
                u8* t19 = r.mBuffer;
                u8 t20 = t19[r.mSeekPt];
                r.mSeekPt = t15 + 1u;
                mWhiteNoZero = t20 != 0;
                f32 t21 = r.readF32();
                mTargetDistanceMin = t21;
                f32 t22 = r.readF32();
                mTargetDistanceY = t22;
                f32 t23 = r.readF32();
                mStaminaRateMin = t23;
                f32 t25 = r.readF32();
                mStaminaRateMax = t25;
            }
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mTargetPartyFlag = t6;
        f32 t8 = r.readF32();
        mTargetRange = t8;
        u32 t9 = r.readU32();
        mAddSortType = t9;
        f32 t11 = r.readF32();
        mHpRateMin = t11;
        f32 t12 = r.readF32();
        mHpRateMax = t12;
        f32 t13 = r.readF32();
        mWhiteHpRateMin = t13;
        f32 t14 = r.readF32();
        mWhiteHpRateMax = t14;
        u32 t15 = r.mSeekPt;
        u32 t16 = r.mBufsiz;
        if (t15 >= t16) {
            if (r.refill()) {
                u32 t18 = r.mSeekPt;
                u8* t19 = r.mBuffer;
                u8 t20 = t19[r.mSeekPt];
                r.mSeekPt = t18 + 1u;
                mWhiteNoZero = t20 != 0;
                f32 t21 = r.readF32();
                mTargetDistanceMin = t21;
                f32 t22 = r.readF32();
                mTargetDistanceY = t22;
                f32 t23 = r.readF32();
                mStaminaRateMin = t23;
                f32 t25 = r.readF32();
                mStaminaRateMax = t25;
            } else {
                mWhiteNoZero = false;
                f32 t21 = r.readF32();
                mTargetDistanceMin = t21;
                f32 t22 = r.readF32();
                mTargetDistanceY = t22;
                f32 t23 = r.readF32();
                mStaminaRateMin = t23;
                f32 t25 = r.readF32();
                mStaminaRateMax = t25;
            }
        } else {
            u8* t19 = r.mBuffer;
            u8 t20 = t19[r.mSeekPt];
            r.mSeekPt = t15 + 1u;
            mWhiteNoZero = t20 != 0;
            f32 t21 = r.readF32();
            mTargetDistanceMin = t21;
            f32 t22 = r.readF32();
            mTargetDistanceY = t22;
            f32 t23 = r.readF32();
            mStaminaRateMin = t23;
            f32 t25 = r.readF32();
            mStaminaRateMax = t25;
        }
    }
}

MtObject* cPrioThkCmdAddPartyStamina::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddPartyStamina;
}

u32 cPrioThkCmdAddPartyStamina::checkEx(uCharacter* pChar, cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (pChar != nullptr) {
        if ((pChar->mTouchType == nDDOModel::TOUCH_STAMINA_RESCUE) && mIgnoreTired) {
            return 0;
        }
        return checkAIPawnStaminaRate(*pChar, mStaminaRateMin, mStaminaRateMax);
    } else {
        return 0;
    }
}

void cPrioThkCmdAddPartyStamina::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            f32 t11 = r.readF32();
            mStaminaRateMin = t11;
            f32 t12 = r.readF32();
            mStaminaRateMax = t12;
            u32 t13 = r.mSeekPt;
            u32 t14 = r.mBufsiz;
            if (t13 >= t14) {
                if (r.refill()) {
                    u32 t16 = r.mSeekPt;
                    u8* t17 = r.mBuffer;
                    u8 t18 = t17[r.mSeekPt];
                    r.mSeekPt = t16 + 1u;
                    mIgnoreTired = t18 != 0;
                } else {
                    mIgnoreTired = false;
                }
            } else {
                u8* t17 = r.mBuffer;
                u8 t18 = t17[r.mSeekPt];
                r.mSeekPt = t13 + 1u;
                mIgnoreTired = t18 != 0;
            }
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            f32 t11 = r.readF32();
            mStaminaRateMin = t11;
            f32 t12 = r.readF32();
            mStaminaRateMax = t12;
            u32 t13 = r.mSeekPt;
            u32 t14 = r.mBufsiz;
            if (t13 >= t14) {
                if (r.refill()) {
                    u32 t16 = r.mSeekPt;
                    u8* t17 = r.mBuffer;
                    u8 t18 = t17[r.mSeekPt];
                    r.mSeekPt = t16 + 1u;
                    mIgnoreTired = t18 != 0;
                } else {
                    mIgnoreTired = false;
                }
            } else {
                u8* t17 = r.mBuffer;
                u8 t18 = t17[r.mSeekPt];
                r.mSeekPt = t13 + 1u;
                mIgnoreTired = t18 != 0;
            }
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mTargetPartyFlag = t6;
        f32 t8 = r.readF32();
        mTargetRange = t8;
        u32 t9 = r.readU32();
        mAddSortType = t9;
        f32 t11 = r.readF32();
        mStaminaRateMin = t11;
        f32 t12 = r.readF32();
        mStaminaRateMax = t12;
        u32 t13 = r.mSeekPt;
        u32 t14 = r.mBufsiz;
        if (t13 >= t14) {
            if (r.refill()) {
                u32 t16 = r.mSeekPt;
                u8* t17 = r.mBuffer;
                u8 t18 = t17[r.mSeekPt];
                r.mSeekPt = t16 + 1u;
                mIgnoreTired = t18 != 0;
            } else {
                mIgnoreTired = false;
            }
        } else {
            u8* t17 = r.mBuffer;
            u8 t18 = t17[r.mSeekPt];
            r.mSeekPt = t13 + 1u;
            mIgnoreTired = t18 != 0;
        }
    }
}

MtObject* cPrioThkCmdAddPartyOcd::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddPartyOcd;
}

u32 cPrioThkCmdAddPartyOcd::checkEx(uCharacter* pChar, cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    // workaround
    bool isAIPawnStateCheckOcdOr(uCharacter&, const cAIPawnOcdArray&);
    if (isAIPawnStateCheckOcdOr(*pChar, mDisableOcd)) {
        return 0;
    }
    bool all_off = true;
    for (u32 i = 0; i < 16; ++i) {
        u32 ocd = mEnableOcd[i];
        if (ocd != 0) {
            all_off = false;
            break;
        }
    }
    if (all_off) {
        return 1;
    }
    return isAIPawnStateCheckOcdOr(*pChar, mEnableOcd);
}

void cPrioThkCmdAddPartyOcd::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            u32 t11 = r.readU32();
            mEnableOcd.elems[0] = t11;
            u32 t13 = r.readU32();
            mEnableOcd.elems[1] = t13;
            u32 t15 = r.readU32();
            mEnableOcd.elems[2] = t15;
            u32 t17 = r.readU32();
            mEnableOcd.elems[3] = t17;
            u32 t19 = r.readU32();
            mEnableOcd.elems[4] = t19;
            u32 t21 = r.readU32();
            mEnableOcd.elems[5] = t21;
            u32 t23 = r.readU32();
            mEnableOcd.elems[6] = t23;
            u32 t25 = r.readU32();
            mEnableOcd.elems[7] = t25;
            u32 t27 = r.readU32();
            mEnableOcd.elems[8] = t27;
            u32 t29 = r.readU32();
            mEnableOcd.elems[9] = t29;
            u32 t31 = r.readU32();
            mEnableOcd.elems[10] = t31;
            u32 t33 = r.readU32();
            mEnableOcd.elems[11] = t33;
            u32 t35 = r.readU32();
            mEnableOcd.elems[12] = t35;
            u32 t37 = r.readU32();
            mEnableOcd.elems[13] = t37;
            u32 t39 = r.readU32();
            mEnableOcd.elems[14] = t39;
            u32 t41 = r.readU32();
            mEnableOcd.elems[15] = t41;
            u32 t43 = r.readU32();
            mDisableOcd.elems[0] = t43;
            u32 t45 = r.readU32();
            mDisableOcd.elems[1] = t45;
            u32 t47 = r.readU32();
            mDisableOcd.elems[2] = t47;
            u32 t49 = r.readU32();
            mDisableOcd.elems[3] = t49;
            u32 t51 = r.readU32();
            mDisableOcd.elems[4] = t51;
            u32 t53 = r.readU32();
            mDisableOcd.elems[5] = t53;
            u32 t55 = r.readU32();
            mDisableOcd.elems[6] = t55;
            u32 t57 = r.readU32();
            mDisableOcd.elems[7] = t57;
            u32 t59 = r.readU32();
            mDisableOcd.elems[8] = t59;
            u32 t61 = r.readU32();
            mDisableOcd.elems[9] = t61;
            u32 t63 = r.readU32();
            mDisableOcd.elems[10] = t63;
            u32 t65 = r.readU32();
            mDisableOcd.elems[11] = t65;
            u32 t67 = r.readU32();
            mDisableOcd.elems[12] = t67;
            u32 t69 = r.readU32();
            mDisableOcd.elems[13] = t69;
            u32 t71 = r.readU32();
            mDisableOcd.elems[14] = t71;
            u32 t73 = r.readU32();
            mDisableOcd.elems[15] = t73;
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            u32 t11 = r.readU32();
            mEnableOcd.elems[0] = t11;
            u32 t13 = r.readU32();
            mEnableOcd.elems[1] = t13;
            u32 t15 = r.readU32();
            mEnableOcd.elems[2] = t15;
            u32 t17 = r.readU32();
            mEnableOcd.elems[3] = t17;
            u32 t19 = r.readU32();
            mEnableOcd.elems[4] = t19;
            u32 t21 = r.readU32();
            mEnableOcd.elems[5] = t21;
            u32 t23 = r.readU32();
            mEnableOcd.elems[6] = t23;
            u32 t25 = r.readU32();
            mEnableOcd.elems[7] = t25;
            u32 t27 = r.readU32();
            mEnableOcd.elems[8] = t27;
            u32 t29 = r.readU32();
            mEnableOcd.elems[9] = t29;
            u32 t31 = r.readU32();
            mEnableOcd.elems[10] = t31;
            u32 t33 = r.readU32();
            mEnableOcd.elems[11] = t33;
            u32 t35 = r.readU32();
            mEnableOcd.elems[12] = t35;
            u32 t37 = r.readU32();
            mEnableOcd.elems[13] = t37;
            u32 t39 = r.readU32();
            mEnableOcd.elems[14] = t39;
            u32 t41 = r.readU32();
            mEnableOcd.elems[15] = t41;
            u32 t43 = r.readU32();
            mDisableOcd.elems[0] = t43;
            u32 t45 = r.readU32();
            mDisableOcd.elems[1] = t45;
            u32 t47 = r.readU32();
            mDisableOcd.elems[2] = t47;
            u32 t49 = r.readU32();
            mDisableOcd.elems[3] = t49;
            u32 t51 = r.readU32();
            mDisableOcd.elems[4] = t51;
            u32 t53 = r.readU32();
            mDisableOcd.elems[5] = t53;
            u32 t55 = r.readU32();
            mDisableOcd.elems[6] = t55;
            u32 t57 = r.readU32();
            mDisableOcd.elems[7] = t57;
            u32 t59 = r.readU32();
            mDisableOcd.elems[8] = t59;
            u32 t61 = r.readU32();
            mDisableOcd.elems[9] = t61;
            u32 t63 = r.readU32();
            mDisableOcd.elems[10] = t63;
            u32 t65 = r.readU32();
            mDisableOcd.elems[11] = t65;
            u32 t67 = r.readU32();
            mDisableOcd.elems[12] = t67;
            u32 t69 = r.readU32();
            mDisableOcd.elems[13] = t69;
            u32 t71 = r.readU32();
            mDisableOcd.elems[14] = t71;
            u32 t73 = r.readU32();
            mDisableOcd.elems[15] = t73;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mTargetPartyFlag = t6;
        f32 t8 = r.readF32();
        mTargetRange = t8;
        u32 t9 = r.readU32();
        mAddSortType = t9;
        u32 t11 = r.readU32();
        mEnableOcd.elems[0] = t11;
        u32 t13 = r.readU32();
        mEnableOcd.elems[1] = t13;
        u32 t15 = r.readU32();
        mEnableOcd.elems[2] = t15;
        u32 t17 = r.readU32();
        mEnableOcd.elems[3] = t17;
        u32 t19 = r.readU32();
        mEnableOcd.elems[4] = t19;
        u32 t21 = r.readU32();
        mEnableOcd.elems[5] = t21;
        u32 t23 = r.readU32();
        mEnableOcd.elems[6] = t23;
        u32 t25 = r.readU32();
        mEnableOcd.elems[7] = t25;
        u32 t27 = r.readU32();
        mEnableOcd.elems[8] = t27;
        u32 t29 = r.readU32();
        mEnableOcd.elems[9] = t29;
        u32 t31 = r.readU32();
        mEnableOcd.elems[10] = t31;
        u32 t33 = r.readU32();
        mEnableOcd.elems[11] = t33;
        u32 t35 = r.readU32();
        mEnableOcd.elems[12] = t35;
        u32 t37 = r.readU32();
        mEnableOcd.elems[13] = t37;
        u32 t39 = r.readU32();
        mEnableOcd.elems[14] = t39;
        u32 t41 = r.readU32();
        mEnableOcd.elems[15] = t41;
        u32 t43 = r.readU32();
        mDisableOcd.elems[0] = t43;
        u32 t45 = r.readU32();
        mDisableOcd.elems[1] = t45;
        u32 t47 = r.readU32();
        mDisableOcd.elems[2] = t47;
        u32 t49 = r.readU32();
        mDisableOcd.elems[3] = t49;
        u32 t51 = r.readU32();
        mDisableOcd.elems[4] = t51;
        u32 t53 = r.readU32();
        mDisableOcd.elems[5] = t53;
        u32 t55 = r.readU32();
        mDisableOcd.elems[6] = t55;
        u32 t57 = r.readU32();
        mDisableOcd.elems[7] = t57;
        u32 t59 = r.readU32();
        mDisableOcd.elems[8] = t59;
        u32 t61 = r.readU32();
        mDisableOcd.elems[9] = t61;
        u32 t63 = r.readU32();
        mDisableOcd.elems[10] = t63;
        u32 t65 = r.readU32();
        mDisableOcd.elems[11] = t65;
        u32 t67 = r.readU32();
        mDisableOcd.elems[12] = t67;
        u32 t69 = r.readU32();
        mDisableOcd.elems[13] = t69;
        u32 t71 = r.readU32();
        mDisableOcd.elems[14] = t71;
        u32 t73 = r.readU32();
        mDisableOcd.elems[15] = t73;
    }
}

MtObject* cPrioThkCmdAddPartyStatus::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddPartyStatus;
}

u32 cPrioThkCmdAddPartyStatus::checkEx(uCharacter* pChar, cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return isEnablePrioThkStatusFlag(mPrioThkStatusFlag, *pChar);
}

void cPrioThkCmdAddPartyStatus::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            u32 t11 = r.readU32();
            unsigned long t13 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&r) + 0);
            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t13) + 120);
            r.read(static_cast<void*>(&mPrioThkStatusFlag), t11 * 4u);
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            u32 t11 = r.readU32();
            unsigned long t13 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&r) + 0);
            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t13) + 120);
            r.read(static_cast<void*>(&mPrioThkStatusFlag), t11 * 4u);
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mTargetPartyFlag = t6;
        f32 t8 = r.readF32();
        mTargetRange = t8;
        u32 t9 = r.readU32();
        mAddSortType = t9;
        u32 t11 = r.readU32();
        unsigned long t13 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&r) + 0);
        unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t13) + 120);
        r.read(static_cast<void*>(&mPrioThkStatusFlag), t11 * 4u);
    }
}

MtObject* cPrioThkCmdAddPartyAction::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddPartyAction;
}

u32 cPrioThkCmdAddPartyAction::checkEx(uCharacter* pChar, cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    s32 t0 = mDoActNoJob;
    if ((t0 != 255) && (t0 != static_cast<int>(cContextInterface::getJob(pChar->mContextInterface.mpContextInstance)))) {
        return 0;
    }
    u32 do_act_no = mDoActNo;
    u32 act_no = getAIOwnerActionNo(*pChar);
    return do_act_no == act_no;
}

void cPrioThkCmdAddPartyAction::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            u32 t11 = r.readU32();
            mDoActNo = t11;
            s32 t13 = r.readS32();
            mDoActNoJob = t13;
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mTargetPartyFlag = t6;
            f32 t8 = r.readF32();
            mTargetRange = t8;
            u32 t9 = r.readU32();
            mAddSortType = t9;
            u32 t11 = r.readU32();
            mDoActNo = t11;
            s32 t13 = r.readS32();
            mDoActNoJob = t13;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mTargetPartyFlag = t6;
        f32 t8 = r.readF32();
        mTargetRange = t8;
        u32 t9 = r.readU32();
        mAddSortType = t9;
        u32 t11 = r.readU32();
        mDoActNo = t11;
        s32 t13 = r.readS32();
        mDoActNoJob = t13;
    }
}

MtObject* cPrioThkCmdAddEvaluation::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddEvaluation;
}

u32 cPrioThkCmdAddEvaluation::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (!mFilter) {
        addResultAllEnemy(io, owner, code);
    }
    for (s32 i = io.mResultTarget.length(); i > 0; i--) {
        cGeneralPoint* p_gp = io.mResultTarget[i - 1];
        uCharacter* p_chara = getGeneralPointOwnerCharacter(p_gp);
        if (p_chara == nullptr || !isEvaTarget(io, owner, code, p_chara)) {
            io.mResultTarget.erase(i - 1);
        }
    }
    return 1;
}

void cPrioThkCmdAddEvaluation::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mTargetType = t6;
            f32 t8 = r.readF32();
            mEveValueMin = t8;
            f32 t10 = r.readF32();
            mEveValueMax = t10;
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mTargetType = t6;
            f32 t8 = r.readF32();
            mEveValueMin = t8;
            f32 t10 = r.readF32();
            mEveValueMax = t10;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mTargetType = t6;
        f32 t8 = r.readF32();
        mEveValueMin = t8;
        f32 t10 = r.readF32();
        mEveValueMax = t10;
    }
}

MtObject* cPrioThkCmdAddAnimalCoop::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddAnimalCoop;
}

u32 cPrioThkCmdAddAnimalCoop::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (!io.mPrioThkOtherFlag.check(2)) {
        return 1;
    }
    cAITargetInfoArray* p_array = io.mpAnimalInfoArray;
    if (p_array == nullptr) {
        return 1;
    }
    uDDOModel* p_master = io.mpMasterCharacter;
    if (p_master == nullptr) {
        return 1;
    }
    f32 target_range = sAIPawnSys::getInstance()->getPawnPrmF32("ANIMAL_COOP_R", 500.0f);
    u32 num = p_array->length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        if (!nDDOMath::isInSide(p_master->getWorldPos(), p_chara->getWorldPos(), target_range, -1.0f)) {
            continue;
        }
        cGeneralPoint* p_gp = p_chara->getGeneralPointFast();
        if (p_gp == nullptr) {
            continue;
        }
        io.mResultTarget.add(p_gp);
    }
    return 1;
}

MtObject* cPrioThkCmdAddAnimalProtect::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddAnimalProtect;
}

u32 cPrioThkCmdAddAnimalProtect::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    // workaround
    extern bool isAIPawnAnimalEnemy(uDDOModel& target, uDDOModel& master, uDDOModel& owner);
    cAITargetInfoArray* p_array = io.mpAnimalInfoArray;
    if (p_array == nullptr) {
        return 1;
    }
    uDDOModel* p_master = io.mpMasterCharacter;
    if (p_master == nullptr) {
        return 1;
    }
    u32 num = p_array->length();
    for (u32 i = 0; i < num; i++) {
        uEnemy* p_em = p_array->getHitUnit<uEnemy>(i);
        if (p_em == nullptr) {
            continue;
        }
        if (!isAIPawnAnimalEnemy(*p_em, *p_master, owner)) {
            continue;
        }
        cGeneralPoint* p_gp = p_em->getGeneralPointFast();
        if (p_gp == nullptr) {
            continue;
        }
        io.mResultTarget.add(p_gp);
    }
    return 1;
}

MtObject* cPrioThkCmdAddCoreNearTarget::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddCoreNearTarget;
}

u32 cPrioThkCmdAddCoreNearTarget::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (!mFilter) {
        addResultAllEnemy(io, owner, code);
    }
    MtTypedArray<uShlBase> shl_list;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB08_CS11_CONST, &shl_list, nullptr);
    u32 num = shl_list.length();
    for (u32 shl_idx = 0; shl_idx < num; shl_idx++) {
        uShlBase* p_shl = shl_list[shl_idx];
        if (p_shl == nullptr) {
            continue;
        }
        const nShlStick::cStickObjectCtrl& stick_obj_ctrl = p_shl->getStickObjCtrl();
        const uDDOModel* p_stick_obj = stick_obj_ctrl.getStickModel();
        if (p_stick_obj == nullptr) {
            continue;
        }
        for (s32 tgt_idx = io.mResultTarget.length(); tgt_idx > 0; tgt_idx--) {
            cGeneralPoint* p_gp_core = io.mResultTarget[tgt_idx - 1];
            uEnemy* p_em = getGeneralPointOwnerEnemy(p_gp_core);
            if (p_em == nullptr || p_em != p_stick_obj) {
                continue;
            }
            cpCorePointCtrl* p_cp_ctrl = p_em->mpCorePointCtrl;
            if (p_cp_ctrl == nullptr) {
                continue;
            }
            bool ret = false;
            u32 num = p_cp_ctrl->getActiveCorePointArrayNum();
            for (u32 i = 0; i < num; i++) {
                const cCorePointInfo* p_info = p_cp_ctrl->getActiveCorePointFromIndex(i);
                if (p_info != nullptr) {
                    MtVector3 core_pos = p_cp_ctrl->getActiveCorePointPos(p_info);
                    if (nDDOMath::isInSide(p_shl->getWorldPos(), core_pos, 100.0f, -1.0f)) {
                        ret = true;
                        break;
                    }
                }
            }
            if (ret) {
                io.mResultTarget.erase(tgt_idx - 1);
            }
        }
    }
    return 1;
}

void cPrioThkCmdAddCoreNearTarget::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
            u32 t6 = r.readU32();
            mTargetType = t6;
        } else {
            mFilter = false;
            u32 t6 = r.readU32();
            mTargetType = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
        u32 t6 = r.readU32();
        mTargetType = t6;
    }
}

MtObject* cPrioThkCmdAddErosionRequest::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddErosionRequest;
}

u32 cPrioThkCmdAddErosionRequest::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cAITargetInfoArray* p_array = io.mpPartyInfoArray;
    if (p_array == nullptr) {
        return 1;
    }
    cGeneralPoint* p_gp = nullptr;
    uHuman* tpHu = nullptr;
    u32 num = p_array->length();
    for (u32 i = 0; i < num; i++) {
        uCharacter* p_chara = p_array->getHitUnit<uCharacter>(i);
        if (p_chara == nullptr) {
            continue;
        }
        if (!p_chara->isHuman()) {
            continue;
        }
        if (p_chara->getUnitParam() == owner.getUnitParam()) {
            continue;
        }
        if (p_chara->isDead()) {
            continue;
        }
        uHuman* pHu = static_cast<uHuman*>(p_chara);
        if (tpHu == nullptr) {
            tpHu = pHu;
            continue;
        }
        if (pHu->getJobRole() > tpHu->getJobRole()) {
            tpHu = pHu;
            continue;
        }
        if (pHu->getJobRole() == tpHu->getJobRole()) {
            if (nDDOMath::getLength(pHu->getWorldPos(), owner.getWorldPos()) < nDDOMath::getLength(tpHu->getWorldPos(), owner.getWorldPos())) {
                tpHu = pHu;
            }
        }
    }
    if (tpHu != nullptr) {
        p_gp = tpHu->getGeneralPointFast();
        if (p_gp != nullptr) {
            io.mResultTarget.add(p_gp);
        }
    }
    return 1;
}

void cPrioThkCmdAddErosionRequest::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
        } else {
            mFilter = false;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
    }
}

MtObject* cPrioThkCmdAddBreakTarget::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdAddBreakTarget;
}

u32 cPrioThkCmdAddBreakTarget::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cGeneralPointIterator iter;
    iter.categoryFlag().set(3);
    MtVector3 owner_pos = owner.getWorldPos();
    for (iter.toBegin(); !iter.isEnd(); iter.toNext()) {
        cGeneralPoint* p_gp = iter.getGeneralPoint();
        if (p_gp == nullptr) {
            continue;
        }
        if (!nDDOMath::isInSideXZ(p_gp->mPos, owner_pos, 1500.0f + p_gp->mRadius, -1.0f)) {
            continue;
        }
        uDDOModel* p_mod = p_gp->getDDOModelOwner();
        if (p_mod == nullptr || !p_mod->isOmModel()) {
            continue;
        }
        uOmModel* p_om = static_cast<uOmModel*>(p_mod);
        if (p_om->getOmCtrl() == nullptr) {
            continue;
        }
        if (static_cast<u32>(p_om->getOmCtrl()->mOmID - 522232) <= 4) {
            io.mResultTarget.add(p_gp);
            return true;
        }
    }
    return false;
}

void cPrioThkCmdAddBreakTarget::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFilter = t5 != 0;
        } else {
            mFilter = false;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFilter = t5 != 0;
    }
}

MtObject* cPrioThkCmdFilTargetStatus::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdFilTargetStatus;
}

u32 cPrioThkCmdFilTargetStatus::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    for (s32 i = io.mResultTarget.length(); i > 0; i--) {
        cGeneralPoint* p_gp = io.mResultTarget[i - 1];
        uCharacter* p_chara = getGeneralPointOwnerCharacter(p_gp);
        if (p_chara != nullptr) {
            bool ret = isEnablePrioThkStatusFlag(mPrioThkStatusFlag, *p_chara);
            if (ret) {
                continue;
            }
        }
        io.mResultTarget.erase(i - 1);
    }
    return 1;
}

void cPrioThkCmdFilTargetStatus::load(MtDataReader& r) {
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(&mPrioThkStatusFlag), t0 * 4u);
}

MtObject* cPrioThkCmdIsBase::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsBase;
}

u32 cPrioThkCmdIsBase::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return mIs;
}

void cPrioThkCmdIsBase::load(MtDataReader& r) {
    nDDOIO::readData(r, mIs);
}

MtObject* cPrioThkCmdIsDamage::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsDamage;
}

u32 cPrioThkCmdIsDamage::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnDamageAction(uDDOModel& owner);
    if (isAIPawnDamageAction(owner) == isRet()) {
        return 1;
    }
    return 0;
}

MtObject* cPrioThkCmdIsBattle::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsBattle;
}

u32 cPrioThkCmdIsBattle::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return static_cast<u32>((static_cast<unsigned long>(io.mThinkBattleStatus == 1) ^ static_cast<unsigned long>(isRet())) ^ 1ul);
}

MtObject* cPrioThkCmdIsEnableArea::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsEnableArea;
}

u32 cPrioThkCmdIsEnableArea::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = io.mResultFollowAreaEnable.isEnableArea(owner, io.mResultFollowOfsPos, io.mResultFollowAngle);
    if (io.mThinkBattleStatus != 1) {
        if (owner.isObjStatus(32)) {
            ret = false;
        }
    }
    return mIs == ret;
}

MtObject* cPrioThkCmdIsStandOffTime::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsStandOffTime;
}

u32 cPrioThkCmdIsStandOffTime::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return static_cast<u32>(static_cast<unsigned long>(mIs) ^ static_cast<unsigned long>(0.0f >= io.mStandOffTime));
}

MtObject* cPrioThkCmdIsNotice::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsNotice;
}

u32 cPrioThkCmdIsNotice::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cAIGrid* p_grid = io.mpGridNotice;
    if (p_grid == nullptr) {
        if (isRet()) {
            return 0;
        }
        return 1;
    }
    const s32* p_val = p_grid->getGridValue(owner.getWorldPos());
    if (p_val == nullptr) {
        if (isRet()) {
            return 0;
        }
        return 1;
    }
    s32 notice_flag = *p_val & mNoticeFlag;
    notice_flag &= ~io.mDisableNotice;
    if (notice_flag != 0) {
        if (isRet()) {
            return 1;
        }
        return 0;
    }
    if (isRet()) {
        return 0;
    }
    return 1;
}

void cPrioThkCmdIsNotice::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            u32 t6 = r.readU32();
            mNoticeFlag = t6;
        } else {
            mIs = false;
            u32 t6 = r.readU32();
            mNoticeFlag = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        u32 t6 = r.readU32();
        mNoticeFlag = t6;
    }
}

MtObject* cPrioThkCmdIsDanger::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsDanger;
}

u32 cPrioThkCmdIsDanger::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cAIGrid* p_grid = io.mpGridDanger;
    if (p_grid) {
        bool ret = isDangerGridCheck(io, owner, code, p_grid);
        return ret != isRet();
    }
    return !isRet();
}

bool cPrioThkCmdIsDanger::isDangerGridCheck(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code, cAIGrid* pGrid) {
    f32 r = mRange;
    MtVector3 min_pos = owner.getWorldPos();
    min_pos.x -= r;
    min_pos.z -= r;
    MtPoint min_xz;
    pGrid->getGridPos(&min_xz, min_pos);
    MtVector3 max_pos = owner.getWorldPos();
    max_pos.x += r;
    max_pos.z += r;
    MtPoint max_xz;
    pGrid->getGridPos(&max_xz, max_pos);
    for (s32 z = min_xz.y; z <= max_xz.y; z++) {
        for (s32 x = min_xz.x; x <= max_xz.x; x++) {
            const s32* p_val = pGrid->getGridValue(x, z);
            if (p_val != nullptr && *p_val != 0) {
                return true;
            }
        }
    }
    return false;
}

void cPrioThkCmdIsDanger::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            f32 t7 = r.readF32();
            mRange = t7;
        } else {
            mIs = false;
            f32 t7 = r.readF32();
            mRange = t7;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        f32 t7 = r.readF32();
        mRange = t7;
    }
}

MtObject* cPrioThkCmdIsAction::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsAction;
}

u32 cPrioThkCmdIsAction::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    u32 act_no = getAIOwnerActionNo(owner);
    if (act_no != 0xFFFFFFFFu) {
        return static_cast<u32>((static_cast<unsigned long>(isRet()) ^ static_cast<unsigned long>(mActNo == act_no)) ^ 1ul);
    } else {
        return !isRet();
    }
}

void cPrioThkCmdIsAction::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            u32 t6 = r.readU32();
            mActNo = t6;
        } else {
            mIs = false;
            u32 t6 = r.readU32();
            mActNo = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        u32 t6 = r.readU32();
        mActNo = t6;
    }
}

MtObject* cPrioThkCmdIsStatus::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsStatus;
}

u32 cPrioThkCmdIsStatus::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = false;
    uDDOModel* p_target = &owner;
    if (mCheckTargetMaster) {
        p_target = io.mpMasterCharacter;
    }
    if (p_target == nullptr) {
        return !isRet();
    }
    ret = isEnablePrioThkStatusFlag(mPrioThkStatusFlag, *p_target);
    return ret == isRet();
}

void cPrioThkCmdIsStatus::load(MtDataReader& r) {
    nDDOIO::readData(r, mIs);
    nDDOIO::readData(r, mPrioThkStatusFlag);
    nDDOIO::readData(r, mCheckTargetMaster);
}

MtObject* cPrioThkCmdIsAutoSituation::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsAutoSituation;
}

u32 cPrioThkCmdIsAutoSituation::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = io.mAIPawnTalkSituationFlag.check(mAutoSituation);
    if (isRet() == ret) {
        return 1;
    }
    return 0;
}

void cPrioThkCmdIsAutoSituation::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            u32 t6 = r.readU32();
            mAutoSituation = t6;
        } else {
            mIs = false;
            u32 t6 = r.readU32();
            mAutoSituation = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        u32 t6 = r.readU32();
        mAutoSituation = t6;
    }
}

MtObject* cPrioThkCmdIsOrder::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsOrder;
}

u32 cPrioThkCmdIsOrder::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnOrder(const cAIPawnOrderGroupArray& orderId, const cAIPawnOrderFlag& flag);
    bool ret = isAIPawnOrder(io.mAIPawnOaderID, mOrderFlag);
    if (ret == isRet()) {
        return 1;
    }
    return 0;
}

void cPrioThkCmdIsOrder::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            u32 t6 = r.readU32();
            unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&r) + 0);
            unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t8) + 120);
            r.read(static_cast<void*>(&mOrderFlag), t6 * 4u);
        } else {
            mIs = false;
            u32 t6 = r.readU32();
            unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&r) + 0);
            unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t8) + 120);
            r.read(static_cast<void*>(&mOrderFlag), t6 * 4u);
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        u32 t6 = r.readU32();
        unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&r) + 0);
        unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t8) + 120);
        r.read(static_cast<void*>(&mOrderFlag), t6 * 4u);
    }
}

MtObject* cPrioThkCmdIsEvaluation::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsEvaluation;
}

u32 cPrioThkCmdIsEvaluation::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern f32 getTargetEvaPoint(uDDOModel*, uCharacter*, u32);
    extern uDDOModel* getTargetEvaUnit(uCharacter*);
    bool ret = false;
    u32 tgt_num = io.mResultTarget.length();
    for (u32 tgt_idx = 0; tgt_idx < tgt_num; tgt_idx++) {
        cGeneralPoint* p_target = io.mResultTarget[tgt_idx];
        uDDOModel* p_model = getGeneralPointOwner(p_target);
        if (p_model == nullptr) {
            continue;
        }
        if (!p_model->isEnemy()) {
            continue;
        }
        uCharacter* p_chr = static_cast<uCharacter*>(p_model);
        cEvaluationName::cEvaluation* p_eva = p_chr->getEvaluation();
        if (p_eva == nullptr) {
            continue;
        }
        f32 em_pook = getTargetEvaPoint(&owner, p_chr, 5);
        cEvaluationName::cEvaluation::EVALUATION_RESULT data = p_eva->getCategoryData(5);
        if (data.mEvalutionCategory != 5) {
            continue;
        }
        f32 eva_max = data.mEvalutionCategoryMax;
        f32 sub = eva_max - em_pook;
        if (sub < 1.1920929e-7f) {
            continue;
        }
        uDDOModel* p_chr_target = getTargetEvaUnit(p_chr);
        if (p_chr_target == nullptr) {
            continue;
        }
        if (mTargetType == TARGET_TYPE_OTHER) {
            if (p_chr_target != &owner) {
                ret = true;
                break;
            }
        } else if (mTargetType == TARGET_TYPE_MINE) {
            if (p_chr_target == &owner) {
                ret = true;
                break;
            }
        }
    }
    return mIs == ret;
}

void cPrioThkCmdIsEvaluation::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            u32 t6 = r.readU32();
            mTargetType = t6;
        } else {
            mIs = false;
            u32 t6 = r.readU32();
            mTargetType = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        u32 t6 = r.readU32();
        mTargetType = t6;
    }
}

MtObject* cPrioThkCmdIsHp::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsHp;
}

u32 cPrioThkCmdIsHp::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool checkAIPawnHpRate(uCharacter& target, f32 minVal, f32 maxVal);
    bool ret = false;
    if (owner.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&owner);
        ret = checkAIPawnHpRate(*p_char, mHpMin, mHpMax);
    }
    if (isRet() == ret) {
        return 1;
    }
    return 0;
}

void cPrioThkCmdIsHp::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            f32 t6 = r.readF32();
            mHpMin = t6;
            f32 t8 = r.readF32();
            mHpMax = t8;
        } else {
            mIs = false;
            f32 t6 = r.readF32();
            mHpMin = t6;
            f32 t8 = r.readF32();
            mHpMax = t8;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        f32 t6 = r.readF32();
        mHpMin = t6;
        f32 t8 = r.readF32();
        mHpMax = t8;
    }
}

MtObject* cPrioThkCmdIsStamina::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsStamina;
}

u32 cPrioThkCmdIsStamina::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool checkAIPawnStaminaRate(uCharacter& target, f32 minVal, f32 maxVal);
    bool ret = false;
    if (owner.isCharacter()) {
        uCharacter* p_char = static_cast<uCharacter*>(&owner);
        ret = checkAIPawnStaminaRate(*p_char, mStaminaMin, mStaminaMax);
    }
    if (isRet() == ret) {
        return 1;
    }
    return 0;
}

void cPrioThkCmdIsStamina::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            f32 t6 = r.readF32();
            mStaminaMin = t6;
            f32 t8 = r.readF32();
            mStaminaMax = t8;
        } else {
            mIs = false;
            f32 t6 = r.readF32();
            mStaminaMin = t6;
            f32 t8 = r.readF32();
            mStaminaMax = t8;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        f32 t6 = r.readF32();
        mStaminaMin = t6;
        f32 t8 = r.readF32();
        mStaminaMax = t8;
    }
}

MtObject* cPrioThkCmdIsStageNo::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsStageNo;
}

u32 cPrioThkCmdIsStageNo::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    aStage* p_stage = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentStage();
    if (p_stage != nullptr) {
        return static_cast<u32>((static_cast<unsigned long>(mStageNo == p_stage->mTrueStageNo) ^ static_cast<unsigned long>(isRet())) ^ 1ul);
    } else {
        return !isRet();
    }
}

void cPrioThkCmdIsStageNo::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            s32 t6 = r.readS32();
            mStageNo = t6;
        } else {
            mIs = false;
            s32 t6 = r.readS32();
            mStageNo = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        s32 t6 = r.readS32();
        mStageNo = t6;
    }
}

MtObject* cPrioThkCmdIsStageType::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsStageType;
}

u32 cPrioThkCmdIsStageType::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    aStage* p_stage = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentStage();
    if (p_stage != nullptr) {
        switch (p_stage->mStageType - 1u) {
            case 0:
            {
                return static_cast<u32>((static_cast<unsigned long>(mIs) ^ static_cast<unsigned long>((mStageTypeFlag >> 1) & 1u)) ^ 1ul);
            }
            case 1:
            {
                return static_cast<u32>((static_cast<unsigned long>(mIs) ^ static_cast<unsigned long>((mStageTypeFlag >> 2) & 1u)) ^ 1ul);
            }
            case 2:
            {
                return static_cast<u32>((static_cast<unsigned long>(mIs) ^ static_cast<unsigned long>((mStageTypeFlag >> 3) & 1u)) ^ 1ul);
            }
            case 3:
            {
                return static_cast<u32>((static_cast<unsigned long>(mIs) ^ static_cast<unsigned long>((mStageTypeFlag >> 4) & 1u)) ^ 1ul);
            }
            default:
            {
                return !mIs;
            }
        }
    } else {
        return !mIs;
    }
}

void cPrioThkCmdIsStageType::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            u32 t6 = r.readU32();
            mStageTypeFlag = t6;
        } else {
            mIs = false;
            u32 t6 = r.readU32();
            mStageTypeFlag = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        u32 t6 = r.readU32();
        mStageTypeFlag = t6;
    }
}

MtObject* cPrioThkCmdIsTarget::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsTarget;
}

u32 cPrioThkCmdIsTarget::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return static_cast<u32>((static_cast<unsigned long>(io.mResultTarget.mLength != 0) ^ static_cast<unsigned long>(isRet())) ^ 1ul);
}

MtObject* cPrioThkCmdIsLanternOn::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsLanternOn;
}

u32 cPrioThkCmdIsLanternOn::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = false;
    if (isLanternOn(io, owner, code)) {
        ret = false;
    } else if (isLanternEquip(io, owner, code)) {
        if (isLanternOnMaster(io, owner, code)) {
            if (!isOcdWepTimer(io, owner, code) && !isOcdOilAndSpreadTimer(io, owner, code)) {
                ret = true;
            }
            if (isOcdAlmostOilOwner(io, owner, code)) {
                ret = false;
            }
        }
    }
    if (ret == isRet()) {
        return true;
    }
    return false;
}

MtObject* cPrioThkCmdIsLanternOff::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsLanternOff;
}

__attribute__((weak)) u32 cPrioThkCmdIsLanternOff::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    DDON_STUB("cPrioThkCmdIsLanternOff::check")
    return {};
}

MtObject* cPrioThkCmdIsReload::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsReload;
}

u32 cPrioThkCmdIsReload::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (owner.mIsHuman) {
        uHuman* p_hm = static_cast<uHuman*>(&owner);
        if (p_hm->mpJob03 != nullptr) {
            if (p_hm->mpJob03->isActive()) {
                if (mUnderNum < static_cast<int>(p_hm->mpJob03->getArrowNum())) {
                    if ((static_cast<float>(static_cast<int>(p_hm->mpJob03->getArrowNum())) / static_cast<float>(static_cast<int>(p_hm->mpJob03->mArrowNumMax_Gi))) > mUnderRate) {
                        return 0;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

void cPrioThkCmdIsReload::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            s32 t6 = r.readS32();
            mUnderNum = t6;
            f32 t9 = r.readF32();
            mUnderRate = t9;
        } else {
            mIs = false;
            s32 t6 = r.readS32();
            mUnderNum = t6;
            f32 t9 = r.readF32();
            mUnderRate = t9;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        s32 t6 = r.readS32();
        mUnderNum = t6;
        f32 t9 = r.readF32();
        mUnderRate = t9;
    }
}

MtObject* cPrioThkCmdIsMasterDead::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsMasterDead;
}

u32 cPrioThkCmdIsMasterDead::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnSituationMasterDead(uCharacter& master);
    bool ret = false;
    uHuman* p_hm = static_cast<uHuman*>(io.mpMasterCharacter);
    if (p_hm != nullptr) {
        ret = isAIPawnSituationMasterDead(*p_hm);
    }
    if (isRet() == ret) {
        return 1;
    }
    return 0;
}

MtObject* cPrioThkCmdIsStatusCounter::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsStatusCounter;
}

u32 cPrioThkCmdIsStatusCounter::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = io.mAIPawnStateCounter[this->mStateID] >= this->mStateTime;
    return this->isRet() == ret;
}

void cPrioThkCmdIsStatusCounter::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            s32 t6 = r.readS32();
            mStateID = t6;
            f32 t9 = r.readF32();
            mStateTime = t9;
        } else {
            mIs = false;
            s32 t6 = r.readS32();
            mStateID = t6;
            f32 t9 = r.readF32();
            mStateTime = t9;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        s32 t6 = r.readS32();
        mStateID = t6;
        f32 t9 = r.readF32();
        mStateTime = t9;
    }
}

MtObject* cPrioThkCmdIsStatusEx::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsStatusEx;
}

u32 cPrioThkCmdIsStatusEx::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool isAICircleSaintShiftUse(cAITargetInfoArray* pParty, cAITargetInfoArray* pEnemy);
    bool isDoActReceiveErosionRescue(cAITargetInfoArray* pParty, uDDOModel& owner, u32 level);
    bool ret = false;
    switch (mCheckID) {
    case 1:
        ret = isAICircleSaintShiftUse(io.mpPartyInfoArray, io.mpEnemyInfoArray);
        break;
    case 2:
        if (io.mReceiveErosionRescueCoolDownTimer <= 0.0f) {
            if (owner.getOcdCtrlPtr() != nullptr && owner.getOcdCtrlPtr()->isOcdActive(0x101b)) {
                ret = isDoActReceiveErosionRescue(io.mpPartyInfoArray, owner, 1);
            }
        }
    case 3:
        if (io.mReceiveErosionRescueCoolDownTimer <= 0.0f) {
            if (owner.getOcdCtrlPtr() != nullptr && owner.getOcdCtrlPtr()->isOcdActive(0x101c)) {
                ret = isDoActReceiveErosionRescue(io.mpPartyInfoArray, owner, 2);
            }
        }
    case 4:
        if (io.mReceiveErosionRescueCoolDownTimer <= 0.0f) {
            if (owner.getOcdCtrlPtr() != nullptr && owner.getOcdCtrlPtr()->isOcdActive(0x101d)) {
                ret = isDoActReceiveErosionRescue(io.mpPartyInfoArray, owner, 3);
            }
        }
        break;
    case 5:
        if (io.mReceiveErosionRescueCoolDownTimer <= 0.0f) {
            if ((owner.getOcdCtrlPtr() != nullptr && owner.getOcdCtrlPtr()->isOcdActive(0x101d)) ||
                (owner.getOcdCtrlPtr() != nullptr && owner.getOcdCtrlPtr()->isOcdActive(0x101c)) ||
                (owner.getOcdCtrlPtr() != nullptr && owner.getOcdCtrlPtr()->isOcdActive(0x101b))) {
                ret = isDoActReceiveErosionRescue(io.mpPartyInfoArray, owner, 4);
            }
        }
        break;
    }
    if (mIs == ret) {
        return 1;
    }
    return 0;
}

void cPrioThkCmdIsStatusEx::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            s32 t6 = r.readS32();
            mCheckID = t6;
        } else {
            mIs = false;
            s32 t6 = r.readS32();
            mCheckID = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        s32 t6 = r.readS32();
        mCheckID = t6;
    }
}

MtObject* cPrioThkCmdIsPartyJob::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsPartyJob;
}

u32 cPrioThkCmdIsPartyJob::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = false;
    if (io.mpPartyInfoArray != nullptr) {
        u32 num = io.mpPartyInfoArray->length();
        for (u32 i = 0; i < num; i++) {
            uCharacter* p_chara = io.mpPartyInfoArray->getHitUnit<uCharacter>(i);
            if (p_chara == nullptr) {
                continue;
            }
            cContextInterface& context = p_chara->getContextInterface();
            switch (context.getJob()) {
            case nHuman::JOB_ID_04:
            case nHuman::JOB_ID_08:
                ret = true;
                break;
            case nHuman::JOB_ID_10:
                if (p_chara->isHuman()) {
                    uHuman* pHm = static_cast<uHuman*>(p_chara);
                    if (pHm->mpJob10 != nullptr && pHm->mpJob10->getBoostMode() == cpJob10::BOOST_MODE_SUPPORT) {
                        ret = true;
                    }
                }
                break;
            }
        }
    }
    return mIs == ret;
}

void cPrioThkCmdIsPartyJob::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
        } else {
            mIs = false;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
    }
}

MtObject* cPrioThkCmdIsShl::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsShl;
}

u32 cPrioThkCmdIsShl::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool searchAIPawnPartyShl(MtTypedArray<uShlBase>&, u32, cAITargetInfoArray*);
    extern bool searchAIPawnTargetShl(MtTypedArray<uShlBase>&, u32, u32);
    if (io.mResultFollowType != 0) {
        return 0;
    }
    MtTypedArray<uShlBase> shl_array;
    bool ret;
    switch (mChkType) {
    case 1:
        ret = searchAIPawnPartyShl(shl_array, mShlId, io.mpPartyInfoArray);
        break;
    case 2:
        ret = searchAIPawnPartyShl(shl_array, mShlId, io.mpEnemyInfoArray);
        break;
    case 3:
        ret = searchAIPawnTargetShl(shl_array, mShlId, owner.getUnitParam());
        break;
    default:
        sShlManager::getInstance()->searchShlFromShlId(static_cast<nShlBase::SHL_ID>(mShlId), &shl_array, nullptr);
        ret = shl_array.length() == 0;
        break;
    }
    return ret == mIs;
}

void cPrioThkCmdIsShl::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            u32 t6 = r.readU32();
            mShlId = t6;
            f32 t8 = r.readF32();
            mLength = t8;
            u32 t9 = r.readU32();
            mChkType = t9;
        } else {
            mIs = false;
            u32 t6 = r.readU32();
            mShlId = t6;
            f32 t8 = r.readF32();
            mLength = t8;
            u32 t9 = r.readU32();
            mChkType = t9;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        u32 t6 = r.readU32();
        mShlId = t6;
        f32 t8 = r.readF32();
        mLength = t8;
        u32 t9 = r.readU32();
        mChkType = t9;
    }
}

MtObject* cPrioThkCmdIsBattleAct::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsBattleAct;
}

u32 cPrioThkCmdIsBattleAct::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    u32 t0 = io.mResultNowThinkID;
    if (t0 != MtCRC::getCRC("BTL_COM", 0xFFFFFFFFu)) {
        u32 t1 = io.mResultNowThinkID;
        if (t1 == MtCRC::getCRC("BTL_SUPPORT", 0xFFFFFFFFu)) {
            return !mIs;
        } else {
            return mIs;
        }
    } else {
        return !mIs;
    }
}

MtObject* cPrioThkCmdIsFollowEnable::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsFollowEnable;
}

u32 cPrioThkCmdIsFollowEnable::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return mIs;
}

MtObject* cPrioThkCmdIsOtherFlag::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsOtherFlag;
}

u32 cPrioThkCmdIsOtherFlag::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return (static_cast<u32>(*reinterpret_cast<const unsigned char*>(&mIs) != 0) ^
            static_cast<u32>((reinterpret_cast<const u32*>(&io)[0x144 / sizeof(u32)] &
                              reinterpret_cast<const u32&>(mCheckPrioThkOtherFlag)) != 0)) ^ 1U;
}

void cPrioThkCmdIsOtherFlag::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            u32 t6 = r.readU32();
            unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&r) + 0);
            unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t8) + 120);
            r.read(static_cast<void*>(&mCheckPrioThkOtherFlag), t6 * 4u);
        } else {
            mIs = false;
            u32 t6 = r.readU32();
            unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&r) + 0);
            unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t8) + 120);
            r.read(static_cast<void*>(&mCheckPrioThkOtherFlag), t6 * 4u);
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        u32 t6 = r.readU32();
        unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&r) + 0);
        unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t8) + 120);
        r.read(static_cast<void*>(&mCheckPrioThkOtherFlag), t6 * 4u);
    }
}

MtObject* cPrioThkCmdIsCanSetEmotion::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsCanSetEmotion;
}

u32 cPrioThkCmdIsCanSetEmotion::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (owner.mIsHuman) {
        return static_cast<u32>((static_cast<unsigned long>(static_cast<uHuman*>(&owner)->isCanSetEmotion()) ^ static_cast<unsigned long>(isRet())) ^ 1ul);
    } else {
        return !isRet();
    }
}

MtObject* cPrioThkCmdIsGuardBit::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsGuardBit;
}

u32 cPrioThkCmdIsGuardBit::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = false;
    if (owner.isHuman()) {
        cpJob04* p_job04 = static_cast<uHuman&>(owner).mpJob04;
        if (p_job04 != nullptr && p_job04->isActive()) {
            u32 guardbits_num = p_job04->getGuardBitNum();
            if (guardbits_num == 0) {
                return 0;
            }
            ret = guardbits_num >= mCheckGuardBitNum;
        }
    }
    if (isRet() == ret) {
        return 1;
    }
    return 0;
}

void cPrioThkCmdIsGuardBit::load(MtDataReader& r) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mIs = t5 != 0;
            u32 t6 = r.readU32();
            mCheckGuardBitNum = t6;
        } else {
            mIs = false;
            u32 t6 = r.readU32();
            mCheckGuardBitNum = t6;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mIs = t5 != 0;
        u32 t6 = r.readU32();
        mCheckGuardBitNum = t6;
    }
}

MtObject* cPrioThkCmdIsTalkWithPl::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsTalkWithPl;
}

u32 cPrioThkCmdIsTalkWithPl::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = sTalkManager::getInstance()->isPawnTalk(&owner);
    return ret == isRet();
}

MtObject* cPrioThkCmdIsBakuensen::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsBakuensen;
}

__attribute__((weak)) u32 cPrioThkCmdIsBakuensen::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    DDON_STUB("cPrioThkCmdIsBakuensen::check")
    return {};
}

MtObject* cPrioThkCmdIsImpactForce::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsImpactForce;
}

__attribute__((weak)) u32 cPrioThkCmdIsImpactForce::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    DDON_STUB("cPrioThkCmdIsImpactForce::check")
    return {};
}

MtObject* cPrioThkCmdIsReleaseAlchemy::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsReleaseAlchemy;
}

u32 cPrioThkCmdIsReleaseAlchemy::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = false;
    if (owner.isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(&owner);
        if (pHuman->getJob() == nHuman::JOB_ID_09) {
            cpJob09* pJob09 = pHuman->mpJob09;
            if (pJob09 != nullptr && pJob09->isActive()) {
                ret = pJob09->isAlchemyShlMaxValue();
            }
        }
    }
    return isRet() == ret;
}

MtObject* cPrioThkCmdIsCanErosionRescue::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdIsCanErosionRescue;
}

u32 cPrioThkCmdIsCanErosionRescue::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (io.mErosionRescueCoolDownTimer > 0.0f) {
        return 0;
    }
    u32 count = 0;
    if (owner.isCharacter()) {
        if (io.mResultTarget.length() == 0) {
            return 0;
        }
        u32 tgt_num = io.mResultTarget.length();
        for (u32 i = 0; i < tgt_num; i++) {
            cGeneralPoint* p_gp = io.mResultTarget[i];
            if (p_gp == nullptr) {
                continue;
            }
            if (!p_gp->isActive()) {
                continue;
            }
            uCharacter* p_target = getGeneralPointOwnerCharacter(p_gp);
            if (::isAIPawnTargetCanErosionRescue(*p_target) && owner.isHuman()) {
                uHuman* pHu = static_cast<uHuman*>(&owner);
                if (pHu->isNowErosion() && p_target->isPawn() &&
                    (::isSameBadStatus(owner, *p_target, nObjCondition::OCD_BAD_EROSION_LV1) ||
                     ::isSameBadStatus(owner, *p_target, nObjCondition::OCD_BAD_EROSION_LV2) ||
                     ::isSameBadStatus(owner, *p_target, nObjCondition::OCD_BAD_EROSION_LV3))) {
                    if (owner.getUnitParam() < p_target->getUnitParam()) {
                        count++;
                    }
                } else {
                    count++;
                }
            }
        }
        if (count == 0) {
            return 0;
        }
    }
    return 1;
}

MtObject* cPrioThkCmdRetEnemyTable::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetEnemyTable;
}

MtObject* cPrioThkCmd::cTmpResult::MyDTI::newInstance() const {
    return new (16u) cTmpResult;
}

__attribute__((weak)) u32 cPrioThkCmdRetEnemyTable::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    DDON_STUB("cPrioThkCmdRetEnemyTable::check")
    return {};
}

void cPrioThkCmdRetEnemyTable::load(MtDataReader& r) {
    nDDOIO::readData(r, mPawnActionGroup);
}

MtObject* cPrioThkCmdRetSupport::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetSupport;
}

__attribute__((weak)) u32 cPrioThkCmdRetSupport::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    DDON_STUB("cPrioThkCmdRetSupport::check")
    return {};
}

MtObject* cPrioThkCmdRetActInter::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetActInter;
}

u32 cPrioThkCmdRetActInter::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (mReqTargetType == cPrioThkIO::RESULT_TYPE_TARGET_POINT && io.mResultTarget.length() == 0) {
        return 0;
    }
    
    const u32 t2 = mActionInterfaceID;
    cPawnAIAction* p_act = cPawnAIAction::findActInterfaceFromID(io.mAIActions, t2);
    if (!p_act || !owner.isCharacter() || !p_act->isEffectiveActInter(static_cast<uCharacter&>(owner))) {
        return 0;
    }
    
    io.mResultActInterID = mActionInterfaceID;
    io.mResultTargetFrame = (mReqTargetFrameType == cPrioThkIO::DATA_ID_STANDOFFTIME ? io.mStandOffTime : mReqTargetFrame);
    io.mResultType = mReqTargetType;
    io.mResultTargetRealPos = mReqTargetRealPos;
    
    cAIPawnOrderParam* p_order = sAIPawnSys::getInstance()->getPawnOrderFormId(io.mActiveOrderId);
    if (p_order && (p_order->mOrderAttrFlag & 0x40u) && mActionInterfaceID == p_order->mOrderAttrActID) {
        io.mResultOrderAction = true;
        io.mResultActEndOrderClear = (p_order->mOrderAttrFlag & 2u) != 0;
    }
    
    const u32 t1 = *reinterpret_cast<const u32*>(&mRetActFlag);
    if (t1 & 1u) {
        io.mResultOrderAction = true;
    }
    if (t1 & 2u) {
        io.mResultActEndOrderClear = true;
    }
    return 1;
}

void cPrioThkCmdRetActInter::load(MtDataReader& r) {
    mActionInterfaceID = r.readU32();
    mReqTargetType = r.readU32();
    mReqTargetRealPos = r.readV3();
    mReqTargetFrameType = r.readU32();
    mReqTargetFrame = r.readF32();
    u32 t1 = r.readU32();
    r.read(static_cast<void*>(&mRetActFlag), t1 * 4u);
}

MtObject* cPrioThkCmdRetActInterTarget::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetActInterTarget;
}

__attribute__((weak)) u32 cPrioThkCmdRetActInterTarget::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    DDON_STUB("cPrioThkCmdRetActInterTarget::check")
    return {};
}

void cPrioThkCmdRetActInterTarget::load(MtDataReader& r) {
    mActionInterfaceID = r.readU32();
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(&mRetActFlag), t0 * 4u);
}

MtObject* cPrioThkCmdRetActGroup::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetActGroup;
}

__attribute__((weak)) u32 cPrioThkCmdRetActGroup::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    DDON_STUB("cPrioThkCmdRetActGroup::check")
    return {};
}

void cPrioThkCmdRetActGroup::load(MtDataReader& r) {
    mActionInterfaceGroup = r.readU32();
    mReqTargetType = r.readU32();
    mReqTargetRealPos = r.readV3();
    nDDOIO::readData(r, mReqTargetFrameType);
    nDDOIO::readData(r, mReqTargetFrame);
    nDDOIO::readData(r, mReqUseEmChecker);
    u32 t2 = r.readU32();
    r.read(static_cast<void*>(&mRetActFlag), t2 * 4u);
}

MtObject* cPrioThkCmdRetGoto::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetGoto;
}

u32 cPrioThkCmdRetGoto::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (nDDOMath::isInSideXZ(owner.getWorldPos(), sWorldOffset::getInstance()->getOffsetPos(mReqTargetRealPos), mReqTargetRange, -1.0f)) {
        return 0;
    }
    io.mResultActInterID = cPawnAIAction::convPawnActID("MV_POS");
    io.mResultType = mReqTargetType;
    io.mResultTargetRealPos = mReqTargetRealPos;
    io.mResultRange = mReqTargetRange;
    switch (mReqMoveType) {
    case MOVE_TYPE_WALK:
        io.mResultReqFlag |= 4;
        break;
    case MOVE_TYPE_RUN:
        io.mResultReqFlag |= 8;
        break;
    case MOVE_TYPE_DASH:
        io.mResultReqFlag |= 16;
        break;
    }
    return 1;
}

void cPrioThkCmdRetGoto::load(MtDataReader& r) {
    mReqTargetType = r.readU32();
    mReqTargetRealPos = r.readV3();
    nDDOIO::readData(r, mReqTargetRange);
    nDDOIO::readData(r, mReqMoveType);
}

MtObject* cPrioThkCmdRetRouteInfo::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetRouteInfo;
}

u32 cPrioThkCmdRetRouteInfo::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cpPathFinding* p_cmp_trace = owner.getPathFindingPtr();
    if (p_cmp_trace == nullptr) {
        return 0;
    }
    MtVector3 target_ofs_pos;
    u32 route_info_id = p_cmp_trace->getRouteInfo(&target_ofs_pos, nullptr, 50.0f);
    switch (route_info_id) {
    case 1:
        io.mResultTargetRealPos = sWorldOffset::getInstance()->getRealPos(target_ofs_pos);
        io.mResultActInterID = cPawnAIAction::convPawnActID("JUMP");
        io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POS;
        return 1;
    case 3:
        io.mResultTargetRealPos = sWorldOffset::getInstance()->getRealPos(target_ofs_pos);
        io.mResultActInterID = cPawnAIAction::convPawnActID("JUMP_DISMOUNT");
        io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POS;
        return 1;
    case 2:
        io.mResultTargetRealPos = sWorldOffset::getInstance()->getRealPos(target_ofs_pos);
        io.mResultActInterID = cPawnAIAction::convPawnActID("MV_CLIMB");
        io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POS;
        return 1;
    case 6:
        if (!isEnableStageWarp(io, owner)) {
            return 0;
        }
        io.mResultTargetRealPos = sWorldOffset::getInstance()->getRealPos(target_ofs_pos);
        io.mResultActInterID = cPawnAIAction::convPawnActID("WARP");
        io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POS;
        return 1;
    default:
        break;
    }
    return 0;
}

MtObject* cPrioThkCmdRetNoMoveJump::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetNoMoveJump;
}

u32 cPrioThkCmdRetNoMoveJump::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnJumpEnablePos(const MtVector3& ownerOfsPos, f32 angleY, f32 upLen, f32 dnLen, bool isdash);
    extern MtVector3 calcFrontPos(f32 angleY, const MtVector3& basePos, f32 len);
    f32 chk_frame = 15.0f;
    if (io.mPrioThkOtherFlag.check(3)) {
        chk_frame = 7.5f;
    }
    if (io.mNoMoveOnFrame < chk_frame) {
        return 0;
    }
    cpInput* p_input = owner.getInputPtr();
    if (p_input == nullptr) {
        return 0;
    }
    f32 angle_y = p_input->mMoveInfo.angle;
    if (!isAIPawnJumpEnablePos(owner.getWorldPos(), angle_y, 500.0f, 1400.0f, false)) {
        return 0;
    }
    MtVector3 target_pos = calcFrontPos(angle_y, owner.getWorldPos(), 200.0f);
    io.mResultTargetRealPos = sWorldOffset::getInstance()->getRealPos(target_pos);
    io.mResultActInterID = cPawnAIAction::convPawnActID("JUMP_NO_MOVE");
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POS;
    return 1;
}

MtObject* cPrioThkCmdRetOrder::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetOrder;
}

u32 cPrioThkCmdRetOrder::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    u32 group = mOrderGroup;
    if (group >= 3) {
        return 0;
    }
    u32 order_id = io.mAIPawnOaderID[group];
    if (order_id == 0) {
        return 0;
    }
    const cAIPawnOrderParam* p_prm = sAIPawnSys::getInstance()->getPawnOrderFormId(order_id);
    if (p_prm == nullptr) {
        return 0;
    }
    
    MtTypedArray<cPawnAIAction> request_action;
    findPawnAIAction(io, owner, request_action, p_prm);
    if (request_action.length() == 0) {
        return 0;
    }
    
    cTmpResultIO tmp_ret;
    u32 tgt_num = io.mResultTarget.length();
    for (u32 tgt_idx = 0; tgt_idx < tgt_num; ++tgt_idx) {
        cGeneralPoint* p_target = io.mResultTarget[tgt_idx];
        uDDOModel* p_em = getGeneralPointOwner(p_target);
        if (p_em == nullptr) {
            continue;
        }
        MtTypedArray<cGeneralPoint> lock_on;
        p_em->getGeneralPointAll(lock_on);
        if (lock_on.length() == 0) {
            continue;
        }
        u32 tgt_num = lock_on.length();
        for (u32 tgt_idx = 0; tgt_idx < tgt_num; ++tgt_idx) {
            cGeneralPoint* p_gp = lock_on[tgt_idx];
            if (p_gp == nullptr) {
                continue;
            }
            if (!p_gp->isActive()) {
                continue;
            }
            findEnableActID(io, owner, tmp_ret, request_action, p_gp);
        }
    }
    
    cTmpResult* p_result = lotEnableActID(tmp_ret);
    if (p_result == nullptr) {
        return 0;
    }
    io.mResultActInterID = p_result->mpPawnAct->getPawnActID();
    io.mResultTarget.erase();
    io.mResultTarget.add(p_result->mpTarget);
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    io.mResultRange = 0.0f;
    io.mResultOrderAction = true;
    io.mResultActEndOrderClear = p_prm->isOrderFlag(2);
    return 1;
}

void cPrioThkCmdRetOrder::findPawnAIAction(cPrioThkIO& io, uDDOModel& owner, MtTypedArray<cPawnAIAction>& dst, const cAIPawnOrderParam* pPrm) {
    if (owner.isCharacter()) {
        if (pPrm->isOrderFlag(0x40)) {
            cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, pPrm->mOrderAttrActID);
            if (p_act != nullptr) {
                dst.add(p_act);
            }
        } else if (pPrm->isOrderFlag(0x180)) {
            findActInterfaceFromGroupEnable(&dst, io, owner, pPrm->mOrderAttrActGroup);
        }
    }
}

void cPrioThkCmdRetOrder::load(MtDataReader& r) {
    nDDOIO::readData(r, mOrderGroup);
}

MtObject* cPrioThkCmdRetFollow::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetFollow;
}

u32 cPrioThkCmdRetFollow::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    bool ret = false;
    for (u32 i = 0; i < 8; i++) {
        const cContextInstHm* p_inst = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (p_inst != nullptr && cContextInterface::getHumanType(p_inst) == 0) {
            const cContextInstHm* p_my_inst = sContextManager::getInstance()->getContextMyPlayer();
            if (p_my_inst != p_inst) {
                io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POS;
                io.mResultActInterID = cPawnAIAction::convPawnActID("MV_POS");
                io.mResultTargetRealPos = sWorldOffset::getInstance()->getRealPos(cContextInterface::getNetPos(p_inst, nullptr));
                switch (mReqMoveType) {
                case 1:
                    io.mResultReqFlag |= 4;
                    break;
                case 2:
                    io.mResultReqFlag |= 8;
                    break;
                case 3:
                    io.mResultReqFlag |= 16;
                    break;
                }
                ret = true;
                break;
            }
        }
    }
    return ret;
}

void cPrioThkCmdRetFollow::load(MtDataReader& r) {
    nDDOIO::readData(r, mReqMoveType);
}

MtObject* cPrioThkCmdRetDispersion::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetDispersion;
}

u32 cPrioThkCmdRetDispersion::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool calcMoveActionGotoRangeRndPos(MtVector3* pDstPos, uDDOModel& owner, const MtVector3& centerPos, f32 centerAngle, const cPawnEnableArea& area, const MtVector3* pRayPos);
    uDDOModel* p_master = io.mpMasterCharacter;
    if (p_master == nullptr) {
        return 0;
    }
    MtVector3 mv_ofs_pos;
    MtVector3 mst_ofs_pos = p_master->getWorldPos();
    if (calcMoveActionGotoRangeRndPos(&mv_ofs_pos, owner, io.mResultFollowOfsPos, io.mResultFollowAngle, io.mResultFollowAreaTarget, &mst_ofs_pos)) {
        io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POS;
        io.mResultActInterID = cPawnAIAction::convPawnActID("MV_POS");
        io.mResultTargetRealPos = sWorldOffset::getInstance()->getRealPos(mv_ofs_pos);
        io.mResultReqFlag = 4;
        return 1;
    }
    return 0;
}

MtObject* cPrioThkCmdRetHealAct::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetHealAct;
}

u32 cPrioThkCmdRetHealAct::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cContextInterface& context = owner.getContextInterface();
    u32 ret = 0;
    if (io.mResultTarget.length() == 0) {
        return 0;
    }
    switch (context.getJob()) {
    case 4: {
        ret = checkHealingSpot(io, owner, code);
        if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
        ret = checkHealing(io, owner, code);
        if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
        break;
    }
    case 8: {
        u32 num = io.mResultTarget.length();
        for (u32 i = 0; i < num; i++) {
            cGeneralPoint* p_gp = io.mResultTarget[i];
            if (p_gp == nullptr || !p_gp->isActive()) { continue; }
            if (!mPrioThkHealActFlag.check(FLAG_DISABLE_HEAL_ARROW)) {
                ret = checkHealArrow(io, owner, code, p_gp);
                if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
            }
            ret = checkHealArrowCS13(io, owner, code, p_gp);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
            ret = checkHealArrow2(io, owner, code, p_gp);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
            ret = checkHealingMe(io, owner, code, p_gp);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
        }
        break;
    }
    case 10: {
        if (mPrioThkHealActFlag.check(FLAG_HEALING_PRIO_HIGH)) {
            ret = checkHealingSpiritAreaHigh(io, owner, code);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
            ret = checkHealingSpiritBitHigh(io, owner, code);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
            ret = checkHealingPointHigh(io, owner, code);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
        }
        if (mPrioThkHealActFlag.check(FLAG_HEALING_PRIO_MIDDLE)) {
            ret = checkHealingSpiritBitMiddle(io, owner, code);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
            ret = checkHealingSpiritAreaMiddle(io, owner, code);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
            ret = checkHealingPointMiddle(io, owner, code);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
        }
        if (mPrioThkHealActFlag.check(FLAG_HEALING_PRIO_LOW)) {
            ret = checkHealingSpiritBitMiddle(io, owner, code);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
            ret = checkHealingSpiritAreaMiddle(io, owner, code);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
            ret = checkHealingPointMiddle(io, owner, code);
            if (ret == 1) { checkResultOrderHeal(io, owner, code); return ret; }
        }
        break;
    }
    }
    return 0;
}

u32 cPrioThkCmdRetHealAct::checkHealArrow(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code, cGeneralPoint* pTarget) {
    extern bool isAIPawnStateCheckHealArrow(uCharacter& target);
    if (!owner.isCharacter()) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_08_CT_01");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    uDDOModel* p_dd_model = pTarget->getDDOModelOwner();
    if (p_dd_model == nullptr) {
        return 0;
    }
    if (!p_dd_model->isCharacter()) {
        return 0;
    }
    uCharacter* p_chr = static_cast<uCharacter*>(p_dd_model);
    if (isAIPawnStateCheckHealArrow(*p_chr) || p_dd_model == &owner) {
        return 0;
    }
    io.mResultTarget.erase();
    io.mResultTarget.add(pTarget);
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

u32 cPrioThkCmdRetHealAct::checkHealArrowCS13(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code, cGeneralPoint* pTarget) {
    if (!owner.isCharacter()) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_08_CT_13");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    uDDOModel* p_dd_model = pTarget->getDDOModelOwner();
    if (p_dd_model == nullptr || p_dd_model == &owner) {
        return 0;
    }
    io.mResultTarget.erase();
    io.mResultTarget.add(pTarget);
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

u32 cPrioThkCmdRetHealAct::checkHealArrow2(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code, cGeneralPoint* pTarget) {
    if (!owner.isCharacter()) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_08_ARROW_2");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    uDDOModel* p_dd_model = pTarget->getDDOModelOwner();
    if (p_dd_model == nullptr || p_dd_model == &owner) {
        return 0;
    }
    io.mResultTarget.erase();
    io.mResultTarget.add(pTarget);
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

u32 cPrioThkCmdRetHealAct::checkHealingMe(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code, cGeneralPoint* pTarget) {
    if (!owner.isCharacter()) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_08_HEAL");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    uDDOModel* p_dd_model = pTarget->getDDOModelOwner();
    if (p_dd_model == nullptr || p_dd_model != &owner) {
        return 0;
    }
    io.mResultTarget.erase();
    io.mResultTarget.add(pTarget);
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

u32 cPrioThkCmdRetHealAct::checkHealingSpiritBitMiddle(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnAtBoosting(uDDOModel& target);
    extern bool isAIPawnHaveShlCreateBySelf(uCharacter& owner, const u32 shl_id);
    if (!owner.isCharacter()) {
        return 0;
    }
    uCharacter* p_char = static_cast<uCharacter*>(&owner);
    if (isAIPawnAtBoosting(owner)) {
        return 0;
    }
    if (isAIPawnHaveShlCreateBySelf(*p_char, nShlBase::SHL_ID_JOB10_CS07_SET)) {
        return 0;
    }
    if (isAIPawnHaveShlCreateBySelf(*p_char, nShlBase::SHL_ID_JOB10_CS07_SET_BOOST)) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_10_CT_07");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    if (io.mActionSpiritStoneHealWaitTimer > 0.0f) {
        return 0;
    }
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

u32 cPrioThkCmdRetHealAct::checkHealingSpiritAreaMiddle(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnAtBoosting(uDDOModel& target);
    extern bool isAIPawnHaveShlCreateBySelf(uCharacter& owner, const u32 shl_id);
    if (!owner.isCharacter()) {
        return 0;
    }
    uCharacter* p_char = static_cast<uCharacter*>(&owner);
    if (isAIPawnAtBoosting(owner)) {
        return 0;
    }
    if (isAIPawnHaveShlCreateBySelf(*p_char, nShlBase::SHL_ID_JOB10_CS08)) {
        return 0;
    }
    if (isAIPawnHaveShlCreateBySelf(*p_char, nShlBase::SHL_ID_JOB10_CS08_BOOST)) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_10_CT_08");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    if (io.mActionSpiritStoneHealWaitTimer > 0.0f) {
        return 0;
    }
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

u32 cPrioThkCmdRetHealAct::checkHealingPointMiddle(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnAtBoosting(uDDOModel& target);
    extern bool isAIPawnOnActiveNormalSupport(uCharacter& target);
    extern bool isAIPawnOnActiveNormalSupportBoost(uCharacter& target);
    if (!owner.isCharacter()) {
        return 0;
    }
    uCharacter* p_char = static_cast<uCharacter*>(&owner);
    if (isAIPawnAtBoosting(owner)) {
        return 0;
    }
    if (isAIPawnOnActiveNormalSupport(*p_char) || isAIPawnOnActiveNormalSupportBoost(*p_char)) {
        return 0;
    }
    if (io.mActionSpiritStoneHealWaitTimer > 0.0f) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_10_SUP_HEAL");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

void cPrioThkCmdRetHealAct::load(MtDataReader& r) {
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(&mPrioThkHealActFlag), t0 * 4u);
}

MtObject* cPrioThkCmdRetCureAct::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetCureAct;
}

u32 cPrioThkCmdRetCureAct::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (io.mResultTarget.length() == 0) {
        return 0;
    }
    cContextInterface& context = owner.getContextInterface();
    u32 ret = 0;
    switch (context.getJob()) {
    case nHuman::JOB_ID_04:
        ret = checkCureSpot(io, owner, code);
        break;
    case nHuman::JOB_ID_08:
        ret = checkCureArrow(io, owner, code);
        break;
    case nHuman::JOB_ID_10:
        ret = checkJob10AreaSupport(io, owner, code);
        break;
    }
    if (ret == 1) {
        checkResultOrderCure(io, owner, code);
        return 1;
    }
    return 0;
}

u32 cPrioThkCmdRetCureAct::checkCureSpot(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnOnActiveSpot(uCharacter& target);
    extern cAIPawnSkillParamNode* getAIPawnSkillParamNode(uCharacter& owner, u32 actNo);
    extern bool isAIPawnStateCheckOcdOr(uCharacter& target, const cAIPawnOcdArray& ocdArray);
    if (!owner.isCharacter()) {
        return 0;
    }
    uCharacter* p_char = static_cast<uCharacter*>(&owner);
    if (isAIPawnOnActiveSpot(*p_char)) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_04_CT_04");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    cGeneralPoint* p_gp = io.mResultTarget[0];
    if (p_gp != nullptr) {
        uDDOModel* p_dd_model = p_gp->getDDOModelOwner();
        if (p_dd_model != nullptr) {
            u32 skill_no = p_act->getJustRangeActNo();
            cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(*p_char, skill_no);
            if (p_node != nullptr) {
                if (p_dd_model->isCharacter()) {
                    if (!isAIPawnStateCheckOcdOr(static_cast<uCharacter&>(*p_dd_model), p_node->mSkillOcd)) {
                        return 0;
                    }
                }
            }
        }
    }
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

u32 cPrioThkCmdRetCureAct::checkCureArrow(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnStateCheckCureArrowMe(uCharacter& target);
    extern cAIPawnSkillParamNode* getAIPawnSkillParamNode(uCharacter& owner, u32 actNo);
    extern bool isAIPawnStateCheckOcdOr(uCharacter& target, const cAIPawnOcdArray& ocdArray);
    if (!owner.isCharacter()) {
        return 0;
    }
    if (io.mActionCureArrowWaitTimer > 0.0f) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_08_CT_02");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    cGeneralPoint* p_gp = io.mResultTarget[0];
    if (p_gp != nullptr) {
        uDDOModel* p_dd_model = p_gp->getDDOModelOwner();
        if (p_dd_model != nullptr) {
            if (p_dd_model == &owner) {
                if (isAIPawnStateCheckCureArrowMe(static_cast<uCharacter&>(owner))) {
                    return 0;
                }
            }
            u32 skill_no = p_act->getJustRangeActNo();
            cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(static_cast<uCharacter&>(owner), skill_no);
            if (p_node != nullptr) {
                if (p_dd_model->isCharacter()) {
                    if (!isAIPawnStateCheckOcdOr(static_cast<uCharacter&>(*p_dd_model), p_node->mSkillOcd)) {
                        return 0;
                    }
                }
            }
        }
    }
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

u32 cPrioThkCmdRetCureAct::checkJob10AreaSupport(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    extern bool isAIPawnActionAreaSupport(uCharacter& owner);
    extern cAIPawnSkillParamNode* getAIPawnSkillParamNode(uCharacter& owner, u32 actNo);
    extern bool isAIPawnStateCheckOcdOr(uCharacter& target, const cAIPawnOcdArray& ocdArray);
    if (!owner.isCharacter()) {
        return 0;
    }
    uCharacter* p_char = static_cast<uCharacter*>(&owner);
    u32 act_id = cPawnAIAction::convPawnActID("ATK_10_CT_08");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    if (io.mActionSpiritStoneHealWaitTimer > 0.0f) {
        return 0;
    }
    if (isAIPawnActionAreaSupport(*p_char)) {
        return 0;
    }
    cGeneralPoint* p_gp = io.mResultTarget[0];
    if (p_gp != nullptr) {
        uDDOModel* p_dd_model = p_gp->getDDOModelOwner();
        if (p_dd_model != nullptr) {
            u32 skill_no = p_act->getJustRangeActNo();
            cAIPawnSkillParamNode* p_node = getAIPawnSkillParamNode(*p_char, skill_no);
            if (p_node != nullptr) {
                if (p_dd_model->isCharacter()) {
                    if (!isAIPawnStateCheckOcdOr(static_cast<uCharacter&>(*p_dd_model), p_node->mSkillOcd)) {
                        return 0;
                    }
                }
            }
        }
    }
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

MtObject* cPrioThkCmdRetStaminaHealAct::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetStaminaHealAct;
}

u32 cPrioThkCmdRetStaminaHealAct::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    cContextInterface& context = owner.getContextInterface();
    switch (context.getJob()) {
    case 4: {
        u32 num = io.mResultTarget.length();
        for (u32 i = 0; i < num; i++) {
            cGeneralPoint* p_gp = io.mResultTarget[i];
            if (p_gp != nullptr) {
                u32 ret = checkHealEnergySpot(io, owner, code, p_gp);
                if (ret == 1) {
                    checkResultOrderHeal(io, owner, code);
                    return 1;
                }
            }
        }
        break;
    }
    case 8: {
        u32 num = io.mResultTarget.length();
        for (u32 i = 0; i < num; i++) {
            cGeneralPoint* p_gp = io.mResultTarget[i];
            if (p_gp != nullptr) {
                u32 ret = checkHealHuruwaseArrow(io, owner, code, p_gp);
                if (ret == 1) {
                    checkResultOrderHeal(io, owner, code);
                    return 1;
                }
            }
        }
        break;
    }
    case 10: {
        u32 num = io.mResultTarget.length();
        for (u32 i = 0; i < num; i++) {
            cGeneralPoint* p_gp = io.mResultTarget[i];
            if (p_gp != nullptr) {
                u32 ret = checkHealJob10NormalSup(io, owner, code, p_gp);
                if (ret == 1) {
                    checkResultOrderHeal(io, owner, code);
                    return 1;
                }
            }
        }
        break;
    }
    }
    return 0;
}

u32 cPrioThkCmdRetStaminaHealAct::checkHealEnergySpot(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code, cGeneralPoint* pTarget) {
    extern bool isAIPawnOnActiveSpotHeal(uCharacter& target);
    extern bool isAIPawnOnActiveSpotEnergy(uCharacter& target);
    if (owner.isCharacter()) {
        u32 id = cPawnAIAction::convPawnActID("ATK_04_CT_10");
        if (this->findActInterfaceFromIDEnable(io, owner, id) != nullptr) {
            uCharacter& chara = static_cast<uCharacter&>(owner);
            if (!isAIPawnOnActiveSpotHeal(chara) && !isAIPawnOnActiveSpotEnergy(chara) && pTarget->getDDOModelOwner() != nullptr) {
                io.mResultActInterID = id;
                io.mResultType = 1u;
                return 1u;
            }
        }
    }
    return 0u;
}

u32 cPrioThkCmdRetStaminaHealAct::checkHealJob10NormalSup(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code, cGeneralPoint* pTarget) {
    extern bool isAIPawnSupBoosting(uDDOModel& target);
    extern bool isAIPawnOnActiveNormalSupport(uCharacter& target);
    extern bool isAIPawnOnActiveNormalSupportBoost(uCharacter& target);
    if (!owner.isCharacter()) {
        return 0;
    }
    u32 act_id = cPawnAIAction::convPawnActID("ATK_10_SUP_NML_STAMINA");
    cPawnAIAction* p_act = findActInterfaceFromIDEnable(io, owner, act_id);
    if (p_act == nullptr) {
        return 0;
    }
    uDDOModel* p_dd_model = pTarget->getDDOModelOwner();
    if (p_dd_model == nullptr) {
        return 0;
    }
    if (!p_dd_model->isCharacter()) {
        return 0;
    }
    if (io.mActionSpiritStoneHealStaminaWaitTimer > 0.0f) {
        return 0;
    }
    u32 mode = cpJob10::BOOST_MODE_NORMAL;
    if (owner.isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(&owner);
        if (pHu->getJob() == nHuman::JOB_ID_10 && pHu->mpJob10 != nullptr) {
            mode = pHu->mpJob10->getBoostMode();
        }
    }
    switch (mode) {
    case cpJob10::BOOST_MODE_NUKE:
        io.mActionSpiritStoneHealStaminaWaitTimer = 0.0f;
        break;
    case cpJob10::BOOST_MODE_SUPPORT:
        io.mActionSpiritStoneHealStaminaWaitTimer = 30.0f;
        break;
    default:
        io.mActionSpiritStoneHealStaminaWaitTimer = 270.0f;
        break;
    }
    uCharacter* p_chr = static_cast<uCharacter*>(&owner);
    if (isAIPawnSupBoosting(owner)) {
        if (isAIPawnOnActiveNormalSupportBoost(*p_chr)) {
            return 0;
        }
    } else {
        if (isAIPawnOnActiveNormalSupport(*p_chr)) {
            return 0;
        }
    }
    io.mResultActInterID = act_id;
    io.mResultType = cPrioThkIO::RESULT_TYPE_TARGET_POINT;
    return 1;
}

MtObject* cPrioThkCmdRetFreeParam::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetFreeParam;
}

u32 cPrioThkCmdRetFreeParam::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    io.mResultFreeParamF32 = mFreeParamF32;
    return 1;
}

void cPrioThkCmdRetFreeParam::load(MtDataReader& r) {
    mFreeParamF32.elems[0] = r.readF32();
    mFreeParamF32.elems[1] = r.readF32();
    mFreeParamF32.elems[2] = r.readF32();
    mFreeParamF32.elems[3] = r.readF32();
}

MtObject* cPrioThkCmdRetActGoldBurst::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdRetActGoldBurst;
}

__attribute__((weak)) u32 cPrioThkCmdRetActGoldBurst::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    DDON_STUB("cPrioThkCmdRetActGoldBurst::check")
    return {};
}

void cPrioThkCmdRetActGoldBurst::load(MtDataReader& r) {
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(&mRetActFlag), t0 * 4u);
}

MtObject* cPrioThkCmdConEventOmElf::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdConEventOmElf;
}

u32 cPrioThkCmdConEventOmElf::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (io.mResultFollowType != 0) {
        return 0;
    }
    cAITargetInfoArray* p_array = io.mpOmInfoArray;
    if (p_array == nullptr) {
        return 0;
    }
    u32 num = p_array->length();
    for (u32 i = 0; i < num; i++) {
        cGeneralPoint* p_gp = p_array->getHitPoint(i);
        if (p_gp == nullptr) {
            continue;
        }
        uDDOModel* p_dd_model = p_gp->getDDOModelOwner();
        if (p_dd_model == nullptr) {
            continue;
        }
        if (!p_dd_model->isOmModel()) {
            continue;
        }
        uOmModel* p_om = static_cast<uOmModel*>(p_dd_model->cast(uOmModel::DTI));
        if (p_om == nullptr) {
            continue;
        }
        if (!p_om->mOmComp.isOnFlag(0x4000000)) {
            continue;
        }
        u32 unique_id = p_om->getUnitParam();
        if (sOmManager::getInstance()->isOpenedElfSW(unique_id)) {
            continue;
        }
        if (!sOmManager::getInstance()->isOnMyPLElfSW(unique_id)) {
            continue;
        }
        io.mResultFollowType = 4;
        io.mResultFollowOfsPos = p_om->getWorldPos();
        io.mResultFollowAngle = 0.0f;
        io.mResultFollowAreaEnable.mMinXZ = 0.0f;
        io.mResultFollowAreaEnable.mMaxXZ = p_gp->mRadius;
        io.mResultFollowAreaEnable.mMinY = -p_gp->mRadius;
        io.mResultFollowAreaEnable.mMaxY = p_gp->mRadius;
        io.mResultFollowAreaEnable.mRadius = 0.0f;
        createFollowAreaTargetDefalt(io, owner);
        return 2;
    }
    return 0;
}

MtObject* cPrioThkCmdConHealFountain::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdConHealFountain;
}

u32 cPrioThkCmdConHealFountain::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (io.mResultFollowType != 0) {
        return 0;
    }
    cAITargetInfoArray* p_array = io.mpOmInfoArray;
    if (p_array == nullptr) {
        return 0;
    }
    u32 num = p_array->length();
    for (u32 i = 0; i < num; i++) {
        cGeneralPoint* p_gp = p_array->getHitPoint(i);
        if (p_gp == nullptr) {
            continue;
        }
        uDDOModel* p_dd_model = p_gp->getDDOModelOwner();
        if (p_dd_model == nullptr) {
            continue;
        }
        if (!p_dd_model->isOmModel()) {
            continue;
        }
        uOmModel* p_om = static_cast<uOmModel*>(p_dd_model->cast(uOmModel::DTI));
        if (p_om == nullptr) {
            continue;
        }
        if ((p_om->mOmComp.mUseComponent & 0x800000) == 0) {
            continue;
        }
        if (!io.mBaseFollowAreaEnable.isEnableArea(io.mBaseFollowAreaOfsPos, p_om->getWorldPos(), io.mBaseFollowAreaAngle)) {
            continue;
        }
        io.mResultFollowType = 4;
        io.mResultFollowOfsPos = p_om->getWorldPos();
        io.mResultFollowAngle = 0.0f;
        io.mResultFollowAreaEnable.mMinXZ = 0.0f;
        io.mResultFollowAreaEnable.mMaxXZ = p_gp->mRadius;
        io.mResultFollowAreaEnable.mMinY = -p_gp->mRadius;
        io.mResultFollowAreaEnable.mMaxY = p_gp->mRadius;
        io.mResultFollowAreaEnable.mRadius = 0.0f;
        createFollowAreaTargetDefalt(io, owner);
        return 2;
    }
    return 0;
}

MtObject* cPrioThkCmdConHealSpot::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdConHealSpot;
}

u32 cPrioThkCmdConHealSpot::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return 0;
}

MtObject* cPrioThkCmdConCureSpot::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdConCureSpot;
}

u32 cPrioThkCmdConCureSpot::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    return 0;
}

MtObject* cPrioThkCmdConSpot::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdConSpot;
}

u32 cPrioThkCmdConSpot::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (io.mResultFollowType != 0) {
        return 0;
    }
    MtTypedArray<uShlBase> shl_array;
    if (!::searchAIPawnPartyShl(shl_array, mShlId, io.mpPartyInfoArray)) {
        return 0;
    }
    uShlBase * p_near_shl = ::searchAIPawnShlNear(shl_array, owner.getWorldPos(), mLength, &io.mBaseFollowAreaEnable, io.mBaseFollowAreaOfsPos, io.mBaseFollowAreaAngle);
    if (p_near_shl == nullptr) {
        return 0;
    }
    io.mResultFollowType = 4;
    io.mResultFollowOfsPos = p_near_shl->getWorldPos();
    io.mResultFollowAngle = 0.0f;
    io.mResultFollowAreaEnable.mMinXZ = 0.0f;
    io.mResultFollowAreaEnable.mMaxXZ = mFollowRange;
    io.mResultFollowAreaEnable.mMinY = -300.0f;
    io.mResultFollowAreaEnable.mMaxY = 300.0f;
    io.mResultFollowAreaEnable.mRadius = 0.0f;
    createFollowAreaTargetDefalt(io, owner);
    return 2;
}

void cPrioThkCmdConSpot::load(MtDataReader& r) {
    nDDOIO::readData(r, mShlId);
    nDDOIO::readData(r, mLength);
    nDDOIO::readData(r, mFollowRange);
}

MtObject* cPrioThkCmdConSpotExt::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdConSpotExt;
}

u32 cPrioThkCmdConSpotExt::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (io.mResultFollowType != 0) {
        return 0;
    }
    MtTypedArray<uShlBase> shl_array;
    if (!::searchAIPawnPartyShl(shl_array, mShlId, io.mpPartyInfoArray)) {
        return 0;
    }
    uShlBase* p_near_shl = ::searchAIPawnShlNear(shl_array, owner.getWorldPos(), mLength, &io.mBaseFollowAreaEnable, io.mBaseFollowAreaOfsPos, io.mBaseFollowAreaAngle);
    if (p_near_shl == nullptr) {
        return 0;
    }
    if ((p_near_shl->getWorldPos() - owner.getWorldPos()).length() < mThroughLength) {
        io.mResultFollowType = 4;
        io.mResultFollowOfsPos = p_near_shl->getWorldPos();
        io.mResultFollowAngle = 0.0f;
        io.mResultFollowAreaEnable.mMinXZ = 0.0f;
        io.mResultFollowAreaEnable.mMaxXZ = mThroughLength;
        io.mResultFollowAreaEnable.mMinY = -300.0f;
        io.mResultFollowAreaEnable.mMaxY = 300.0f;
        io.mResultFollowAreaEnable.mRadius = 0.0f;
        createFollowAreaTargetDefalt(io, owner);
    } else {
        io.mResultFollowType = 4;
        io.mResultFollowOfsPos = p_near_shl->getWorldPos();
        io.mResultFollowAngle = 0.0f;
        io.mResultFollowAreaEnable.mMinXZ = 0.0f;
        io.mResultFollowAreaEnable.mMaxXZ = mFollowRange;
        io.mResultFollowAreaEnable.mMinY = -300.0f;
        io.mResultFollowAreaEnable.mMaxY = 300.0f;
        io.mResultFollowAreaEnable.mRadius = 0.0f;
        createFollowAreaTargetDefalt(io, owner);
    }
    return 2;
}

void cPrioThkCmdConSpotExt::load(MtDataReader& r) {
    nDDOIO::readData(r, mShlId);
    nDDOIO::readData(r, mLength);
    nDDOIO::readData(r, mThroughLength);
    nDDOIO::readData(r, mFollowRange);
}

MtObject* cPrioThkCmdConFollowArea::MyDTI::newInstance() const {
    return new (16u) cPrioThkCmdConFollowArea;
}

u32 cPrioThkCmdConFollowArea::check(cPrioThkIO& io, uDDOModel& owner, cPrioThkCode& code) {
    if (io.mResultFollowType != 0) {
        return 0;
    }
    if (mAreaType == 0) {
        return 0;
    }
    f32 angle;
    MtVector3 ofs_pos;
    if (mAreaPosType == POS_TYPE_TARGET) {
        if (io.mResultTarget.length() == 0) {
            return 0;
        }
        cGeneralPoint* p_gp = io.mResultTarget[0];
        if (!p_gp) {
            return 0;
        }
        angle = nDDOMath::clampRadian(atan2f(p_gp->mAngle.x, p_gp->mAngle.z));
        ofs_pos = p_gp->mPos;
    } else if (mAreaPosType == POS_TYPE_PRECAUTION) {
        if (io.mResultTarget.length() == 0) {
            return 0;
        }
        cGeneralPoint* p_gp = io.mResultTarget[0];
        if (!p_gp) {
            return 0;
        }
        uCharacter* p_char = io.mpMasterCharacter;
        if (!p_char) {
            return 0;
        }
        ofs_pos = p_char->getWorldPos();
        angle = nDDOMath::calcXZAngle(ofs_pos, p_gp->mPos);
    } else {
        uCharacter* p_char = io.mpMasterCharacter;
        if (!p_char) {
            return 0;
        }
        angle = p_char->getAngle().y;
        ofs_pos = p_char->getWorldPos();
    }
    if (!io.mBaseFollowAreaEnable.isEnableArea(io.mBaseFollowAreaOfsPos, ofs_pos, io.mBaseFollowAreaAngle)) {
        return 0;
    }
    if (mAreaPosOfsZ != 0.0f) {
        MtVector3 tmp_ret;
        MtVector3 tmp_pos = ::calcFrontPos(angle, ofs_pos, mAreaPosOfsZ);
        if (::calcTargetPosAimScr(&tmp_ret, tmp_pos, owner, 0)) {
            ofs_pos = tmp_ret;
        }
    }
    io.mResultFollowAngle = angle;
    io.mResultFollowOfsPos = ofs_pos;
    io.mResultFollowType = mAreaType;
    io.mResultFollowAreaEnable = mAreaEnable;
    io.mResultFollowAreaTarget = io.mResultFollowAreaEnable;
    if (io.mResultFollowAreaEnable.mMaxXZ < 300.0f) {
        io.mResultFollowAreaTarget.mMaxXZ -= 50.0f;
    } else if (io.mResultFollowAreaEnable.mMaxXZ < 600.0f) {
        io.mResultFollowAreaTarget.mMaxXZ -= 100.0f;
    } else {
        io.mResultFollowAreaTarget.mMaxXZ -= 200.0f;
    }
    if (io.mResultFollowAreaEnable.mMinXZ > 200.0f) {
        io.mResultFollowAreaTarget.mMinXZ += 100.0f;
    } else if (io.mResultFollowAreaEnable.mMinXZ > 100.0f) {
        io.mResultFollowAreaTarget.mMinXZ += 50.0f;
    }
    io.mResultFollowAreaTarget.mMaxY -= 50.0f;
    io.mResultFollowAreaTarget.mMinY += 50.0f;
    if (mNoContinue) {
        return 1;
    }
    return 2;
}

void cPrioThkCmdConFollowArea::load(MtDataReader& r) {
    nDDOIO::readData(r, mAreaType);
    nDDOIO::readData(r, mAreaPosType);
    nDDOIO::readData(r, mAreaPosOfsZ);
    nDDOIO::readData(r, mAreaEnable.mMinXZ);
    nDDOIO::readData(r, mAreaEnable.mMaxXZ);
    nDDOIO::readData(r, mAreaEnable.mMinY);
    nDDOIO::readData(r, mAreaEnable.mMaxY);
    nDDOIO::readData(r, mAreaEnable.mRadius);
    nDDOIO::readData(r, mNoContinue);
}

const MtDTI& rPriorityThink::getDTI() const {
    return rPriorityThink::DTI;
}

MT_CTSTR rPriorityThink::getExt() const {
    return "ptk";
}

u32 rPriorityThink::getDataVersion() const {
    return 47;
}

const MtDTI& cPrioThkCode::getDTI() const {
    return cPrioThkCode::DTI;
}

const MtDTI& cPrioThkCmd::getDTI() const {
    return cPrioThkCmd::DTI;
}

const MtDTI& cPrioThkCmdAddBase::getDTI() const {
    return cPrioThkCmdAddBase::DTI;
}

const MtDTI& cPrioThkCmdAddHiPrioEnemy::getDTI() const {
    return cPrioThkCmdAddHiPrioEnemy::DTI;
}

const MtDTI& cPrioThkCmdAddEnemy::getDTI() const {
    return cPrioThkCmdAddEnemy::DTI;
}

const MtDTI& cPrioThkCmdAddEnemyRange::getDTI() const {
    return cPrioThkCmdAddEnemyRange::DTI;
}

const MtDTI& cPrioThkCmdAddEnemyHp::getDTI() const {
    return cPrioThkCmdAddEnemyHp::DTI;
}

const MtDTI& cPrioThkCmdAddEnemyClimb::getDTI() const {
    return cPrioThkCmdAddEnemyClimb::DTI;
}

const MtDTI& cPrioThkCmdAddParty::getDTI() const {
    return cPrioThkCmdAddParty::DTI;
}

const MtDTI& cPrioThkCmdAddPartyHp::getDTI() const {
    return cPrioThkCmdAddPartyHp::DTI;
}

const MtDTI& cPrioThkCmdAddPartyHpForShift::getDTI() const {
    return cPrioThkCmdAddPartyHpForShift::DTI;
}

const MtDTI& cPrioThkCmdAddPartyStamina::getDTI() const {
    return cPrioThkCmdAddPartyStamina::DTI;
}

const MtDTI& cPrioThkCmdAddPartyOcd::getDTI() const {
    return cPrioThkCmdAddPartyOcd::DTI;
}

const MtDTI& cPrioThkCmdAddPartyStatus::getDTI() const {
    return cPrioThkCmdAddPartyStatus::DTI;
}

const MtDTI& cPrioThkCmdAddPartyAction::getDTI() const {
    return cPrioThkCmdAddPartyAction::DTI;
}

const MtDTI& cPrioThkCmdAddEvaluation::getDTI() const {
    return cPrioThkCmdAddEvaluation::DTI;
}

const MtDTI& cPrioThkCmdAddAnimalCoop::getDTI() const {
    return cPrioThkCmdAddAnimalCoop::DTI;
}

const MtDTI& cPrioThkCmdAddAnimalProtect::getDTI() const {
    return cPrioThkCmdAddAnimalProtect::DTI;
}

const MtDTI& cPrioThkCmdAddCoreNearTarget::getDTI() const {
    return cPrioThkCmdAddCoreNearTarget::DTI;
}

const MtDTI& cPrioThkCmdAddErosionRequest::getDTI() const {
    return cPrioThkCmdAddErosionRequest::DTI;
}

const MtDTI& cPrioThkCmdAddBreakTarget::getDTI() const {
    return cPrioThkCmdAddBreakTarget::DTI;
}

const MtDTI& cPrioThkCmdFilTargetStatus::getDTI() const {
    return cPrioThkCmdFilTargetStatus::DTI;
}

const MtDTI& cPrioThkCmdIsBase::getDTI() const {
    return cPrioThkCmdIsBase::DTI;
}

const MtDTI& cPrioThkCmdIsDamage::getDTI() const {
    return cPrioThkCmdIsDamage::DTI;
}

const MtDTI& cPrioThkCmdIsBattle::getDTI() const {
    return cPrioThkCmdIsBattle::DTI;
}

const MtDTI& cPrioThkCmdIsEnableArea::getDTI() const {
    return cPrioThkCmdIsEnableArea::DTI;
}

const MtDTI& cPrioThkCmdIsStandOffTime::getDTI() const {
    return cPrioThkCmdIsStandOffTime::DTI;
}

const MtDTI& cPrioThkCmdIsNotice::getDTI() const {
    return cPrioThkCmdIsNotice::DTI;
}

const MtDTI& cPrioThkCmdIsDanger::getDTI() const {
    return cPrioThkCmdIsDanger::DTI;
}

const MtDTI& cPrioThkCmdIsAction::getDTI() const {
    return cPrioThkCmdIsAction::DTI;
}

const MtDTI& cPrioThkCmdIsStatus::getDTI() const {
    return cPrioThkCmdIsStatus::DTI;
}

const MtDTI& cPrioThkCmdIsAutoSituation::getDTI() const {
    return cPrioThkCmdIsAutoSituation::DTI;
}

const MtDTI& cPrioThkCmdIsOrder::getDTI() const {
    return cPrioThkCmdIsOrder::DTI;
}

const MtDTI& cPrioThkCmdIsEvaluation::getDTI() const {
    return cPrioThkCmdIsEvaluation::DTI;
}

const MtDTI& cPrioThkCmdIsHp::getDTI() const {
    return cPrioThkCmdIsHp::DTI;
}

const MtDTI& cPrioThkCmdIsStamina::getDTI() const {
    return cPrioThkCmdIsStamina::DTI;
}

const MtDTI& cPrioThkCmdIsStageNo::getDTI() const {
    return cPrioThkCmdIsStageNo::DTI;
}

const MtDTI& cPrioThkCmdIsStageType::getDTI() const {
    return cPrioThkCmdIsStageType::DTI;
}

const MtDTI& cPrioThkCmdIsTarget::getDTI() const {
    return cPrioThkCmdIsTarget::DTI;
}

const MtDTI& cPrioThkCmdIsLanternOn::getDTI() const {
    return cPrioThkCmdIsLanternOn::DTI;
}

const MtDTI& cPrioThkCmdIsLanternOff::getDTI() const {
    return cPrioThkCmdIsLanternOff::DTI;
}

const MtDTI& cPrioThkCmdIsReload::getDTI() const {
    return cPrioThkCmdIsReload::DTI;
}

const MtDTI& cPrioThkCmdIsMasterDead::getDTI() const {
    return cPrioThkCmdIsMasterDead::DTI;
}

const MtDTI& cPrioThkCmdIsStatusCounter::getDTI() const {
    return cPrioThkCmdIsStatusCounter::DTI;
}

const MtDTI& cPrioThkCmdIsStatusEx::getDTI() const {
    return cPrioThkCmdIsStatusEx::DTI;
}

const MtDTI& cPrioThkCmdIsPartyJob::getDTI() const {
    return cPrioThkCmdIsPartyJob::DTI;
}

const MtDTI& cPrioThkCmdIsShl::getDTI() const {
    return cPrioThkCmdIsShl::DTI;
}

const MtDTI& cPrioThkCmdIsBattleAct::getDTI() const {
    return cPrioThkCmdIsBattleAct::DTI;
}

const MtDTI& cPrioThkCmdIsFollowEnable::getDTI() const {
    return cPrioThkCmdIsFollowEnable::DTI;
}

const MtDTI& cPrioThkCmdIsOtherFlag::getDTI() const {
    return cPrioThkCmdIsOtherFlag::DTI;
}

const MtDTI& cPrioThkCmdIsCanSetEmotion::getDTI() const {
    return cPrioThkCmdIsCanSetEmotion::DTI;
}

const MtDTI& cPrioThkCmdIsGuardBit::getDTI() const {
    return cPrioThkCmdIsGuardBit::DTI;
}

const MtDTI& cPrioThkCmdIsTalkWithPl::getDTI() const {
    return cPrioThkCmdIsTalkWithPl::DTI;
}

const MtDTI& cPrioThkCmdIsBakuensen::getDTI() const {
    return cPrioThkCmdIsBakuensen::DTI;
}

const MtDTI& cPrioThkCmdIsImpactForce::getDTI() const {
    return cPrioThkCmdIsImpactForce::DTI;
}

const MtDTI& cPrioThkCmdIsReleaseAlchemy::getDTI() const {
    return cPrioThkCmdIsReleaseAlchemy::DTI;
}

const MtDTI& cPrioThkCmdIsCanErosionRescue::getDTI() const {
    return cPrioThkCmdIsCanErosionRescue::DTI;
}

const MtDTI& cPrioThkCmdRetEnemyTable::getDTI() const {
    return cPrioThkCmdRetEnemyTable::DTI;
}

const MtDTI& cPrioThkCmdRetSupport::getDTI() const {
    return cPrioThkCmdRetSupport::DTI;
}

const MtDTI& cPrioThkCmdRetActInter::getDTI() const {
    return cPrioThkCmdRetActInter::DTI;
}

const MtDTI& cPrioThkCmdRetActInterTarget::getDTI() const {
    return cPrioThkCmdRetActInterTarget::DTI;
}

const MtDTI& cPrioThkCmdRetActGroup::getDTI() const {
    return cPrioThkCmdRetActGroup::DTI;
}

const MtDTI& cPrioThkCmdRetGoto::getDTI() const {
    return cPrioThkCmdRetGoto::DTI;
}

const MtDTI& cPrioThkCmdRetRouteInfo::getDTI() const {
    return cPrioThkCmdRetRouteInfo::DTI;
}

const MtDTI& cPrioThkCmdRetNoMoveJump::getDTI() const {
    return cPrioThkCmdRetNoMoveJump::DTI;
}

const MtDTI& cPrioThkCmdRetOrder::getDTI() const {
    return cPrioThkCmdRetOrder::DTI;
}

const MtDTI& cPrioThkCmdRetFollow::getDTI() const {
    return cPrioThkCmdRetFollow::DTI;
}

const MtDTI& cPrioThkCmdRetDispersion::getDTI() const {
    return cPrioThkCmdRetDispersion::DTI;
}

const MtDTI& cPrioThkCmdRetHealAct::getDTI() const {
    return cPrioThkCmdRetHealAct::DTI;
}

const MtDTI& cPrioThkCmdRetCureAct::getDTI() const {
    return cPrioThkCmdRetCureAct::DTI;
}

const MtDTI& cPrioThkCmdRetStaminaHealAct::getDTI() const {
    return cPrioThkCmdRetStaminaHealAct::DTI;
}

const MtDTI& cPrioThkCmdRetFreeParam::getDTI() const {
    return cPrioThkCmdRetFreeParam::DTI;
}

const MtDTI& cPrioThkCmdRetActGoldBurst::getDTI() const {
    return cPrioThkCmdRetActGoldBurst::DTI;
}

const MtDTI& cPrioThkCmdConEventOmElf::getDTI() const {
    return cPrioThkCmdConEventOmElf::DTI;
}

const MtDTI& cPrioThkCmdConHealFountain::getDTI() const {
    return cPrioThkCmdConHealFountain::DTI;
}

const MtDTI& cPrioThkCmdConHealSpot::getDTI() const {
    return cPrioThkCmdConHealSpot::DTI;
}

const MtDTI& cPrioThkCmdConCureSpot::getDTI() const {
    return cPrioThkCmdConCureSpot::DTI;
}

const MtDTI& cPrioThkCmdConSpot::getDTI() const {
    return cPrioThkCmdConSpot::DTI;
}

const MtDTI& cPrioThkCmdConSpotExt::getDTI() const {
    return cPrioThkCmdConSpotExt::DTI;
}

const MtDTI& cPrioThkCmdConFollowArea::getDTI() const {
    return cPrioThkCmdConFollowArea::DTI;
}

const MtDTI& cPrioThkCmd::cTmpResult::getDTI() const {
    return cPrioThkCmd::cTmpResult::DTI;
}

cPrioThkIO::cPrioThkIO() {
    mpAIActInterDisableMgr = nullptr;
    mBaseFollowAreaOfsPos = MtVector3::Zero;
    mBaseFollowAreaAngle = 0.0f;
    memset(mAIPawnOaderID.elems, 0, sizeof(mAIPawnOaderID.elems));
    mStandOffTime = 0.0f;
    mThinkBattleStatus = 0;
    mpNpc = nullptr;
    mpOmInfoArray = nullptr;
    mpAnimalInfoArray = nullptr;
    mpEnemyInfoArray = nullptr;
    mpPartyInfoArray = nullptr;
    mpMasterCharacter = nullptr;
    mpGridDanger = nullptr;
    mpGridNotice = nullptr;
    mCtrlPrioThinkPrio = 0;
    mNoMoveOnFrame = 0.0f;
    mPrioThkOtherFlag.toArrayPtr()[0] = 0;
    mDisableNotice = 0;
    mArrowChgIntervalTimer = 0.0f;
    memset(&mAIPawnStateCounter, 0, sizeof(mAIPawnStateCounter));
    mActiveOrderId = 0;
    mpCheckHitUnit = nullptr;
    mErosionRescueCoolDownTimer = 0.0f;
    mActionSpiritStoneHealStaminaWaitTimer = 0.0f;
    mActionSpiritStoneSupWaitTimer = 0.0f;
    mActionMedalChgWaitTimer = 0.0f;
    mActionSpiritStoneHealWaitTimer = 0.0f;
    mResultNowThinkID = 0;
    mActionCureArrowWaitTimer = 0.0f;
    mReceiveErosionRescueCoolDownTimer = 0.0f;
    clearResultAll();
}

const MtDTI& cPrioThkIO::getDTI() const {
    return cPrioThkIO::DTI;
}

inline cPrioThkIO::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkIO::MyDTI cPrioThkIO::DTI("cPrioThkIO", &::cAIObject::DTI, 608ul, 0u, 0u);

inline cPrioThkCmd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmd::MyDTI cPrioThkCmd::DTI("cPrioThkCmd", &::cAIResource::DTI, 8ul, 0u, 0u);

inline cPrioThkCode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCode::MyDTI cPrioThkCode::DTI("cPrioThkCode", &::cAIResource::DTI, 88ul, 0u, 0u);

inline rPriorityThink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rPriorityThink::MyDTI rPriorityThink::DTI("rPriorityThink", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline cPrioThkCmdAddBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddBase::MyDTI cPrioThkCmdAddBase::DTI("cPrioThkCmdAddBase", &::cPrioThkCmd::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdAddHiPrioEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddHiPrioEnemy::MyDTI cPrioThkCmdAddHiPrioEnemy::DTI("cPrioThkCmdAddHiPrioEnemy", &::cPrioThkCmdAddBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdAddEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddEnemy::MyDTI cPrioThkCmdAddEnemy::DTI("cPrioThkCmdAddEnemy", &::cPrioThkCmdAddBase::DTI, 32ul, 0u, 0u);

inline cPrioThkCmdAddEnemyRange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddEnemyRange::MyDTI cPrioThkCmdAddEnemyRange::DTI("cPrioThkCmdAddEnemyRange", &::cPrioThkCmdAddBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdAddEnemyHp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddEnemyHp::MyDTI cPrioThkCmdAddEnemyHp::DTI("cPrioThkCmdAddEnemyHp", &::cPrioThkCmdAddBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdAddEnemyClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddEnemyClimb::MyDTI cPrioThkCmdAddEnemyClimb::DTI("cPrioThkCmdAddEnemyClimb", &::cPrioThkCmdAddBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdAddParty::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddParty::MyDTI cPrioThkCmdAddParty::DTI("cPrioThkCmdAddParty", &::cPrioThkCmdAddBase::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdAddPartyHp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddPartyHp::MyDTI cPrioThkCmdAddPartyHp::DTI("cPrioThkCmdAddPartyHp", &::cPrioThkCmdAddParty::DTI, 56ul, 0u, 0u);

inline cPrioThkCmdAddPartyHpForShift::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddPartyHpForShift::MyDTI cPrioThkCmdAddPartyHpForShift::DTI("cPrioThkCmdAddPartyHpForShift", &::cPrioThkCmdAddParty::DTI, 64ul, 0u, 0u);

inline cPrioThkCmdAddPartyStamina::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddPartyStamina::MyDTI cPrioThkCmdAddPartyStamina::DTI("cPrioThkCmdAddPartyStamina", &::cPrioThkCmdAddParty::DTI, 40ul, 0u, 0u);

inline cPrioThkCmdAddPartyOcd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddPartyOcd::MyDTI cPrioThkCmdAddPartyOcd::DTI("cPrioThkCmdAddPartyOcd", &::cPrioThkCmdAddParty::DTI, 152ul, 0u, 0u);

inline cPrioThkCmdAddPartyStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddPartyStatus::MyDTI cPrioThkCmdAddPartyStatus::DTI("cPrioThkCmdAddPartyStatus", &::cPrioThkCmdAddParty::DTI, 32ul, 0u, 0u);

inline cPrioThkCmdAddPartyAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddPartyAction::MyDTI cPrioThkCmdAddPartyAction::DTI("cPrioThkCmdAddPartyAction", &::cPrioThkCmdAddParty::DTI, 32ul, 0u, 0u);

inline cPrioThkCmdAddEvaluation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddEvaluation::MyDTI cPrioThkCmdAddEvaluation::DTI("cPrioThkCmdAddEvaluation", &::cPrioThkCmdAddBase::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdAddAnimalCoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddAnimalCoop::MyDTI cPrioThkCmdAddAnimalCoop::DTI("cPrioThkCmdAddAnimalCoop", &::cPrioThkCmdAddBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdAddAnimalProtect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddAnimalProtect::MyDTI cPrioThkCmdAddAnimalProtect::DTI("cPrioThkCmdAddAnimalProtect", &::cPrioThkCmdAddBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdAddCoreNearTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddCoreNearTarget::MyDTI cPrioThkCmdAddCoreNearTarget::DTI("cPrioThkCmdAddCoreNearTarget", &::cPrioThkCmdAddBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdAddErosionRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddErosionRequest::MyDTI cPrioThkCmdAddErosionRequest::DTI("cPrioThkCmdAddErosionRequest", &::cPrioThkCmdAddBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdAddBreakTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdAddBreakTarget::MyDTI cPrioThkCmdAddBreakTarget::DTI("cPrioThkCmdAddBreakTarget", &::cPrioThkCmdAddBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdFilTargetStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdFilTargetStatus::MyDTI cPrioThkCmdFilTargetStatus::DTI("cPrioThkCmdFilTargetStatus", &::cPrioThkCmd::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsBase::MyDTI cPrioThkCmdIsBase::DTI("cPrioThkCmdIsBase", &::cPrioThkCmd::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsDamage::MyDTI cPrioThkCmdIsDamage::DTI("cPrioThkCmdIsDamage", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsBattle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsBattle::MyDTI cPrioThkCmdIsBattle::DTI("cPrioThkCmdIsBattle", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsEnableArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsEnableArea::MyDTI cPrioThkCmdIsEnableArea::DTI("cPrioThkCmdIsEnableArea", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsStandOffTime::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsStandOffTime::MyDTI cPrioThkCmdIsStandOffTime::DTI("cPrioThkCmdIsStandOffTime", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsNotice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsNotice::MyDTI cPrioThkCmdIsNotice::DTI("cPrioThkCmdIsNotice", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsDanger::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsDanger::MyDTI cPrioThkCmdIsDanger::DTI("cPrioThkCmdIsDanger", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsAction::MyDTI cPrioThkCmdIsAction::DTI("cPrioThkCmdIsAction", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsStatus::MyDTI cPrioThkCmdIsStatus::DTI("cPrioThkCmdIsStatus", &::cPrioThkCmdIsBase::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdIsAutoSituation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsAutoSituation::MyDTI cPrioThkCmdIsAutoSituation::DTI("cPrioThkCmdIsAutoSituation", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsOrder::MyDTI cPrioThkCmdIsOrder::DTI("cPrioThkCmdIsOrder", &::cPrioThkCmdIsBase::DTI, 48ul, 0u, 0u);

inline cPrioThkCmdIsEvaluation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsEvaluation::MyDTI cPrioThkCmdIsEvaluation::DTI("cPrioThkCmdIsEvaluation", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsHp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsHp::MyDTI cPrioThkCmdIsHp::DTI("cPrioThkCmdIsHp", &::cPrioThkCmdIsBase::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdIsStamina::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsStamina::MyDTI cPrioThkCmdIsStamina::DTI("cPrioThkCmdIsStamina", &::cPrioThkCmdIsBase::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdIsStageNo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsStageNo::MyDTI cPrioThkCmdIsStageNo::DTI("cPrioThkCmdIsStageNo", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsStageType::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsStageType::MyDTI cPrioThkCmdIsStageType::DTI("cPrioThkCmdIsStageType", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsTarget::MyDTI cPrioThkCmdIsTarget::DTI("cPrioThkCmdIsTarget", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsLanternOn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsLanternOn::MyDTI cPrioThkCmdIsLanternOn::DTI("cPrioThkCmdIsLanternOn", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsLanternOff::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsLanternOff::MyDTI cPrioThkCmdIsLanternOff::DTI("cPrioThkCmdIsLanternOff", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsReload::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsReload::MyDTI cPrioThkCmdIsReload::DTI("cPrioThkCmdIsReload", &::cPrioThkCmdIsBase::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdIsMasterDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsMasterDead::MyDTI cPrioThkCmdIsMasterDead::DTI("cPrioThkCmdIsMasterDead", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsStatusCounter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsStatusCounter::MyDTI cPrioThkCmdIsStatusCounter::DTI("cPrioThkCmdIsStatusCounter", &::cPrioThkCmdIsBase::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdIsStatusEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsStatusEx::MyDTI cPrioThkCmdIsStatusEx::DTI("cPrioThkCmdIsStatusEx", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsPartyJob::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsPartyJob::MyDTI cPrioThkCmdIsPartyJob::DTI("cPrioThkCmdIsPartyJob", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsShl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsShl::MyDTI cPrioThkCmdIsShl::DTI("cPrioThkCmdIsShl", &::cPrioThkCmdIsBase::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdIsBattleAct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsBattleAct::MyDTI cPrioThkCmdIsBattleAct::DTI("cPrioThkCmdIsBattleAct", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsFollowEnable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsFollowEnable::MyDTI cPrioThkCmdIsFollowEnable::DTI("cPrioThkCmdIsFollowEnable", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsOtherFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsOtherFlag::MyDTI cPrioThkCmdIsOtherFlag::DTI("cPrioThkCmdIsOtherFlag", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsCanSetEmotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsCanSetEmotion::MyDTI cPrioThkCmdIsCanSetEmotion::DTI("cPrioThkCmdIsCanSetEmotion", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsGuardBit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsGuardBit::MyDTI cPrioThkCmdIsGuardBit::DTI("cPrioThkCmdIsGuardBit", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsTalkWithPl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsTalkWithPl::MyDTI cPrioThkCmdIsTalkWithPl::DTI("cPrioThkCmdIsTalkWithPl", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsBakuensen::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsBakuensen::MyDTI cPrioThkCmdIsBakuensen::DTI("cPrioThkCmdIsBakuensen", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsImpactForce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsImpactForce::MyDTI cPrioThkCmdIsImpactForce::DTI("cPrioThkCmdIsImpactForce", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsReleaseAlchemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsReleaseAlchemy::MyDTI cPrioThkCmdIsReleaseAlchemy::DTI("cPrioThkCmdIsReleaseAlchemy", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdIsCanErosionRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdIsCanErosionRescue::MyDTI cPrioThkCmdIsCanErosionRescue::DTI("cPrioThkCmdIsCanErosionRescue", &::cPrioThkCmdIsBase::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdRetEnemyTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetEnemyTable::MyDTI cPrioThkCmdRetEnemyTable::DTI("cPrioThkCmdRetEnemyTable", &::cPrioThkCmd::DTI, 16ul, 0u, 0u);

inline cPrioThkCmd::cTmpResult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmd::cTmpResult::MyDTI cPrioThkCmd::cTmpResult::DTI("cPrioThkCmdRetEnemyTable::cTmpResult", &::MtObject::DTI, 48ul, 0u, 0u);

inline cPrioThkCmdRetSupport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetSupport::MyDTI cPrioThkCmdRetSupport::DTI("cPrioThkCmdRetSupport", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdRetActInter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetActInter::MyDTI cPrioThkCmdRetActInter::DTI("cPrioThkCmdRetActInter", &::cPrioThkCmd::DTI, 64ul, 0u, 0u);

inline cPrioThkCmdRetActInterTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetActInterTarget::MyDTI cPrioThkCmdRetActInterTarget::DTI("cPrioThkCmdRetActInterTarget", &::cPrioThkCmd::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdRetActGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetActGroup::MyDTI cPrioThkCmdRetActGroup::DTI("cPrioThkCmdRetActGroup", &::cPrioThkCmd::DTI, 64ul, 0u, 0u);

inline cPrioThkCmdRetGoto::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetGoto::MyDTI cPrioThkCmdRetGoto::DTI("cPrioThkCmdRetGoto", &::cPrioThkCmd::DTI, 48ul, 0u, 0u);

inline cPrioThkCmdRetRouteInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetRouteInfo::MyDTI cPrioThkCmdRetRouteInfo::DTI("cPrioThkCmdRetRouteInfo", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdRetNoMoveJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetNoMoveJump::MyDTI cPrioThkCmdRetNoMoveJump::DTI("cPrioThkCmdRetNoMoveJump", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdRetOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetOrder::MyDTI cPrioThkCmdRetOrder::DTI("cPrioThkCmdRetOrder", &::cPrioThkCmd::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdRetFollow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetFollow::MyDTI cPrioThkCmdRetFollow::DTI("cPrioThkCmdRetFollow", &::cPrioThkCmd::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdRetDispersion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetDispersion::MyDTI cPrioThkCmdRetDispersion::DTI("cPrioThkCmdRetDispersion", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdRetHealAct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetHealAct::MyDTI cPrioThkCmdRetHealAct::DTI("cPrioThkCmdRetHealAct", &::cPrioThkCmd::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdRetCureAct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetCureAct::MyDTI cPrioThkCmdRetCureAct::DTI("cPrioThkCmdRetCureAct", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdRetStaminaHealAct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetStaminaHealAct::MyDTI cPrioThkCmdRetStaminaHealAct::DTI("cPrioThkCmdRetStaminaHealAct", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdRetFreeParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetFreeParam::MyDTI cPrioThkCmdRetFreeParam::DTI("cPrioThkCmdRetFreeParam", &::cPrioThkCmd::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdRetActGoldBurst::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdRetActGoldBurst::MyDTI cPrioThkCmdRetActGoldBurst::DTI("cPrioThkCmdRetActGoldBurst", &::cPrioThkCmd::DTI, 16ul, 0u, 0u);

inline cPrioThkCmdConEventOmElf::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdConEventOmElf::MyDTI cPrioThkCmdConEventOmElf::DTI("cPrioThkCmdConEventOmElf", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdConHealFountain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdConHealFountain::MyDTI cPrioThkCmdConHealFountain::DTI("cPrioThkCmdConHealFountain", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdConHealSpot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdConHealSpot::MyDTI cPrioThkCmdConHealSpot::DTI("cPrioThkCmdConHealSpot", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdConCureSpot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdConCureSpot::MyDTI cPrioThkCmdConCureSpot::DTI("cPrioThkCmdConCureSpot", &::cPrioThkCmd::DTI, 8ul, 0u, 0u);

inline cPrioThkCmdConSpot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdConSpot::MyDTI cPrioThkCmdConSpot::DTI("cPrioThkCmdConSpot", &::cPrioThkCmd::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdConSpotExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdConSpotExt::MyDTI cPrioThkCmdConSpotExt::DTI("cPrioThkCmdConSpotExt", &::cPrioThkCmd::DTI, 24ul, 0u, 0u);

inline cPrioThkCmdConFollowArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrioThkCmdConFollowArea::MyDTI cPrioThkCmdConFollowArea::DTI("cPrioThkCmdConFollowArea", &::cPrioThkCmd::DTI, 64ul, 0u, 0u);

template MtTypedArray<cPrioThkCode>::~MtTypedArray();

template MtTypedArray<cPrioThkCmd>::~MtTypedArray();

template MtTypedArray<cPrioThkCmd::cTmpResult>::~MtTypedArray();

template void nDDOIO::readMtArrayEx(MtDataReader&, MtTypedArray<cPrioThkCmd>&);

template cPrioThkCode* rTbl2<cPrioThkCode>::getData(unsigned int);

template bool rTbl2<cPrioThkCode>::load(MtStream&);

template bool rTbl2<cPrioThkCode>::loadCore(MtDataReader&);

template const cPrioThkCode* rTbl2<cPrioThkCode>::getData(unsigned int) const;

template unsigned int rTbl2<cPrioThkCode>::getDataNum() const;

template rTbl2<cPrioThkCode>::~rTbl2();

template void rTbl2<cPrioThkCode>::allocData(unsigned int);

