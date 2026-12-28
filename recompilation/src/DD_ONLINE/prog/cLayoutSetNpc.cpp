// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cLayoutSetNpc.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cLayoutSet.h"
#include "cSetInfoNpc.h"
#include "../../XFramework/cUnit.h"
#include "cpLayout.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rLayout.h"
#include "rLayoutGroupParam.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sGame.h"
#include "sNpcManager.h"
#include "../../XFramework/sRemoteProcedure.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "uControlNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cLayoutSetNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLayoutSetNpc::MyDTI cLayoutSetNpc::DTI("cLayoutSetNpc", &::cLayoutSet::DTI, 136ul, 0u, 0u);

MtObject* cLayoutSetNpc::MyDTI::newInstance() const {
    return new (16u) cLayoutSetNpc;
}

void* cLayoutSetNpc::operator new(size_t sz, u32 align) {
    return cLayoutSetNpc::getAllocator()->memAlloc(sz, align, cLayoutSetNpc::DTI.getID());
}

cLayoutSetNpc::cLayoutSetNpc() {
}

cLayoutSetNpc::~cLayoutSetNpc() {
    kill();
}

void cLayoutSetNpc::createProperty(MtPropertyList& s) {
}

void cLayoutSetNpc::setup() {
    this->cLayoutSet::setup();
}

void cLayoutSetNpc::move() {
    this->cLayoutSet::move();
}

void cLayoutSetNpc::finish() {
    deleteAllUnit();
}

MtObject* cLayoutSetNpc::setLayoutUnit(rLayout* pLayout, u32 no, bool isFroceSet, u32 mode) {
    if (pLayout == nullptr) {
        return nullptr;
    }
    rLayout::SetInfo* psi = pLayout->getSetInfo(no);
    if (psi == nullptr) {
        return nullptr;
    }
    cSetInfoNpc* psin = static_cast<cSetInfoNpc*>(psi->mpInfo->cast(cSetInfoNpc::DTI));
    if (psin == nullptr) {
        return nullptr;
    }
    if (sNpcManager::getInstance()->isNpcNoSetPS3(sGame::getInstance()->getStageNo(), pLayout->getLayoutID().mGroup, no, 0)) {
        return nullptr;
    }
    if (!sNpcManager::getInstance()->isExistNpc(psin->getNpcId())) {
        return nullptr;
    }
    nLayout::stUniqueID uniqueId(nLayout::createUniqueID(nLayout::U_NPC, mLayoutID.mGroup, psi->mID, sGame::getInstance()->getStageNo()));
    cUnit* pUnit = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId.mUniqueId);
    if (pUnit != nullptr) {
        return pUnit;
    }
    uControlNpc* pNpcControl = createUnitNpc(psi);
    return pNpcControl;
}

uControlNpc* cLayoutSetNpc::createUnitNpc(const rLayout::SetInfo* psi) {
    if (psi == nullptr) {
        return nullptr;
    }
    nLayout::stUniqueID uniqueId(nLayout::createUniqueID(nLayout::U_NPC, mLayoutID.mGroup, psi->mID, sGame::getInstance()->getStageNo()));
    cContextInstNpc* pNpcInst = sContextManager::getInstance()->searchContextNpc(uniqueId.mUniqueId);
    if (pNpcInst == nullptr) {
        sContextManager::getInstance()->requestCreateContextInst(10, uniqueId.mUniqueId, -1);
        return nullptr;
    }
    cContextInterface::setUniqueId(pNpcInst, nullptr, uniqueId.mUniqueId);
    cSetInfoNpc* psin = static_cast<cSetInfoNpc*>(psi->mpInfo->cast(cSetInfoNpc::DTI));
    s32 npcId = psin->getNpcId();
    if (npcId >= 6000 && npcId < 6008) {
        s32 index = npcId - 6000;
        if (index >= sGame::getInstance()->getMemberNum(false)) {
            return nullptr;
        }
    }
    if (npcId >= 6100 && npcId < 6108) {
        s32 index = npcId - 6100;
        if (index >= sGame::getInstance()->getMemberNum(false)) {
            return nullptr;
        }
    }
    uControlNpc* pNpc = createControl(&uniqueId, psin, pNpcInst);
    cContextInterface::setJob(pNpcInst, static_cast<u8>(sNpcManager::getInstance()->getJobId(psin->getNpcId())));
    return pNpc;
}

