// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIGaugeArts.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "cpJob03.h"
#include "cpJob05.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sPlayerManager.h"
#include "uDDOModel.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIGaugeArts::getDTI() const {
    return uGUIGaugeArts::DTI;
}

void* uGUIGaugeArts::operator new(size_t sz, u32 align) {
    return uGUIGaugeArts::getAllocator()->memAlloc(sz, align, uGUIGaugeArts::DTI.getID());
}

__attribute__((weak)) const MtVector2 uGUIGaugeArts::getGaugeMouseChantInfo() {
    DDON_STUB("uGUIGaugeArts::getGaugeMouseChantInfo")
    __builtin_unreachable();
}

uGUIGaugeArts::~uGUIGaugeArts() {
    // Approximate from the ELF
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGaugeArts::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_ACTN_GUI"), 129u, 1468991633l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIGaugeArts::setup() {
    DDON_STUB("uGUIGaugeArts::setup")
    /* stub */
}

void uGUIGaugeArts::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

__attribute__((weak)) void uGUIGaugeArts::updateInit() {
    DDON_STUB("uGUIGaugeArts::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIGaugeArts::updateWait() {
    DDON_STUB("uGUIGaugeArts::updateWait")
    /* stub */
}

inline uGUIGaugeArts::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeArts::MyDTI uGUIGaugeArts::DTI("uGUIGaugeArts", &::uGUIBase::DTI, 2880ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIGaugeArts::MyDTI::newInstance() const {
    DDON_STUB("uGUIGaugeArts::MyDTI::newInstance")
    return nullptr;
}

