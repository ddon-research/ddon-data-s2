// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sShlManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "nCastUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nShlBase.h"
#include "../../generated/shared/nSound.constants.h"
#include "rShlLimit.h"
#include "rShlParamList.h"
#include "sArchiveManager.h"
#include "sGame.h"
#include "../../XFramework/sRemoteProcedure.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlFollowMove.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sShlManager* sShlManager::mpInstance;

inline sShlManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShlManager::MyDTI sShlManager::DTI("sShlManager", &::sUnitManager::DTI, 600ul, 0u, 0u);

inline sShlManager::cShlLimitCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShlManager::cShlLimitCtrl::MyDTI sShlManager::cShlLimitCtrl::DTI("sShlManager::cShlLimitCtrl", &::MtObject::DTI, 24ul, 0u, 0u);

inline sShlManager::cShlLimitCnt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShlManager::cShlLimitCnt::MyDTI sShlManager::cShlLimitCnt::DTI("sShlManager::cShlLimitCnt", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sShlManager::MyDTI::newInstance() const {
    return new (16u) sShlManager;
}

void* sShlManager::operator new(size_t sz, u32 align) {
    return sShlManager::getAllocator()->memAlloc(sz, align, sShlManager::DTI.getID());
}

MtObject* sShlManager::cShlLimitCtrl::MyDTI::newInstance() const {
    return new (16u) sShlManager::cShlLimitCtrl;
}

MtObject* sShlManager::cShlLimitCnt::MyDTI::newInstance() const {
    return new (16u) sShlManager::cShlLimitCnt;
}

sShlManager::sShlManager() {
    mpInstance = this;
    init();
    mprShlLimit = nullptr;
    mprCustomShlLimit = nullptr;
    for (u32 i = 0; i < 8; i++) {
        mShlShotCnt[i] = 0;
    }
    mLimitShlArray.clear(true);
    mLimitShlArray.setAutoDelete(false);
    clearLimitCount();
}

sShlManager::~sShlManager() {
    sShlManager::mpInstance = nullptr;
}

void sShlManager::createProperty(MtPropertyList& s) {
    this->sUnitManager::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mShlShotCnt", &mShlShotCnt[0], 32u, 8u);
}

MtUI* sShlManager::createUI(MtProperty& prop) {
    return this->sUnitManager::createUI(prop);
}

void sShlManager::move() {
    moveShlLimit();
    this->sUnitManager::move();
}

__attribute__((weak)) void sShlManager::moveShlLimit() {
    DDON_STUB("sShlManager::moveShlLimit")
    /* stub */
}

void sShlManager::progCustomLimit(cCustomShlLimit* pLimit, uShlBase* pAddShl, MtTypedArray<uShlBase> ar) {
    if (pAddShl == nullptr) {
        return;
    }
    uDDOModel* pOwner = pAddShl->getOwner();
    if (pOwner == nullptr) {
        return;
    }
    if (pLimit->mLimitType == 0) {
        mShlLimitCount[0].mShlCnt++;
        if (mShlLimitCount[0].mShlCnt > pLimit->mShlMaxNum) {
            bool found = false;
            if (pLimit->mKillType == 1) {
                for (u32 i = 0; i < ar.length(); i++) {
                    uShlBase* pShl = ar.at(i);
                    if (pShl != nullptr && pShl->isEnable() && pShl != pAddShl) {
                        if (pShl->getShlId() == pAddShl->getShlId()) {
                            found = true;
                            pShl->kill();
                            break;
                        }
                    }
                }
            }
            if (!found) {
                uShlBase* pshl = ar.at(0);
                if (pshl != nullptr) {
                    pshl->kill();
                }
            }
        }
    } else if (pLimit->mLimitType == 1) {
        u32 index = 0;
        for (u32 i = 0; i < 15; i++) {
            if (mShlLimitCount[i].mpOwner == nullptr) {
                mShlLimitCount[i].mpOwner = pOwner;
                index = i;
                mShlLimitCount[index].mShlCnt++;
                break;
            }
            if (mShlLimitCount[i].mpOwner == pOwner) {
                index = i;
                mShlLimitCount[index].mShlCnt++;
                break;
            }
        }
        if (mShlLimitCount[index].mShlCnt > pLimit->mShlMaxNum) {
            uShlBase* pTmpKillShl = nullptr;
            bool found = false;
            for (u32 i = 0; i < ar.length(); i++) {
                uShlBase* pShl = ar.at(i);
                if (pShl == nullptr) {
                    continue;
                }
                if (pShl == pAddShl) {
                    continue;
                }
                if (!pShl->isEnable()) {
                    continue;
                }
                if (pShl->getOwner() != pOwner) {
                    continue;
                }
                if (pTmpKillShl == nullptr) {
                    pTmpKillShl = pShl;
                }
                if (pLimit->mKillType == 1) {
                    if (pShl->getShlId() != pAddShl->getShlId()) {
                        continue;
                    }
                }
                pShl->kill();
                found = true;
                break;
            }
            if (!found && pTmpKillShl != nullptr) {
                pTmpKillShl->kill();
            }
        }
    }
}

void sShlManager::releaseResource() {
    if (mprShlLimit != nullptr) {
        mprShlLimit->release();
        mprShlLimit = nullptr;
    }
    if (mprCustomShlLimit == nullptr) {
        return;
    }
    mprCustomShlLimit->release();
    mprCustomShlLimit = nullptr;
}

estUnitType<uDDOModel, void> sShlManager::createUnit(rShlParamList* pr, s32 group, s32 index, u32 unique_id, uDDOModel* pOwner, uDDOModel* pCpOwner, bool isOnline) {
    if (pr == nullptr) {
        return nullptr;
    }
    const cShlParamBase* pParam = pr->getParam(group, index);
    if (pParam == nullptr) {
        return nullptr;
    }
    uShlBase* pShl = static_cast<uShlBase*>(sUnitManager::createUnit(pParam->getShlDTI(), unique_id, sUnitExt::ML_SHELL, sUnitExt::GPT_OBJ2_SUB1, sUnitManager::ADD_TYPE_BOTTOM, nullptr).mpUnit);
    if (pShl == nullptr) {
        return nullptr;
    }
    if (isOnline) {
        uControl* pCtrl = uControl::createControl(0x40, 0, unique_id);
        if (pCtrl != nullptr) {
            pCtrl->connectModel(pShl);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_CTRL), pCtrl, sUnitExt::GPT_OBJ2_SUB1);
        }
    }
    pShl->setShlParamList(pr);
    pShl->setShlParam(pParam);
    pShl->setShlParamGroup(group);
    pShl->setShlParamIndex(index);
    pShl->setOwner(pOwner);
    pShl->setShlParent(pOwner);
    pShl->setMaster(true);
    if (!pShl->isShlOption(cShlParamBase::SO_NO_USE_KEEP_ATK_ADJUST)) {
        if (pCpOwner != nullptr && pCpOwner->isShlBase()) {
            uShlBase* pCpShl = static_cast<uShlBase*>(pCpOwner);
            pShl->setAtkAdjustUniqueId(pCpShl->getAtkAdjustUniqueId());
        } else {
            pShl->setAtkAdjustUniqueId(pOwner->getAtkAdjustUniqueId());
        }
    }
    return pShl;
}

