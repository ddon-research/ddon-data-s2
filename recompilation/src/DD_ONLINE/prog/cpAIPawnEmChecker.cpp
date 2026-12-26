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
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpAIPawnEmChecker::getDTI() const {
    return cpAIPawnEmChecker::DTI;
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

__attribute__((weak)) void cpAIPawnEmChecker::move() {
    DDON_STUB("cpAIPawnEmChecker::move")
    /* stub */
}

void cpAIPawnEmChecker::updatePtr() {
    this->cpComponent::updatePtr();
}

__attribute__((weak)) void cpAIPawnEmChecker::updateActiveAIPawnEmPrmNode() {
    DDON_STUB("cpAIPawnEmChecker::updateActiveAIPawnEmPrmNode")
    /* stub */
}

u32 cpAIPawnEmChecker::getActivePrmNodeNum() const {
    return mActivePrmNode.mLength;
}

const cAIPawnEmNode* cpAIPawnEmChecker::getActivePrmNode(u32 idx) const {
    return static_cast<const cAIPawnEmNode*>(mActivePrmNode.mpArray[idx]);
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

void cpAIPawnEmChecker::getActiveAIPawnEmPrmNode(MtTypedArray<cAIPawnEmNode>& dst) {
    // Approximate from the ELF
    u32 num = mActivePrmNode.mLength;
    if (num != 0) {
        u32 v0_0 = dst.mLength;
        u32 v0_4 = dst.mBufsiz;
        unsigned int i0_9 = 0;
        u32 v1_0;
        u32 v1_4;
        for (;;) {
            MtObject* t0 = mActivePrmNode.getBuffer()[static_cast<int>(i0_9)];
            if (v0_0 < v0_4) {
                dst.mLength = v0_0 + 1u;
                dst.mpArray[v0_0] = t0;
                v1_0 = v0_0 + 1u;
                v1_4 = v0_4;
            } else {
                void* t1 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(v0_4 + 32u) * 8, 16u);
                memset(t1, 0, static_cast<size_t>(v0_4 + 32u) * 8);
                memcpy(t1, static_cast<const void*>(dst.mpArray), static_cast<size_t>(dst.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(dst.mpArray));
                dst.mpArray = static_cast<MtObject* *>(t1);
                dst.mBufsiz = v0_4 + 32u;
                u32 t2 = dst.mLength;
                dst.mLength = t2 + 1u;
                dst.mpArray[t2] = t0;
                v1_0 = t2 + 1u;
                v1_4 = v0_4 + 32u;
            }
            if (num != (i0_9 + 1u)) {
                v0_0 = v1_0;
                v0_4 = v1_4;
                i0_9 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) bool cpAIPawnEmChecker::isWeakAttr(u32 attr) const {
    DDON_STUB("cpAIPawnEmChecker::isWeakAttr")
    return {};
}

inline cpAIPawnEmChecker::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpAIPawnEmChecker::MyDTI cpAIPawnEmChecker::DTI("cpAIPawnEmChecker", &::cpComponent::DTI, 128ul, 0u, 0u);

MtObject* cpAIPawnEmChecker::MyDTI::newInstance() const {
    return new (16u) cpAIPawnEmChecker;
}

template MtTypedArray<cAIPawnEmNode>::~MtTypedArray();

