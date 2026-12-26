// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uEm015720.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cState.h"
#include "cStateEm015720.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEnemySbc.h"
#include "cpHpDamageCtrl.h"
#include "cpMotionSe.h"
#include "cpOcdCtrl.h"
#include "cpRootComponent.h"
#include "cpStateManager.h"
#include "cpStatusChange.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "sObjCondition.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEm4LegL.h"
#include "uEnemy.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEm015720LegCtrl::getDTI() const {
    return cEm015720LegCtrl::DTI;
}

void cEm015720LegCtrl::update() {
    updateSubHpStep(mEm015720LegInfoArray.elems[0]);
    if (mEm015720LegInfoArray.elems[0].stepNo != 0) {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[0].mRegionNo - 1), mEm015720LegInfoArray.elems[0].stepNo - 1u);
    } else {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[0].mRegionNo - 1), 0u);
    }
    updateSubHpStep(mEm015720LegInfoArray.elems[1]);
    if (mEm015720LegInfoArray.elems[1].stepNo != 0) {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[1].mRegionNo - 1), mEm015720LegInfoArray.elems[1].stepNo - 1u);
    } else {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[1].mRegionNo - 1), 0u);
    }
    updateSubHpStep(mEm015720LegInfoArray.elems[2]);
    if (mEm015720LegInfoArray.elems[2].stepNo != 0) {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[2].mRegionNo - 1), mEm015720LegInfoArray.elems[2].stepNo - 1u);
    } else {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[2].mRegionNo - 1), 0u);
    }
    updateSubHpStep(mEm015720LegInfoArray.elems[3]);
    if (mEm015720LegInfoArray.elems[3].stepNo != 0) {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[3].mRegionNo - 1), mEm015720LegInfoArray.elems[3].stepNo - 1u);
    } else {
        mpEnemy->mpDDMrlMgr->requestMaterialAnimationLevel(static_cast<u32>(mEm015720LegInfoArray.elems[3].mRegionNo - 1), 0u);
    }
}

__attribute__((weak)) void cEm015720LegCtrl::updateSubHpStep(cEm015720LegCtrl::cEm015720LegInfo& info) {
    DDON_STUB("cEm015720LegCtrl::updateSubHpStep")
    /* stub */
}

MtObject* cEm015720LegCtrl::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cEm015720LegCtrl;
}

const MtDTI& uEm015720::getDTI() const {
    return uEm015720::DTI;
}

__attribute__((weak)) void uEm015720::setup() {
    DDON_STUB("uEm015720::setup")
    /* stub */
}

void uEm015720::kill() {
    if (mCarapaceLoopStopSe != -1) {
        if (mpMotionSe != nullptr) {
            rSoundRequest* t0 = mpMotionSe->getRequest(0u);
            if (t0 != nullptr) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(t0, static_cast<u32>(mCarapaceLoopStopSe), reinterpret_cast<uintptr>(this), static_cast<const uCoord*>(this), 73, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            }
            mCarapaceLoopStopSe = -1;
            if (mpEfcHandleCarapace != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCarapace, 1u);
                mpEfcHandleCarapace = nullptr;
            }
            this->uEnemy::kill();
        } else {
            mCarapaceLoopStopSe = -1;
            if (mpEfcHandleCarapace != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCarapace, 1u);
                mpEfcHandleCarapace = nullptr;
            }
            this->uEnemy::kill();
        }
    } else {
        if (mpEfcHandleCarapace != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCarapace, 1u);
            mpEfcHandleCarapace = nullptr;
        }
        this->uEnemy::kill();
    }
}

__attribute__((weak)) void uEm015720::update() {
    DDON_STUB("uEm015720::update")
    /* stub */
}

void uEm015720::updatePtr() {
    this->uEnemy::updatePtr();
}

void uEm015720::updateEfcHandle() {
    this->uDDOModel::updateEfcHandle();
    if (mpEfcHandleCarapace == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleCarapace)) {
        return;
    }
    mpEfcHandleCarapace->mpOwner = nullptr;
    mpEfcHandleCarapace = nullptr;
}

