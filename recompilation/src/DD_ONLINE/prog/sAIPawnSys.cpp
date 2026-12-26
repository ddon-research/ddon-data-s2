// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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
    if (sAIPawnSys::mpInstance == nullptr) sAIPawnSys::mpInstance = this;
    mAIPawnRotateNo = 1;
    mReqPawnOrder.elems[0] = 0u;
    mReqPawnOrder.elems[1] = 0u;
    mReqPawnOrder.elems[2] = 0u;
    mAIPawnOrderTargetTime = 0.0f;
    mAIPawnRotateDisable = false;
    mAIPawnRotateFourceUpdate = false;
    mAIPawnRotateTbl.elems[2] = 0u;
    mAIPawnRotateTbl.elems[3] = 0u;
    mAIPawnRotateTbl.elems[0] = 0u;
    mAIPawnRotateTbl.elems[1] = 0u;
    mpPawnOrderTarget = nullptr;
    mpPawnOwnerTargetOld = nullptr;
    mpPawnOwnerTarget = nullptr;
    mNetMsgPawnOrder = 0xffffffff;
    mNetMsgPawnPartyIndex = 0xffffffff;
    mNetMsgNgTimer = 0.0f;
    mAIPawnReqPartyInDeployLimit = 0.0f;
    mIsDispPawnTargetUi = false;
}

sAIPawnSys::~sAIPawnSys() {
    if (mpInstance == this) {
        mpInstance = nullptr;
    }
}

void sAIPawnSys::move() {
    mAIPawnRotateNo = mAIPawnRotateNo % 3u + 1u;
    mAIPawnRotateFourceUpdate = sMain::getInstance()->mDeltaTime >= 3.0f;
    mAIPawnRotateFourceUpdate = mAIPawnRotateFourceUpdate || mAIPawnRotateDisable;
    updatePawnOrder();
    if (mAIPawnReqPartyInDeployLimit > 0.0f) {
        mAIPawnReqPartyInDeployLimit -= sMain::getInstance()->mDeltaTime;
    }
    if (mpPawnOwnerTarget != nullptr && !mpPawnOwnerTarget->isEnable()) {
        mpPawnOwnerTarget = nullptr;
    }
    if (mpPawnOwnerTargetOld != nullptr && !mpPawnOwnerTargetOld->isEnable()) {
        mpPawnOwnerTargetOld = nullptr;
    }
    if (mpPawnOrderTarget != nullptr && !mpPawnOrderTarget->isEnable()) {
        mpPawnOrderTarget = nullptr;
    }
}

void sAIPawnSys::reset() {
    mpPawnWarpEpv.releasePtr();
    mpAIPawnSkillParamTbl.releasePtr();
    mpAIPawnParam.releasePtr();
    mpAIPawnOrderRes.releasePtr();
}

