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

const MtDTI& cEnemyThinkName::cEnemyThink::getDTI() const {
    return cEnemyThinkName::cEnemyThink::DTI;
}

bool cEnemyThinkName::cEnemyThink::castUserFunc(cThinkMgrName::cThinkMgr* pThinkMgr, const kTHINKDATA& tbl, u32 funcNo, u32 value, MtObject* pMtObj) {
    if (pMtObj != nullptr) {
        return ::cEnemyThinkName::cEnemyThink::checkCommonScript(pThinkMgr, pMtObj, funcNo, value);
    } else {
        return false;
    }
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

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkCommonScript(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 funcNo, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkCommonScript")
    return {};
}

__attribute__((weak)) void* cEnemyThinkName::cEnemyThink::actCommonScript(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 funcNo, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::actCommonScript")
    return nullptr;
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkEmLevel(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkEmLevel")
    return {};
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkClimb(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkClimb")
    return {};
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkLessLifeTarget(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkLessLifeTarget")
    return {};
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkTargetBuff(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkTargetBuff")
    return {};
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkActiveEnemyCountL(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkActiveEnemyCountL")
    return {};
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkActiveEnemyCountS(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkActiveEnemyCountS")
    return {};
}

bool cEnemyThinkName::cEnemyThink::checkHoveringLevel(MtObject* pMtObj, u32 value) {
    // Approximate from the ELF
    bool b3_0;
    if (pMtObj != nullptr) {
        const MtDTI& t0 = pMtObj->getDTI();
        MT_CTSTR t2 = ::uEnemy::DTI.mName;
        const MT_CTSTR t3 = t0.mName;
        if (t2 != t3) {
            for (const MtDTI* v0_0 = &t0;;) {
                MtDTI* t4 = v0_0->mpParent;
                if (t4 != nullptr) {
                    MT_CTSTR t5 = t4->mName;
                    if (t2 != t5) {
                        v0_0 = t4;
                    } else {
                        break;
                    }
                } else {
                    b3_0 = false;
                    return b3_0;
                }
            }
            if (pMtObj == nullptr) {
                b3_0 = false;
                return b3_0;
            }
        }
    } else {
        b3_0 = false;
        return b3_0;
    }
    uEnemy* pEm = static_cast<uEnemy*>(pMtObj);
    cpFlightCtrl* t6 = pEm->mpFlightCtrl;
    if (t6 == nullptr) {
        b3_0 = false;
    } else {
        s32 t7 = t6->mHoveringLevelMax;
        uDDOModel* t8 = t6->mpModel;
        uDDOModel* t9 = t8->getTarget();
        if (t9 != nullptr) {
            unsigned int t11 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t9) + 16);
            if (((t11 & 7u) - 1u) <= 1u) {
                b3_0 = 50.0f > ::__builtin_fabsf((t9->mWmat.m[3].y + t6->mBaseHoverAltitude[static_cast<int>((static_cast<int>((static_cast<int>(value) <= -1) ? 0u : value) < t7) ? ((static_cast<int>(value) <= -1) ? 0u : value) : static_cast<unsigned int>(t7 - 1))]) - t6->mpModel->mWmat.m[3].y);
            } else {
                uDDOModel* t12 = t6->mpModel;
                const MtVector3& t13 = t12->getTargetPos();
                b3_0 = 50.0f > ::__builtin_fabsf((t13.y + t6->mBaseHoverAltitude[static_cast<int>((static_cast<int>((static_cast<int>(value) <= -1) ? 0u : value) < t7) ? ((static_cast<int>(value) <= -1) ? 0u : value) : static_cast<unsigned int>(t7 - 1))]) - t6->mpModel->mWmat.m[3].y);
            }
        } else {
            uDDOModel* t12 = t6->mpModel;
            const MtVector3& t13 = t12->getTargetPos();
            b3_0 = 50.0f > ::__builtin_fabsf((t13.y + t6->mBaseHoverAltitude[static_cast<int>((static_cast<int>((static_cast<int>(value) <= -1) ? 0u : value) < t7) ? ((static_cast<int>(value) <= -1) ? 0u : value) : static_cast<unsigned int>(t7 - 1))]) - t6->mpModel->mWmat.m[3].y);
        }
    }
    return b3_0;
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkReminderCount(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkReminderCount")
    return {};
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkJob04CsS(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkJob04CsS")
    return {};
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkWallBetweenTarget(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkWallBetweenTarget")
    return {};
}

__attribute__((weak)) bool cEnemyThinkName::cEnemyThink::checkLessLifeParty(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::checkLessLifeParty")
    return {};
}

__attribute__((weak)) void* cEnemyThinkName::cEnemyThink::actTraceInit(MtObject* pMtObj) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::actTraceInit")
    return nullptr;
}

__attribute__((weak)) void* cEnemyThinkName::cEnemyThink::actTrace(MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::actTrace")
    return nullptr;
}

void* cEnemyThinkName::cEnemyThink::actTraceJump(MtObject* pMtObj, u32 value) {
    // Approximate from the ELF
    if (pMtObj == nullptr) {
        return nullptr;
    } else {
        const MtDTI& t0 = pMtObj->getDTI();
        MT_CTSTR v0_1 = ::uEnemy::DTI.mName;
        if (v0_1 != t0.mName) {
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_0->mpParent == nullptr) {
                    return nullptr;
                } else {
                    if (v0_1 != v0_0->mpParent->mName) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
            if (pMtObj == nullptr) {
                return nullptr;
            }
        }
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(pMtObj);
    cpRootComponent* t1 = pEnemy->mComponentMgr.mpRootComponent;
    if (t1 != nullptr) {
        if (t1->find(::cpPathFinding::DTI, true, true) != nullptr) {
            cpEnemyThink* pCpEnemyThink = static_cast<cpEnemyThink*>(t1->find(::cpEnemyThink::DTI, true, true));
            if (pCpEnemyThink != nullptr) {
                static_cast<uDDOModel*>(pMtObj)->setTarget(static_cast<uDDOModel*>(nullptr));
                MtVector3 frame56;
                frame56.x = pCpEnemyThink->mTargetJumpPos.x;
                frame56.y = pCpEnemyThink->mTargetJumpPos.y;
                frame56.z = pCpEnemyThink->mTargetJumpPos.z;
                frame56.pad_ = 0.0f;
                static_cast<uDDOModel*>(pMtObj)->setTargetPos(frame56);
            }
        }
    }
    return nullptr;
}

__attribute__((weak)) void* cEnemyThinkName::cEnemyThink::actSetTargetDataNoBattlePoint(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value) {
    DDON_STUB("cEnemyThinkName::cEnemyThink::actSetTargetDataNoBattlePoint")
    return nullptr;
}

void* cEnemyThinkName::cEnemyThink::actSetStartThinkEnd(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value) {
    // Approximate from the ELF
    if (pThinkMgr != nullptr) {
        if (pMtObj != nullptr) {
            const MtDTI& t0 = pMtObj->getDTI();
            MT_CTSTR v0_1 = ::uEnemy::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (pMtObj != nullptr) {
                        uEnemy* pEnemy = static_cast<uEnemy*>(pMtObj);
                        ::cContextInterface::getEnemyStartWait(pEnemy->mContextInterface.mpContextInstance, pEnemy->mContextInterface.mpContextCharacter);
                        bool t1 = ::cContextInterface::getEnemyStartWait(pEnemy->mContextInterface.mpContextInstance, pEnemy->mContextInterface.mpContextCharacter);
                        ::cContextInterface::setEnemyStartWait(pEnemy->mContextInterface.mpContextInstance, pEnemy->mContextInterface.mpContextCharacter, false);
                        if (t1) {
                            ::cContextInterface::setEnemyStartWaitChange(pEnemy->mContextInterface.mpContextInstance, pEnemy->mContextInterface.mpContextCharacter, true);
                        }
                        pEnemy->mIsStartWait = false;
                    }
                    return nullptr;
                }
            }
        }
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

inline cEnemyThinkName::cEnemyThink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEnemyThinkName::cEnemyThink::MyDTI cEnemyThinkName::cEnemyThink::DTI("cEnemyThink", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* cEnemyThinkName::cEnemyThink::MyDTI::newInstance() const {
    return new (16u) ::cEnemyThinkName::cEnemyThink;
}

