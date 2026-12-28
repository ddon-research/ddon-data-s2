// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rAtDfRateRaid.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cAtDfRateRaid::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAtDfRateRaid::MyDTI cAtDfRateRaid::DTI("cAtDfRateRaid", &::MtObject::DTI, 16ul, 0u, 0u);

inline rAtDfRateRaid::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAtDfRateRaid::MyDTI rAtDfRateRaid::DTI("rAtDfRateRaid", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cAtDfRateRaid::MyDTI::newInstance() const {
    return new (16u) cAtDfRateRaid;
}

void cAtDfRateRaid::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "攻撃力", &mAttack, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "攻防数", &mAtDfRate, 0u, 0u);
}

MtObject* rAtDfRateRaid::MyDTI::newInstance() const {
    return new (16u) rAtDfRateRaid;
}

bool rAtDfRateRaid::loadData(MtDataReader& in, cAtDfRateRaid* pData) {
    nDDOIO::readData(in, pData->mAttack);
    nDDOIO::readData(in, pData->mAtDfRate);
    return true;
}

const MtDTI& cAtDfRateRaid::getDTI() const {
    return cAtDfRateRaid::DTI;
}

const MtDTI& rAtDfRateRaid::getDTI() const {
    return rAtDfRateRaid::DTI;
}

MT_CTSTR rAtDfRateRaid::getExt() const {
    return "atdf_raid";
}

u32 rAtDfRateRaid::getDataVersion() const {
    return 17;
}

template cAtDfRateRaid* rTbl2<cAtDfRateRaid>::getData(unsigned int);

template bool rTbl2<cAtDfRateRaid>::load(MtStream&);

template bool rTbl2<cAtDfRateRaid>::loadCore(MtDataReader&);

template const cAtDfRateRaid* rTbl2<cAtDfRateRaid>::getData(unsigned int) const;

template unsigned int rTbl2<cAtDfRateRaid>::getDataNum() const;

template rTbl2<cAtDfRateRaid>::~rTbl2();

