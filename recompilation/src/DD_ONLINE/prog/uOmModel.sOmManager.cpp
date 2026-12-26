// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uOmModel.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cDDMaterialCtrl.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nDDOModel.h"
#include "../../XFramework/rEffectList.h"
#include "rOmParam.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/sEffect.h"
#include "sEnemyManager.h"
#include "../../XFramework/sMain.h"
#include "sOmManager.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseEffect.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uEffect.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) bool uOmModel::isAQCDraw() {
    DDON_STUB("uOmModel::isAQCDraw")
    return {};
}

const MtDTI& uOmShell::getDTI() const {
    return uOmShell::DTI;
}

uOmShell::~uOmShell() {
}

void uOmShell::setup() {
    // Approximate from the ELF
    this->cUnit::setup();
    u32 t1 = getHitLightToModel();
    unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 312);
    mMaxLightNum = t1;
    sOmManager* v0_10 = sOmManager::getInstance();
    cOmControl* v0_0 = nullptr;
    unsigned int i0_3 = 0;
    cOmControl* v1_11;
    for (;;) {
        cOmControl* t3 = v0_10->mpCtrl603000[i0_3];
        if (t3 != nullptr) {
            u32 t4 = MtRandom::instance.nrand();
            float t5 = 2.3283064e-10f;
            float t6 = 0.5f;
            if (t6 > (t5 * static_cast<float>(t4))) {
                if ((i0_3 + 1u) <= 3u) {
                    v0_0 = t3;
                    i0_3 = i0_3 + 1u;
                } else {
                    v1_11 = t3;
                    break;
                }
            } else {
                v1_11 = t3;
                break;
            }
        } else {
            if ((i0_3 + 1u) <= 3u) {
                i0_3 = i0_3 + 1u;
            } else {
                v1_11 = v0_0;
                break;
            }
        }
    }
    mpCtrl = v1_11;
}

__attribute__((weak)) void uOmShell::move() {
    DDON_STUB("uOmShell::move")
    /* stub */
}

void uOmShell::kill() {
    rSoundRequest* prsrq = static_cast<rSoundRequest*>(sResource::getInstance()->create(rSoundRequest::DTI, "sound\\se\\om\\om603000\\om603000", 1u));
    static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(prsrq, 65u, reinterpret_cast<const uintptr>(this), sSoundExt::SE_SEARCH_KEY_ALL);
    if (prsrq != nullptr) {
        prsrq->release();
    }
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uOmShell::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
}

MtUI* uOmShell::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

void uOmShell::updatePtr() {
    if (mpuFx != nullptr) {
        if (!mpuFx->isEnable()) {
            mpuFx = nullptr;
        }
    }
    if (mpCtrl == nullptr) {
        return;
    }
    if (mpCtrl->isEnableCtrl()) {
        return;
    }
    mpCtrl = nullptr;
}

u32 uOmShell::getHitLightToModel() {
    return 1;
}

inline uOmShell::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOmShell::MyDTI uOmShell::DTI("uOmShell", &::uModel::DTI, 8112ul, 0u, 0u);

MtObject* uOmShell::MyDTI::newInstance() const {
    return new (16u) uOmShell;
}