u32 uEm015720::subActSelectDmgChanceDown(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (!isDead()) {
        if (getEnemyID() != 0x15721) {
            if (getEnemyID() == 0x80600) {
                cContextInstance* pCon = getContextInst();
                if (pCon != nullptr) {
                    if (this->uDDOModel::mIsEnemy) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pCon) + 2992)) == 3) {
                            return static_cast<u32>(((mObjStatus & 2ul) == 0) ? 16392 : 16395);
                        } else {
                            return static_cast<unsigned int>((((mObjStatus & 2ul) >> 1) * 3ul) + 16384ul);
                        }
                    } else {
                        return static_cast<unsigned int>(((static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8944)) & 2) >> 1) * 3ul) + 16384ul);
                    }
                } else {
                    return static_cast<unsigned int>(((static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8944)) & 2) >> 1) * 3ul) + 16384ul);
                }
            } else {
                return static_cast<unsigned int>(((static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8944)) & 2) >> 1) * 3ul) + 16384ul);
            }
        } else {
            cContextInstance* pCon = getContextInst();
            if (pCon != nullptr) {
                if (this->uDDOModel::mIsEnemy) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pCon) + 2992)) == 3) {
                        return static_cast<u32>(((mObjStatus & 2ul) == 0) ? 16392 : 16395);
                    } else {
                        return static_cast<unsigned int>((((mObjStatus & 2ul) >> 1) * 3ul) + 16384ul);
                    }
                } else {
                    return static_cast<unsigned int>(((static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8944)) & 2) >> 1) * 3ul) + 16384ul);
                }
            } else {
                return static_cast<unsigned int>(((static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8944)) & 2) >> 1) * 3ul) + 16384ul);
            }
        }
    } else {
        return 8246;
    }
}

__attribute__((weak)) void uEm015720::createComponent() {
    DDON_STUB("uEm015720::createComponent")
    /* stub */
}

void uEm015720::setupComponentPtr() {
    this->uEnemy::setupComponentPtr();
    mpEnemySbc = static_cast<cpEnemySbc*>(mComponentMgr.getRootComponent()->find(cpEnemySbc::DTI, true, true));
    mpEm015720StateManager = static_cast<cpStateManager*>(mComponentMgr.getRootComponent()->find("StateEm015720", true));
}

__attribute__((weak)) void uEm015720::setupActionList() {
    DDON_STUB("uEm015720::setupActionList")
    /* stub */
}

void uEm015720::callbackChanceDown() {
    this->uEnemy::callbackChanceDown();
    if (isAbnormalConditionActive(8193u)) {
        recoverAbnormalCondition(8193u);
    }
    if (isAbnormalConditionActive(8194u)) {
        recoverAbnormalCondition(8194u);
    }
    if (isAbnormalConditionActive(8195u)) {
        recoverAbnormalCondition(8195u);
    }
    if (isAbnormalConditionActive(8196u)) {
        recoverAbnormalCondition(8196u);
    }
    if (!isAbnormalConditionActive(8197u)) {
        return;
    }
    recoverAbnormalCondition(8197u);
}

void uEm015720::callbackRegionBreakMasterSlave(u32 regionNo) {
    this->uEnemy::callbackRegionBreakMasterSlave(regionNo);
    if (regionNo != 7) {
        return;
    }
    if (mpEnemySbc == nullptr) {
        return;
    }
    if (!mpEnemySbc->getIsSetSbc()) {
        return;
    }
    mpEnemySbc->setTarasukSBCPartsOff();
}

void uEm015720::setEnemySbc(bool flag) {
    if (mpEnemySbc != nullptr) {
        mpEnemySbc->setEnemySbc(flag);
    }
    if (flag) {
        if (isDead(7u)) {
            if (mpEnemySbc != nullptr) {
                if (mpEnemySbc->getIsSetSbc()) {
                    mpEnemySbc->setTarasukSBCPartsOff();
                }
            }
        }
    }
    mSbcRno = static_cast<u32>((flag <= false) ? 2 : 1);
    mSBCCollisionWaitCount = 0;
}

