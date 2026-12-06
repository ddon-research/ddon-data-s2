// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sAIPawnSys.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCRC.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpCharacterEdit.h"
#include "cpPawnThink.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "rAIPawnOrder.h"
#include "rAIPawnSkillParam.h"
#include "rEffectProvider.h"
#include "rFreeF32Tbl.h"
#include "../../XFramework/rGUIMessage.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sChat.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sAIPawnSys::getDTI() const {
    return sAIPawnSys::DTI;
}

void* sAIPawnSys::operator new(size_t sz, u32 align) {
    return sAIPawnSys::getAllocator()->memAlloc(sz, align, sAIPawnSys::DTI.getID());
}

sAIPawnSys::sAIPawnSys() {
    DDON_STUB("sAIPawnSys::sAIPawnSys")
    /* stub */
}

sAIPawnSys::~sAIPawnSys() {
    DDON_STUB("sAIPawnSys::~sAIPawnSys")
    /* stub */
}

__attribute__((weak)) void sAIPawnSys::move() {
    DDON_STUB("sAIPawnSys::move")
    /* stub */
}

__attribute__((weak)) void sAIPawnSys::reset() {
    DDON_STUB("sAIPawnSys::reset")
    /* stub */
}

__attribute__((weak)) void sAIPawnSys::initGame() {
    DDON_STUB("sAIPawnSys::initGame")
    /* stub */
}

void sAIPawnSys::clear() {
    clearPawnOrder();
}

__attribute__((weak)) void sAIPawnSys::getAIPawnRotateNo(u32* pDst) {
    DDON_STUB("sAIPawnSys::getAIPawnRotateNo")
    /* stub */
}

bool sAIPawnSys::isAIPawnRotateEnable(u32 no) const {
    if ((no - 1u) <= 2u) {
        if (!mAIPawnRotateFourceUpdate) {
            return mAIPawnRotateNo == no;
        }
    }
    return true;
}

