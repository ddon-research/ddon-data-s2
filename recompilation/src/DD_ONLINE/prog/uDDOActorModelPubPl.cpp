// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uDDOActorModelPubPl.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextInterface.h"
#include "cEquipData.h"
#include "cPlayerLoadManager.h"
#include "cpEquip.h"
#include "cpSoftBody.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rItemList.h"
#include "rWeaponResTable.h"
#include "sItemManager.h"
#include "sPlayerManager.h"
#include "uArmor.h"
#include "uDDOActorModelPl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uDDOActorModelPubPl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDDOActorModelPubPl::MyDTI uDDOActorModelPubPl::DTI("uDDOActorModelPubPl", &::uDDOActorModelPl::DTI, 12144ul, 0u, 0u);

MtObject* uDDOActorModelPubPl::MyDTI::newInstance() const {
    return new (16u) uDDOActorModelPubPl;
}

uDDOActorModelPubPl::~uDDOActorModelPubPl() {
}

void uDDOActorModelPubPl::setup() {
    this->uDDOActorModelPl::setup();
}

void uDDOActorModelPubPl::move() {
    this->uDDOActorModelPl::move();
    if (mSoftBodyPause == mSoftBodyPauseOld) {
        return;
    }
    pauseEquipSoftBody(mSoftBodyPause);
    mSoftBodyPauseOld = mSoftBodyPause;
}

void uDDOActorModelPubPl::pauseEquipSoftBody(bool isPause) {
    if (mpEquip != nullptr) {
        for (u32 i = 0; i < 8; ++i) {
            uArmor* pArmor = mpEquip->getArmor(i);
            if (pArmor != nullptr) {
                if (pArmor->mpSoftBody != nullptr) {
                    pArmor->mpSoftBody->setPause(isPause);
                }
            }
        }
        uArmor* pArmor = mpEquip->getHair();
        if (pArmor != nullptr) {
            if (pArmor->mpSoftBody != nullptr) {
                pArmor->mpSoftBody->setPause(isPause);
            }
        }
    }
}

void uDDOActorModelPubPl::createProperty(MtPropertyList& s) {
    this->uDDOActorModelPl::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSoftBodyPause", &mSoftBodyPause, 0u, 0u);
}

__attribute__((weak)) void uDDOActorModelPubPl::initEquip() {
    DDON_STUB("uDDOActorModelPubPl::initEquip")
    /* stub */
}

const MtDTI& uDDOActorModelPubPl::getDTI() const {
    return uDDOActorModelPubPl::DTI;
}

