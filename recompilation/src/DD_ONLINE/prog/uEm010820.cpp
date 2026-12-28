// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm010820.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cEmActDamage.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEmWeak.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uEm010820::MyDTI::newInstance() const {
    return new (16u) uEm010820;
}

void uEm010820::setupActionList() {
    // workaround
    enum {
        ACT_BANK_PERSONAL = 4,
    };
    // workaround
    extern const cActList Enemy010820ActionList[4];
    uEmWeak::setupActionList();
    if (getActMgrPtr() != nullptr) {
        getActMgrPtr()->setActionList(ACT_BANK_PERSONAL, Enemy010820ActionList, nullptr);
    }
}

void uEm010820::callbackGuarded(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uCharacter::callbackGuarded(pHitInfo);
    getActionRequestPtr()->mRequestActionReq = 16384;
}

MtObject* cEm010820ActDead::MyDTI::newInstance() const {
    return new (16u) cEm010820ActDead;
}

void cEm010820ActDead::move() {
    if (this->cAction::mRno == 0) {
        if (mpModel->getMotionNo(0u) == 549) {
            f32 t0 = mpModel->getMotionFrame(0u);
            if (t0 >= 71.0f) {
                mpModel->mMotion[0].mAttr = mpModel->mMotion[0].mAttr | 16u;
                mpModel->mMotion[0].mState = 4;
            }
            this->cEmActDead::move();
        } else {
            this->cEmActDead::move();
        }
    } else {
        this->cEmActDead::move();
    }
}

const MtDTI& uEm010820::getDTI() const {
    return uEm010820::DTI;
}

const MtDTI& cEm010820ActDead::getDTI() const {
    return cEm010820ActDead::DTI;
}

inline uEm010820::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm010820::MyDTI uEm010820::DTI("uEm010820", &::uEmWeak::DTI, 23744ul, 0u, 0u);

extern const cActList Enemy010820ActionList[4] = {
    cActList(&cEmActBlow::DTI, 258, cActParam(530, 0, 0, 16385, 1.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(5, 52, 26, 16)),
    cActList(&cEmActBlowLanding::DTI, 257, cActParam(549, 0, 0, 17, 8246.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 0, 26, 4)),
    cActList(&cEmActBlow::DTI, 258, cActParam(530, 0, 0, 16387, 1.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(5, 52, 26, 16)),
    cActList(&cEm010820ActDead::DTI, 257, cActParam(549, 569, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 0, 26, 4)),
};

inline cEm010820ActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEm010820ActDead::MyDTI cEm010820ActDead::DTI("cEm010820ActDead", &::cEmActDead::DTI, 112ul, 0u, 0u);

