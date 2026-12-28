// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpActionManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cDelegate.h"
#include "cHitInfoAfter.h"
#include "../../XFramework/cUnit.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpHpDamageCtrl.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nAction.h"
#include "nActionManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpActionManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpActionManager::MyDTI cpActionManager::DTI("cpActionManager", &::cpComponent::DTI, 568ul, 0u, 0u);

MtObject* cpActionManager::MyDTI::newInstance() const {
    return new (16u) cpActionManager;
}

void* cpActionManager::operator new(size_t sz, u32 align) {
    return cpActionManager::getAllocator()->memAlloc(sz, align, cpActionManager::DTI.getID());
}

cpActionManager::cpActionManager() {
    mID = 0;
    mpTop = this;
    mpNext = nullptr;
    mpModel = nullptr;
    mActNo = 0xffffffff;
    mActNoOld = 0xffffffff;
    mActExParam.mReplaceActParam = false;
    mActExParam.mFParam[2] = 0.0f;
    mActExParam.mFParam[3] = 0.0f;
    mActExParam.mFParam[0] = 0.0f;
    mActExParam.mFParam[1] = 0.0f;
    mActExParam.mUParam[2] = 0u;
    mActExParam.mUParam[3] = 0u;
    mActExParam.mUParam[0] = 0u;
    mActExParam.mUParam[1] = 0u;
    mReqPrio = static_cast<nAction::ACT_PRIO>(1);
    mPrio = static_cast<nAction::ACT_PRIO>(1);
    mpAction = nullptr;
    mRequestActNo = 0xffffffff;
    mEndAction = false;
    mIsSetAction = false;
    mIsPreinit = false;
    for (u32 i = 0; i < 16; ++i) {
        mpActList[i] = nullptr;
    }
    for (u32 i = 0; i < 16; ++i) {
        mpActionParam[i] = nullptr;
    }
    mActNo_PreInit = 0xffffffff;
    mActNoOld_PreInit = 0xffffffff;
    mIsUseActExParam = false;
}

cpActionManager::~cpActionManager() {
    DDON_STUB("cpActionManager::~cpActionManager")
    /* stub */
}

void cpActionManager::setID(s32 id) {
    if (static_cast<unsigned int>(id) <= 7) {
        mID = static_cast<u32>(id);
    }
}

cpActionManager* cpActionManager::getActionManager(u32 id) {
    if (mpTop != nullptr) {
        for (cpActionManager* v0_0 = mpTop;;) {
            if (v0_0->mID == id) {
                return v0_0;
            } else {
                if (v0_0->mpNext != nullptr) {
                    v0_0 = v0_0->mpNext;
                } else {
                    break;
                }
            }
        }
    }
    return nullptr;
}

void cpActionManager::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    if (mpModel != nullptr) {
        mpModel->update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpActionManager::update, "");
    }
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent == nullptr) {
        return;
    }
    pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpActionManager::compMoveAfter, "");
}

__attribute__((weak)) void cpActionManager::update() {
    DDON_STUB("cpActionManager::update")
    /* stub */
}

void cpActionManager::compMoveAfter() {
    if (mpAction == nullptr) {
        return;
    }
    if (!mpAction->checkMoveAfter()) {
        return;
    }
    mpAction->moveAfter();
}

void cpActionManager::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpAction == nullptr) {
        return;
    }
    mpAction->updatePtr();
}

void cpActionManager::updateEfcHandle() {
    if (mpAction == nullptr) {
        return;
    }
    mpAction->updateEfcHandle();
}

void cpActionManager::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpAction == nullptr) {
        return;
    }
    mpAction->applyWorldOffset(offset, absolute_offset);
}

const cActNetParam* cpActionManager::getActNetParam() {
    if (mActNo != 0xFFFFFFFFu) {
        return &mpActList[(mActNo >> 12) & 15u][mActNo & 0xFFFF0FFFu].mNetParam;
    } else {
        return nullptr;
    }
}

void cpActionManager::kill() {
    if (mpAction == nullptr) {
        return;
    }
    mpAction->final();
}

void cpActionManager::setActionList(u32 bank, const cActList* pTbl, rActionParam* pActionParamRes) {
    if (bank <= 15u) {
        mpActList[bank] = pTbl;
    }
}

