// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawMaterialStdDM.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "nDrawMaterial.h"
#include "nDrawMaterialStd.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::MaterialStdDM::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::MaterialStdDM::MyDTI nDraw::MaterialStdDM::DTI("nDraw::MaterialStdDM", &::nDraw::MaterialStd::DTI, 208ul, 0u, 0u);

MtObject* nDraw::MaterialStdDM::MyDTI::newInstance() const {
    return new (16u) ::nDraw::MaterialStdDM;
}

void nDraw::MaterialStdDM::usage() {
}

nDraw::MaterialStdDM::~MaterialStdDM() {
}

void nDraw::MaterialStdDM::createProperty(MtPropertyList& s) {
    this->::nDraw::Material::createProperty(s);
}

MtUI* nDraw::MaterialStdDM::createUI(MtProperty& prop) {
    return this->::nDraw::Material::createUI(prop);
}

const MtDTI& nDraw::MaterialStdDM::getDTI() const {
    return nDraw::MaterialStdDM::DTI;
}

