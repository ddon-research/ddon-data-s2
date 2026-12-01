// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sVibrationExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/rVibration.h"
#include "sInputManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sVibration.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sVibrationExt::getDTI() const {
    return sVibrationExt::DTI;
}

void* sVibrationExt::operator new(size_t sz, u32 align) {
    return sVibrationExt::getAllocator()->memAlloc(sz, align, sVibrationExt::DTI.getID());
}

sVibrationExt::sVibrationExt() {
    mprVibration[3] = nullptr;
    mprVibration[2] = nullptr;
    mprVibration[1] = nullptr;
    mprVibration[0] = nullptr;
    mPriority = 255;
    mPadVibrationEnable = true;
    mCameraVibrationEnable = false;
}

sVibrationExt::~sVibrationExt() {
    if (mprVibration[0] != nullptr) {
        mprVibration[0]->cResource::release();
        mprVibration[0] = nullptr;
    }
    if (mprVibration[1] != nullptr) {
        mprVibration[1]->cResource::release();
        mprVibration[1] = nullptr;
    }
    if (mprVibration[2] != nullptr) {
        mprVibration[2]->cResource::release();
        mprVibration[2] = nullptr;
    }
    if (mprVibration[3] == nullptr) {
        return;
    }
    mprVibration[3]->cResource::release();
    mprVibration[3] = nullptr;
}

void sVibrationExt::createProperty(MtPropertyList& s) {
    this->sVibration::createProperty(s);
}

void sVibrationExt::move() {
    // Approximate from the ELF
    if (static_cast<sPadExt*>(sPad::getInstance())->mPadInfo[0].isVibration()) {
        sPad::getInstance()->mPad[static_cast<unsigned int>(static_cast<sPadExt*>(sPad::getInstance())->mGamePadId)].Info.Input_attr = sPad::getInstance()->mPad[static_cast<unsigned int>(static_cast<sPadExt*>(sPad::getInstance())->mGamePadId)].Info.Input_attr & 0xFFFFFFFDu;
    } else {
        sPad::getInstance()->mPad[static_cast<unsigned int>(static_cast<sPadExt*>(sPad::getInstance())->mGamePadId)].Info.Input_attr = sPad::getInstance()->mPad[static_cast<unsigned int>(static_cast<sPadExt*>(sPad::getInstance())->mGamePadId)].Info.Input_attr | 2u;
    }
    this->sVibration::move();
}

__attribute__((weak)) void sVibrationExt::reqVibration(u32 ListNo, u32 Priority, rVibration* pExtVibration) {
    DDON_STUB("sVibrationExt::reqVibration")
    /* stub */
}

__attribute__((weak)) sVibration::VibFlag sVibrationExt::getGamePadVibFlag() {
    DDON_STUB("sVibrationExt::getGamePadVibFlag")
    __builtin_unreachable();
}

inline sVibrationExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sVibrationExt::MyDTI sVibrationExt::DTI("sVibrationExt", &::sVibration::DTI, 2336ul, 0u, 0u);

MtObject* sVibrationExt::MyDTI::newInstance() const {
    return new (16u) sVibrationExt;
}

