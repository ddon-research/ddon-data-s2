// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStageEpvCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cEfcHandle.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "res_ptr.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sWeatherManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cStageEpvCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStageEpvCtrl::MyDTI cStageEpvCtrl::DTI("cStageEpvCtrl", &::MtObject::DTI, 176ul, 0u, 0u);

MtObject* cStageEpvCtrl::MyDTI::newInstance() const {
    return new (16u) cStageEpvCtrl;
}

cStageEpvCtrl::cStageEpvCtrl() : mIndexAlways(-1), mIndexDay(-1), mIndexNight(-1) {
    mOfsPos = MtVector3::Zero;
}

cStageEpvCtrl::~cStageEpvCtrl() {
    cStageEpvCtrl::releaseEpvCtrl();
}

void cStageEpvCtrl::releaseEpvCtrl() {
    deleteEffect();
    mIndexAlways = -1;
    mIndexDay = -1;
    mIndexNight = -1;
    mOfsPos = MtVector3::Zero;
    mpEpv.releasePtr();
}

void cStageEpvCtrl::move() {
    if (mStageEfcHandle[0].length() == 0) {
        setStageEffect(0);
    }
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    u32 on_efc;
    u32 off_efc;
    switch (sWeatherManager::getInstance()->getWeatherPhase()) {
    case sWeatherManager::WEATHER_PHASE_DAY:
        on_efc = 1;
        off_efc = 2;
        break;
    default:
        on_efc = 2;
        off_efc = 1;
        break;
    }
    if (mStageEfcHandle[on_efc].length() == 0) {
        setStageEffect(on_efc);
    }
    if (mStageEfcHandle[off_efc].length() != 0) {
        endStageEffect(off_efc, 4);
    }
}

void cStageEpvCtrl::updatePtr() {
    for (u32 i = 0; i < 4; i++) {
        static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mStageEfcHandle[i]);
    }
}

void cStageEpvCtrl::deleteEffect() {
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_9;
    u32 v2_0;
    for (;;) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mStageEfcHandle[i], 2u);
        if (mStageEfcHandle[i].mLength != 0) {
            v1_0 = mStageEfcHandle[i].mLength;
            i1_9 = 0;
            for (;;) {
                if (mStageEfcHandle[i].mpArray[i1_9] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mStageEfcHandle[i].mpArray[i1_9];
                    v2_0 = mStageEfcHandle[i].mLength;
                }
                if ((i1_9 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_9 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mStageEfcHandle[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageEfcHandle[i].mpArray));
        }
        mStageEfcHandle[i].mpArray = nullptr;
        mStageEfcHandle[i].mBufsiz = 0;
        mStageEfcHandle[i].mLength = 0;
        if ((i + 1u) != 4) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

void cStageEpvCtrl::setEffectProvider(rEffectProvider* pRes) {
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_9;
    u32 v2_0;
    for (;;) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mStageEfcHandle[i], 2u);
        if (mStageEfcHandle[i].mLength != 0) {
            v1_0 = mStageEfcHandle[i].mLength;
            i1_9 = 0;
            for (;;) {
                if (mStageEfcHandle[i].mpArray[i1_9] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mStageEfcHandle[i].mpArray[i1_9];
                    v2_0 = mStageEfcHandle[i].mLength;
                }
                if ((i1_9 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_9 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mStageEfcHandle[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageEfcHandle[i].mpArray));
        }
        mStageEfcHandle[i].mpArray = nullptr;
        mStageEfcHandle[i].mBufsiz = 0;
        mStageEfcHandle[i].mLength = 0;
        if ((i + 1u) != 4) {
            i = i + 1u;
        } else {
            break;
        }
    }
    mpEpv.setPtr(pRes);
}

void cStageEpvCtrl::setEffectProviderIndex(s32 always, s32 day, s32 night) {
    mIndexAlways = always;
    mIndexDay = day;
    mIndexNight = night;
}

void cStageEpvCtrl::setOfsPos(const MtVector3& pos) {
    mOfsPos = pos;
}

const MtDTI& cStageEpvCtrl::getDTI() const {
    return cStageEpvCtrl::DTI;
}

