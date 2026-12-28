// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEnemyThink.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cAITargetInfo.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEvaluation.h"
#include "cGeneralPoint.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpContentsEnemy.h"
#include "cpEnemyThink.h"
#include "cpErosionEnemyBase.h"
#include "cpFlightCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpJob04.h"
#include "cpJob07.h"
#include "cpJob09.h"
#include "cpLayout.h"
#include "cpOcdCtrl.h"
#include "cpPathFinding.h"
#include "cpPawnThink.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpStateManager.h"
#include "cpjob10.h"
#include "nCastUtility.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sAI.h"
#include "sAIExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sContextManager.h"
#include "sEnemyManager.h"
#include "sFlag.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEm015720.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEnemyThinkName::cEnemyThink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEnemyThinkName::cEnemyThink::MyDTI cEnemyThinkName::cEnemyThink::DTI("cEnemyThink", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* cEnemyThinkName::cEnemyThink::MyDTI::newInstance() const {
    return new (16u) ::cEnemyThinkName::cEnemyThink;
}

bool cEnemyThinkName::cEnemyThink::castUserFunc(cThinkMgrName::cThinkMgr* pThinkMgr, const kTHINKDATA& tbl, u32 funcNo, u32 value, MtObject* pMtObj) {
    if (pMtObj != nullptr) {
        return ::cEnemyThinkName::cEnemyThink::checkCommonScript(pThinkMgr, pMtObj, funcNo, value);
    } else {
        return false;
    }
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkCommonScript(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 funcNo, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkCommonScript")
    return {};
}

bool cEnemyThinkName::cEnemyThink::checkEmLevel(MtObject* pMtObj, u32 value) {
    u32 lv;
    uEnemy* pEnemy = castObjEnemy(pMtObj);
    if (pEnemy != nullptr) {
        lv = pEnemy->getContextInterface().getLv();
    } else {
        uHuman* pHm = castObjHuman(pMtObj);
        if (pHm == nullptr) {
            return false;
        }
        cContextPlayerInfo* pInfo = pHm->getContextPlayerInfo();
        if (pInfo == nullptr) {
            return false;
        }
        nJobParam::cJobInfo jobInfo;
        jobInfo = pInfo->getJobInfo(pInfo->getCurrentJob());
        lv = jobInfo.getLv();
    }
    return lv >= value;
}

bool cEnemyThinkName::cEnemyThink::checkClimb(MtObject* pMtObj, u32 value) {
    bool result = false;
    u32 cnt = 0;
    uEnemy* pEnemy = castObjEnemy(pMtObj);
    if (pEnemy != nullptr) {
        cpComponent* pCpRoot = pEnemy->getRootComponent();
        if (pCpRoot != nullptr) {
            for (u32 i = 0; i < 8; i++) {
                const cContextInstHm* pCtx = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
                if (pCtx != nullptr && pCtx->isSync(true)) {
                    uHuman* pHm = sPlayerManager::getInstance()->getPlayerParty(cContextInterface::getMemberIndex(pCtx));
                    if (pHm != nullptr && pHm->isEnable() && pHm->getStateActionPtr() != nullptr && pHm->getStateActionPtr()->getStateNo() == cState::STATE_ENEMY_CLIMB) {
                        if (pHm->getClimbEnemyUId() == pEnemy->getUnitParam()) {
                            cnt++;
                        }
                    }
                }
            }
            if (cnt >= value) {
                result = true;
            }
        }
    }
    return result;
}

bool cEnemyThinkName::cEnemyThink::checkLessLifeTarget(MtObject* pMtObj, u32 value) {
    uDDOModel* pModel = getObjNewTarget(pMtObj);
    if (pModel != nullptr) {
        f32 hpMax = static_cast<f32>(pModel->getHpMaxRoot());
        f32 per = hpMax != 0.0f ? static_cast<f32>(pModel->getHpRoot()) / hpMax * 100.0f : 0.0f;
        if (per < value) {
            return true;
        }
    }
    return false;
}

bool cEnemyThinkName::cEnemyThink::checkTargetBuff(MtObject* pMtObj, u32 value) {
    bool result = false;
    uDDOModel* pModel = getObjNewTarget(pMtObj);
    if (pModel != nullptr && pModel->isCharacter()) {
        cpOcdCtrl* pOcd = pModel->getOcdCtrl();
        if (pOcd != nullptr) {
            result = pOcd->isOcdActive(value);
        }
    }
    return result;
}

bool cEnemyThinkName::cEnemyThink::checkActiveEnemyCountL(MtObject* pMtObj, u32 value) {
    bool ret = false;
    u32 activeCount = 0;
    uEnemy* pEm = castObjEnemy(pMtObj);
    if (pEm != nullptr) {
        nLayout::stLayoutID lotId;
        if (pEm->getLayoutPtr() != nullptr) {
            lotId = pEm->getLayoutPtr()->getLayoutId();
        }
        for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
            uDDOModel* pMod = static_cast<uDDOModel*>(sEnemyManager::getInstance()->getUnitDirect(i).mpUnit);
            if (pMod != nullptr && pMod->isEnable() && pMod != pEm) {
                if (pMod->isEnemy()) {
                    uEnemy* pOther = static_cast<uEnemy*>(pMod);
                    if (pOther->getEnemyEnumID() != pEm->getEnemyEnumID()) {
                        if (pOther->getLayoutPtr() != nullptr) {
                            if (lotId == pOther->getLayoutPtr()->getLayoutId()) {
                                if (!pOther->getEnemyWaitting()) {
                                    activeCount++;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (activeCount >= value) {
            ret = true;
        }
    }
    return ret;
}

bool cEnemyThinkName::cEnemyThink::checkActiveEnemyCountS(MtObject* pMtObj, u32 value) {
    bool ret = false;
    u32 activeCount = 0;
    uEnemy* pEm = castObjEnemy(pMtObj);
    if (pEm != nullptr) {
        nLayout::stLayoutID lotId;
        if (pEm->getLayoutPtr() != nullptr) {
            lotId = pEm->getLayoutPtr()->getLayoutId();
        }
        for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
            uDDOModel* pMod = static_cast<uDDOModel*>(sEnemyManager::getInstance()->getUnitDirect(i).mpUnit);
            if (pMod != nullptr && pMod->isEnable() && pMod != pEm) {
                if (pMod->isEnemy()) {
                    uEnemy* pOther = static_cast<uEnemy*>(pMod);
                    if (pOther->getEnemyEnumID() != pEm->getEnemyEnumID()) {
                        if (pOther->getLayoutPtr() != nullptr) {
                            if (lotId == pOther->getLayoutPtr()->getLayoutId()) {
                                if (!pOther->getEnemyWaitting()) {
                                    activeCount++;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (activeCount <= value) {
            ret = true;
        }
    }
    return ret;
}

bool cEnemyThinkName::cEnemyThink::checkHoveringLevel(MtObject* pMtObj, u32 value) {
    bool ret = false;
    uEnemy* pEm = castObjEnemy(pMtObj);
    if (pEm != nullptr) {
        if (pEm->mpFlightCtrl != nullptr) {
            ret = pEm->mpFlightCtrl->checkAltitudeHoveringLevel(value);
        }
    }
    return ret;
}

bool cEnemyThinkName::cEnemyThink::checkReminderCount(MtObject* pMtObj, u32 value) {
    bool ret = false;
    u32 count = value >> 24;
    u32 liveCount = 0;
    uEnemy* pEm = castObjEnemy(pMtObj);
    if (pEm != nullptr) {
    nLayout::stLayoutID lotId;
    if (pEm->getLayoutPtr() != nullptr) {
        lotId = pEm->getLayoutPtr()->mLayoutId;
    }
    for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
        uDDOModel* pMod = static_cast<uDDOModel*>(sEnemyManager::getInstance()->getUnitDirect(i).mpUnit);
        if (pMod == nullptr || !pMod->isEnable() || pMod == pEm) {
            continue;
        }
        if (pMod->isEnemy()) {
            uEnemy* pOther = static_cast<uEnemy*>(pMod);
            if (pOther->getEnemyEnumID() == pEm->getEnemyEnumID()) {
                continue;
            }
            if (value & 0x10000) {
                if (pOther->isEnemyGroup(static_cast<nEnemy::ENEMY_GROUP>(value & 0xffff))) {
                    liveCount++;
                }
            } else if (value & 0x100000) {
                if (pOther->getEnemyEnumID() == (value & 0xffff)) {
                    liveCount++;
                }
            } else if (pOther->getLayoutPtr() != nullptr) {
                if (lotId == pOther->getLayoutPtr()->mLayoutId) {
                    liveCount++;
                }
            }
        }
        if (pMod->isHumanEnemy()) {
            uHumanEnemy* pOther = static_cast<uHumanEnemy*>(pMod);
            if (pOther->getEnemyEnumID() == pEm->getEnemyEnumID()) {
                continue;
            }
            if (value & 0x10000) {
                nEnemy::ENEMY_GROUP grp = static_cast<nEnemy::ENEMY_GROUP>(value & 0xffff);
                if (grp == nEnemy::EM_GRP_HUMAN && static_cast<u32>(pOther->getEnemyEnumID()) >= nEnemy::EM_HUMAN_START && static_cast<u32>(pOther->getEnemyEnumID()) < nEnemy::EM_HUMAN_END) {
                    liveCount++;
                }
            } else if (value & 0x100000) {
                if (pOther->getEnemyEnumID() == (value & 0xffff)) {
                    liveCount++;
                }
            } else if (pOther->getLayoutPtr() != nullptr) {
                if (lotId == pOther->getLayoutPtr()->mLayoutId) {
                    liveCount++;
                }
            }
        }
    }
    if (liveCount <= count) {
        ret = true;
    }
    }
    return ret;
}

bool cEnemyThinkName::cEnemyThink::checkJob04CsS(MtObject* pMtObj, u32 value) {
    uHuman* pHm = castObjHuman(pMtObj);
    if (pHm != nullptr && pHm->isHumanEnemy() && pHm->getJob() == nHuman::JOB_ID_04) {
        if (pHm->mpJob04->isAttackCircle() || pHm->mpJob04->isDefenceCircle() || pHm->mpJob04->isIronField()) {
            return true;
        }
    }
    return false;
}

bool cEnemyThinkName::cEnemyThink::checkWallBetweenTarget(MtObject* pMtObj, u32 value) {
    uCharacter* pChar = castObjCharacter(pMtObj);
    if (pChar != nullptr) {
    uModel::Joint* pJnt = pChar->getJointFromNo(0);
    MtVector3 myPos = pJnt ? pJnt->getWorldPos() : pChar->getWorldPos();
    MtVector3 tgtPos = pChar->getTargetPos();
    uDDOModel* pTgt = pChar->getTarget();
    if (pTgt != nullptr) {
        pJnt = pTgt->getJointFromNo(0);
        tgtPos = pJnt ? pJnt->getWorldPos() : pTgt->getWorldPos();
    }
    MtVector3 dist = tgtPos - myPos;
    f32 len = dist.length();
    if (len > value) {
        dist = dist.normalize();
        dist *= value;
        tgtPos = myPos + dist;
    }
    MtLineSegment line(myPos, tgtPos);
    sCollision::Param Param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    Param.setCollisionTarget(1, pChar->getScrCollisionPtr()->getFilter(), 1, true);
    if (sCollision::getInstance()->isIntersect(line, Param)) {
        return true;
    }
    }
    return false;
}

bool cEnemyThinkName::cEnemyThink::checkLessLifeParty(MtObject* pMtObj, u32 value) {
    bool ret = false;
    uHuman* p_hm = castObjHuman(pMtObj);
    if (p_hm != nullptr) {
        cpPawnThink* p_pw_think = p_hm->getPawnThinkPtr();
        if (p_pw_think != nullptr) {
            const cAITargetInfoArray& party_list = p_pw_think->getPrioThinkPartyList();
            for (u32 i = 0; i < party_list.length(); i++) {
                cAITargetInfo* pInfo = party_list.at(i);
                if (pInfo != nullptr) {
                    uDDOModel* pModel = pInfo->getTargetUnit<uDDOModel>();
                    if (pModel != nullptr) {
                        f32 hpMax = static_cast<f32>(pModel->getHpMaxRoot());
                        f32 per = hpMax != 0.0f ? static_cast<f32>(pModel->getHpRoot()) / hpMax * 100.0f : 0.0f;
                        if (per < value) {
                            ret = true;
                            break;
                        }
                    }
                }
            }
        }
    }
    return ret;
}

void* cEnemyThinkName::cEnemyThink::castUserFuncExec(cThinkMgrName::cThinkMgr* pThinkMgr, const kTHINKDATA& tbl, u32 funcNo, u32 value, MtObject* pMtObj) {
    if (funcNo > 499u) {
        if (pMtObj != nullptr) {
            if (funcNo > 999u) {
                ::cEnemyThinkName::cEnemyThink::actCommonScript(pThinkMgr, pMtObj, funcNo, value);
            }
        }
    }
    return nullptr;
}

__attribute__((weak)) void* cEnemyThinkName::cEnemyThink::actCommonScript(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 funcNo, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::actCommonScript")
    return nullptr;
}

void* cEnemyThinkName::cEnemyThink::actTraceInit(MtObject* pMtObj) {
    uEnemy* pEnemy = castObjEnemy(pMtObj);
    if (pEnemy == nullptr) {
        return nullptr;
    }
    cpPathFinding* pCpPath = nullptr;
    cpComponent* pCpRoot = pEnemy->getRootComponent();
    if (pCpRoot != nullptr) {
        pCpPath = static_cast<cpPathFinding*>(pCpRoot->find(cpPathFinding::DTI, true, true));
    }
    if (pCpPath == nullptr) {
        return nullptr;
    }
    cpEnemyThink* pCpEnemyThink = nullptr;
    if (pCpRoot != nullptr) {
        pCpEnemyThink = static_cast<cpEnemyThink*>(pCpRoot->find(cpEnemyThink::DTI, true, true));
    }
    if (pCpEnemyThink == nullptr) {
        return nullptr;
    }
    const MtVector3 targetPos(pEnemy->getTargetPos());
    MtVector3 nextPos(MtVector3::Zero);
    f32 nextDir = 0.0f;
    pCpPath->setTraceRange(50.0f);
    u32 trace_result = pCpPath->trace(targetPos, nextPos, nextDir);
    switch (trace_result) {
    case 0:
    case 1:
        pEnemy->setTraceEnd(false);
        break;
    }
    return nullptr;
}

__attribute__((weak)) void* cEnemyThinkName::cEnemyThink::actTrace(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::actTrace")
    return nullptr;
}

void* cEnemyThinkName::cEnemyThink::actTraceJump(MtObject* pMtObj, u32 value) {
    uEnemy* pEnemy = castObjEnemy(pMtObj);
    if (pEnemy == nullptr) {
        return nullptr;
    }
    cpPathFinding* pCpPath = nullptr;
    cpComponent* pCpRoot = pEnemy->getRootComponent();
    if (pCpRoot != nullptr) {
        pCpPath = static_cast<cpPathFinding*>(pCpRoot->find(cpPathFinding::DTI, true, true));
        if (pCpPath == nullptr) {
            return nullptr;
        }
        cpEnemyThink* pCpEnemyThink = static_cast<cpEnemyThink*>(pCpRoot->find(cpEnemyThink::DTI, true, true));
        if (pCpEnemyThink != nullptr) {
            pEnemy->setTarget(nullptr);
            pEnemy->setTargetPos(pCpEnemyThink->getTargetJumpPos());
        }
    }
    return nullptr;
}

__attribute__((weak)) void* cEnemyThinkName::cEnemyThink::actSetTargetDataNoBattlePoint(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::actSetTargetDataNoBattlePoint")
    return nullptr;
}

void* cEnemyThinkName::cEnemyThink::actSetStartThinkEnd(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value) {
    if (pThinkMgr == nullptr || pMtObj == nullptr) {
        return nullptr;
    }
    uEnemy* pEnemy = castObjEnemy(pMtObj);
    if (pEnemy != nullptr) {
        pEnemy->setStartWait(false, true);
    }
    return nullptr;
}

void* cEnemyThinkName::cEnemyThink::actStartWaitEnemy(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj) {
    bool isNotEnemy = false;
    uEnemy* pEnemy = castObjEnemy(pMtObj);
    if (pEnemy == nullptr) {
        uHumanEnemy* pEmHm = static_cast<uHumanEnemy*>(pMtObj->cast(uHumanEnemy::DTI));
        if (pEmHm != nullptr) {
            isNotEnemy = true;
        }
    }
    if (isNotEnemy) {
        for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
            uDDOModel* pEm = sEnemyManager::getInstance()->getUnit<uDDOModel>(i);
            if (pEm != nullptr && pEm->isEnemy()) {
                static_cast<uEnemy*>(pEm)->setEnemyWaitting(false, true);
            }
        }
    }
    return nullptr;
}

const MtDTI& cEnemyThinkName::cEnemyThink::getDTI() const {
    return cEnemyThinkName::cEnemyThink::DTI;
}