void sAIPawnSys::releaseAIPawnRotateNo(u32* pDst) {
    // Approximate from the ELF
    if (pDst == nullptr) {
        return;
    }
    u32 t0 = *pDst;
    if ((t0 - 1u) > 2u) {
        *pDst = 0;
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        if (mAIPawnRotateTbl.elems[(t0 <= 3u) ? t0 : 0u] != 0) {
            mAIPawnRotateTbl.elems[(t0 <= 3u) ? t0 : 0u] = mAIPawnRotateTbl.elems[(t0 <= 3u) ? t0 : 0u] - 1u;
        }
        *pDst = 0;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

__attribute__((weak)) void sAIPawnSys::updatePawnOrder() {
    DDON_STUB("sAIPawnSys::updatePawnOrder")
    /* stub */
}

u32 sAIPawnSys::getPawnOrderNum() const {
    if (mpAIPawnOrderRes.mpPtr != nullptr) {
        return mpAIPawnOrderRes.mpPtr->getDataNum();
    } else {
        return 0;
    }
}

cAIPawnOrderParam* sAIPawnSys::getPawnOrderFormId(u32 id) {
    // Approximate from the ELF
    rAIPawnOrder* p_ptr = mpAIPawnOrderRes.mpPtr;
    cAIPawnOrderParam* v1_0;
    if (p_ptr == nullptr) {
        v1_0 = nullptr;
    } else {
        u32 num = p_ptr->getDataNum();
        if (num == 0) {
            v1_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cAIPawnOrderParam* p_prm = p_ptr->getData(i0_2);
                if (p_prm->mID == id) {
                    v1_0 = p_prm;
                    break;
                } else {
                    if ((i0_2 + 1u) < num) {
                        i0_2 += 1u;
                    } else {
                        v1_0 = nullptr;
                        break;
                    }
                }
            }
        }
    }
    return v1_0;
}

uDDOModel* sAIPawnSys::getPawnOrderTarget() {
    return mpPawnOrderTarget;
}

__attribute__((weak)) void sAIPawnSys::reqPawnOrder(u32 order) {
    DDON_STUB("sAIPawnSys::reqPawnOrder")
    /* stub */
}

__attribute__((weak)) uDDOModel* sAIPawnSys::calcPawnOrderTarget() {
    DDON_STUB("sAIPawnSys::calcPawnOrderTarget")
    return nullptr;
}

__attribute__((weak)) void sAIPawnSys::receivePawnOrder(u32 party_index, u32 order) {
    DDON_STUB("sAIPawnSys::receivePawnOrder")
    /* stub */
}

__attribute__((weak)) void sAIPawnSys::sendPawnOrder(u32 order) {
    DDON_STUB("sAIPawnSys::sendPawnOrder")
    /* stub */
}

void sAIPawnSys::setPawnOwnerTarget(uDDOModel* pOwner, uDDOModel* pTarget) {
    if (pOwner == nullptr) {
        return;
    }
    if (!pOwner->isMaster()) {
        return;
    }
    if ((pOwner->mUnitId & 8u) == 0) {
        return;
    }
    if (pTarget == mpPawnOwnerTarget) {
        return;
    }
    if (pTarget != nullptr) {
        if (pTarget->mGpCategoy == 2) {
            mpPawnOwnerTargetOld = mpPawnOwnerTarget;
            mpPawnOwnerTarget = pTarget;
        }
    } else {
        mpPawnOwnerTargetOld = mpPawnOwnerTarget;
        mpPawnOwnerTarget = pTarget;
    }
}

uDDOModel* sAIPawnSys::getPawnOwnerTarget() {
    return mpPawnOwnerTarget;
}

uDDOModel* sAIPawnSys::getPawnOwnerTargetOld() {
    return mpPawnOwnerTargetOld;
}

__attribute__((weak)) bool sAIPawnSys::isPawnGroupThinkEnableAct(uCharacter& chara, u32 groupThinkID) {
    DDON_STUB("sAIPawnSys::isPawnGroupThinkEnableAct")
    return {};
}

__attribute__((weak)) void sAIPawnSys::createPawnWarpEpv(uHuman* pModel, const MtVector3& ofsPos) {
    DDON_STUB("sAIPawnSys::createPawnWarpEpv")
    /* stub */
}

cAIPawnSkillParamNode* sAIPawnSys::findAIPawnSkillParamNode(s32 job, s32 actNo) {
    // Approximate from the ELF
    rAIPawnSkillParamTbl* p_aps_res = mpAIPawnSkillParamTbl.mpPtr;
    cAIPawnSkillParamNode* v2_10;
    if (p_aps_res == nullptr) {
        v2_10 = nullptr;
    } else {
        u32 num = p_aps_res->getDataNum();
        if (num == 0) {
            v2_10 = nullptr;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cAIPawnSkillParamNode* t0 = p_aps_res->getData(i0_3);
                if (t0 != nullptr) {
                    if (actNo == t0->getActionNo()) {
                        if (t0->mJob == 255) {
                            v2_10 = t0;
                            break;
                        } else {
                            if (t0->mJob == job) {
                                v2_10 = t0;
                                break;
                            }
                        }
                    }
                }
                if ((i0_3 + 1u) < num) {
                    i0_3 += 1u;
                } else {
                    v2_10 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_10;
}

void sAIPawnSys::reqPartyInDeploy() {
    mAIPawnReqPartyInDeployLimit = 900.0f;
}

bool sAIPawnSys::isPartyInDeploy() const {
    return mAIPawnReqPartyInDeployLimit > 0.0f;
}

void sAIPawnSys::resetPartyInDeploy() {
    mAIPawnReqPartyInDeployLimit = 0.0f;
}

f32 sAIPawnSys::getPawnPrmF32(MT_CTSTR tag, f32 def) {
    rFreeF32Tbl* p_pw_info = mpAIPawnParam.mpPtr;
    if (p_pw_info != nullptr) {
        return p_pw_info->getTagF32(MtCRC::getCRC(tag, 0xFFFFFFFFu), def);
    } else {
        return def;
    }
}

MtVector3 sAIPawnSys::getPawnPrmVec3(MT_CTSTR tag, const MtVector3& def) {
    rFreeF32Tbl* p_pw_info = mpAIPawnParam.mpPtr;
    if (p_pw_info != nullptr) {
        return p_pw_info->getTagVec3(MtCRC::getCRC(tag, 0xFFFFFFFFu), def);
    } else {
        return def;
    }
}

__attribute__((weak)) MtVector4 sAIPawnSys::getPawnPrmVec4(MT_CTSTR tag, const MtVector4& def) {
    DDON_STUB("sAIPawnSys::getPawnPrmVec4")
    __builtin_unreachable();
}

__attribute__((weak)) void sAIPawnSys::createProperty(MtPropertyList& s) {
}

inline sAIPawnSys::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIPawnSys::MyDTI sAIPawnSys::DTI("sAIPawnSys", &::cSystem::DTI, 144ul, 0u, 0u);

sAIPawnSys* sAIPawnSys::mpInstance;

__attribute__((weak)) MtObject* sAIPawnSys::MyDTI::newInstance() const {
    DDON_STUB("sAIPawnSys::MyDTI::newInstance")
    return nullptr;
}