void cpActionManager::callPreInit(u32 actNo) {
    mIsPreinit = true;
    mActNo_PreInit = actNo;
    mActNoOld_PreInit = mActNo;
    if (actNo != 0xFFFFFFFFu) {
        if (mpActList[(actNo >> 12) & 15u] != nullptr) {
            const MtDTI* pDTI = mpActList[(actNo >> 12) & 15u][actNo & 0xFFFF0FFFu].cActList::getDtiPtr();
            if (pDTI != nullptr) {
                cAction* pAction = static_cast<cAction*>(pDTI->newInstance());
                if (pAction != nullptr) {
                    uDDOModel* t1 = mpModel;
                    cpActionRequest* t2 = t1->getActionRequestPtr();
                    pAction->mpActMgr = this;
                    pAction->mpActReq = t2;
                    pAction->mpModel = t1;
                    pAction->preInit();
                    delete pAction;
                }
            }
        }
    }
    mIsPreinit = false;
    mActNo_PreInit = 0xFFFFFFFF;
    mActNoOld_PreInit = 0xFFFFFFFF;
}

bool cpActionManager::checkPriority(nAction::ACT_PRIO prio, cHitInfoAfter* pHitInfo, bool eqFaild) {
    bool isCatchReleaseAttack = false;
    if (pHitInfo != nullptr) {
        const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
        if (pAttackParam != nullptr && (pAttackParam->mFlag3 & 0x20000) != 0) {
            isCatchReleaseAttack = true;
        }
    }
    if (mpModel->isMaster()) {
        cpHpDamageCtrl* pHpDmgCtrl = mpModel->getHpDamageCtrlPtr();
        if (pHpDmgCtrl != nullptr) {
            if (pHpDmgCtrl->isRequestDie() || pHpDmgCtrl->isDead()) {
                if (mReqPrio == nAction::PRIO_REACTION) {
                    mReqPrio = nAction::PRIO_DMG_LOWEST;
                }
                if (mPrio == nAction::PRIO_REACTION) {
                    mPrio = nAction::PRIO_DMG_LOWEST;
                }
            }
        }
        bool bReq = false;
        bool bPrio = false;
        if (eqFaild) {
            if (mReqPrio >= prio) {
                bReq = true;
            }
            if (mPrio >= prio) {
                bPrio = true;
            }
        } else {
            if (mReqPrio > prio) {
                bReq = true;
            }
            if (mPrio > prio) {
                bPrio = true;
            }
        }
        if (bReq) {
            if (mReqPrio == nAction::PRIO_DMG_CONST && isCatchReleaseAttack) {
                if (mpModel->getCatchCtrlPtr() != nullptr) {
                    mpModel->getCatchCtrlPtr()->cancelCaughtActionReq();
                }
            } else {
                return false;
            }
        }
        if (bPrio) {
            if (mPrio == nAction::PRIO_DMG_CONST && isCatchReleaseAttack) {
                if (mpModel->getCatchCtrlPtr() != nullptr) {
                    mpModel->getCatchCtrlPtr()->cancelCaughtActionReq();
                }
            } else {
                return false;
            }
        }
    }
    mReqPrio = prio;
    return true;
}

const cActNetParam* cpActionManager::getActNetParam(u32 ActNo) {
    if (ActNo != 0xFFFFFFFFu) {
        if (mpActList[(ActNo >> 12) & 15u] != nullptr) {
            return &mpActList[(ActNo >> 12) & 15u][ActNo & 0xFFFF0FFFu].mNetParam;
        }
    }
    return nullptr;
}

void cpActionManager::setAction(u32 ActNo, bool replace_act_param, u32 uparam0, u32 uparam1, u32 uparam2, u32 uparam3, f32 fparam0, f32 fparam1, f32 fparam2, f32 fparam3) {
    mRequestActNo = ActNo;
    mEndAction = false;
    mIsSetAction = true;
    mActExParam.mReplaceActParam = replace_act_param;
    mActExParam.mUParam[0] = uparam0;
    mActExParam.mUParam[1] = uparam1;
    mActExParam.mUParam[2] = uparam2;
    mActExParam.mUParam[3] = uparam3;
    mActExParam.mFParam[0] = fparam0;
    mActExParam.mFParam[1] = fparam1;
    mActExParam.mFParam[2] = fparam2;
    mActExParam.mFParam[3] = fparam3;
    if (mpModel->isMaster() || !isCommuAction(mRequestActNo)) {
        callPreInit(mRequestActNo);
    }
    if (!mpModel->isMaster() && mpModel->getActionRequestPtr() != nullptr) {
        if (mpModel->getActionRequestPtr()->checkNoSendFlag()) {
            callPreInit(mRequestActNo);
        }
    }
}

