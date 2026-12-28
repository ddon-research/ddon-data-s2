// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawMaterialStdEst.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "nDrawMaterial.h"
#include "nDrawMaterialStd.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::MaterialStdEst::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::MaterialStdEst::MyDTI nDraw::MaterialStdEst::DTI("nDraw::MaterialStdEst", &::nDraw::MaterialStd::DTI, 208ul, 0u, 0u);

MtObject* nDraw::MaterialStdEst::MyDTI::newInstance() const {
    return new (16u) ::nDraw::MaterialStdEst;
}

void nDraw::MaterialStdEst::usage() {
}

nDraw::MaterialStdEst::MaterialStdEst() {
    mTechnique = 0xC111EB29;
}

nDraw::MaterialStdEst::~MaterialStdEst() {
}

void nDraw::MaterialStdEst::createProperty(MtPropertyList& s) {
    this->::nDraw::Material::createProperty(s);
}

MtUI* nDraw::MaterialStdEst::createUI(MtProperty& prop) {
    return this->::nDraw::Material::createUI(prop);
}

const MtDTI& nDraw::MaterialStdEst::getDTI() const {
    return nDraw::MaterialStdEst::DTI;
}

