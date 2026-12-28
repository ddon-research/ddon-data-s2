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

inline aViewer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aViewer::MyDTI aViewer::DTI("aViewer", &::cArea::DTI, 48ul, 0u, 0u);

MtObject* aViewer::MyDTI::newInstance() const {
    return new (16u) aViewer;
}

aViewer::~aViewer() {
}

bool aViewer::load() {
    return true;
}

void aViewer::init() {
    ::sceSystemServiceHideSplashScreen();
    uFreeCamera* pcam = new (16u) uFreeCamera;
    uHemiSphereLight* plight = new (16u) uHemiSphereLight;
    sUnit::getInstance()->addBottom(LINE_1, pcam, u64(0));
    sUnit::getInstance()->addBottom(LINE_2, plight, u64(0));
    if (sCamera::getInstance() != nullptr) {
        sCamera::getInstance()->reset();
        sCamera::getInstance()->setCamera(sCamera::VIEWPORT_0, pcam);
        sCamera::getInstance()->setBGColor(0xff404040);
    }
}

void aViewer::final() {
    this->cArea::final();
    sUnit::getInstance()->killAll();
}

const MtDTI& aViewer::getDTI() const {
    return aViewer::DTI;
}

