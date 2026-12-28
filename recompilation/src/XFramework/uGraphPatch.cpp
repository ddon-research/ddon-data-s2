// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGraphPatch.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDraw.h"
#include "nGraphComponent.h"
#include "rGraphPatch.h"
#include "sMain.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGraphPatch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGraphPatch::MyDTI uGraphPatch::DTI("uGraphPatch", &::cUnit::DTI, 88ul, 0u, 0u);

MtObject* uGraphPatch::MyDTI::newInstance() const {
    return new (16u) uGraphPatch;
}

void uGraphPatch::usage() {
}

uGraphPatch::~uGraphPatch() {
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void uGraphPatch::move() {
    if (mpResource == nullptr) {
        return;
    }
    if (mpResource->mComponentList.mpOutput == nullptr) {
        return;
    }
    if (!mpResource->mComponentList.mpOutput->mEnable) {
        return;
    }
    mpResource->mComponentList.mpOutput->move(((sMain::mpInstance)->mDeltaTime * 60.0f) / (sMain::mpInstance)->mFps);
}

void uGraphPatch::draw(cDraw* p_draw) {
    if (mpResource == nullptr) {
        return;
    }
    nGraphComponent::Base* pc = mpResource->getComponentList().getOutput();
    if (pc == nullptr) {
        return;
    }
    p_draw->setDrawPass(getPass(), false);
    p_draw->setDrawPriority(mPriority);
    if (pc->isEnable()) {
        pc->draw(p_draw);
    }
}

MtUI* uGraphPatch::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uGraphPatch::createProperty(MtPropertyList& prop_list) {
    this->cUnit::createProperty(prop_list);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mPass", &mPass, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
}

const MtDTI& uGraphPatch::getDTI() const {
    return uGraphPatch::DTI;
}

inline void* uGraphPatch::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(uGraphPatch::DTI)->memAlloc(sz, align, uGraphPatch::DTI.getID());
}

inline uGraphPatch::uGraphPatch() {
    // unproven
    mpResource = nullptr;
    setDrawMode(1);
    mPass = nDraw::PASS_SOLID;
    mPriority = 0;
    mpResource = static_cast<rGraphPatch*>(sResource::getInstance()->create(rGraphPatch::DTI, "test", 1u));
}

