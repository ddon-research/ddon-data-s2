// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "rAttackParam.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpActionManager::getDTI() const {
    return cpActionManager::DTI;
}

void* cpActionManager::operator new(size_t sz, u32 align) {
    return cpActionManager::getAllocator()->memAlloc(sz, align, cpActionManager::DTI.getID());
}

cpActionManager::cpActionManager() {
    DDON_STUB("cpActionManager::cpActionManager")
    /* stub */
}

cpActionManager::~cpActionManager() {
    DDON_STUB("cpActionManager::~cpActionManager")
    /* stub */
}

void cpActionManager::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpActionManager::setID(s32 id) {
    if (static_cast<unsigned int>(id) <= 7) {
        mID = static_cast<u32>(id);
    }
}

cpActionManager* cpActionManager::getActionManager(u32 id) {
    // Approximate from the ELF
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

__attribute__((weak)) void cpActionManager::setup() {
    DDON_STUB("cpActionManager::setup")
    /* stub */
}

__attribute__((weak)) void cpActionManager::update() {
    DDON_STUB("cpActionManager::update")
    /* stub */
}

void cpActionManager::kill() {
    if (mpAction == nullptr) {
        return;
    }
    mpAction->final();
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

void cpActionManager::compMoveAfter() {
    if (mpAction == nullptr) {
        return;
    }
    if (!mpAction->checkMoveAfter()) {
        return;
    }
    mpAction->moveAfter();
}

void cpActionManager::setActionList(u32 bank, const cActList* pTbl, rActionParam* pActionParamRes) {
    if (bank <= 15u) {
        mpActList[bank] = pTbl;
    }
}

__attribute__((weak)) void cpActionManager::callPreInit(u32 actNo) {
    DDON_STUB("cpActionManager::callPreInit")
    /* stub */
}

__attribute__((weak)) void cpActionManager::setAction(u32 ActNo, bool replace_act_param, u32 uparam0, u32 uparam1, u32 uparam2, u32 uparam3, f32 fparam0, f32 fparam1, f32 fparam2, f32 fparam3) {
    DDON_STUB("cpActionManager::setAction")
    /* stub */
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

__attribute__((weak)) const cActParam* cpActionManager::getActParam() {
    DDON_STUB("cpActionManager::getActParam")
    return nullptr;
}

__attribute__((weak)) const cActParam* cpActionManager::getActParam(u32 ActNo) {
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

const cActNetParam* cpActionManager::getActNetParam() {
    if (mActNo != 0xFFFFFFFFu) {
        return &mpActList[(mActNo >> 12) & 15u][mActNo & 0xFFFF0FFFu].mNetParam;
    } else {
        return nullptr;
    }
}

const cActNetParam* cpActionManager::getActNetParam(u32 ActNo) {
    if (ActNo != 0xFFFFFFFFu) {
        if (mpActList[(ActNo >> 12) & 15u] != nullptr) {
            return &mpActList[(ActNo >> 12) & 15u][ActNo & 0xFFFF0FFFu].mNetParam;
        }
    }
    return nullptr;
}

u32 cpActionManager::getActionNo_PreInit() const {
    return mActNo_PreInit;
}

__attribute__((weak)) const cActParam* cpActionManager::getActParam_PreInit() {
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

__attribute__((weak)) bool cpActionManager::checkPriority(nAction::ACT_PRIO prio, cHitInfoAfter* pHitInfo, bool eqFaild) {
    DDON_STUB("cpActionManager::checkPriority")
    return {};
}

__attribute__((weak)) void cpActionManager::endActionNoSend() {
    DDON_STUB("cpActionManager::endActionNoSend")
    /* stub */
}

inline cpActionManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpActionManager::MyDTI cpActionManager::DTI("cpActionManager", &::cpComponent::DTI, 568ul, 0u, 0u);

__attribute__((weak)) MtObject* cpActionManager::MyDTI::newInstance() const {
    DDON_STUB("cpActionManager::MyDTI::newInstance")
    return nullptr;
}

