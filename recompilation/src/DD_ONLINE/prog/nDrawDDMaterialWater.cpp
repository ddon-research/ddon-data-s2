// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawDDMaterialWater.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/nDraw.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/nDrawMaterialStd.h"
#include "../../XFramework/nDrawMaterialStdEst.h"
#include "../../XFramework/sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::DDMrlStdEstScrWater::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::DDMrlStdEstScrWater::MyDTI nDraw::DDMrlStdEstScrWater::DTI("nDraw::DDMrlStdEstScrWater", &::nDraw::MaterialStdEst::DTI, 224ul, 0u, 0u);

MtObject* nDraw::DDMrlStdEstScrWater::MyDTI::newInstance() const {
    return new (16u) ::nDraw::DDMrlStdEstScrWater;
}

nDraw::DDMrlStdEstScrWater::~DDMrlStdEstScrWater() {
}

u32 nDraw::DDMrlStdEstScrWater::setDrawState(cDraw* pdraw, nDraw::PASS_TYPE overrideDrawPass) {
    return this->::nDraw::MaterialStd::setDrawState(pdraw, ((pdraw->mContext.drawmode & 1u) == 0) ? overrideDrawPass : ::nDraw::PASS_WATER);
}

bool nDraw::DDMrlStdEstScrWater::beginDraw(cDraw* pdraw, u32 pass) {
    return this->::nDraw::MaterialStd::beginDraw(pdraw, pass);
}

void nDraw::DDMrlStdEstScrWater::endDraw(cDraw* pdraw, u32 pass) {
    if (mpDepthStencilStateOrg != nullptr) {
        if (mpDepthStencilStateOrg == sShader2::getInstance()->getDepthStencilState(0xb81391b9u)) {
            setDepthStencilState(0xb81391b9u, 0);
        } else if (mpDepthStencilStateOrg == sShader2::getInstance()->getDepthStencilState(0x50a081bau)) {
            setDepthStencilState(0x50a081bau, 0);
        } else if (mpDepthStencilStateOrg == sShader2::getInstance()->getDepthStencilState(0xd79e01bdu)) {
            setDepthStencilState(0xd79e01bdu, 0);
        } else if (mpDepthStencilStateOrg == sShader2::getInstance()->getDepthStencilState(0x305111bfu)) {
            setDepthStencilState(0x305111bfu, 0);
        } else if (mpDepthStencilStateOrg == sShader2::getInstance()->getDepthStencilState(0x45aeb1c0u)) {
            setDepthStencilState(0x45aeb1c0u, 0);
        }
        mpDepthStencilStateOrg = nullptr;
    }
    nDraw::MaterialStdEst::endDraw(pdraw, pass);
}

const MtDTI& nDraw::DDMrlStdEstScrWater::getDTI() const {
    return nDraw::DDMrlStdEstScrWater::DTI;
}

