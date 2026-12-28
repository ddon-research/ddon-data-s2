// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uTextureBlend.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nGUI.h"
#include "rRenderTargetTexture.h"
#include "rTexture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uTextureBlend::MyDTI::newInstance() const {
    return new (16u) uTextureBlend;
}

void uTextureBlend::usage() {
}

uTextureBlend::~uTextureBlend() {
    if (mpDestTex != nullptr) {
        mpDestTex->release();
        mpDestTex = nullptr;
    }
    if (mpSrcTex0 != nullptr) {
        mpSrcTex0->release();
        mpSrcTex0 = nullptr;
    }
    if (mpSrcTex1 == nullptr) {
        return;
    }
    mpSrcTex1->release();
    mpSrcTex1 = nullptr;
}

void uTextureBlend::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendMode", &mBlendMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendFactor", &mBlendFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDestTex", "resource", static_cast<void*>(&mpDestTex), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSrcTex0", "resource", static_cast<void*>(&mpSrcTex0), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSrcTex1", "resource", static_cast<void*>(&mpSrcTex1), 0u, 0u);
}

MtUI* uTextureBlend::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uTextureBlend::draw(cDraw* pdraw) {
    DDON_STUB("uTextureBlend::draw")
    /* stub */
}

const MtDTI& uTextureBlend::getDTI() const {
    return uTextureBlend::DTI;
}

inline uTextureBlend::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uTextureBlend::MyDTI uTextureBlend::DTI("uTextureBlend", &::cUnit::DTI, 104ul, 0u, 0u);

static MtFloat3 cube_vertex[24] = {
    MtFloat3(1.0f, 1.0f, 1.0f),
    MtFloat3(1.0f, 1.0f, -1.0f),
    MtFloat3(1.0f, -1.0f, 1.0f),
    MtFloat3(1.0f, -1.0f, -1.0f),
    MtFloat3(-1.0f, 1.0f, -1.0f),
    MtFloat3(-1.0f, 1.0f, 1.0f),
    MtFloat3(-1.0f, -1.0f, -1.0f),
    MtFloat3(-1.0f, -1.0f, 1.0f),
    MtFloat3(-1.0f, 1.0f, -1.0f),
    MtFloat3(1.0f, 1.0f, -1.0f),
    MtFloat3(-1.0f, 1.0f, 1.0f),
    MtFloat3(1.0f, 1.0f, 1.0f),
    MtFloat3(-1.0f, -1.0f, 1.0f),
    MtFloat3(1.0f, -1.0f, 1.0f),
    MtFloat3(-1.0f, -1.0f, -1.0f),
    MtFloat3(1.0f, -1.0f, -1.0f),
    MtFloat3(-1.0f, 1.0f, 1.0f),
    MtFloat3(1.0f, 1.0f, 1.0f),
    MtFloat3(-1.0f, -1.0f, 1.0f),
    MtFloat3(1.0f, -1.0f, 1.0f),
    MtFloat3(1.0f, 1.0f, -1.0f),
    MtFloat3(-1.0f, 1.0f, -1.0f),
    MtFloat3(1.0f, -1.0f, -1.0f),
    MtFloat3(-1.0f, -1.0f, -1.0f),
};

