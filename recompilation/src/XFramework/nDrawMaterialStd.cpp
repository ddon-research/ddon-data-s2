// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawMaterialStd.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawMaterial.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "sRender.h"
#include "sScene.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nDraw::MaterialStd::usage() {
}

const MtDTI& nDraw::MaterialStd::getDTI() const {
    return nDraw::MaterialStd::DTI;
}

nDraw::MaterialStd::MaterialStd() : nDraw::Material(0x25FCFB26u) {
}

void nDraw::MaterialStd::createProperty(MtPropertyList& s) {
    this->::nDraw::Material::createProperty(s);
}

MtUI* nDraw::MaterialStd::createUI(MtProperty& prop) {
    return this->::nDraw::Material::createUI(prop);
}

u32 nDraw::MaterialStd::setDrawState(cDraw* pdraw, nDraw::PASS_TYPE overrideDrawPass) {
    // Approximate from the ELF
    u32 pass_num = this->::nDraw::Material::setDrawState(pdraw, overrideDrawPass);
    if (pass_num != 0) {
        u32 t0 = setDeferredLightingState(pdraw, pass_num);
        if ((mTangent & 1u) != 0) {
            if ((((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 560)) & 30ul) ^ 12ul) == 0) {
                if ((::sRender::mpInstance)->mTangentRendering) {
                    nDraw::Scene* scene = pdraw->mContext.pscene;
                    if (scene != nullptr) {
                        return t0 + ((scene->mAttributes >> 20) & 1u);
                    } else {
                        return t0;
                    }
                } else {
                    return t0;
                }
            } else {
                return t0;
            }
        } else {
            return t0;
        }
    } else {
        if ((((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 560)) & 0x400000000000001Eul) ^ 0x400000000000000Cul) == 0) {
            (::sScene::mpInstance)->::sScene::setFogState(pdraw, 0u);
            setTechniqueState(pdraw, 3u);
            return 1;
        } else {
            return 0;
        }
    }
}

__attribute__((weak)) bool nDraw::MaterialStd::beginDraw(cDraw* pdraw, u32 pass) {
    DDON_STUB("nDraw::MaterialStd::beginDraw")
    return {};
}

void nDraw::MaterialStd::endDraw(cDraw* pdraw, u32 pass) {
    if ((pdraw->mContext.pass ^ 11u) != 0) {
        return;
    }
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 24080)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24888))) {
        return;
    }
    if ((pdraw->mES & 128u) != 0) {
        u32 t0 = pdraw->mStateCuePt;
        pdraw->mStateCue[t0].index = 1505;
        pdraw->mStateCue[t0].layout = 0;
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24888);
        pdraw->mStateCue[t0].state = pdraw->mContext.states[1505];
        pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24888) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 24080);
        pdraw->mContext.states[1505].crc = 1505;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
    } else {
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24888) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 24080);
        pdraw->mContext.states[1505].crc = 1505;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
    }
}

nDraw::MaterialStd::~MaterialStd() {
}

__attribute__((weak)) u32 nDraw::MaterialStd::setDeferredLightingState(cDraw* pdraw, u32 pass) {
    DDON_STUB("nDraw::MaterialStd::setDeferredLightingState")
    return {};
}

inline nDraw::MaterialStd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::MaterialStd::MyDTI nDraw::MaterialStd::DTI("nDraw::MaterialStd", &::nDraw::Material::DTI, 208ul, 0u, 0u);

MtObject* nDraw::MaterialStd::MyDTI::newInstance() const {
    return new (16u) ::nDraw::MaterialStd;
}