void uEm015720::setSbcPosAngle(MtVector3& pos, MtVector3& angle) {
    if (mpEnemySbc == nullptr) {
        return;
    }
    mpEnemySbc->setSbcPosAngle(pos, angle);
}

void uEm015720::updateSBC() {
    unsigned int i0_3;
    if (mSbcRno == 2) {
        if (mpEnemySbc != nullptr) {
            if (!mpEnemySbc->isSbcActive(0u)) {
                if (mSBCCollisionWaitCount <= 4u) {
                    mSBCCollisionWaitCount = mSBCCollisionWaitCount + 1u;
                    return;
                } else {
                    mSbcRno = 0;
                    mSBCCollisionWaitCount = 0;
                    i0_3 = 0;
                }
            } else {
                return;
            }
        } else {
            if (mSBCCollisionWaitCount <= 4u) {
                mSBCCollisionWaitCount = mSBCCollisionWaitCount + 1u;
                return;
            } else {
                mSbcRno = 0;
                mSBCCollisionWaitCount = 0;
                i0_3 = 0;
            }
        }
    } else {
        if (mSbcRno == 1) {
            if (mpEnemySbc != nullptr) {
                if (mpEnemySbc->isSbcActive(0u)) {
                    if (mSBCCollisionWaitCount <= 4u) {
                        mSBCCollisionWaitCount = mSBCCollisionWaitCount + 1u;
                        return;
                    } else {
                        mSbcRno = 0;
                        mSBCCollisionWaitCount = 0;
                        i0_3 = 0;
                    }
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    }
    for (;;) {
        uHuman* t0 = sPlayerManager::getInstance()->getPlayerParty(static_cast<s32>(i0_3));
        if (t0 != nullptr) {
            if (!t0->isMaster()) {
                break;
            } else {
                t0->requestSafePosSetLand();
            }
        }
        if ((i0_3 + 1u) <= 7u) {
            i0_3 += 1u;
        } else {
            break;
        }
    }
}

void uEm015720::callbackChangeAction(cpActionManager* pAct) {
    // Approximate from the ELF
    if (getActMgrPtr() == nullptr) {
        return;
    }
    if ((getActMgrPtr()->mRequestActNo - 16385u) <= 12u) {
        if (((4369u >> ((getActMgrPtr()->mRequestActNo - 16385u) & 31u)) & 1u) != 0) {
            mpEm015720StateManager->setState(1);
        } else {
            mpEm015720StateManager->setState(0);
        }
    } else {
        mpEm015720StateManager->setState(0);
    }
}

u32 uEm015720::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    // Approximate from the ELF
    u32 t0 = this->uEnemy::replaceCollisionAttr(attr, pCollNode);
    return ((((mObjStatus & 0x80000000ul) == 0) || ((t0 & 64u) == 0)) == false) ? (t0 & 0xFFFFFFBFu) : t0;
}

__attribute__((weak)) void uEm015720::requestWeakPointEffect() {
    DDON_STUB("uEm015720::requestWeakPointEffect")
    /* stub */
}

__attribute__((weak)) void uEm015720::requestChanceDownGroundEffect() {
    DDON_STUB("uEm015720::requestChanceDownGroundEffect")
    /* stub */
}

bool uEm015720::isSbcOn() const {
    if (mpEnemySbc != nullptr) {
        return mpEnemySbc->getIsSetSbc();
    } else {
        return false;
    }
}

bool uEm015720::checkRegionStatusOriginal1() const {
    return isAbnormalConditionActive(8194u);
}

bool uEm015720::checkRegionStatusOriginal2() const {
    return isAbnormalConditionActive(8195u);
}

void uEm015720::updateEnchantType() {
    mEnchantTypeOld = mEnchantType;
    mEnchantType = -1;
    mElementTypeOld = mElementType;
    mElementType = nDDOGame::ELEMENT_TYPE_INIT;
    for (unsigned int i0_3 = 8193; i0_3 <= 8197u; i0_3 += 1u) {
        if (isAbnormalConditionActive(i0_3)) {
            mEnchantType = static_cast<s32>(i0_3);
            break;
        }
    }
    if (getActMgrPtr() != nullptr) {
        u32 t0 = getActMgrPtr()->getActionNo();
        if ((t0 - 4097u) <= 5u) {
            if (((49u >> ((t0 - 4097u) & 31u)) & 1u) == 0) {
                if (!isMoveFreeze()) {
                    if (!getOcdCtrlPtr()->isOcdActive(4099u)) {
                        mElementType = sObjCondition::getInstance()->convertOcdToElement(static_cast<u32>(mEnchantType));
                    }
                }
            }
        } else {
            if (!isMoveFreeze()) {
                if (!getOcdCtrlPtr()->isOcdActive(4099u)) {
                    mElementType = sObjCondition::getInstance()->convertOcdToElement(static_cast<u32>(mEnchantType));
                }
            }
        }
    } else {
        if (!isMoveFreeze()) {
            if (!getOcdCtrlPtr()->isOcdActive(4099u)) {
                mElementType = sObjCondition::getInstance()->convertOcdToElement(static_cast<u32>(mEnchantType));
            }
        }
    }
    if (mEnchantType != -1) {
        if (mEnchantType == mEnchantTypeOld) {
            mSameEnchantTime = sMain::getInstance()->mDeltaTime + mSameEnchantTime;
        } else {
            mSameEnchantTime = 0.0f;
        }
    } else {
        mSameEnchantTime = 0.0f;
    }
}

__attribute__((weak)) void uEm015720::updateCarapace() {
    DDON_STUB("uEm015720::updateCarapace")
    /* stub */
}

void uEm015720::updateCarapaceCol(bool isSetup) {
    cpStatusChange* pCpStatusChange = getStatusChangePtr();
    if (pCpStatusChange == nullptr) {
        return;
    }
    if (mElementType != nDDOGame::ELEMENT_TYPE_THUNDER) {
        if (mElementType == nDDOGame::ELEMENT_TYPE_ICE) {
            pCpStatusChange->changeCollisionBitProg(28u, false, !isSetup);
            pCpStatusChange->changeCollisionBitProg(29u, false, !isSetup);
            pCpStatusChange->changeCollisionBitProg(30u, true, !isSetup);
        } else {
            if (mElementType == nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
                pCpStatusChange->changeCollisionBitProg(28u, false, !isSetup);
                pCpStatusChange->changeCollisionBitProg(29u, true, !isSetup);
            } else {
                pCpStatusChange->changeCollisionBitProg(28u, true, !isSetup);
                pCpStatusChange->changeCollisionBitProg(29u, false, !isSetup);
            }
            pCpStatusChange->changeCollisionBitProg(30u, false, !isSetup);
        }
        pCpStatusChange->changeCollisionBitProg(31u, false, !isSetup);
    } else {
        pCpStatusChange->changeCollisionBitProg(28u, false, !isSetup);
        pCpStatusChange->changeCollisionBitProg(29u, false, !isSetup);
        pCpStatusChange->changeCollisionBitProg(30u, false, !isSetup);
        pCpStatusChange->changeCollisionBitProg(31u, true, !isSetup);
    }
}

MtObject* uEm015720::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uEm015720;
}

inline uEm015720::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm015720::MyDTI uEm015720::DTI("uEm015720", &::uEm4LegL::DTI, 23856ul, 0u, 0u);

inline cEm015720LegCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEm015720LegCtrl::MyDTI cEm015720LegCtrl::DTI("cEm015720LegCtrl", &::MtObject::DTI, 48ul, 0u, 0u);

