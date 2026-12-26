// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm010820.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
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

const MtDTI& cEm010820ActDead::getDTI() const {
    return cEm010820ActDead::DTI;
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

MtObject* cEm010820ActDead::MyDTI::newInstance() const {
    return new (16u) cEm010820ActDead;
}

const MtDTI& uEm010820::getDTI() const {
    return uEm010820::DTI;
}

__attribute__((weak)) void uEm010820::setupActionList() {
    DDON_STUB("uEm010820::setupActionList")
    /* stub */
}

void uEm010820::callbackGuarded(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uCharacter::callbackGuarded(pHitInfo);
    getActionRequestPtr()->mRequestActionReq = 16384;
}

MtObject* uEm010820::MyDTI::newInstance() const {
    return new (16u) uEm010820;
}

inline uEm010820::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm010820::MyDTI uEm010820::DTI("uEm010820", &::uEmWeak::DTI, 23744ul, 0u, 0u);

inline cEm010820ActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEm010820ActDead::MyDTI cEm010820ActDead::DTI("cEm010820ActDead", &::cEmActDead::DTI, 112ul, 0u, 0u);

