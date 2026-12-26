// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <system_service.h>
#include "aViewer.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uFreeCamera.h"
#include "../../XFramework/uLight.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& aViewer::getDTI() const {
    return aViewer::DTI;
}

aViewer::~aViewer() {
}

bool aViewer::load() {
    return true;
}

__attribute__((weak)) void aViewer::init() {
    DDON_STUB("aViewer::init")
    /* stub */
}

void aViewer::final() {
    this->cArea::final();
    sUnit::getInstance()->killAll();
}

inline aViewer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aViewer::MyDTI aViewer::DTI("aViewer", &::cArea::DTI, 48ul, 0u, 0u);

MtObject* aViewer::MyDTI::newInstance() const {
    return new (16u) aViewer;
}

