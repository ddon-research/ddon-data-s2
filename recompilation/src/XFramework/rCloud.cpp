// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rCloud.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "rTexture.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void rCloud::usage() {
}

const MtDTI& rCloud::getDTI() const {
    return rCloud::DTI;
}

__attribute__((weak)) bool rCloud::load(MtStream& in) {
    DDON_STUB("rCloud::load")
    return {};
}

__attribute__((weak)) bool rCloud::save(MtStream& out) {
    DDON_STUB("rCloud::save")
    return {};
}

MT_CTSTR rCloud::getExt() const {
    return "cld";
}

rCloud::~rCloud() {
    if (mpTexture == nullptr) {
        return;
    }
    mpTexture->release();
    mpTexture = nullptr;
}

inline rCloud::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCloud::MyDTI rCloud::DTI("rCloud", &::cResource::DTI, 1344ul, 0u, 0u);

__attribute__((weak)) MtObject* rCloud::MyDTI::newInstance() const {
    DDON_STUB("rCloud::MyDTI::newInstance")
    return nullptr;
}

