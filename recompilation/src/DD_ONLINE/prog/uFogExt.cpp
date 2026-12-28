// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uFogExt.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/uFog.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uColorFogExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uColorFogExt::MyDTI uColorFogExt::DTI("uColorFogExt", &::uColorFog::DTI, 784ul, 0u, 0u);

inline uLightScatteringFogExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLightScatteringFogExt::MyDTI uLightScatteringFogExt::DTI("uLightScatteringFogExt", &::uLightScatteringFog::DTI, 608ul, 0u, 0u);

MtObject* uColorFogExt::MyDTI::newInstance() const {
    return new (16u) uColorFogExt;
}

uColorFogExt::uColorFogExt() {
}

uColorFogExt::~uColorFogExt() {
}

MtObject* uLightScatteringFogExt::MyDTI::newInstance() const {
    return new (16u) uLightScatteringFogExt;
}

uLightScatteringFogExt::~uLightScatteringFogExt() {
}

const MtDTI& uColorFogExt::getDTI() const {
    return uColorFogExt::DTI;
}

const MtDTI& uLightScatteringFogExt::getDTI() const {
    return uLightScatteringFogExt::DTI;
}

