// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpMotionCamera.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpStateManager.h"
#include "rCameraParamList.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sFlag.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpMotionCamera::getDTI() const {
    return cpMotionCamera::DTI;
}

void* cpMotionCamera::operator new(size_t sz, u32 align) {
    return cpMotionCamera::getAllocator()->memAlloc(sz, align, cpMotionCamera::DTI.getID());
}

cpMotionCamera::cpMotionCamera() {
    mprCameraParamList = nullptr;
    mIsMotion = false;
}

cpMotionCamera::~cpMotionCamera() {
    if (mprCameraParamList == nullptr) {
        return;
    }
    mprCameraParamList->release();
    mprCameraParamList = nullptr;
}

__attribute__((weak)) void cpMotionCamera::setup() {
    DDON_STUB("cpMotionCamera::setup")
    /* stub */
}

void cpMotionCamera::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpMotionCamera::setCameraParamList(rCameraParamList* pCameraParamList) {
    if (mprCameraParamList != nullptr) {
        mprCameraParamList->release();
        mprCameraParamList = nullptr;
    }
    mprCameraParamList = pCameraParamList;
    pCameraParamList->addRef();
}

__attribute__((weak)) void cpMotionCamera::updateMotion() {
    DDON_STUB("cpMotionCamera::updateMotion")
    /* stub */
}

inline cpMotionCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpMotionCamera::MyDTI cpMotionCamera::DTI("cpMotionCamera", &::cpComponent::DTI, 96ul, 0u, 0u);

MtObject* cpMotionCamera::MyDTI::newInstance() const {
    return new (16u) cpMotionCamera;
}