cAction* cpActionManager::getAction() {
    return mpAction;
}

u32 cpActionManager::getActionNo() {
    return mActNo;
}

u32 cpActionManager::getActionNoOld() {
    return mActNoOld;
}

const cActParam* cpActionManager::getActParam() {
    if (mActNo != 0xFFFFFFFFu) {
        if (mActExParam.mReplaceActParam) {
            mActExParamActList.mParam0 = mActExParam.mUParam[0];
            mActExParamActList.mParam1 = mActExParam.mUParam[1];
            mActExParamActList.mParam2 = mActExParam.mUParam[2];
            mActExParamActList.mParam3 = mActExParam.mUParam[3];
            mActExParamActList.mParam4 = mActExParam.mFParam[0];
            mActExParamActList.mParam5 = mActExParam.mFParam[1];
            mActExParamActList.mParam6 = mActExParam.mFParam[2];
            mActExParamActList.mParam7 = mActExParam.mFParam[3];
            return &mActExParamActList;
        } else {
            return &mpActList[(mActNo >> 12) & 15u][mActNo & 0xFFFF0FFFu].mParam;
        }
    } else {
        return nullptr;
    }
}

const cActParam* cpActionManager::getActParam(u32 ActNo) {
    if (ActNo == 0xFFFFFFFFu) {
        return nullptr;
    }
    if (mActExParam.mReplaceActParam) {
        // workaround
        reinterpret_cast<u32*>(&mActExParamActList)[0] = mActExParam.mUParam[0];
        reinterpret_cast<u32*>(&mActExParamActList)[1] = mActExParam.mUParam[1];
        reinterpret_cast<u32*>(&mActExParamActList)[2] = mActExParam.mUParam[2];
        reinterpret_cast<u32*>(&mActExParamActList)[3] = mActExParam.mUParam[3];
        reinterpret_cast<f32*>(&mActExParamActList)[4] = mActExParam.mFParam[0];
        reinterpret_cast<f32*>(&mActExParamActList)[5] = mActExParam.mFParam[1];
        reinterpret_cast<f32*>(&mActExParamActList)[6] = mActExParam.mFParam[2];
        reinterpret_cast<f32*>(&mActExParamActList)[7] = mActExParam.mFParam[3];
        return &mActExParamActList;
    }
    u32 bank = (ActNo >> 12) & 15u;
    u32 index = ActNo & 0xFFFF0FFFu;
    return &mpActList[bank][index].mParam;
}

__attribute__((weak)) void cpActionManager::endActionNoSend() {
    DDON_STUB("cpActionManager::endActionNoSend")
    /* stub */
}

u32 cpActionManager::getActionNo_PreInit() const {
    return mActNo_PreInit;
}

const cActParam* cpActionManager::getActParam_PreInit() {
    u32 ActNo = mActNo_PreInit;
    if (ActNo == 0xFFFFFFFFu) {
        return nullptr;
    }
    if (mActExParam.mReplaceActParam) {
        // workaround
        reinterpret_cast<u32*>(&mActExParamActList)[0] = mActExParam.mUParam[0];
        reinterpret_cast<u32*>(&mActExParamActList)[1] = mActExParam.mUParam[1];
        reinterpret_cast<u32*>(&mActExParamActList)[2] = mActExParam.mUParam[2];
        reinterpret_cast<u32*>(&mActExParamActList)[3] = mActExParam.mUParam[3];
        reinterpret_cast<f32*>(&mActExParamActList)[4] = mActExParam.mFParam[0];
        reinterpret_cast<f32*>(&mActExParamActList)[5] = mActExParam.mFParam[1];
        reinterpret_cast<f32*>(&mActExParamActList)[6] = mActExParam.mFParam[2];
        reinterpret_cast<f32*>(&mActExParamActList)[7] = mActExParam.mFParam[3];
        return &mActExParamActList;
    }
    u32 bank = (ActNo >> 12) & 15u;
    u32 index = ActNo & 0xFFFF0FFFu;
    return &mpActList[bank][index].mParam;
}

const MtDTI& cpActionManager::getDTI() const {
    return cpActionManager::DTI;
}

void cpActionManager::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