void sAIPawnSys::initGame() {
    rEffectProvider* p_res_epv = static_cast<rEffectProvider*>(sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_WARPEPV", 1u, false));
    rAIPawnSkillParamTbl* p_aps_res = reinterpret_cast<rAIPawnSkillParamTbl*>(p_res_epv);
    rFreeF32Tbl* p_res_prm = reinterpret_cast<rFreeF32Tbl*>(p_res_epv);
    rAIPawnOrder* p_pao_res = reinterpret_cast<rAIPawnOrder*>(p_res_epv);
    mpPawnWarpEpv.setPtr(p_res_epv);
    if (p_res_epv != nullptr) {
        p_res_epv->release();
        cResource* t0 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_SKL_PRM", 1u, false);
        mpAIPawnSkillParamTbl.setPtr(static_cast<rAIPawnSkillParamTbl*>(t0));
        if (t0 != nullptr) {
            t0->release();
            cResource* t1 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_INFO", 1u, false);
            mpAIPawnParam.setPtr(static_cast<rFreeF32Tbl*>(t1));
            if (t1 != nullptr) {
                t1->release();
                cResource* t2 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_ODR", 1u, false);
                mpAIPawnOrderRes.setPtr(static_cast<rAIPawnOrder*>(t2));
                if (t2 != nullptr) {
                    t2->release();
                }
                mReqPawnOrder.elems[0] = 0;
                mReqPawnOrder.elems[1] = 0;
                mReqPawnOrder.elems[2] = 0;
                mAIPawnOrderTargetTime = 0.0f;
                mAIPawnReqPartyInDeployLimit = 0.0f;
                mpPawnOrderTarget = nullptr;
                mpPawnOwnerTargetOld = nullptr;
                mpPawnOwnerTarget = nullptr;
            } else {
                cResource* t2 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_ODR", 1u, false);
                mpAIPawnOrderRes.setPtr(static_cast<rAIPawnOrder*>(t2));
                if (t2 != nullptr) {
                    t2->release();
                }
                mReqPawnOrder.elems[0] = 0;
                mReqPawnOrder.elems[1] = 0;
                mReqPawnOrder.elems[2] = 0;
                mAIPawnOrderTargetTime = 0.0f;
                mAIPawnReqPartyInDeployLimit = 0.0f;
                mpPawnOrderTarget = nullptr;
                mpPawnOwnerTargetOld = nullptr;
                mpPawnOwnerTarget = nullptr;
            }
        } else {
            cResource* t1 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_INFO", 1u, false);
            mpAIPawnParam.setPtr(static_cast<rFreeF32Tbl*>(t1));
            if (t1 != nullptr) {
                t1->release();
                cResource* t2 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_ODR", 1u, false);
                mpAIPawnOrderRes.setPtr(static_cast<rAIPawnOrder*>(t2));
                if (t2 != nullptr) {
                    t2->release();
                }
                mReqPawnOrder.elems[0] = 0;
                mReqPawnOrder.elems[1] = 0;
                mReqPawnOrder.elems[2] = 0;
                mAIPawnOrderTargetTime = 0.0f;
                mAIPawnReqPartyInDeployLimit = 0.0f;
                mpPawnOrderTarget = nullptr;
                mpPawnOwnerTargetOld = nullptr;
                mpPawnOwnerTarget = nullptr;
            } else {
                cResource* t2 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_ODR", 1u, false);
                mpAIPawnOrderRes.setPtr(static_cast<rAIPawnOrder*>(t2));
                if (t2 != nullptr) {
                    t2->release();
                }
                mReqPawnOrder.elems[0] = 0;
                mReqPawnOrder.elems[1] = 0;
                mReqPawnOrder.elems[2] = 0;
                mAIPawnOrderTargetTime = 0.0f;
                mAIPawnReqPartyInDeployLimit = 0.0f;
                mpPawnOrderTarget = nullptr;
                mpPawnOwnerTargetOld = nullptr;
                mpPawnOwnerTarget = nullptr;
            }
        }
    } else {
        cResource* t0 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_SKL_PRM", 1u, false);
        mpAIPawnSkillParamTbl.setPtr(static_cast<rAIPawnSkillParamTbl*>(t0));
        if (t0 != nullptr) {
            t0->release();
            cResource* t1 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_INFO", 1u, false);
            mpAIPawnParam.setPtr(static_cast<rFreeF32Tbl*>(t1));
            if (t1 != nullptr) {
                t1->release();
                cResource* t2 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_ODR", 1u, false);
                mpAIPawnOrderRes.setPtr(static_cast<rAIPawnOrder*>(t2));
                if (t2 != nullptr) {
                    t2->release();
                }
                mReqPawnOrder.elems[0] = 0;
                mReqPawnOrder.elems[1] = 0;
                mReqPawnOrder.elems[2] = 0;
                mAIPawnOrderTargetTime = 0.0f;
                mAIPawnReqPartyInDeployLimit = 0.0f;
                mpPawnOrderTarget = nullptr;
                mpPawnOwnerTargetOld = nullptr;
                mpPawnOwnerTarget = nullptr;
            } else {
                cResource* t2 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_ODR", 1u, false);
                mpAIPawnOrderRes.setPtr(static_cast<rAIPawnOrder*>(t2));
                if (t2 != nullptr) {
                    t2->release();
                }
                mReqPawnOrder.elems[0] = 0;
                mReqPawnOrder.elems[1] = 0;
                mReqPawnOrder.elems[2] = 0;
                mAIPawnOrderTargetTime = 0.0f;
                mAIPawnReqPartyInDeployLimit = 0.0f;
                mpPawnOrderTarget = nullptr;
                mpPawnOwnerTargetOld = nullptr;
                mpPawnOwnerTarget = nullptr;
            }
        } else {
            cResource* t1 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_INFO", 1u, false);
            mpAIPawnParam.setPtr(static_cast<rFreeF32Tbl*>(t1));
            if (t1 != nullptr) {
                t1->release();
                cResource* t2 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_ODR", 1u, false);
                mpAIPawnOrderRes.setPtr(static_cast<rAIPawnOrder*>(t2));
                if (t2 != nullptr) {
                    t2->release();
                }
                mReqPawnOrder.elems[0] = 0;
                mReqPawnOrder.elems[1] = 0;
                mReqPawnOrder.elems[2] = 0;
                mAIPawnOrderTargetTime = 0.0f;
                mAIPawnReqPartyInDeployLimit = 0.0f;
                mpPawnOrderTarget = nullptr;
                mpPawnOwnerTargetOld = nullptr;
                mpPawnOwnerTarget = nullptr;
            } else {
                cResource* t2 = sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_ODR", 1u, false);
                mpAIPawnOrderRes.setPtr(static_cast<rAIPawnOrder*>(t2));
                if (t2 != nullptr) {
                    t2->release();
                }
                mReqPawnOrder.elems[0] = 0;
                mReqPawnOrder.elems[1] = 0;
                mReqPawnOrder.elems[2] = 0;
                mAIPawnOrderTargetTime = 0.0f;
                mAIPawnReqPartyInDeployLimit = 0.0f;
                mpPawnOrderTarget = nullptr;
                mpPawnOwnerTargetOld = nullptr;
                mpPawnOwnerTarget = nullptr;
            }
        }
    }
}

void sAIPawnSys::clear() {
    clearPawnOrder();
}

void sAIPawnSys::getAIPawnRotateNo(u32* pDst) {
    if (pDst != nullptr) {
        releaseAIPawnRotateNo(pDst);
        lock();
        u32 min_idx = 1;
        for (u32 i = 2; i < 4; i++) {
            if (mAIPawnRotateTbl[i] < mAIPawnRotateTbl[min_idx]) {
                min_idx = i;
            }
        }
        mAIPawnRotateTbl[min_idx]++;
        unlock();
        *pDst = min_idx;
    }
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

void sAIPawnSys::reqPawnOrder(u32 order) {
    // Approximate from the ELF
    rAIPawnOrder* v0_10 = mpAIPawnOrderRes.mpPtr;
    if (v0_10 != nullptr) {
        u32 v0_11 = v0_10->getDataNum();
        if (v0_11 != 0) {
            for (unsigned int i0_12 = 0;;) {
                cAIPawnOrderParam* t0 = v0_10->getData(i0_12);
                if (t0->mID == order) {
                    if (t0 != nullptr) {
                        u32 t1 = t0->mOrderGroup;
                        if (t1 <= 2u) {
                            if (t0->mOrderType == 2) {
                                mIsDispPawnTargetUi = false;
                                if ((t0->mOrderAttrFlag & 0x780000u) == 0) {
                                    mIsDispPawnTargetUi = true;
                                }
                                mpPawnOrderTarget = calcPawnOrderTarget();
                                mAIPawnOrderTargetTime = t0->mEnableFrame;
                            }
                            mReqPawnOrder.elems[t1] = order;
                            sendPawnOrder(order);
                        }
                    }
                    return;
                } else {
                    if ((i0_12 + 1u) < v0_11) {
                        i0_12 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) uDDOModel* sAIPawnSys::calcPawnOrderTarget() {
    DDON_STUB("sAIPawnSys::calcPawnOrderTarget")
    return nullptr;
}

void sAIPawnSys::receivePawnOrder(u32 party_index, u32 order) {
    for (u32 i = 0; i < 8; i++) {
        const cContextInstHm* pContextHm = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pContextHm == nullptr) {
            continue;
        }
        if (cContextInterface::getPlCharacterId(pContextHm) != party_index) {
            continue;
        }
        if (cContextInterface::getStageNo(pContextHm, nullptr) != sGame::getInstance()->mStageNo) {
            continue;
        }
        MtString full_name;
        cGUIUtility::makeCharName(full_name, nGUIExt::NAME_TYPE_FULL_FULL, cContextInterface::getFirstName(pContextHm), cContextInterface::getLastName(pContextHm), nullptr);
        sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 223), 20, nullptr, true, full_name, nullptr, 0, order, 0, 0, nullptr, nullptr, nullptr, 0);
    }
}

void sAIPawnSys::sendPawnOrder(u32 order) {
    if (mNetMsgNgTimer > 0.0f) {
    } else {
        rAIPawnOrder* v0_11 = mpAIPawnOrderRes.mpPtr;
        if (v0_11 != nullptr) {
            u32 v0_10 = v0_11->getDataNum();
            if (v0_10 != 0) {
                for (unsigned int i0_3 = 0;;) {
                    cAIPawnOrderParam* t0 = v0_11->getData(i0_3);
                    if (t0->mID != order) {
                        if ((i0_3 + 1u) < v0_10) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    } else {
                        if (t0 != nullptr) {
                            if (sPlayerManager::getInstance()->mpMyPlayer != nullptr) {
                                mNetMsgPawnPartyIndex = cContextInterface::getPlCharacterId(sContextManager::getInstance()->getContextMyPlayer());
                                mNetMsgPawnOrder = order;
                                sGame::getInstance()->sendPawnOrder();
                                mNetMsgPawnPartyIndex = 0xFFFFFFFF;
                                mNetMsgPawnOrder = 0xFFFFFFFF;
                                mNetMsgNgTimer = 60.0f;
                            }
                        }
                        return;
                    }
                }
            }
        }
    }
}

void sAIPawnSys::setPawnOwnerTarget(uDDOModel* pOwner, uDDOModel* pTarget) {
    if (pOwner == nullptr) {
        return;
    }
    if (!pOwner->isMaster()) {
        return;
    }
    if (!pOwner->mIsPlayer) {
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

void sAIPawnSys::createPawnWarpEpv(uHuman* pModel, const MtVector3& ofsPos) {
    rEffectProvider* p_res_epv = mpPawnWarpEpv.mpPtr;
    if (p_res_epv != nullptr) {
        cpCharacterEdit* p_edit = pModel->mpCharacterEdit;
        f32 height = p_edit != nullptr ? p_edit->getHeightScale() : 1.0f;
        MtVector3 pos = ofsPos;
        pos.y += height * 120.0f;
        MtVector3 scale(height, height, height);
        sEffectExt::EfcParam param;
        param.setPos(pos);
        param.setScale(scale);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(p_res_epv, 0, 10, param, nullptr);
    }
}

cAIPawnSkillParamNode* sAIPawnSys::findAIPawnSkillParamNode(s32 job, s32 actNo) {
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

MtVector4 sAIPawnSys::getPawnPrmVec4(MT_CTSTR tag, const MtVector4& def) {
    rFreeF32Tbl* p_pw_info = mpAIPawnParam.getResPtr();
    if (p_pw_info != nullptr) {
        return p_pw_info->getTagVec4(tag, def);
    }
    return def;
}

void sAIPawnSys::createProperty(MtPropertyList& s) {
}

inline sAIPawnSys::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIPawnSys::MyDTI sAIPawnSys::DTI("sAIPawnSys", &::cSystem::DTI, 144ul, 0u, 0u);

sAIPawnSys* sAIPawnSys::mpInstance;

MtObject* sAIPawnSys::MyDTI::newInstance() const {
    return new (16u) sAIPawnSys;
}