u32 sShlManager::getShlUniqueId() {
    lock();
    const s32 index = sGame::getInstance()->getSelfMemberIndex();
    const u32 uniqId = 0x10000u << index;
    u32 cnt;
    cRemoteProcedure* t0;
    do {
        cnt = mShlShotCnt[index];
        t0 = static_cast<sRemoteProcedure*>(sRemoteProcedure::getInstance())->getObject(uniqId + cnt * 8 + 0xbbe);
        mShlShotCnt[index]++;
    } while (t0 != nullptr);
    if (mShlShotCnt[index] >= 0xfff9) {
        mShlShotCnt[index] = 0;
    }
    unlock();
    return uniqId + cnt * 8 + 6;
}

void sShlManager::makeSearchNameShlParamList(MT_CHAR* outName) {
    ::strcpy(outName, "SHL_PALAM_LIST");
}

void sShlManager::searchShlFromShlId(nShlBase::SHL_ID id, MtTypedArray<uShlBase>* pAr, uDDOModel* pOwner) {
    if (pAr == nullptr) {
        return;
    }
    for (u32 i = 0; i < getUnitNum(); i++) {
        uShlBase* pShl = getUnit<uShlBase>(i);
        if (pShl != nullptr && pShl->getShlId() == id) {
            if (pOwner != nullptr) {
                if (pShl->getOwner() == pOwner) {
                    pAr->add(pShl);
                }
            } else {
                pAr->add(pShl);
            }
        }
    }
}

void sShlManager::createShlLimitResource() {
    cResource* t0 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_SHL_LIMIT_SLM", 1u, false);
    if (t0 != nullptr) {
        mprShlLimit = static_cast<rShlLimit*>(t0);
        t0->addRef();
        t0->release();
        cResource* t1 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_SHL_LIMIT_CSL", 1u, false);
        if (t1 != nullptr) {
            mprCustomShlLimit = static_cast<rCustimShlLimit*>(t1);
            t1->addRef();
            t1->release();
        }
    } else {
        cResource* t1 = sArchiveManager::getInstance()->createRes("game_common", "RES_ID_SHL_LIMIT_CSL", 1u, false);
        if (t1 != nullptr) {
            mprCustomShlLimit = static_cast<rCustimShlLimit*>(t1);
            t1->addRef();
            t1->release();
        }
    }
}

void sShlManager::deleteShlFromOwner(uDDOModel* pOwner) {
    if (pOwner == nullptr) {
        return;
    }
    for (u32 i = 0; i < getUnitNum(); i++) {
        uShlBase* pShl = getUnit<uShlBase>(i);
        if (pShl != nullptr && pShl->getOwner() != nullptr) {
            if (pOwner->getUnitParam() == pShl->getOwner()->getUnitParam()) {
                pShl->kill();
            }
        }
    }
}

const MtDTI& sShlManager::getDTI() const {
    return sShlManager::DTI;
}

const MtDTI& sShlManager::cShlLimitCnt::getDTI() const {
    return sShlManager::cShlLimitCnt::DTI;
}

const MtDTI& sShlManager::cShlLimitCtrl::getDTI() const {
    return sShlManager::cShlLimitCtrl::DTI;
}

template MtTypedArray<sShlManager::cShlLimitCtrl>::~MtTypedArray();

