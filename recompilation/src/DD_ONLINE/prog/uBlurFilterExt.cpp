// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uBlurFilterExt.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uBlurFilterExt::getDTI() const {
    return uBlurFilterExt::DTI;
}

inline uBlurFilterExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBlurFilterExt::MyDTI uBlurFilterExt::DTI("uBlurFilterExt", &::uBlurFilter::DTI, 240ul, 0u, 0u);

MtObject* uBlurFilterExt::MyDTI::newInstance() const {
    return new (16u) uBlurFilterExt;
}

