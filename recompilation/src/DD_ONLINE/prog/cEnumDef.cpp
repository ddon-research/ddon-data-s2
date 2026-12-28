// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cEnumDef.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEnumDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEnumDef::MyDTI cEnumDef::DTI("cEnumDef", &::MtObject::DTI, 16ul, 0u, 0u);

inline rEnumDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEnumDef::MyDTI rEnumDef::DTI("rEnumDef", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cEnumDef::MyDTI::newInstance() const {
    return new (16u) cEnumDef;
}

MtObject* rEnumDef::MyDTI::newInstance() const {
    return new (16u) rEnumDef;
}

bool rEnumDef::loadData(MtDataReader& in, cEnumDef* pData) {
    nDDOIO::readData(in, pData->mNameID);
    nDDOIO::readData(in, pData->mValue);
    return true;
}

const MtDTI& rEnumDef::getDTI() const {
    return rEnumDef::DTI;
}

MT_CTSTR rEnumDef::getExt() const {
    return "edf";
}

u32 rEnumDef::getDataVersion() const {
    return 4;
}

const MtDTI& cEnumDef::getDTI() const {
    return cEnumDef::DTI;
}

template cEnumDef* rTbl2<cEnumDef>::getData(unsigned int);

template bool rTbl2<cEnumDef>::load(MtStream&);

template bool rTbl2<cEnumDef>::loadCore(MtDataReader&);

template const cEnumDef* rTbl2<cEnumDef>::getData(unsigned int) const;

template unsigned int rTbl2<cEnumDef>::getDataNum() const;

template rTbl2<cEnumDef>::~rTbl2();

