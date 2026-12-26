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

const MtDTI& nDraw::DDMrlStdEstScrWater::getDTI() const {
    return nDraw::DDMrlStdEstScrWater::DTI;
}

u32 nDraw::DDMrlStdEstScrWater::setDrawState(cDraw* pdraw, nDraw::PASS_TYPE overrideDrawPass) {
    return this->::nDraw::MaterialStd::setDrawState(pdraw, ((pdraw->mContext.drawmode & 1u) == 0) ? overrideDrawPass : ::nDraw::PASS_WATER);
}

bool nDraw::DDMrlStdEstScrWater::beginDraw(cDraw* pdraw, u32 pass) {
    return this->::nDraw::MaterialStd::beginDraw(pdraw, pass);
}

__attribute__((weak)) void nDraw::DDMrlStdEstScrWater::endDraw(cDraw* pdraw, u32 pass) {
    DDON_STUB("nDraw::DDMrlStdEstScrWater::endDraw")
    /* stub */
}

nDraw::DDMrlStdEstScrWater::~DDMrlStdEstScrWater() {
}

inline nDraw::DDMrlStdEstScrWater::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::DDMrlStdEstScrWater::MyDTI nDraw::DDMrlStdEstScrWater::DTI("nDraw::DDMrlStdEstScrWater", &::nDraw::MaterialStdEst::DTI, 224ul, 0u, 0u);

MtObject* nDraw::DDMrlStdEstScrWater::MyDTI::newInstance() const {
    return new (16u) ::nDraw::DDMrlStdEstScrWater;
}

