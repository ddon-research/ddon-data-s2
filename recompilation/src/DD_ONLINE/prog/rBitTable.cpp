// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rBitTable.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cBitTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBitTable::MyDTI cBitTable::DTI("cBitTable", &::MtObject::DTI, 24ul, 0u, 0u);

inline rBitTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rBitTable::MyDTI rBitTable::DTI("rBitTable", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cBitTable::MyDTI::newInstance() const {
    return new (16u) cBitTable;
}

MtObject* rBitTable::MyDTI::newInstance() const {
    return new (16u) rBitTable;
}

void cBitTable::createProperty(MtPropertyList& s) {
}

bool rBitTable::loadData(MtDataReader& in, cBitTable* pData) {
    nDDOIO::readData(in, pData->mBitData);
    nDDOIO::readData(in, pData->mCommandType);
    return true;
}

const MtDTI& rBitTable::getDTI() const {
    return rBitTable::DTI;
}

MT_CTSTR rBitTable::getExt() const {
    return "btb";
}

u32 rBitTable::getDataVersion() const {
    return 2;
}

const MtDTI& cBitTable::getDTI() const {
    return cBitTable::DTI;
}

template cBitTable* rTbl2<cBitTable>::getData(unsigned int);

template bool rTbl2<cBitTable>::load(MtStream&);

template bool rTbl2<cBitTable>::loadCore(MtDataReader&);

template const cBitTable* rTbl2<cBitTable>::getData(unsigned int) const;

template unsigned int rTbl2<cBitTable>::getDataNum() const;

template rTbl2<cBitTable>::~rTbl2();

