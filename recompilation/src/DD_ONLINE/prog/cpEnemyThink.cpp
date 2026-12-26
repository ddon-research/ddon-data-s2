// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpEnemyThink.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cContextInterface.h"
#include "cDelegate.h"
#include "cEvaluation.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cpAISensor.h"
#include "cpActionManager.h"
#include "cpActionSelect.h"
#include "cpComponent.h"
#include "cpHpDamageCtrl.h"
#include "cpOcdCtrl.h"
#include "cpStateManager.h"
#include "cpThinkBase.h"
#include "../../generated/shared/nDDOIO.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#include "res_ptr.h"
#include "sPlayerManager.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cRage::getDTI() const {
    return cRage::DTI;
}

bool cRage::checkRageStatus(uDDOModel* pModel) {
    if (pModel == nullptr) {
        return false;
    }
    mMindStatusFrame -= pModel->getDeltaTime();
    if (mMindStatusFrame < 0.0f) {
        mMindStatusFrame = 0.0f;
    }
    if (mMindStatusFrame > 0.0f) {
        return mMindStatus == 1;
    }
    if (mMindStatusForced) {
        return false;
    }
    cpHpDamageCtrl* pDamageCtrl = pModel->getHpDamageCtrlPtr();
    if (pDamageCtrl == nullptr) {
        return false;
    }
    cParentRegionStatus* pMainRegion = pDamageCtrl->findParentRegionFromNo(0);
    if (pMainRegion != nullptr) {
        f64 hpmax = pMainRegion->getHpMax();
        if (!(hpmax > 0.0)) {
            return false;
        }
        f64 rate = pMainRegion->getHp() / hpmax;
        float hpPer = static_cast<f32>(rate) * 100.0f;
        if (hpPer <= mStatusStartHpPer && (mEnable || hpPer >= mStatusEndHpPer)) {
            mMindStatusFrame = mMindStatusFrameMax;
            mEnable = false;
            if (mMindStatus == 1) {
                mNowMindStatus = 1;
                return true;
            }
        }
    }
    mNowMindStatus = 0;
    return false;
}

MtObject* cRage::MyDTI::newInstance() const {
    return new (16u) cRage;
}

const MtDTI& cpEnemyThink::getDTI() const {
    return cpEnemyThink::DTI;
}

void* cpEnemyThink::operator new(size_t sz, u32 align) {
    return cpEnemyThink::getAllocator()->memAlloc(sz, align, cpEnemyThink::DTI.getID());
}

cpEnemyThink::cpEnemyThink() {
    mDamagePos = MtVector3::Zero;
    mIsBigEnemy = false;
    mTargetJumpPos = MtVector3::Zero;
    mTargetJumpDir = 0.0f;
    mpRageTable = nullptr;
    mRage.mAutoDelete = true;
    mIsRage = false;
    mIsThinkStop = false;
    mIsFmsTarget = false;
    mpFsmTarget = nullptr;
    mVecFsmTarget = MtVector3::Zero;
    mpModel = nullptr;
}

cpEnemyThink::~cpEnemyThink() {
    // Approximate from the ELF
    if (mpRageTable == nullptr) {
        return;
    }
    mpRageTable->release();
    mpRageTable = nullptr;
}

__attribute__((weak)) void cpEnemyThink::setup() {
    DDON_STUB("cpEnemyThink::setup")
    /* stub */
}

void cpEnemyThink::before() {
    mcThink.NextThinkTimer(mpModel->getDeltaTime());
}

u32 cpEnemyThink::callbackGetAction() {
    // Approximate from the ELF
    if (mIsThinkStop) {
        mIsThinkStop = false;
    } else {
        if (mpModel != nullptr) {
            if (mpModel->mGuardComponent.mpActMgr != nullptr) {
                if (mActive) {
                    if (!mpModel->isDead()) {
                        u32 t0 = mpModel->getActMgrPtr()->getActionNo();
                        if (((mpModel->getActMgrPtr()->getActionNo() >> 8) & 32u) == 0) {
                            if ((mpModel->getActMgrPtr()->getActionNo() & 12288u) == 12288) {
                                if ((mpModel->getActMgrPtr()->getActionNo() != 0xFFFFFFFFu) && !mpModel->getActMgrPtr()->isEndAction()) {
                                    return 0xFFFFFFFF;
                                }
                            }
                        } else {
                            if ((mpModel->getActMgrPtr()->getActionNo() != 0xFFFFFFFFu) && !mpModel->getActMgrPtr()->isEndAction()) {
                                return 0xFFFFFFFF;
                            }
                        }
                        if (!mpModel->getActMgrPtr()->isEndAction()) {
                            if (mcThink.isActTrue()) {
                                mcThink.mbActEndFlg = mpModel->getActMgrPtr()->isEndAction();
                            } else {
                                mcThink.mbActEndFlg = mpModel->getActMgrPtr()->isEndAction();
                                if (t0 != 0xFFFFFFFFu) {
                                    return 0xFFFFFFFF;
                                }
                            }
                        } else {
                            mcThink.mbActEndFlg = mpModel->getActMgrPtr()->isEndAction();
                        }
                        return getActionNo();
                    }
                }
            }
        }
    }
    return 0xFFFFFFFF;
}

