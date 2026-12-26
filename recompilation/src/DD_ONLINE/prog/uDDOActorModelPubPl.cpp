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

const MtDTI& uDDOActorModelPubPl::getDTI() const {
    return uDDOActorModelPubPl::DTI;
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

void uDDOActorModelPubPl::createProperty(MtPropertyList& s) {
    this->uDDOActorModelPl::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSoftBodyPause", &mSoftBodyPause, 0u, 0u);
}

__attribute__((weak)) void uDDOActorModelPubPl::initEquip() {
    DDON_STUB("uDDOActorModelPubPl::initEquip")
    /* stub */
}

void uDDOActorModelPubPl::pauseEquipSoftBody(bool isPause) {
    // Approximate from the ELF
    if (mpEquip != nullptr) {
        if (isPause) {
            uArmor* t0 = mpEquip->getArmor(0u);
            if (t0 != nullptr) {
                cpSoftBody* t1 = t0->mpSoftBody;
                if (t1 != nullptr) {
                    t1->mIsStop = isPause;
                    t1->mIsResetRestartSave = t1->mIsResetRestart;
                    t1->mIsResetRestart = false;
                }
            }
            uArmor* t2 = mpEquip->getArmor(1u);
            if (t2 != nullptr) {
                cpSoftBody* t3 = t2->mpSoftBody;
                if (t3 != nullptr) {
                    t3->mIsStop = isPause;
                    t3->mIsResetRestartSave = t3->mIsResetRestart;
                    t3->mIsResetRestart = false;
                }
            }
            uArmor* t4 = mpEquip->getArmor(2u);
            if (t4 != nullptr) {
                cpSoftBody* t5 = t4->mpSoftBody;
                if (t5 != nullptr) {
                    t5->mIsStop = isPause;
                    t5->mIsResetRestartSave = t5->mIsResetRestart;
                    t5->mIsResetRestart = false;
                }
            }
            uArmor* t6 = mpEquip->getArmor(3u);
            if (t6 != nullptr) {
                cpSoftBody* t7 = t6->mpSoftBody;
                if (t7 != nullptr) {
                    t7->mIsStop = isPause;
                    t7->mIsResetRestartSave = t7->mIsResetRestart;
                    t7->mIsResetRestart = false;
                }
            }
            uArmor* t8 = mpEquip->getArmor(4u);
            if (t8 != nullptr) {
                cpSoftBody* t9 = t8->mpSoftBody;
                if (t9 != nullptr) {
                    t9->mIsStop = isPause;
                    t9->mIsResetRestartSave = t9->mIsResetRestart;
                    t9->mIsResetRestart = false;
                }
            }
            uArmor* t10 = mpEquip->getArmor(5u);
            if (t10 != nullptr) {
                cpSoftBody* t11 = t10->mpSoftBody;
                if (t11 != nullptr) {
                    t11->mIsStop = isPause;
                    t11->mIsResetRestartSave = t11->mIsResetRestart;
                    t11->mIsResetRestart = false;
                }
            }
            uArmor* t12 = mpEquip->getArmor(6u);
            if (t12 != nullptr) {
                cpSoftBody* t13 = t12->mpSoftBody;
                if (t13 != nullptr) {
                    t13->mIsStop = isPause;
                    t13->mIsResetRestartSave = t13->mIsResetRestart;
                    t13->mIsResetRestart = false;
                }
            }
            uArmor* t14 = mpEquip->getArmor(7u);
            if (t14 != nullptr) {
                cpSoftBody* t15 = t14->mpSoftBody;
                if (t15 != nullptr) {
                    t15->mIsStop = isPause;
                    t15->mIsResetRestartSave = t15->mIsResetRestart;
                    t15->mIsResetRestart = false;
                }
            }
        } else {
            uArmor* t16 = mpEquip->getArmor(0u);
            if (t16 != nullptr) {
                cpSoftBody* t17 = t16->mpSoftBody;
                if (t17 != nullptr) {
                    t17->mIsStop = isPause;
                    t17->mIsResetRestart = t17->mIsResetRestartSave;
                }
            }
            uArmor* t18 = mpEquip->getArmor(1u);
            if (t18 != nullptr) {
                cpSoftBody* t19 = t18->mpSoftBody;
                if (t19 != nullptr) {
                    t19->mIsStop = isPause;
                    t19->mIsResetRestart = t19->mIsResetRestartSave;
                }
            }
            uArmor* t20 = mpEquip->getArmor(2u);
            if (t20 != nullptr) {
                cpSoftBody* t21 = t20->mpSoftBody;
                if (t21 != nullptr) {
                    t21->mIsStop = isPause;
                    t21->mIsResetRestart = t21->mIsResetRestartSave;
                }
            }
            uArmor* t22 = mpEquip->getArmor(3u);
            if (t22 != nullptr) {
                cpSoftBody* t23 = t22->mpSoftBody;
                if (t23 != nullptr) {
                    t23->mIsStop = isPause;
                    t23->mIsResetRestart = t23->mIsResetRestartSave;
                }
            }
            uArmor* t24 = mpEquip->getArmor(4u);
            if (t24 != nullptr) {
                cpSoftBody* t25 = t24->mpSoftBody;
                if (t25 != nullptr) {
                    t25->mIsStop = isPause;
                    t25->mIsResetRestart = t25->mIsResetRestartSave;
                }
            }
            uArmor* t26 = mpEquip->getArmor(5u);
            if (t26 != nullptr) {
                cpSoftBody* t27 = t26->mpSoftBody;
                if (t27 != nullptr) {
                    t27->mIsStop = isPause;
                    t27->mIsResetRestart = t27->mIsResetRestartSave;
                }
            }
            uArmor* t28 = mpEquip->getArmor(6u);
            if (t28 != nullptr) {
                cpSoftBody* t29 = t28->mpSoftBody;
                if (t29 != nullptr) {
                    t29->mIsStop = isPause;
                    t29->mIsResetRestart = t29->mIsResetRestartSave;
                }
            }
            uArmor* t30 = mpEquip->getArmor(7u);
            if (t30 != nullptr) {
                cpSoftBody* t31 = t30->mpSoftBody;
                if (t31 != nullptr) {
                    t31->mIsStop = isPause;
                    t31->mIsResetRestart = t31->mIsResetRestartSave;
                }
            }
        }
        uArmor* t32 = mpEquip->getHair();
        if (t32 != nullptr) {
            cpSoftBody* t33 = t32->mpSoftBody;
            if (t33 != nullptr) {
                t33->mIsStop = isPause;
                if (isPause) {
                    t33->mIsResetRestartSave = t33->mIsResetRestart;
                    t33->mIsResetRestart = false;
                } else {
                    t33->mIsResetRestart = t33->mIsResetRestartSave;
                }
            }
        }
    }
}

inline uDDOActorModelPubPl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDDOActorModelPubPl::MyDTI uDDOActorModelPubPl::DTI("uDDOActorModelPubPl", &::uDDOActorModelPl::DTI, 12144ul, 0u, 0u);

MtObject* uDDOActorModelPubPl::MyDTI::newInstance() const {
    return new (16u) uDDOActorModelPubPl;
}

