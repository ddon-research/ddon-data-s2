// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include <system_error>
#include "sAIPawnNotice.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cHitNode.h"
#include "../../XFramework/cSystem.h"
#include "cpOcdCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCollNode.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sAIPawnNotice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIPawnNotice::MyDTI sAIPawnNotice::DTI("sAIPawnNotice", &::cSystem::DTI, 2088ul, 0u, 0u);

sAIPawnNotice* sAIPawnNotice::mpInstance;

MtObject* sAIPawnNotice::MyDTI::newInstance() const {
    return new (16u) sAIPawnNotice;
}

void* sAIPawnNotice::operator new(size_t sz, u32 align) {
    return sAIPawnNotice::getAllocator()->memAlloc(sz, align, sAIPawnNotice::DTI.getID());
}

sAIPawnNotice::sAIPawnNotice() {
    if ((sAIPawnNotice::mpInstance) == nullptr) {
        sAIPawnNotice::mpInstance = this;
    }
    mRefNodeStackIdx = 0;
    mRefNodeNum = 0;
    memset(static_cast<void*>(&mRefNodeStack), 0, 2049ul);
}

sAIPawnNotice::~sAIPawnNotice() {
    if (this != (sAIPawnNotice::mpInstance)) {
        return;
    }
    sAIPawnNotice::mpInstance = nullptr;
}

void sAIPawnNotice::move() {
    mRefNodeNum = mRefNodeStackIdx > 256 ? 256 : mRefNodeStackIdx;
    updateCheckNodeNotice();
    if (mReqDelete) {
        bool shift_on = false;
        s32 new_ref_num = 0;
        s32 ref_num = mRefNodeNum;
        for (s32 i = 0; i < ref_num; i++) {
            cHitNode* p_node = mRefNodeStack[i];
            if (p_node != nullptr) {
                if (shift_on) {
                    mRefNodeStack[new_ref_num] = p_node;
                }
                new_ref_num++;
            } else {
                shift_on = true;
            }
        }
        mRefNodeNum = new_ref_num;
        mRefNodeStackIdx = new_ref_num;
    }
}

void sAIPawnNotice::updateCheckNodeNotice() {
    s32 stack_num = mRefNodeStackIdx < 256 ? mRefNodeStackIdx : 256;
    for (s32 i = 0; i < stack_num; i++) {
        if (mRefNodeStack[i] == nullptr) {
            continue;
        }
        uDDOModel* pModel = mRefNodeStack[i]->getOwnerUnit();
        if (pModel == nullptr) {
            continue;
        }
        if (pModel->getOcdCtrlPtr() == nullptr) {
            continue;
        }
        if (pModel->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_FREEZE)
            || pModel->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_STONE)
            || pModel->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_GOLD)) {
            const cCollNode* p_col_node = mRefNodeStack[i]->mpCollNode;
            if (p_col_node == nullptr) {
                break;
            }
            mRefNodeStack[i] = nullptr;
            mReqDelete = true;
        }
    }
}

void sAIPawnNotice::reset() {
    mRefNodeStackIdx = 0;
    mRefNodeNum = 0;
    mReqDelete = false;
}

void sAIPawnNotice::initGame() {
    reset();
}

void sAIPawnNotice::reqAddHitNodeNotice(cHitNode* pNotice) {
    const cCollNode* p_col_node = pNotice->getCollNode();
    if (p_col_node == nullptr) {
        return;
    }
    if ((p_col_node->mColNodeFlag & 7u) == 0) {
        return;
    }
    int32_t t0 = sceAtomicAdd32Relaxed(&mRefNodeStackIdx, 1);
    if (t0 <= 255) {
        mRefNodeStack.elems[(static_cast<unsigned int>(t0) <= 255) ? static_cast<unsigned int>(t0) : 0u] = pNotice;
    }
}

void sAIPawnNotice::reqDelHitNodeNotice(cHitNode* pNotice) {
    const cCollNode* p_col_node = pNotice->mpCollNode;
    if (p_col_node == nullptr) {
        return;
    }
    s32 stack_num = mRefNodeStackIdx < 257 ? mRefNodeStackIdx : 256;
    for (s32 i = 0; i < stack_num; i++) {
        if (mRefNodeStack[i] == pNotice) {
            mRefNodeStack[i] = nullptr;
            mReqDelete = true;
            return;
        }
    }
}

s32 sAIPawnNotice::getRefNodeNum() const {
    return mRefNodeNum;
}

const cHitNode* sAIPawnNotice::getRefNode(s32 idx) const {
    if (idx > -1) {
        if (idx < mRefNodeNum) {
            return mRefNodeStack.elems[(static_cast<unsigned int>(idx) <= 255) ? static_cast<unsigned int>(idx) : 0u];
        }
    }
    return nullptr;
}

const MtDTI& sAIPawnNotice::getDTI() const {
    return sAIPawnNotice::DTI;
}

