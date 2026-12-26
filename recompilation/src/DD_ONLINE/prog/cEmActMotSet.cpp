// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmActMotSet.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cActList.h"
#include "cEnemyAction.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNpc.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rMotionList.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sWorldOffset.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnInit(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnMove(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }

const MtDTI& cEmActMotSet::getDTI() const {
    return cEmActMotSet::DTI;
}

__attribute__((weak)) void cEmActMotSet::init() {
    DDON_STUB("cEmActMotSet::init")
    /* stub */
}

__attribute__((weak)) void cEmActMotSet::move() {
    DDON_STUB("cEmActMotSet::move")
    /* stub */
}

void cEmActMotSet::final() {
    this->cEmActMotPlay::final();
}

inline cEmActMotSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActMotSet::MyDTI cEmActMotSet::DTI("cEmActMotSet", &::cEmActMotPlay::DTI, 112ul, 0u, 0u);

MtObject* cEmActMotSet::MyDTI::newInstance() const {
    return new (16u) cEmActMotSet;
}

const MtDTI& cEmActNpcTalk::getDTI() const {
    return cEmActNpcTalk::DTI;
}

void cEmActNpcTalk::init() {
    this->cEmActBase::init();
    this->cAction::mRno0 = 0;
}

void cEmActNpcTalk::move() {
    this->cEmActMotPlay::move();
    if (this->cAction::mRno0 != 2) {
        if (this->cAction::mRno0 == 1) {
            this->cAction::mRno0 = static_cast<unsigned char>(nNpc::actTalkTurnMove(mpModel, mParam));
        } else {
            if (this->cAction::mRno0 == 0) {
                this->cAction::mRno0 = static_cast<unsigned char>(nNpc::actTalkTurnInit(mpModel, mParam));
            }
        }
    } else {
        if (mpModel != nullptr) {
            uControlNpc* t0 = mpModel->getCtrlNpc();
            if (t0 != nullptr) {
                t0->mIsEnableTalkAct = true;
            }
        }
    }
}

void cEmActNpcTalk::final() {
    this->cEmActMotPlay::final();
}

inline cEmActNpcTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNpcTalk::MyDTI cEmActNpcTalk::DTI("cEmActNpcTalk", &::cEmActMotPlay::DTI, 112ul, 0u, 0u);

__attribute__((weak)) MtObject* cEmActNpcTalk::MyDTI::newInstance() const {
    DDON_STUB("cEmActNpcTalk::MyDTI::newInstance")
    return nullptr;
}

