// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpAIPawnEmChecker.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpCorePointCtrl.h"
#include "cpObjCollision.h"
#include "cpRegionStatusCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAIPawnEmParam.h"
#include "res_ptr.h"
#include "sAIPawnTalkMgr.h"
#include "sArchiveManager.h"
#include "sEffectExt.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpAIPawnEmChecker::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpAIPawnEmChecker::MyDTI cpAIPawnEmChecker::DTI("cpAIPawnEmChecker", &::cpComponent::DTI, 128ul, 0u, 0u);

MtObject* cpAIPawnEmChecker::MyDTI::newInstance() const {
    return new (16u) cpAIPawnEmChecker;
}

void* cpAIPawnEmChecker::operator new(size_t sz, u32 align) {
    return cpAIPawnEmChecker::getAllocator()->memAlloc(sz, align, cpAIPawnEmChecker::DTI.getID());
}

cpAIPawnEmChecker::cpAIPawnEmChecker() : mIsEnableSearchCore(false) {
}

cpAIPawnEmChecker::~cpAIPawnEmChecker() {
}

void cpAIPawnEmChecker::setup() {
    rAIPawnEmParam* p_em_param = static_cast<rAIPawnEmParam*>(sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_PW_EMPRM", 1u, false));
    if (p_em_param != nullptr) {
        setAIPawnEmParam(p_em_param);
        p_em_param->release();
    }
}

void cpAIPawnEmChecker::move() {
    updateActiveAIPawnEmPrmNode();
    updateEnableSearchCore();
}

void cpAIPawnEmChecker::updateActiveAIPawnEmPrmNode() {
    mActivePrmNode.erase();
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    rAIPawnEmParam* p_prm = getAIPawnEmParam();
    if (p_prm == nullptr) {
        return;
    }
    cpRegionStatusCtrl* p_reg_st = p_owner->getRegionStatusCtrlPtr();
    if (p_reg_st == nullptr) {
        return;
    }
    cpCorePointCtrl* p_cp_ctrl = nullptr;
    if (p_owner->isEnemy()) {
        uEnemy* p_em = static_cast<uEnemy*>(p_owner);
        p_cp_ctrl = p_em->mpCorePointCtrl;
    }
    u32 num = p_prm->getDataNum();
    s32 status_no = p_reg_st->getStatusNo();
    mActivePrmNode.reserve(num);
    for (u32 i = 0; i < num; i++) {
        cAIPawnEmNode* p_node = p_prm->getData(i);
        s32 node_status = p_node->mEmStatusNo;
        if (node_status >= 0 && status_no != node_status) {
            continue;
        }
        s32 region_no = p_node->mActiveCoreRegionNo;
        if (region_no >= 0) {
            if (p_cp_ctrl == nullptr || !p_cp_ctrl->isCorePointActive(region_no, nRegionStatus::CORE_POINT_TYPE_CORE_POINT)) {
                continue;
            }
            if (!sAIPawnTalkMgr::getInstance()->mIsSituationTargetCore && 0.0f >= sAIPawnTalkMgr::getInstance()->mPawnTalknTargetCoreTimer) {
                sAIPawnTalkMgr::getInstance()->setIsSituationTargetCore(true);
            }
        }
        region_no = p_node->mActiveMaskEffectResionNo;
        if (region_no >= 0) {
            if (p_cp_ctrl == nullptr || !p_cp_ctrl->isCorePointActive(region_no, nRegionStatus::CORE_POINT_TYPE_EROSION_ALL)) {
                continue;
            }
        }
        if (p_owner->isEnemy()) {
            bool skip_flg = false;
            uEnemy* p_em = static_cast<uEnemy*>(p_owner);
            switch (p_node->mEmSpStatus) {
            case cAIPawnEmNode::SP_STATE_YUSA_CHANGE_OCD:
                skip_flg = !p_em->isActiveShakeChanceTime(nObjCollision::SHAKE_CHANCE_TYPE_SHRINK);
                break;
            case cAIPawnEmNode::SP_STATE_YUSA_CHANGE_SEQ:
                skip_flg = !p_em->isActiveShakeChanceTime(nObjCollision::SHAKE_CHANCE_TYPE_SEQUENCE);
                break;
            case cAIPawnEmNode::SP_STATE_YUSA_CHANGE_ALL:
                skip_flg = !p_em->isActiveShakeChanceTime();
                break;
            }
            if (skip_flg) {
                continue;
            }
        }
        if (static_cast<u32>(p_node->mLayer) <= 63) {
            cpObjCollisionBase* pObjCollision = p_owner->getObjCollisionPtr();
            if (pObjCollision != nullptr && !pObjCollision->isLayerOn(p_node->mLayer)) {
                continue;
            }
        }
        mActivePrmNode.add(p_node);
    }
}

void cpAIPawnEmChecker::updatePtr() {
    this->cpComponent::updatePtr();
}

f32 cpAIPawnEmChecker::getDistance() const {
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner != nullptr) {
        if (mpEmParam.mpPtr != nullptr) {
            return p_owner->mScale.z * mpEmParam.mpPtr->mDistance;
        } else {
            return p_owner->mScale.z * 200.0f;
        }
    } else {
        return 200.0f;
    }
}

f32 cpAIPawnEmChecker::getRangeSize() const {
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner != nullptr) {
        if (mpEmParam.mpPtr != nullptr) {
            return p_owner->mScale.z * mpEmParam.mpPtr->mRangeSize;
        } else {
            return p_owner->mScale.z * 50.0f;
        }
    } else {
        return 50.0f;
    }
}

bool cpAIPawnEmChecker::isEnableSearchCore() const {
    return mIsEnableSearchCore;
}

u32 cpAIPawnEmChecker::getActivePrmNodeNum() const {
    return mActivePrmNode.mLength;
}

const cAIPawnEmNode* cpAIPawnEmChecker::getActivePrmNode(u32 idx) const {
    return static_cast<const cAIPawnEmNode*>(mActivePrmNode.mpArray[idx]);
}

__attribute__((weak)) bool cpAIPawnEmChecker::isWeakAttr(u32 attr) const {
    DDON_STUB("cpAIPawnEmChecker::isWeakAttr")
    return {};
}

void cpAIPawnEmChecker::getActiveAIPawnEmPrmNode(MtTypedArray<cAIPawnEmNode>& dst) {
    u32 num = mActivePrmNode.length();
    for (u32 i = 0; i < num; i++) {
        dst.add(mActivePrmNode[i]);
    }
}

const MtDTI& cpAIPawnEmChecker::getDTI() const {
    return cpAIPawnEmChecker::DTI;
}

template MtTypedArray<cAIPawnEmNode>::~MtTypedArray();

