// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "nDrawDDMaterialStd.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/nDraw.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/nDrawMaterialStd.h"
#include "../../XFramework/nDrawMaterialStdEst.h"
#include "../../XFramework/nDrawResource.h"
#include "../../XFramework/nDrawTexture.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::DDMrlStdEstObj::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::DDMrlStdEstObj::MyDTI nDraw::DDMrlStdEstObj::DTI("nDraw::DDMrlStdEstObj", &::nDraw::MaterialStdEst::DTI, 304ul, 0u, 0u);

inline nDraw::DDMrlStdEstScr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::DDMrlStdEstScr::MyDTI nDraw::DDMrlStdEstScr::DTI("nDraw::DDMrlStdEstScr", &::nDraw::MaterialStdEst::DTI, 208ul, 0u, 0u);

inline nDraw::DDMrlStdEstScrVtxAlpBld::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::DDMrlStdEstScrVtxAlpBld::MyDTI nDraw::DDMrlStdEstScrVtxAlpBld::DTI("nDraw::DDMrlStdEstScrVtxAlpBld", &::nDraw::MaterialStdEst::DTI, 208ul, 0u, 0u);

inline nDraw::DDMrlStdEstVfx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::DDMrlStdEstVfx::MyDTI nDraw::DDMrlStdEstVfx::DTI("nDraw::DDMrlStdEstVfx", &::nDraw::MaterialStdEst::DTI, 208ul, 0u, 0u);

MtObject* nDraw::DDMrlStdEstObj::MyDTI::newInstance() const {
    return new (16u) DDMrlStdEstObj;
}

nDraw::DDMrlStdEstObj::~DDMrlStdEstObj() {
}

void nDraw::DDMrlStdEstObj::update(f32 dt) {
    nDraw::MaterialStdEst::update(dt);
    nDraw::ConstantTable* pct;
    switch (mBaseShaderMode) {
    case 1:
    case 4:
    case 5:
        pct = getConstantBuffer(0x6d828326u);
        if (pct != nullptr) {
            pct->setScalarF(0xc9803001u, mAlphaClipThreshold);
            pct->setScalarF(0xc9804001u, mBlendAlphaThreshold);
            pct->setScalarF(0xc9805001u, mBlendAlphaBand);
        }
        break;
    case 2:
        pct = getConstantBuffer(0x6d828326u);
        if (pct != nullptr) {
            f32 NowACT = pct->getScalarF(0xc9803001u);
            f32 NowBAT = pct->getScalarF(0xc9804001u);
            f32 NowBAB = pct->getScalarF(0xc9805001u);
            if (NowACT > mAlphaClipThreshold) {
                setAlphaClipThreshold(NowACT);
            }
            if (NowBAT > mBlendAlphaThreshold) {
                setBlendAlphaThreshold(NowBAT);
            }
            if (NowBAB > mBlendAlphaBand) {
                setBlendAlphaBand(NowBAB);
            }
            pct->setScalarF(0xc9803001u, mAlphaClipThreshold);
            pct->setScalarF(0xc9804001u, mBlendAlphaThreshold);
            pct->setScalarF(0xc9805001u, mBlendAlphaBand);
        }
        pct = getConstantBuffer(0xb4974327u);
        if (pct != nullptr) {
            pct->setScalarF(0xc9c00001u, mEmissionFactor);
        }
        break;
    case 3:
        pct = getConstantBuffer(0x6d828326u);
        if (pct != nullptr) {
            f32 NowACT = pct->getScalarF(0xc9803001u);
            f32 NowBAT = pct->getScalarF(0xc9804001u);
            f32 NowBAB = pct->getScalarF(0xc9805001u);
            if (NowACT > mAlphaClipThreshold) {
                setAlphaClipThreshold(NowACT);
            }
            if (NowBAT > mBlendAlphaThreshold) {
                setBlendAlphaThreshold(NowBAT);
            }
            if (NowBAB > mBlendAlphaBand) {
                setBlendAlphaBand(NowBAB);
            }
            pct->setScalarF(0xc9803001u, mAlphaClipThreshold);
            pct->setScalarF(0xc9804001u, mBlendAlphaThreshold);
            pct->setScalarF(0xc9805001u, mBlendAlphaBand);
        }
        break;
    }
}

__attribute__((weak)) u32 nDraw::DDMrlStdEstObj::setDrawState(cDraw* pdraw, nDraw::PASS_TYPE overrideDrawPass) {
    DDON_STUB("nDraw::DDMrlStdEstObj::setDrawState")
    return {};
}

MtObject* nDraw::DDMrlStdEstScr::MyDTI::newInstance() const {
    return new (16u) ::nDraw::DDMrlStdEstScr;
}

nDraw::DDMrlStdEstScr::~DDMrlStdEstScr() {
}

MtObject* nDraw::DDMrlStdEstScrVtxAlpBld::MyDTI::newInstance() const {
    return new (16u) ::nDraw::DDMrlStdEstScrVtxAlpBld;
}

nDraw::DDMrlStdEstScrVtxAlpBld::~DDMrlStdEstScrVtxAlpBld() {
}

MtObject* nDraw::DDMrlStdEstVfx::MyDTI::newInstance() const {
    return new (16u) ::nDraw::DDMrlStdEstVfx;
}

nDraw::DDMrlStdEstVfx::~DDMrlStdEstVfx() {
}

const MtDTI& nDraw::DDMrlStdEstObj::getDTI() const {
    return nDraw::DDMrlStdEstObj::DTI;
}

const MtDTI& nDraw::DDMrlStdEstScr::getDTI() const {
    return nDraw::DDMrlStdEstScr::DTI;
}

const MtDTI& nDraw::DDMrlStdEstScrVtxAlpBld::getDTI() const {
    return nDraw::DDMrlStdEstScrVtxAlpBld::DTI;
}

const MtDTI& nDraw::DDMrlStdEstVfx::getDTI() const {
    return nDraw::DDMrlStdEstVfx::DTI;
}

