// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sGuideExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetCom.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/sGuideBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sGuideExt::getDTI() const {
    return sGuideExt::DTI;
}

void* sGuideExt::operator new(size_t sz, u32 align) {
    return sGuideExt::getAllocator()->memAlloc(sz, align, sGuideExt::DTI.getID());
}

sGuideExt::sGuideExt() {
    setThreadSafe(true);
    mpInstance = this;
    mpNav = nullptr;
    mpRichPresence = nullptr;
}

sGuideExt::~sGuideExt() {
    if (mpRichPresence != nullptr) {
        mpRichPresence->Release();
    }
}

void sGuideExt::createProperty(MtPropertyList& s) {
    this->sGuideBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "内部文言の初期化", static_cast<MT_MFUNC>(&::sGuideExt::initInnerString), 10u);
}

void sGuideExt::initInnerString() {
}

void sGuideExt::moveEx() {
    if (mpRichPresence == nullptr) {
        return;
    }
    mpRichPresence->update();
}

void sGuideExt::onNotifyEvent(u32 notifyID, u32 param) {
}

inline sGuideExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGuideExt::MyDTI sGuideExt::DTI("sGuideExt", &::cSystem::DTI, 64ul, 0u, 0u);

sGuideExt* sGuideExt::mpInstance;

MtObject* sGuideExt::MyDTI::newInstance() const {
    return new (16u) sGuideExt;
}

