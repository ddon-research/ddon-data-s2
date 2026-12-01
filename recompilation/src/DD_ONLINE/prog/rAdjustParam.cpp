// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rAdjustParam.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cAdjustParam::getDTI() const {
    return cAdjustParam::DTI;
}

void cAdjustParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mParam", &mParam, 0u, 0u);
}

inline cAdjustParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAdjustParam::MyDTI cAdjustParam::DTI("cAdjustParam", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cAdjustParam::MyDTI::newInstance() const {
    return new (16u) cAdjustParam;
}

const MtDTI& rAdjustParam::getDTI() const {
    return rAdjustParam::DTI;
}

bool rAdjustParam::loadData(MtDataReader& in, cAdjustParam* pData) {
    pData->mParam = in.readF32();
    return true;
}

MT_CTSTR rAdjustParam::getExt() const {
    return "ajp";
}

u32 rAdjustParam::getDataVersion() const {
    return 256;
}

inline rAdjustParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAdjustParam::MyDTI rAdjustParam::DTI("rAdjustParam", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rAdjustParam::MyDTI::newInstance() const {
    return new (16u) rAdjustParam;
}

template cAdjustParam* rTbl2<cAdjustParam>::getData(unsigned int);

template bool rTbl2<cAdjustParam>::load(MtStream&);

// Approximate from the ELF
template bool rTbl2<cAdjustParam>::loadCore(MtDataReader&);

template const cAdjustParam* rTbl2<cAdjustParam>::getData(unsigned int) const;

template unsigned int rTbl2<cAdjustParam>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cAdjustParam>::~rTbl2();