uControlNpc* cLayoutSetNpc::createControl(nLayout::stUniqueID* pUniqueId, cSetInfoNpc* pSetInfoNpc, cContextInstNpc* pContext) {
    if (pUniqueId == nullptr || pSetInfoNpc == nullptr) {
        return nullptr;
    }
    if (sRemoteProcedure::getInstance()->getObject(3000 + pUniqueId->mUniqueId) != nullptr) {
        return nullptr;
    }
    uControlNpc* pNpc = static_cast<uControlNpc*>(sSetManager::getInstance()->createControlInstance(16, pUniqueId->mUniqueId, 0xffffffffu));
    if (pNpc == nullptr) {
        return nullptr;
    }
    pNpc->setContextInst(pContext);
    pNpc->setLayoutId(getLayoutID());
    pNpc->setSplitId(getSplitID());
    pNpc->setSetNo(nLayout::getUniqueIDLayoutID(pUniqueId->mUniqueId));
    pNpc->setGroupParam(getGroupParam());
    pNpc->setUnitInfo(0, pUniqueId->mUniqueId, 0);
    pNpc->getContextInterface().setStageNo(sGame::getInstance()->getStageNo());
    pSetInfoNpc->applyInfo(pNpc);
    if (getGroupParam()->isParts()) {
        MtVector3 pos = sWorldOffset::getInstance()->getOffsetPos(pSetInfoNpc->mPosition) + getGroupParam()->getPartsOffset();
        pNpc->setSetPos(pos);
        pNpc->setNetPos(pos);
    }
    if (sWorldOffset::getInstance()->getStatus() == sWorldOffset::ST_MOVE) {
        pNpc->applyWorldOffset(sWorldOffset::getInstance()->getWorldAbsoluteOffset(), MtVector3::Zero);
    }
    pNpc->setGroupParam(getGroupParam());
    if (getGroupParam() != nullptr && getGroupParam()->isSetSimpleEv()) {
        pNpc->setIsCommunicate(false);
        pNpc->setFsmEventNpc(true);
    }
    sNpcManager::getInstance()->applyNpcInfo(pSetInfoNpc->mNpcId, pContext, pNpc);
    pNpc->setJobParam();
    if (pNpc->isAttend()) {
        pNpc->getContextInterface().setMasterChangeFlag(true);
    }
    pNpc->setUseJobParamEx(sNpcManager::getInstance()->isNpcUseJobParamEx(pUniqueId->mStageId, pUniqueId->mLayoutGroup, pUniqueId->mLayoutId, 0));
    return pNpc;
}

bool cLayoutSetNpc::deleteAllUnit() {
    bool ret = false;
    for (u32 i = 0; i < mUnitArray.length(); i++) {
        uControlNpc* pUnit = static_cast<uControlNpc*>(mUnitArray[i]);
        if (pUnit == nullptr) {
            continue;
        }
        if (pUnit->getObjModel() != nullptr && sTalkManager::getInstance()->getTalkTarget() == pUnit->getObjModel()) {
            continue;
        }
        sControlManager::getInstance()->releaseUnit(pUnit);
        ret = true;
    }
    return ret;
}

MtObject* cLayoutSetNpc::getUnit(u32 id) {
    if (mUnitArray.mLength != 0) {
        u32 i = 0;
        do {
            uControlNpc* pCB = static_cast<uControlNpc*>(mUnitArray.mpArray[i]);
            if (pCB != nullptr) {
                if (pCB->mLayout.mSetNo == static_cast<int>(id)) {
                    return pCB;
                }
            }
            i += 1u;
        } while (i < mUnitArray.mLength);
    }
    return nullptr;
}

const MtDTI& cLayoutSetNpc::getDTI() const {
    return cLayoutSetNpc::DTI;
}

bool cLayoutSetNpc::isUseUnitData() const {
    return false;
}

