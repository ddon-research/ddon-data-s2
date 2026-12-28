// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cDamageMsg.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cHitGeom.h"
#include "cHitInfoAfterLocal.h"
#include "cHitNode.h"
#include "../../XFramework/cUnit.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "sObjCollision.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cDamageMsg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDamageMsg::MyDTI cDamageMsg::DTI("cDamageMsg", &::MtObject::DTI, 128ul, 0u, 0u);

MtObject* cDamageMsg::MyDTI::newInstance() const {
    return new (16u) cDamageMsg;
}

void* cDamageMsg::operator new(size_t sz, u32 align) {
    return cDamageMsg::getAllocator()->memAlloc(sz, align, cDamageMsg::DTI.getID());
}

void cDamageMsg::operator delete(void* p_addr) {
    cDamageMsg::getAllocator()->memFree(p_addr);
}

void cDamageMsg::makeInfoFromHitNode(const cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    const uDDOModel* pAttcker = pHitInfo->mpAtkModel;
    if (pAttcker == nullptr || !pAttcker->isEnable()) {
        return;
    }
    setAttackerUID(pAttcker->getUnitParam());
    s32 attackIndex = 0;
    u32 attackTableUID = 0;
    if (pHitInfo->mpAtkNode != nullptr) {
        const cAttackParam* pParam = pHitInfo->mpAtkNode->getAttackParam();
        const rAttackParam* pParamTable = pHitInfo->mpAtkNode->getAttackParamRes();
        if (pParam != nullptr && pParamTable != nullptr) {
            attackIndex = pParam->mIndex;
            attackTableUID = pParamTable->mUParam64[0];
        }
    }
    setAttackParamUID(sObjCollision::getInstance()->makeParamUID(attackTableUID, attackIndex));
    s32 collNodeIndex = 0;
    u32 collNodeTableUID = 0;
    if (pHitInfo->mpDfdNode != nullptr) {
        const cCollNode* pCollNode = pHitInfo->mpDfdNode->getCollNode();
        const rCollNode* pCollNodeTable = pHitInfo->mpDfdNode->getCollNodeRes();
        if (pCollNode != nullptr && pCollNodeTable != nullptr) {
            collNodeIndex = (pCollNode->mIndex << 16) | pHitInfo->mpDfdGeom->mpSrcGeom->mIndex;
            collNodeTableUID = pCollNodeTable->mUParam64[0];
        }
    }
    setDfdNodeUID(sObjCollision::getInstance()->makeParamUID(collNodeTableUID, collNodeIndex));
    setDamageDir(pHitInfo->mHitNormal);
    if (pHitInfo->mpAtkNode != nullptr && pHitInfo->mpAtkNode->getCollNode() != nullptr) {
        setAttackAttr(pHitInfo->mpAtkModel->replaceCollisionAttr(pHitInfo->mpAtkNode->getCollNode()->getAttr(), pHitInfo->mpAtkNode->getCollNode()));
    } else {
        setAttackAttr(0);
    }
    if (pHitInfo->mpAtkModel->isShlBase()) {
        uShlBase* pShlBase = static_cast<uShlBase*>(pHitInfo->mpAtkModel);
        uDDOModel* pOwner = pShlBase->getOwner();
        setAttackerShlPrivate(true);
        if (pOwner != nullptr) {
            setShlOwnerUID(pOwner->getUnitParam());
        }
        mLocalInfo.setShlAtkPtr(pShlBase);
    }
    setAtkAdjustUniqueId(pHitInfo->mAtkAdjustUniqueId);
    mLocalInfo.setHitPos(pHitInfo->mHitPos);
}

const MtDTI& cDamageMsg::getDTI() const {
    return cDamageMsg::DTI;
}

