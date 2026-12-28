// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sAppExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sApp.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sAppExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAppExt::MyDTI sAppExt::DTI("sAppExt", &::sApp::DTI, 10320ul, 0u, 0u);

sAppExt* sAppExt::mpInstance;

MtObject* sAppExt::MyDTI::newInstance() const {
    return new (16u) sAppExt;
}

sAppExt::~sAppExt() {
    sAppExt::mpInstance = nullptr;
}

void sAppExt::createProperty(MtPropertyList& s) {
    this->sApp::createProperty(s);
}

const MtDTI& sAppExt::getDTI() const {
    return sAppExt::DTI;
}