void cpEnemyThink::updatePtr() {
    this->cpComponent::updatePtr();
    mcThink.mTargetMgr.updatePtr();
    if (mpFsmTarget == nullptr) {
        return;
    }
    if (mpFsmTarget->isEnable()) {
        return;
    }
    mpFsmTarget = nullptr;
}

__attribute__((weak)) void cpEnemyThink::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("cpEnemyThink::applyWorldOffset")
    /* stub */
}

__attribute__((weak)) u32 cpEnemyThink::getActionNo() {
    DDON_STUB("cpEnemyThink::getActionNo")
    return {};
}

bool cpEnemyThink::isChangeRage() {
    bool result = false;
    bool isRage = false;
    for (u32 i = 0; i < mRage.size(); i++) {
        if (mRage[i]->checkRageStatus(mpModel) && !isRage) {
            isRage = true;
        }
    }
    if (!mIsRage && isRage) {
        result = true;
    }
    mIsRage = isRage;
    return result;
}

uDDOModel* cpEnemyThink::getNewTarget() {
    cThinkMgrName::cThinkMgrTargetData* pTargetData = mcThink.mTargetMgr.getpNewTarget();
    if (pTargetData == nullptr) {
        return nullptr;
    }
    uDDOModel* pObjModel = static_cast<uDDOModel*>(pTargetData->mpTargetChar);
    if (pObjModel != nullptr && pObjModel->isEnable() && pObjModel->mIsDDOModel) {
        return pObjModel;
    }
    return nullptr;
}

bool cpEnemyThink::setTargetThinkMgr(const kTHINKDATA& tbl, MtObject* pMtObj, cThinkMgrName::cThinkMgr* pThinkmgr, u32 targetDataIdx) {
    if (pMtObj != nullptr) {
        if (!pMtObj->isKindOf(uCharacter::DTI)) {
            return false;
        } else {
            if (targetDataIdx > 22u) {
                return false;
            } else {
                if (pThinkmgr->mTargetMgr.mTargetData[targetDataIdx].mpTargetChar != nullptr) {
                    if (!pThinkmgr->mTargetMgr.mTargetData[targetDataIdx].mpTargetChar->isKindOf(uDDOModel::DTI)) {
                        return false;
                    } else {
                        uDDOModel* pTgt = static_cast<uDDOModel*>(pThinkmgr->mTargetMgr.mTargetData[targetDataIdx].mpTargetChar);
                        static_cast<uDDOModel*>(pMtObj)->setTarget(pTgt);
                        static_cast<uDDOModel*>(pMtObj)->setTargetPos(pTgt->getWorldPos());
                        return true;
                    }
                } else {
                    static_cast<uDDOModel*>(pMtObj)->setTarget(static_cast<uDDOModel*>(nullptr));
                    static_cast<uDDOModel*>(pMtObj)->setTargetPos(pThinkmgr->mTargetMgr.mTargetData[targetDataIdx].mTargetPos);
                    return true;
                }
            }
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cpEnemyThink::setResourceRage(rRageTable* pRes) {
    DDON_STUB("cpEnemyThink::setResourceRage")
    /* stub */
}

MtObject* cpEnemyThink::MyDTI::newInstance() const {
    return new (16u) cpEnemyThink;
}

const MtDTI& rRageTable::getDTI() const {
    return rRageTable::DTI;
}

bool rRageTable::loadData(MtDataReader& in, cRage* pData) {
    nDDOIO::readData(in, pData->mStatusStartHpPer);
    nDDOIO::readData(in, pData->mStatusEndHpPer);
    nDDOIO::readData(in, pData->mMindStatus);
    nDDOIO::readData(in, pData->mMindStatusFrameMax);
    return true;
}

MT_CTSTR rRageTable::getExt() const {
    return "rag";
}

u32 rRageTable::getDataVersion() const {
    return 257;
}

MtObject* rRageTable::MyDTI::newInstance() const {
    return new (16u) rRageTable;
}

inline cpEnemyThink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEnemyThink::MyDTI cpEnemyThink::DTI("cpEnemyThink", &::cpThinkBase::DTI, 5104ul, 0u, 0u);

inline cRage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cRage::MyDTI cRage::DTI("cRage", &::MtObject::DTI, 40ul, 0u, 0u);

inline rRageTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rRageTable::MyDTI rRageTable::DTI("rRageTable", &::rTbl2Base::DTI, 128ul, 0u, 0u);

template MtTypedArray<cRage>::~MtTypedArray();

template cRage* rTbl2<cRage>::getData(unsigned int);

template bool rTbl2<cRage>::load(MtStream&);

template bool rTbl2<cRage>::loadCore(MtDataReader&);

template const cRage* rTbl2<cRage>::getData(unsigned int) const;

template unsigned int rTbl2<cRage>::getDataNum() const;

template rTbl2<cRage>::~rTbl2();

